#include "saturn/scl.h"

/* Each map register holds two six-bit page numbers, one per byte. */
#define WRITE_PLANES(n) \
    case 2 * (n): \
        map[n] = (map[n] & 0xFF00) | page; \
        break; \
    case 2 * (n) + 1: \
        map[n] = (map[n] & 0xFF) | (page << 8); \
        break

#define READ_PLANES(n) \
    case 2 * (n): return map[n] & 0x3F; \
    case 2 * (n) + 1: return (map[n] & 0x3F00) >> 8

/* The upper three bits of each page number select the map offset. */
void SCL_SetMapOffset(Uint16 surfaces, Uint16 page)
{
    SCL_Open();
    if (surfaces & SCL_NBG0) {
        page >>= 6;
        SCL_REGS.mpofn = (SCL_REGS.mpofn & 0xFFF0) | page;
    }
    if (surfaces & SCL_NBG1) {
        page = (page & 0x1C0) >> 2;
        SCL_REGS.mpofn = (SCL_REGS.mpofn & 0xFF0F) | page;
    }
    if (surfaces & SCL_NBG2) {
        page = (page & 0x1C0) << 2;
        SCL_REGS.mpofn = (SCL_REGS.mpofn & 0xF0FF) | page;
    }
    if (surfaces & SCL_NBG3) {
        page = (page & 0x1C0) << 6;
        SCL_REGS.mpofn = (SCL_REGS.mpofn & 0x0FFF) | page;
    }
    if (surfaces & SCL_RBG0) {
        page >>= 6;
        SCL_REGS.mpofr = (SCL_REGS.mpofr & 0xFFF0) | page;
    }
    if (surfaces & SCL_RBG1) {
        page = (page & 0x1C0) >> 2;
        SCL_REGS.mpofr = (SCL_REGS.mpofr & 0xFF0F) | page;
    }
    SCL_Close();
}

Uint16 SCL_GetMapOffset(Uint16 surface)
{
    switch (surface) {
    case SCL_NBG0:
        return SCL_REGS.mpofn & 7;
    case SCL_NBG1:
        return (SCL_REGS.mpofn & (7 << 4)) >> 4;
    case SCL_NBG2:
        return (SCL_REGS.mpofn & (7 << 8)) >> 8;
    case SCL_NBG3:
        return (SCL_REGS.mpofn & (7 << 12)) >> 12;
    case SCL_RBG0:
        return SCL_REGS.mpofr & 7;
    case SCL_RBG1:
        return (SCL_REGS.mpofr & (7 << 4)) >> 4;
    }
    return 0xFFFF;
}

void SCL_SetMapPage(Uint16 *map, Uint16 plane, Uint16 page)
{
    SCL_Open();
    page &= 0x3F;
    switch (plane) {
    WRITE_PLANES(0);
    WRITE_PLANES(1);
    WRITE_PLANES(2);
    WRITE_PLANES(3);
    WRITE_PLANES(4);
    WRITE_PLANES(5);
    WRITE_PLANES(6);
    WRITE_PLANES(7);
    }
    SCL_Close();
}

Uint16 SCL_GetMapPage(const Uint16 *map, Uint16 plane)
{
    switch (plane) {
    READ_PLANES(0);
    READ_PLANES(1);
    READ_PLANES(2);
    READ_PLANES(3);
    READ_PLANES(4);
    READ_PLANES(5);
    READ_PLANES(6);
    READ_PLANES(7);
    }
    return 0xFFFF;
}

void SCL_SetPlanePage(Uint16 surface, Uint16 plane, Uint16 page)
{
    switch (surface) {
    case SCL_NBG0:
        SCL_SetMapPage(&SCL_REGS.mpabn0, plane, page);
        break;
    case SCL_NBG1:
        SCL_SetMapPage(&SCL_REGS.mpabn1, plane, page);
        break;
    case SCL_NBG2:
        SCL_SetMapPage(&SCL_REGS.mpabn2, plane, page);
        break;
    case SCL_NBG3:
        SCL_SetMapPage(&SCL_REGS.mpabn3, plane, page);
        break;
    case SCL_RBG0:
        SCL_SetMapPage(&SCL_REGS.mpabra, plane, page);
        break;
    case SCL_RBG1:
        SCL_SetMapPage(&SCL_REGS.mpabrb, plane, page);
        break;
    }
}

Uint16 SCL_GetPlanePage(Uint16 surface, Uint16 plane)
{
    switch (surface) {
    case SCL_NBG0:
        return SCL_GetMapPage(&SCL_REGS.mpabn0, plane);
    case SCL_NBG1:
        return SCL_GetMapPage(&SCL_REGS.mpabn1, plane);
    case SCL_NBG2:
        return SCL_GetMapPage(&SCL_REGS.mpabn2, plane);
    case SCL_NBG3:
        return SCL_GetMapPage(&SCL_REGS.mpabn3, plane);
    case SCL_RBG0:
        return SCL_GetMapPage(&SCL_REGS.mpabra, plane);
    case SCL_RBG1:
        return SCL_GetMapPage(&SCL_REGS.mpabrb, plane);
    }
    return 0xFFFF;
}

void SCL_SetMap(Uint16 surface, const void *address)
{
    Uint16 page;

    if (surface == SCL_RBG0 || surface == SCL_RBG1) {
        page = SCL_PageNumber(SCL_RBG0, address);
    } else {
        page = SCL_PageNumber(surface, address);
    }
    switch (surface) {
    case SCL_RBG0:
    case SCL_RBG1:
        SCL_SetPlanePage(surface, 4, page);
        SCL_SetPlanePage(surface, 5, page);
        SCL_SetPlanePage(surface, 6, page);
        SCL_SetPlanePage(surface, 7, page);
        SCL_SetPlanePage(surface, 8, page);
        SCL_SetPlanePage(surface, 9, page);
        SCL_SetPlanePage(surface, 10, page);
        SCL_SetPlanePage(surface, 11, page);
        SCL_SetPlanePage(surface, 12, page);
        SCL_SetPlanePage(surface, 13, page);
        SCL_SetPlanePage(surface, 14, page);
        SCL_SetPlanePage(surface, 15, page);
        /* fall through */
    case SCL_NBG0:
    case SCL_NBG1:
    case SCL_NBG2:
    case SCL_NBG3:
        SCL_SetPlanePage(surface, 0, page);
        SCL_SetPlanePage(surface, 1, page);
        SCL_SetPlanePage(surface, 2, page);
        SCL_SetPlanePage(surface, 3, page);
        SCL_SetMapOffset(surface, page);
        break;
    }
}

Uint8 *SCL_GetPageAddress(Uint16 surface, Uint16 plane)
{
    return (Uint8 *)(VDP2_VRAM_BASE +
                    ((SCL_GetMapOffset(surface) << 6) | SCL_GetPlanePage(surface, plane)) *
                    SCL_PageBytes(surface));
}
