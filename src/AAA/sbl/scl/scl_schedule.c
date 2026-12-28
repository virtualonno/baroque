#include "saturn/scl.h"

void SCL_SetBankA(Uint16 split);
void SCL_SetBankB(Uint16 split);

void SCL_DisplayFrame(void)
{
    SCL_Open();
    SCL_REGS.tvmd = (SCL_REGS.tvmd & 0x7FFF) | 0x8000;
    SCL_Close();
}

void SCL_SetFrameInterval(void)
{
    SCL_Open();
    SCL_REGS.tvmd &= 0x7FFF;
    SCL_Close();
}

void SCL_SetColRamMode(Sint32 mode)
{
    Uint16 value = mode;

    SCL_Open();
    SCL_REGS.ramctl = (SCL_REGS.ramctl & 0xCFFF) | (value << 12);
    VDP2_REGS->ramctl = SCL_REGS.ramctl;
    SCL_Close();
}

Uint16 SCL_GetColRamMode(void)
{
    const volatile Uint16 *ramctl = &SCL_REGS.ramctl;
    return (*ramctl >> 12) & 3;
}

void SCL_SetBack(Sint32 mode, Sint32 color)
{
    Uint16 split_a = mode;
    Uint16 split_b = color;

    SCL_SetBankA(split_a);
    SCL_SetBankB(split_b);
}

void SCL_SetBankA(Uint16 split)
{
    SCL_REGS.ramctl = (SCL_REGS.ramctl & 0xFEFF) | (split << 8);
}

void SCL_SetBankB(Uint16 split)
{
    SCL_REGS.ramctl = (SCL_REGS.ramctl & 0xFDFF) | (split << 9);
}

Uint16 SCL_GetBankA(void)
{
    const volatile Uint16 *ramctl = &SCL_REGS.ramctl;
    return (*ramctl >> 8) & 1;
}

Uint16 SCL_GetBankB(void)
{
    const volatile Uint16 *ramctl = &SCL_REGS.ramctl;
    return (*ramctl >> 9) & 1;
}

Uint16 SCL_CycleMask(Uint16 bank)
{
    switch (bank) {
    case SCL_CYCLE_NBG0: return 1;
    case SCL_CYCLE_NBG1: return 2;
    case SCL_CYCLE_NBG2: return 4;
    case SCL_CYCLE_NBG3: return 8;
    default: return 0;
    }
}

extern void SCL_AssignNameCycles(Uint16 surface, Uint16 *pattern, Uint32 *assigned);
extern void SCL_AssignCharacterCycles(Uint16 surface, Uint16 *pattern, Uint32 names);

#define A0 0x25E00000UL
#define A1 0x25E20000UL
#define B0 0x25E40000UL
#define B1 0x25E60000UL

/* The second half of an unsplit bank uses the first half's cycle pattern. */
#define SELECT_BANK(address) \
    { \
        if ((address) >= A0 && (address) < A1) \
            (address) = A0; \
        if ((address) >= A1 && (address) < B0) { \
            if (SCL_GetBankA()) \
                (address) = A1; \
            else \
                (address) = A0; \
        } \
        if ((address) >= B0 && (address) < B1) \
            (address) = B0; \
        if ((address) >= B1) { \
            if (SCL_GetBankB()) \
                (address) = B1; \
            else \
                (address) = B0; \
        } \
    }

