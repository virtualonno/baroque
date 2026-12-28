#include "saturn/per.h"
#include "baroque/sys.h"

PerRecord *g_aaa_per_records __attribute__((section(".cbss"))) = 0;
PerPortInfo *g_aaa_per_ports __attribute__((section(".cbss"))) = 0;
PerPort g_aaa_port_data[2] __attribute__((section(".xbss"))) = { 0 };
Uint8 g_per_work_buffer[432] __attribute__((section(".xbss"))) = { 0 };

#define PER_NO_DEVICE 0xFFU
#define PER_DEVICE_ID(p) ((Uint8)((p)->id | (p)->extended_id))

extern PerRecord *g_aaa_per_records;
extern PerPortInfo *g_aaa_per_ports;
extern PerPort g_aaa_port_data[2];

Sint32 PER_InitPads(void)
{
    return PER_Init(2, 12, 15, g_per_work_buffer, 0);
}

void PER_UpdatePorts(void)
{
    PerPort *out;
    PerRecord *records;

    PER_GetData(&g_aaa_per_records, &g_aaa_per_ports);
    records = g_aaa_per_records;
    out = g_aaa_port_data;
    out[0].status = g_aaa_per_ports[0].status | g_aaa_per_ports[0].count;
    out[0].count = g_aaa_per_ports[0].count;
    out[0].devices = records;
    out[1].status = g_aaa_per_ports[1].status | g_aaa_per_ports[1].count;
    out[1].count = g_aaa_per_ports[1].count;
    out[1].devices = g_aaa_per_ports[0].count == 0 ? records + 1 : records + g_aaa_per_ports[0].count;
}

PerRecord *PER_GetRawPad(void *work, Sint32 port)
{
    PerPort *input = work;
    PerRecord *result = NULL;

    if ((Uint32)port < input->count) {
        PerRecord *pad = &input->devices[port];

        if (PER_DEVICE_ID(pad) != PER_NO_DEVICE) {
            result = pad;
        }
    }
    return result;
}

/* Unlike the raw lookup, this counts only occupied slots. */
PerRecord *PER_GetConnectedPad(const PerPort *work, Uint32 index)
{
    PerRecord *result = NULL;
    Uint32 connected = 0;
    Uint32 i;

    for (i = 0; i < work->count; i++) {
        if (PER_DEVICE_ID(&work->devices[i]) != PER_NO_DEVICE) {
            if (connected == index) {
                result = &work->devices[i];
                break;
            }
            connected++;
        }
    }
    return result;
}

void PER_DecodeDigital(const PerRecord *raw, PadState *out)
{
    Uint16 held = (~raw->data[1] & 0xFF) | ((~raw->data[0] & 0xFF) << 8);

    out->trigger = (out->held ^ held) & held;
    out->release = ~held & out->held;
    out->held = held;
}

void PER_DecodeAnalog(const PerRecord *raw, PadState *out)
{
    Uint16 held = (~raw->data[1] & 0xF8) | ((~raw->data[0] & 0xFF) << 8);
    Uint8 dir = 0;

    out->trigger = (out->held ^ held) & held;
    out->release = ~held & out->held;
    out->held = held;
    out->analog_axes[0] = raw->data[2];
    out->analog_axes[1] = raw->data[3];
    out->analog_axes[3] = raw->data[4];
    out->analog_axes[2] = raw->data[5];
    if (out->analog_axes[1] < 64)
        dir |= 1;
    if (out->analog_axes[1] > 192)
        dir |= 2;
    if (out->analog_axes[0] < 64)
        dir |= 4;
    if (out->analog_axes[0] > 192)
        dir |= 8;

    out->analog_dir_trig = (out->analog_dir_held ^ dir) & dir;
    out->analog_dir_rel = (out->analog_dir_held ^ dir) & ~dir;
    out->analog_dir_held = dir;
}

void PER_DecodePad(const PerRecord *pad, PadState *out)
{
    Uint8 id = PER_NO_DEVICE;

    if (pad != NULL) {
        id = PER_DEVICE_ID(pad);
        per_decoders[id](pad, out);
    }
    out->pad_id = id;
}
