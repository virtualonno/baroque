#if !defined(CYGNUS_REENT_H)
#define CYGNUS_REENT_H

#include "saturn/types.h"

#define _ATEXIT_SIZE 32

typedef void (*_atexit_fn)(void);

struct _atexit {
    struct _atexit *_next;
    int _ind;
    _atexit_fn _fns[_ATEXIT_SIZE];
};

typedef long (*_sfile_seek_fn)(Uint8 *, long, int);

struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct {
        unsigned char *_base;
        int _size;
    } _bf;
    int _lbfsize;
    Uint8 *_cookie;
    int (*_read)(Uint8 *, char *, int);
    int (*_write)(Uint8 *, const char *, int);
    _sfile_seek_fn _seek;
    int (*_close)(Uint8 *);
    struct {
        unsigned char *_base;
        int _size;
    } _ub;
    unsigned char *_up;
    int _ur;
    unsigned char _ubuf[3];
    unsigned char _nbuf[1];
    struct {
        unsigned char *_base;
        int _size;
    } _lb;
    int _blksize;
    int _offset;
    struct _reent *_data;
};

typedef void (*_sig_func_ptr)(int);

struct _reent {
    int _errno;
    struct __sFILE *_stdin;
    struct __sFILE *_stdout;
    struct __sFILE *_stderr;
    char *_scanpoint;
    char _asctime[26];
    long _next;
    int _inc;
    char _emergency[25];
    int _current_category;
    const char *_current_locale;
    int __sdidinit;
    void (*__cleanup)(struct _reent *);
    char *_result;
    int _result_k;
    char *_p5s;
    char **_freelist;
    int _signgam;
    int _cvtlen;
    char *_cvtbuf;
    unsigned char *_nextf[30];
    unsigned int _nmalloc[30];
    struct _atexit *_atexit;
    struct _atexit _atexit0;
    _sig_func_ptr *_sig_func;
    struct _glue {
        struct _glue *_next;
        int _niobs;
        struct __sFILE *_iobs;
    } __sglue;
    struct __sFILE __sf[3];
};

#define _REENT _impure_ptr
extern struct _reent *_impure_ptr;
extern int errno;

struct stat {
    short st_dev;
    unsigned short st_ino;
    unsigned int st_mode;
    unsigned int st_nlink;
    unsigned short st_uid;
    unsigned short st_gid;
    short st_rdev;
    long st_size;
    long st_atime;
    long st_spare1;
    long st_mtime;
    long st_spare2;
    long st_ctime;
    long st_spare3;
    long st_blksize;
    long st_blocks;
    long st_spare4[2];
};

#define S_IFCHR 0020000
#define EINVAL  22
#define EAGAIN  11
#define ECHILD  10
#define ENOMEM  12
#define SIGABRT 6

extern void *_malloc_r(struct _reent *, unsigned int);
extern void _free_r(struct _reent *, void *);
extern void *_realloc_r(struct _reent *, void *, unsigned int);
extern void *_sbrk_r(struct _reent *, unsigned int);
extern void *_sbrk(int);
extern int _exit(int);
extern int _kill(int, int);
extern int _getpid(void);
extern int _kill_r(struct _reent *, int, int);
extern int _getpid_r(struct _reent *);
extern int _raise_r(struct _reent *, int);
extern int raise(int);
extern int abort(void);
extern void *malloc(unsigned int);
extern void free(void *);
extern void *realloc(void *, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern int memcmp(const Uint8 *, const Uint8 *, unsigned int);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern unsigned int __mulsi3(unsigned int x, unsigned int y);

#endif /* CYGNUS_REENT_H */