void SCL_BuildCyclePatterns(void)
{
    Uint32 pages[4] = {0, 0, 0, 0};
    Uint32 chars[4] = {0, 0, 0, 0};
    Uint32 cells[2] = {0, 0};
    Uint32 names[4] = {0};
    Uint16 i, surface, character, base;
    Uint16 *page;

    SCL_Open();
    SCL_REGS.cyca0l = SCL_REGS.cyca0u = SCL_REGS.cyca1l = SCL_REGS.cyca1u =
        SCL_REGS.cycb0l = SCL_REGS.cycb0u = SCL_REGS.cycb1l = SCL_REGS.cycb1u = 0xFFFF;
    for (i = 0; i < 4; i++) {
        surface = SCL_CycleMask(i);
        if (SCL_REGS.bgon & surface) {
            if (!SCL_GetBitmapMode(surface)) {
                if (i < 2 && SCL_GetVerticalCellScroll(surface))
                    cells[i] = (Uint32)SCL_GetVerticalCellTable();
                page = (Uint16 *)SCL_GetPageAddress(surface, 0);
                pages[i] = (Uint32)page;
                if (SCL_GetPatternSize(surface)) {
                    character = *page;
                    if (SCL_GetFlipMode(surface))
                        character &= 0xFFF;
                    else
                        character &= 0x3FF;
                    base = SCL_GetCharacterBase(surface);
                    if (SCL_GetCharSize(surface)) {
                        character <<= 2;
                        character |= base & 3;
                        character |= (base & 0x1C) << 10;
                    } else {
                        character |= base << 10;
                    }
                } else {
                    character = page[1];
                }
                chars[i] = VDP2_VRAM_BASE + character * 32;
            }
            if (i < 2)
                SELECT_BANK(cells[i]);
            SELECT_BANK(pages[i]);
            SELECT_BANK(chars[i]);
        }
    }
    for (i = 0; i < 2; i++) {
        surface = SCL_CycleMask(i);
        if (SCL_REGS.bgon & surface) {
            switch (cells[i]) {
            case A0: SCL_AssignVerticalCycle(surface, &SCL_REGS.cyca0l); break;
            case A1: SCL_AssignVerticalCycle(surface, &SCL_REGS.cyca1l); break;
            case B0: SCL_AssignVerticalCycle(surface, &SCL_REGS.cycb0l); break;
            case B1: SCL_AssignVerticalCycle(surface, &SCL_REGS.cycb1l); break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        surface = SCL_CycleMask(i);
        if (SCL_REGS.bgon & surface) {
            switch (pages[i]) {
            case A0: SCL_AssignNameCycles(surface, &SCL_REGS.cyca0l, &names[i]); break;
            case A1: SCL_AssignNameCycles(surface, &SCL_REGS.cyca1l, &names[i]); break;
            case B0: SCL_AssignNameCycles(surface, &SCL_REGS.cycb0l, &names[i]); break;
            case B1: SCL_AssignNameCycles(surface, &SCL_REGS.cycb1l, &names[i]); break;
            }
            switch (chars[i]) {
            case A0: SCL_AssignCharacterCycles(surface, &SCL_REGS.cyca0l, names[i]); break;
            case A1: SCL_AssignCharacterCycles(surface, &SCL_REGS.cyca1l, names[i]); break;
            case B0: SCL_AssignCharacterCycles(surface, &SCL_REGS.cycb0l, names[i]); break;
            case B1: SCL_AssignCharacterCycles(surface, &SCL_REGS.cycb1l, names[i]); break;
            }
        }
    }
    SCL_Close();
}

void SCL_AssignVerticalCycle(Uint16 surface, Uint16 *pattern)
{
    Uint32 exclude = 0;
    Uint32 code = 0;
    Uint32 pair = ((Uint32)pattern[0] << 16) | pattern[1];

    switch (surface) {
    case SCL_NBG0:
        code = 12;
        exclude = 0xFFFFFF;
        break;
    case SCL_NBG1:
        code = 13;
        exclude = 0xFFFFF;
        break;
    }
    SCL_AssignCycle(&pair, code, exclude);
    pattern[0] = pair >> 16;
    pattern[1] = pair;
}

void SCL_AssignNameCycles(Uint16 surface, Uint16 *pattern, Uint32 *assigned)
{
    Uint32 code = 0;
    Uint32 pair = ((Uint32)pattern[0] << 16) | pattern[1];
    Uint16 reduction = SCL_GetReduction(surface);

    switch (surface) {
    case SCL_NBG0:
        code = 0;
        break;
    case SCL_NBG1:
        code = 1;
        break;
    case SCL_NBG2:
        code = 2;
        break;
    case SCL_NBG3:
        code = 3;
        break;
    }
    switch (reduction) {
    case SCL_REDUCE_QUARTER:
        *assigned |= SCL_AssignCycle(&pair, code, 0);
        *assigned |= SCL_AssignCycle(&pair, code, 0);
        /* fall through */
    case SCL_REDUCE_HALF:
        *assigned |= SCL_AssignCycle(&pair, code, 0);
        /* fall through */
    case SCL_REDUCE_NONE:
        *assigned |= SCL_AssignCycle(&pair, code, 0);
        break;
    }
    pattern[0] = pair >> 16;
    pattern[1] = pair;
}

/* An unused bank can be dedicated to one character
 * fetch code. Each access cycle occupies a nibble. */
#define ALL_CYCLES(code) \
    (((code) << 28) | ((code) << 24) | ((code) << 20) | ((code) << 16) | \
     ((code) << 12) | ((code) << 8) | ((code) << 4) | (code))

void SCL_AssignCharacterCycles(Uint16 surface, Uint16 *pattern, Uint32 names)
{
    Uint32 code = 0;
    Uint32 exclude = 0;
    Uint32 saved;
    Uint32 pair = ((Uint32)pattern[0] << 16) | pattern[1];
    Uint16 reduction = SCL_GetReduction(surface);
    Uint16 color = SCL_GetColorMode(surface);

    /* VDP2 character fetch codes: NBG0..NBG3 map to nibbles 4..7 in CYCA/CYCB. */
    switch (surface) {
    case SCL_NBG0: code = 4; break;
    case SCL_NBG1: code = 5; break;
    case SCL_NBG2: code = 6; break;
    case SCL_NBG3: code = 7; break;
    }
    /* When NBG0/NBG1 pattern-name fetch landed in T0 (top nibble), character data can take any free slot. */
    if ((surface == SCL_NBG0 || surface == SCL_NBG1) && (names & 0xF0000000UL)) {
        switch (color) {
        case SCL_COL_TYPE_16:
            switch (reduction) {
            case SCL_REDUCE_QUARTER:
                SCL_AssignCycle(&pair, code, 0);
                SCL_AssignCycle(&pair, code, 0);
                /* fall through */
            case SCL_REDUCE_HALF:
                SCL_AssignCycle(&pair, code, 0);
                /* fall through */
            case SCL_REDUCE_NONE:
                SCL_AssignCycle(&pair, code, 0);
                break;
            }
            break;
        case SCL_COL_TYPE_256:
            switch (reduction) {
            case SCL_REDUCE_HALF:
                SCL_AssignCycle(&pair, code, 0);
                SCL_AssignCycle(&pair, code, 0);
                /* fall through */
            case SCL_REDUCE_NONE:
                SCL_AssignCycle(&pair, code, 0);
                SCL_AssignCycle(&pair, code, 0);
                break;
            }
            break;
        case SCL_COL_TYPE_2048:
        case SCL_COL_TYPE_32768:
            SCL_AssignCycle(&pair, code, 0);
            SCL_AssignCycle(&pair, code, 0);
            SCL_AssignCycle(&pair, code, 0);
            SCL_AssignCycle(&pair, code, 0);
            break;
        case SCL_COL_TYPE_16777216:
            if (pair == 0xFFFFFFFFUL)
                pair = ALL_CYCLES(code);
            break;
        }
    } else {
        /* Exclude cycles disallowed by VDP2 pipeline latency relative to the pattern-name fetch slot. */
        if (names & 0xF0000000UL)
            exclude = 0x000F0000;
        else if (names & 0x0F000000)
            exclude = 0x0000F000;
        else if (names & 0x00F00000)
            exclude = 0x0000FF00;
        else if (names & 0x000F0000)
            exclude = 0x0000FFF0;
        else if (names & 0x0000F000)
            exclude = 0x0000FFFF;
        else if (names & 0x00000F00)
            exclude = 0xF000FFFFUL;
        else if (names & 0x000000F0)
            exclude = 0xFF00FFFFUL;
        else if (names & 0x0000000F)
            exclude = 0xFFF0FFFFUL;

        /* Color modes 0..4 (16/256/2048/32K/16M) scale the required character cycles per line. */
        switch (color) {
        case SCL_COL_TYPE_16:
            switch (reduction) {
            case SCL_REDUCE_QUARTER:
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                /* fall through */
            case SCL_REDUCE_HALF:
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                /* fall through */
            case SCL_REDUCE_NONE:
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                break;
            }
            break;
        case SCL_COL_TYPE_256:
            switch (reduction) {
            case SCL_REDUCE_HALF:
                saved = names;
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                names = saved;
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                /* fall through */
            case SCL_REDUCE_NONE:
                saved = names;
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                names = saved;
                SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
                break;
            }
            break;
        case SCL_COL_TYPE_2048:
        case SCL_COL_TYPE_32768:
            saved = names;
            SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
            names = saved;
            SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
            names = saved;
            SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
            names = saved;
            SCL_AssignCycle(&pair, code, SCL_ReserveCycle(&names) | exclude);
            break;
        case SCL_COL_TYPE_16777216:
            if (pair == 0xFFFFFFFFUL)
                pair = ALL_CYCLES(code);
            break;
        }
    }
    pattern[0] = pair >> 16;
    pattern[1] = pair;
}

Uint32 SCL_ReserveCycle(Uint32 *pattern)
{
    Uint32 mask;

    for (mask = 0xF0000000UL; mask; mask >>= 4) {
        if ((*pattern & mask) == mask) {
            *pattern &= ~mask;
            return mask;
        }
    }
    return 0;
}

Uint32 SCL_AssignCycle(Uint32 *pattern, Uint32 code, Uint32 excluded)
{
    Uint32 mask;
    Uint16 i;

    code <<= 28;
    mask = 0xF0000000UL;
    for (i = 0; i < 8; i++) {
        if ((excluded & mask) != mask && (*pattern & mask) == mask) {
            *pattern = (*pattern & ~mask) | code;
            return mask;
        }
        code >>= 4;
        mask >>= 4;
    }
    return 0;
}

#define COLOR_BUFFER ((void *)g_scl_color_buffer)

void SCL_CopyWords(Uint16 *dst, const Uint16 *src, Uint32 count)
{
    Uint32 i;

    if (dst && src) {
        for (i = 0; i < count; i++) {
            *dst++ = *src++;
        }
    }
}

void SCL_SetLineColor(Uint16 *table, const Uint16 *colors, Uint16 count)
{
    SCL_Open();
    SCL_CopyWords(table, colors, count);
    SCL_PAIRS.line_color = ((Uint32)table - VDP2_VRAM_BASE) >> 1;
    if (count == 1) {
        SCL_PAIRS.line_color &= 0x7FFFFFFFUL;
    } else {
        SCL_PAIRS.line_color |= 0x80000000UL;
    }
    SCL_Close();
}

void SCL_EnableLineColor(Uint16 surfaces)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        SCL_REGS.lnclen |= 1;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.lnclen |= 2;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.lnclen |= 4;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.lnclen |= 8;
    }
    if (surfaces & SCL_RBG0) {
        SCL_REGS.lnclen |= 16;
    }
    if (surfaces & SCL_SPR) {
        SCL_REGS.lnclen |= 32;
    }
    SCL_Close();
}

