#include "saturn/scl.h"

void SCL_SetColorOffset(Uint16 surface, Uint16 offset)
{
    Uint16 unit = SCL_GetColRamMode() == 2 ? 1024 : 512;

    offset /= unit;
    switch (surface) {
    case SCL_NBG0:
    case SCL_RBG1:
        SCL_REGS.craofa = (SCL_REGS.craofa & 0xFFF0) | offset;
        break;
    case SCL_NBG1:
        SCL_REGS.craofa = (SCL_REGS.craofa & 0xFF0F) | (offset << 4);
        break;
    case SCL_NBG2:
        SCL_REGS.craofa = (SCL_REGS.craofa & 0xF0FF) | (offset << 8);
        break;
    case SCL_NBG3:
        SCL_REGS.craofa = (SCL_REGS.craofa & 0x0FFF) | (offset << 12);
        break;
    case SCL_RBG0:
        SCL_REGS.craofb = (SCL_REGS.craofb & 0xFFF0) | offset;
        break;
    case SCL_SPR:
        SCL_REGS.craofb = (SCL_REGS.craofb & 0xFF0F) | (offset << 4);
        break;
    }
}

Uint16 SCL_GetColorOffset(Uint16 surface)
{
    switch (surface) {
    case SCL_SURFACE_NONE:
        return 0;
    case SCL_NBG0:
    case SCL_RBG1:
        return (SCL_REGS.craofa & 0x0003) >> 0;
    case SCL_NBG1:
        return (SCL_REGS.craofa & 0x0030) >> 4;
    case SCL_NBG2:
        return (SCL_REGS.craofa & 0x0300) >> 8;
    case SCL_NBG3:
        return (SCL_REGS.craofa & 0x3000) >> 12;
    case SCL_RBG0:
        return (SCL_REGS.craofb & 0x0003) >> 0;
    case SCL_SPR:
        return (SCL_REGS.craofb & 0x0030) >> 4;
    }
    return 0xFFFF;
}

Uint8 *SCL_ColorAddress(Uint16 surface)
{
    Uint16 unit = SCL_GetColRamMode() == 2 ? 1024 : 512;

    return (Uint8 *)(VDP2_CRAM_BASE + SCL_GetColorOffset(surface) * unit);
}

void SCL_SetColRam(Uint16 index, const void *src, Uint16 count, Uint16 surface)
{
    if (SCL_GetColRamMode() == 2) {
        Uint32 *dest = (Uint32 *)SCL_ColorAddress(surface) + index;

        do {
            *dest++ = *(const Uint32 *)src;
            src = (const Uint32 *)src + 1;
        } while (--count);
    } else {
        Uint16 *dest = (Uint16 *)SCL_ColorAddress(surface) + index;

        do {
            *dest++ = *(const Uint16 *)src;
            src = (const Uint16 *)src + 1;
        } while (--count);
    }
}

void SCL_FillColRam(Uint16 index, Rgb15 color, Uint16 count, Uint16 surface)
{
    if (SCL_GetColRamMode() == 2) {
        Uint32 *dest = (Uint32 *)SCL_ColorAddress(surface) + index;

        do {
            *dest++ = SCL_EXPAND_COLOR(color);
        } while (--count);
    } else {
        Uint16 *dest = (Uint16 *)SCL_ColorAddress(surface) + index;

        do {
            *dest++ = color;
        } while (--count);
    }
}
