#include "baroque/adx.h"

typedef Sint16 AdxHeaderWord __attribute__((__may_alias__));

void adx_hdr_clear_ver(Sint32 a, Sint32 b, Sint16 *p0, Sint16 *p1)
{
    *p1 = 0;
    *p0 = 0;
}

Sint32 adx_parse_header(const AdxHdrRaw *buf, Sint32 nbyte, Sint16 *hdr_size,
                    Sint8 *code_type, Sint8 *bit_depth, Sint8 *blk_bytes,
                    Sint8 *nch, Sint32 *sfreq, Sint32 *total_smpl,
                    Sint32 *blk_smpl)
{
    Uint32 off;

    if (nbyte < 16)
        return -1;
    if (buf->magic != 0x8000)
        return -2;
    off = 2;
    *hdr_size = *(const AdxHeaderWord *)((const Uint8 *)buf + off) + 4;
    off = 4;
    *code_type = ((const Sint8 *)buf)[off];
    off++;
    *blk_bytes = ((const Sint8 *)buf)[off];
    off++;
    *bit_depth = ((const Sint8 *)buf)[off];
    off++;
    *nch = ((const Sint8 *)buf)[off];
    *sfreq = buf->sfreq;
    *total_smpl = buf->total_smpl;
    *blk_smpl = (*blk_bytes - 2) * 8 / *bit_depth;
    return 0;
}

Sint32 adx_parse_cutoff(const AdxHdrRaw *buf, Sint32 nbyte, Sint16 *cutoff)
{
    Uint32 off;

    if (nbyte < 18)
        return -1;
    if (buf->magic != 0x8000)
        return -2;
    if (buf->data_off < 14)
        return -1;
    off = 16;
    *cutoff = *(const AdxHeaderWord *)((const Uint8 *)buf + off);
    return 0;
}

Sint32 adx_parse_loop(const AdxHdrRaw *buf, Sint32 nbyte, Sint32 *lp_ins,
                    Sint16 *lp_flg, Sint16 *lp_type, Sint32 *lp_start_smpl,
                    Sint32 *lp_start_byte, Sint32 *lp_end_smpl,
                    Sint32 *lp_end_byte)
{
    Uint32 off;
    Sint32 loop_size;

    *lp_flg = 0;
    loop_size = 48;
    if (nbyte < loop_size)
        return -1;
    if (buf->magic != 0x8000)
        return -2;
    if (buf->data_off < loop_size - 4)
        return -1;
    off = 20;
    *lp_ins = *(const AdxHeaderWord *)((const Uint8 *)buf + off);
    off = 22;
    *lp_flg = *(const AdxHeaderWord *)((const Uint8 *)buf + off);
    if (*lp_flg != 1)
        return -2;
    off = 26;
    *lp_type = *(const AdxHeaderWord *)((const Uint8 *)buf + off);
    *lp_start_smpl = buf->lp_start_smpl;
    *lp_start_byte = buf->lp_start_byte;
    *lp_end_smpl = buf->lp_end_smpl;
    *lp_end_byte = buf->lp_end_byte;
    return 0;
}