void SCL_DisableLineColor(Uint16 surfaces)
{
    SCL_Open();
    if ((surfaces & SCL_NBG0) || (surfaces & SCL_RBG1)) {
        SCL_REGS.lnclen &= 0xFFFE;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.lnclen &= 0xFFFD;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.lnclen &= 0xFFFB;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.lnclen &= 0xFFF7;
    }
    if (surfaces & SCL_RBG0) {
        SCL_REGS.lnclen &= 0xFFEF;
    }
    if (surfaces & SCL_SPR) {
        SCL_REGS.lnclen &= 0xFFDF;
    }
    SCL_Close();
}

void SCL_SetColorBuffer(Uint16 index, const void *colors, Uint16 count, Uint16 surface)
{
    SCL_OpenColor();
    index += SCL_GetColorOffset(surface) * 256;
    if (SCL_GetColRamMode() == 2) {
        const Uint32 *src_long = colors;
        Uint32 *dest = (Uint32 *)COLOR_BUFFER + index;

        do {
            *dest++ = *src_long++;
        } while (--count);
    } else {
        const Uint16 *src_word = colors;
        Uint16 *dest = (Uint16 *)COLOR_BUFFER + index;

        do {
            *dest++ = *src_word++;
        } while (--count);
    }
    SCL_CloseColor();
}

