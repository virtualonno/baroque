#if !defined(SATURN_SCSP_DSP_ASM_H)
#define SATURN_SCSP_DSP_ASM_H

/*
 * Sega Saturn SCSP DSP MPRO instruction format. Each instruction is four
 * 16-bit words in big-endian target order. The reserved bits are deliberately
 * zero: the named fields below are the complete documented IIR/mixer layout.
 */
#if defined(__ASSEMBLER__)

#define SCSP_DSP_COEF_WORD(value) .short value
#define SCSP_DSP_ZERO_WORDS(count) \
    .rept count \
    .short 0 \
    .endr

#define SCSP_DSP_MPRO_WORD0(tra, twt, twa) \
    .short ((((tra) & 0x7f) << 8) | (((twt) & 1) << 7) | ((twa) & 0xff))
#define SCSP_DSP_MPRO_WORD1(xsel, ysel, ira, iwt, iwa) \
    .short ((((xsel) & 1) << 15) | (((ysel) & 3) << 13) | \
            (((ira) & 0x3f) << 6) | (((iwt) & 1) << 5) | ((iwa) & 0x1f))
#define SCSP_DSP_MPRO_WORD2(table, mwt, mrd, ewt, ewa, adrl, frcl, shift, \
                            yrl, negb, zero, bsel) \
    .short ((((table) & 1) << 15) | (((mwt) & 1) << 14) | \
            (((mrd) & 1) << 13) | (((ewt) & 1) << 12) | \
            (((ewa) & 0x0f) << 8) | (((adrl) & 1) << 7) | \
            (((frcl) & 1) << 6) | (((shift) & 3) << 4) | \
            (((yrl) & 1) << 3) | (((negb) & 1) << 2) | \
            (((zero) & 1) << 1) | ((bsel) & 1))
#define SCSP_DSP_MPRO_WORD3(nofl, coef, masa, adreb, nxadr) \
    .short ((((nofl) & 1) << 15) | (((coef) & 0x3f) << 9) | \
            (((masa) & 0x1f) << 2) | (((adreb) & 1) << 1) | \
            ((nxadr) & 1))
#define SCSP_DSP_MPRO_STEP(tra, twt, twa, xsel, ysel, ira, iwt, iwa, \
                           table, mwt, mrd, ewt, ewa, adrl, frcl, shift, \
                           yrl, negb, zero, bsel, nofl, coef, masa, adreb, \
                           nxadr) \
    SCSP_DSP_MPRO_WORD0(tra, twt, twa) \
    SCSP_DSP_MPRO_WORD1(xsel, ysel, ira, iwt, iwa) \
    SCSP_DSP_MPRO_WORD2(table, mwt, mrd, ewt, ewa, adrl, frcl, shift, \
                        yrl, negb, zero, bsel) \
    SCSP_DSP_MPRO_WORD3(nofl, coef, masa, adreb, nxadr)

#else

#define SCSP_DSP_MPRO_WORD0(tra, twt, twa) \
    ((((tra) & 0x7f) << 8) | (((twt) & 1) << 7) | ((twa) & 0xff))
#define SCSP_DSP_MPRO_WORD1(xsel, ysel, ira, iwt, iwa) \
    ((((xsel) & 1) << 15) | (((ysel) & 3) << 13) | \
     (((ira) & 0x3f) << 6) | (((iwt) & 1) << 5) | ((iwa) & 0x1f))
#define SCSP_DSP_MPRO_WORD2(table, mwt, mrd, ewt, ewa, adrl, frcl, shift, \
                            yrl, negb, zero, bsel) \
    ((((table) & 1) << 15) | (((mwt) & 1) << 14) | (((mrd) & 1) << 13) | \
     (((ewt) & 1) << 12) | (((ewa) & 0x0f) << 8) | (((adrl) & 1) << 7) | \
     (((frcl) & 1) << 6) | (((shift) & 3) << 4) | (((yrl) & 1) << 3) | \
     (((negb) & 1) << 2) | (((zero) & 1) << 1) | ((bsel) & 1))
#define SCSP_DSP_MPRO_WORD3(nofl, coef, masa, adreb, nxadr) \
    ((((nofl) & 1) << 15) | (((coef) & 0x3f) << 9) | \
     (((masa) & 0x1f) << 2) | (((adreb) & 1) << 1) | ((nxadr) & 1))

typedef struct ScspDspMproStep {
    Uint16 word[4];
} ScspDspMproStep;

/* A complete MPRO step, suitable for a four-word C initializer. */
#define SCSP_DSP_MPRO_STEP(tra, twt, twa, xsel, ysel, ira, iwt, iwa, \
                           table, mwt, mrd, ewt, ewa, adrl, frcl, shift, \
                           yrl, negb, zero, bsel, nofl, coef, masa, adreb, \
                           nxadr) \
    { SCSP_DSP_MPRO_WORD0(tra, twt, twa), \
      SCSP_DSP_MPRO_WORD1(xsel, ysel, ira, iwt, iwa), \
      SCSP_DSP_MPRO_WORD2(table, mwt, mrd, ewt, ewa, adrl, frcl, shift, \
                          yrl, negb, zero, bsel), \
      SCSP_DSP_MPRO_WORD3(nofl, coef, masa, adreb, nxadr) }

#endif /* __ASSEMBLER__ */

#endif /* SATURN_SCSP_DSP_ASM_H */
