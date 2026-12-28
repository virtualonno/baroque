#include "saturn/scl.h"
#include "saturn/hw.h"

#define SET_CLOCK SATURN_BIOS_SET_CLOCK
#define DOT_CLOCK SATURN_BIOS_DOT_CLOCK

void SCL_SetDisplayMode(Uint16 interlace, Uint16 vertical, Uint16 horizontal)
{
    Uint32 clock = DOT_CLOCK;

    SCL_REGS.tvmd &= 0xff08;
    switch (vertical) {
    case SCL_224LINE: SCL_REGS.tvmd |= 0; break;
    case SCL_240LINE: SCL_REGS.tvmd |= 0x10; break;
    case SCL_256LINE: SCL_REGS.tvmd |= 0x20; break;
    }
    switch (interlace) {
    case SCL_INTERLACE_NONE: SCL_REGS.tvmd |= 0; break;
    case SCL_INTERLACE_SINGLE: SCL_REGS.tvmd |= 0x80; break;
    case SCL_INTERLACE_DOUBLE: SCL_REGS.tvmd |= 0xc0; break;
    }
    switch (horizontal) {
    case SCL_HORIZONTAL_NORMAL_A:
        SCL_REGS.tvmd |= 0;
        if (clock != 0)
            SET_CLOCK(0);
        break;
    case SCL_NORMAL_B:
        SCL_REGS.tvmd |= 1;
        if (clock != 1)
            SET_CLOCK(1);
        break;
    case SCL_HORIZONTAL_HI_A:
        SCL_REGS.tvmd |= 2;
        if (clock != 0)
            SET_CLOCK(0);
        break;
    case SCL_HORIZONTAL_HI_B:
        SCL_REGS.tvmd |= 3;
        if (clock != 1)
            SET_CLOCK(1);
        break;
    case SCL_HORIZONTAL_WIDE_A:
        SCL_REGS.tvmd |= 4;
        if (clock != 0)
            SET_CLOCK(0);
        break;
    case SCL_HORIZONTAL_WIDE_B:
        SCL_REGS.tvmd |= 5;
        if (clock != 1)
            SET_CLOCK(1);
        break;
    case SCL_HORIZONTAL_EXWIDE_A:
        SCL_REGS.tvmd |= 6;
        if (clock != 0)
            SET_CLOCK(0);
        break;
    case SCL_HORIZONTAL_EXWIDE_B:
        SCL_REGS.tvmd |= 7;
        if (clock != 1)
            SET_CLOCK(1);
        break;
    }
}