void SCL_FillColorBuffer(Uint16 index, Rgb15 color, Uint16 count, Uint16 surface)
{
    SCL_OpenColor();
    index += SCL_GetColorOffset(surface) * 256;
    if (SCL_GetColRamMode() == 2) {
        Uint32 *dest = (Uint32 *)COLOR_BUFFER + index;

        do {
            *dest++ = SCL_EXPAND_COLOR(color);
        } while (--count);
    } else {
        Uint16 *dest = (Uint16 *)COLOR_BUFFER + index;

        do {
            *dest++ = color;
        } while (--count);
    }
    SCL_CloseColor();
}

void SCL_EnableDisplay(Uint16 surfaces)
{
    SCL_Open();
    SCL_REGS.bgon |= surfaces;
    SCL_Close();
}

void SCL_SetDisplay(Uint16 surfaces)
{
    SCL_Open();
    SCL_REGS.bgon = (SCL_REGS.bgon & 0xFF00) | surfaces;
    SCL_Close();
}

void SCL_DisableDisplay(Uint16 surfaces)
{
    SCL_Open();
    SCL_REGS.bgon &= surfaces ^ 0x1F3F;
    SCL_Close();
}

void SCL_SetCharacter(Uint16 surfaces, Uint16 color, Uint16 bitmap, Uint16 size)
{
    SCL_Open();
    if (surfaces & (SCL_NBG0 | SCL_RBG1)) {
        color <<= 4;
        SCL_REGS.chctla &= 0xFF00;
        if (bitmap) {
            SCL_REGS.chctla |= color | (size << 2) | 2;
        } else {
            SCL_REGS.chctla |= color | size;
        }
    }
    if (surfaces & SCL_NBG1) {
        color <<= 12;
        SCL_REGS.chctla &= 0x00FF;
        if (bitmap) {
            SCL_REGS.chctla |= color | (size << 10) | 0x200;
        } else {
            SCL_REGS.chctla |= color | (size << 8);
        }
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.chctlb = (SCL_REGS.chctlb & 0xFFF0) | (color << 1) | size;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.chctlb = (SCL_REGS.chctlb & 0xFF0F) | (color << 5) | (size << 4);
    }
    if (surfaces & SCL_RBG0) {
        color <<= 12;
        SCL_REGS.chctlb &= 0x00FF;
        if (bitmap) {
            SCL_REGS.chctlb |= color | (size << 10) | 0x200;
        } else {
            SCL_REGS.chctlb |= color | (size << 8);
        }
    }
    SCL_Close();
}

