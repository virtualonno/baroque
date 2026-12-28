#if !defined(AAA_GFS_OPS_H)
#define AAA_GFS_OPS_H

#include "saturn/gfs_cd.h"

typedef struct GfsCopyOps {
    Bool (*available)(void);
    void (*copy)(Uint32 *, Sint32, const Uint32 *, Sint32, Uint32);
    Bool (*busy)(void);
} GfsCopyOps;

extern const GfsCopyOps g_gfs_copy_ops[4];

typedef struct GfsReaderOps {
    Sint32 (*query)(GfsReader *, Sint32, Sint32 *);
    GfsBlock *(*acquire)(GfsReader *, Sint32);
    Bool (*begin)(GfsBlock *, GfsCdSource *);
    void (*release)(GfsReader *, GfsBlock *, Sint32);
} GfsReaderOps;

extern const GfsReaderOps g_gfs_reader_ops[];

#endif
