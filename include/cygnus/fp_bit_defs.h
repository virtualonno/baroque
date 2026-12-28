#if !defined(CYGNUS_FP_BIT_DEFS_H)
#define CYGNUS_FP_BIT_DEFS_H

/* Software IEEE 754 floating-point configuration shared by fp_bit.c and dp_bit.c. */

typedef float SFtype __attribute__ ((mode (SF)));
typedef float DFtype __attribute__ ((mode (DF)));

typedef int HItype __attribute__ ((mode (HI)));
typedef int SItype __attribute__ ((mode (SI)));
typedef unsigned int USItype __attribute__ ((mode (SI)));
typedef int DItype __attribute__ ((mode (DI)));
typedef unsigned int UDItype __attribute__ ((mode (DI)));
typedef int word_type __attribute__ ((mode (__word__)));

struct DIstruct { SItype high, low; };
typedef union DIunion {
    struct DIstruct s;
    DItype ll;
} DIunion;

#if !defined(CMPtype)
#define CMPtype SItype
#endif

typedef unsigned int UHItype __attribute__ ((mode (HI)));

#define MAX_SI_INT   ((SItype) ((unsigned) (~0)>>1))
#define MAX_USI_INT  ((USItype) ~0)

#ifdef FLOAT_ONLY
#define NO_DI_MODE
#endif

#ifdef FLOAT
#define NGARDS           7L
#define GARDROUND        0x3f
#define GARDMASK         0x7f
#define GARDMSB          0x40
#define EXPBITS          8
#define EXPBIAS          127
#define FRACBITS         23
#define EXPMAX           (0xff)
#define QUIET_NAN        0x100000L
#define FRAC_NBITS       32
#define FRACHIGH         0x80000000L
#define FRACHIGH2        0xc0000000L
#define FP_MUL_EXP_BIAS  2
#define FP_PACK          pack_f
#define FP_UNPACK        unpack_f
#define FP_MAKE          __make_fp
#define FP_ADD           __addsf3
#define FP_SUB           __subsf3
#define FP_MUL           __mulsf3
#define FP_DIV           __divsf3
#define FP_CMP           __cmpsf2
#define FP_EQ            __eqsf2
#define FP_NE            __nesf2
#define FP_GT            __gtsf2
#define FP_GE            __gesf2
#define FP_LT            __ltsf2
#define FP_LE            __lesf2
#define FP_SI_TO_FLOAT   __floatsisf
#define FP_FLOAT_TO_SI   __fixsfsi
#define FP_FLOAT_TO_USI  __fixunssfsi
#define FP_NEGATE        __negsf2
#define FP_CONVERT       __extendsfdf2
#define FP_CONVERT_MAKE  __make_dp
#define FP_CONVERT_FRAC(f) (((UDItype)(f)) << F_D_BITOFF)
typedef DFtype FP_CONVERT_TYPE;
typedef USItype fractype;
typedef UHItype halffractype;
typedef SFtype FLO_type;
typedef SItype intfrac;
#else
#define PREFIXFPDP       dp
#define PREFIXSFDF       df
#define NGARDS           8L
#define GARDROUND        0x7f
#define GARDMASK         0xff
#define GARDMSB          0x80
#define EXPBITS          11
#define EXPBIAS          1023
#define FRACBITS         52
#define EXPMAX           (0x7ff)
#define QUIET_NAN        0x8000000000000LL
#define FRAC_NBITS       64
#define FRACHIGH         0x8000000000000000LL
#define FRACHIGH2        0xc000000000000000LL
#define FP_MUL_EXP_BIAS  4
#define FP_PACK          pack_d
#define FP_UNPACK        unpack_d
#define FP_MAKE          __make_dp
#define FP_ADD           __adddf3
#define FP_SUB           __subdf3
#define FP_MUL           __muldf3
#define FP_DIV           __divdf3
#define FP_CMP           __cmpdf2
#define FP_EQ            __eqdf2
#define FP_NE            __nedf2
#define FP_GT            __gtdf2
#define FP_GE            __gedf2
#define FP_LT            __ltdf2
#define FP_LE            __ledf2
#define FP_SI_TO_FLOAT   __floatsidf
#define FP_FLOAT_TO_SI   __fixdfsi
#define FP_FLOAT_TO_USI  __fixunsdfsi
#define FP_NEGATE        __negdf2
#define FP_CONVERT       __truncdfsf2
#define FP_CONVERT_MAKE  __make_fp
#define FP_CONVERT_FRAC(f) ((f) >> F_D_BITOFF)
typedef SFtype FP_CONVERT_TYPE;
typedef UDItype fractype;
typedef USItype halffractype;
typedef DFtype FLO_type;
typedef DItype intfrac;
#endif

#define INLINE __inline__
#define LSHIFT(a) { a = (a & 1) | (a >> 1); }

#define F_D_BITOFF   (52+8-(23+7))
#define NORMAL_EXPMIN (-(EXPBIAS)+1)
#define IMPLICIT_1   (1LL<<(FRACBITS+NGARDS))
#define IMPLICIT_2   (1LL<<(FRACBITS+1+NGARDS))

typedef enum fp_class_type {
    CLASS_SNAN,
    CLASS_QNAN,
    CLASS_ZERO,
    CLASS_NUMBER,
    CLASS_INFINITY
} fp_class_type;

typedef union fp_fraction_union {
    fractype ll;
    halffractype l[2];
} fp_fraction_union;

typedef struct fp_number_type {
    fp_class_type class;
    unsigned int sign;
    int normal_exp;
    fp_fraction_union fraction;
} fp_number_type;

typedef union FLO_union_type {
    FLO_type value;
    fractype value_raw;
#if !defined(FLOAT)
    halffractype words[2];
#endif
} FLO_union_type;

#if defined(__sh2__)
extern FLO_type FP_PACK (fp_number_type *src);
extern void FP_UNPACK (FLO_union_type *src, fp_number_type *dst);
extern fp_number_type *_fpadd_parts (fp_number_type *a, fp_number_type *b, fp_number_type *tmp);
extern fp_number_type *_fpmul_parts (fp_number_type *a, fp_number_type *b, fp_number_type *tmp);
extern fp_number_type *_fpdiv_parts (fp_number_type *a, fp_number_type *b, fp_number_type *tmp);
extern int _fpcmp_parts (fp_number_type *a, fp_number_type *b);
#endif

extern DFtype __make_dp (fp_class_type, unsigned int, int, UDItype frac);
extern SFtype __make_fp (fp_class_type, unsigned int, int, USItype frac);

#endif /* CYGNUS_FP_BIT_DEFS_H */