/* RBG1 shares NBG0's character and pattern name controls. */

Uint16 SCL_GetColorMode(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return (SCL_REGS.chctla & (7 << 4)) >> 4;
    case SCL_NBG1:
        return (SCL_REGS.chctla & (3 << 12)) >> 12;
    case SCL_NBG2:
        return (SCL_REGS.chctlb & (1 << 1)) >> 1;
    case SCL_NBG3:
        return (SCL_REGS.chctlb & (1 << 5)) >> 5;
    case SCL_RBG0:
        return (SCL_REGS.chctlb & (7 << 12)) >> 12;
    }
    return 0xFFFF;
}

Uint16 SCL_GetBitmapMode(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return (SCL_REGS.chctla & (1 << 1)) >> 1;
    case SCL_NBG1:
        return (SCL_REGS.chctla & (1 << 9)) >> 9;
    case SCL_RBG0:
        return (SCL_REGS.chctlb & (1 << 9)) >> 9;
    }
    return 0;
}

Uint16 SCL_GetCharSize(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return SCL_REGS.chctla & 1;
    case SCL_NBG1:
        return (SCL_REGS.chctla & (1 << 8)) >> 8;
    case SCL_NBG2:
        return SCL_REGS.chctlb & 1;
    case SCL_NBG3:
        return (SCL_REGS.chctlb & (1 << 4)) >> 4;
    case SCL_RBG0:
        return (SCL_REGS.chctlb & (1 << 8)) >> 8;
    }
    return 0xFFFF;
}

