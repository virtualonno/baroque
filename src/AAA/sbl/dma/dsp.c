#include "saturn/dsp.h"
#include "saturn/int.h"
#include "saturn/scu.h"

void DSP_LoadProgram(Uint8 address, const Uint32 *src, Uint16 words)
{
    Uint32 control;
    Sint32 i;

    INT_CHANGE_SCU_MASK(~0UL, SCU_INT_DSP_END);
    SCU_DSP_CONTROL = 0;
    control = address | SCU_DSP_CTRL_LE;
    SCU_DSP_CONTROL = control;
    for (i = 0; i < words; i++) {
        SCU_DSP_PROGRAM = *src++;
    }
}

void DSP_WriteData(Uint8 address, const Uint32 *src, Uint16 words)
{
    Uint32 offset;
    Sint32 i;

    SCU_DSP_CONTROL = 0;
    offset = address;
    SCU_DSP_ADDRESS = offset;
    for (i = 0; i < words; i++) {
        SCU_DSP_DATA = *src++;
    }
}

void DSP_ReadData(Uint32 *dst, Uint8 address, Uint16 words)
{
    Uint32 offset;
    Sint32 i;

    SCU_DSP_CONTROL = 0;
    offset = address;
    SCU_DSP_ADDRESS = offset++;
    for (i = 0; i < words; i++) {
        *dst++ = SCU_DSP_DATA;
    }
}

void DSP_Start(Uint8 address)
{
    Uint32 control;

    SCU_DSP_CONTROL = 0;
    control = address | SCU_DSP_CTRL_EX | SCU_DSP_CTRL_LE;
    SCU_DSP_CONTROL = control;
}

void DSP_Stop(void)
{
    SCU_DSP_CONTROL = 0;
}

Bool DSP_CheckEnd(void)
{
    if (SCU_DSP_STATUS & SCU_INT_DSP_END) {
        while (SCU_DSP_CONTROL & SCU_DSP_CTRL_DMA_BUSY) {
        }
        SCU_DSP_STATUS = ~SCU_INT_DSP_END;
        SH2_CCR_WORD |= 0x10;
        return TRUE;
    } else {
        return FALSE;
    }
}