void SCL_SetPatternSize(Uint16 surfaces, Uint16 value)
{
    SCL_Open();
    value <<= 15;
    if (surfaces & (SCL_NBG0 | SCL_RBG1)) {
        SCL_REGS.pncn0 = (SCL_REGS.pncn0 & 0x7FFF) | value;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.pncn1 = (SCL_REGS.pncn1 & 0x7FFF) | value;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.pncn2 = (SCL_REGS.pncn2 & 0x7FFF) | value;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.pncn3 = (SCL_REGS.pncn3 & 0x7FFF) | value;
    }
    if (surfaces & SCL_RBG0) {
        SCL_REGS.pncr = (SCL_REGS.pncr & 0x7FFF) | value;
    }
    SCL_Close();
}

Uint16 SCL_GetPatternSize(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
    case SCL_RBG1:
        return (SCL_REGS.pncn0 & (1 << 15)) >> 15;
    case SCL_NBG1:
        return (SCL_REGS.pncn1 & (1 << 15)) >> 15;
    case SCL_NBG2:
        return (SCL_REGS.pncn2 & (1 << 15)) >> 15;
    case SCL_NBG3:
        return (SCL_REGS.pncn3 & (1 << 15)) >> 15;
    case SCL_RBG0:
        return (SCL_REGS.pncr & (1 << 15)) >> 15;
    }
    return 0xFFFF;
}

void SCL_SetPatternControl(Uint16 surfaces, Uint16 flip, Uint16 priority,
                           Uint16 color, Uint16 palette, Uint16 character)
{
    SCL_Open();
    flip <<= 14;
    priority <<= 9;
    color <<= 8;
    palette <<= 5;
    if (surfaces & (SCL_NBG0 | SCL_RBG1)) {
        SCL_REGS.pncn0 = (SCL_REGS.pncn0 & 0x8000) | flip | priority | color | palette | character;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.pncn1 = (SCL_REGS.pncn1 & 0x8000) | flip | priority | color | palette | character;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.pncn2 = (SCL_REGS.pncn2 & 0x8000) | flip | priority | color | palette | character;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.pncn3 = (SCL_REGS.pncn3 & 0x8000) | flip | priority | color | palette | character;
    }
    if (surfaces & SCL_RBG0) {
        SCL_REGS.pncr = (SCL_REGS.pncr & 0x8000) | flip | priority | color | palette | character;
    }
    SCL_Close();
}

Uint16 SCL_GetFlipMode(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
    case SCL_RBG1:
        return (SCL_REGS.pncn0 & (1 << 14)) >> 14;
    case SCL_NBG1:
        return (SCL_REGS.pncn1 & (1 << 14)) >> 14;
    case SCL_NBG2:
        return (SCL_REGS.pncn2 & (1 << 14)) >> 14;
    case SCL_NBG3:
        return (SCL_REGS.pncn3 & (1 << 14)) >> 14;
    case SCL_RBG0:
        return (SCL_REGS.pncr & (1 << 14)) >> 14;
    }
    return 0xFFFF;
}

void SCL_SetCharacterBase(Uint16 surfaces, Uint16 value)
{
    SCL_Open();
    if (surfaces & (SCL_NBG0 | SCL_RBG1)) {
        SCL_REGS.pncn0 = (SCL_REGS.pncn0 & 0xFFE0) | value;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.pncn1 = (SCL_REGS.pncn1 & 0xFFE0) | value;
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.pncn2 = (SCL_REGS.pncn2 & 0xFFE0) | value;
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.pncn3 = (SCL_REGS.pncn3 & 0xFFE0) | value;
    }
    if (surfaces & SCL_RBG0) {
        SCL_REGS.pncr = (SCL_REGS.pncr & 0xFFE0) | value;
    }
    SCL_Close();
}

Uint16 SCL_GetCharacterBase(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
    case SCL_RBG1:
        return SCL_REGS.pncn0 & 31;
    case SCL_NBG1:
        return SCL_REGS.pncn1 & 31;
    case SCL_NBG2:
        return SCL_REGS.pncn2 & 31;
    case SCL_NBG3:
        return SCL_REGS.pncn3 & 31;
    case SCL_RBG0:
        return SCL_REGS.pncr & 31;
    }
    return 0xFFFF;
}

void SCL_SetPlaneSize(Uint16 surfaces, Uint16 value)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xFFFC) | value;
    }
    if (surfaces & SCL_NBG1) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xFFF3) | (value << 2);
    }
    if (surfaces & SCL_NBG2) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xFFCF) | (value << 4);
    }
    if (surfaces & SCL_NBG3) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xFF3F) | (value << 6);
    }
    if (surfaces & SCL_RBG0) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xFCFF) | (value << 8);
    }
    if (surfaces & SCL_RBG1) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xCFFF) | (value << 12);
    }
    SCL_Close();
}

Uint16 SCL_GetPlaneSize(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return SCL_REGS.plsz & 3;
    case SCL_NBG1:
        return (SCL_REGS.plsz & (3 << 2)) >> 2;
    case SCL_NBG2:
        return (SCL_REGS.plsz & (3 << 4)) >> 4;
    case SCL_NBG3:
        return (SCL_REGS.plsz & (3 << 6)) >> 6;
    case SCL_RBG0:
        return (SCL_REGS.plsz & (3 << 8)) >> 8;
    case SCL_RBG1:
        return (SCL_REGS.plsz & (3 << 12)) >> 12;
    }
    return 0xFFFF;
}

void SCL_SetScreenOver(Uint16 surfaces, Uint16 value)
{
    SCL_Open();
    if (surfaces & SCL_RBG0) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0xF3FF) | (value << 10);
    }
    if (surfaces & SCL_RBG1) {
        SCL_REGS.plsz = (SCL_REGS.plsz & 0x3FFF) | (value << 14);
    }
    SCL_Close();
}

Uint16 SCL_PageBytes(Uint16 surface)
{
    if (SCL_GetPatternSize(surface)) {
        if (SCL_GetCharSize(surface)) {
            return 0x800;
        }
        return 0x2000;
    }
    if (SCL_GetCharSize(surface)) {
        return 0x1000;
    }
    return 0x4000;
}

Uint16 SCL_PageNumber(Uint16 surface, const void *address)
{
    if (SCL_GetBitmapMode(surface)) {
        return (((Uint32)address - VDP2_VRAM_BASE) >> 17) & 7;
    }
    return (((Uint32)address - VDP2_VRAM_BASE) / SCL_PageBytes(surface)) & 0x1FF;
}
