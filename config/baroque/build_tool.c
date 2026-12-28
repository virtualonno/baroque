/* Standalone Sega Saturn build helper (strict ISO C99, zero dependencies).
 * Subcommands: coff-to-bin, split-asm, rewrite-split-ld, zero-pool-fill,
 * plus shared sha256, verify-sha256, slice, and emit-array. */
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void die(const char *msg) {
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

static void *xmalloc(size_t n) {
    void *p = malloc(n ? n : 1);
    if (!p) die("out of memory");
    return p;
}

static void *xrealloc(void *ptr, size_t n) {
    void *p = realloc(ptr, n ? n : 1);
    if (!p) die("out of memory");
    return p;
}

static inline uint16_t rd_u16le(const uint8_t *p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static inline uint32_t rd_u32le(const uint8_t *p) {
    return (uint32_t)p[0]
        | ((uint32_t)p[1] << 8)
        | ((uint32_t)p[2] << 16)
        | ((uint32_t)p[3] << 24);
}

static inline uint16_t rd_u16be(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static inline uint32_t rd_u32be(const uint8_t *p) {
    return ((uint32_t)p[0] << 24)
        | ((uint32_t)p[1] << 16)
        | ((uint32_t)p[2] << 8)
        | (uint32_t)p[3];
}

static inline void wr_u16le(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xffu);
    p[1] = (uint8_t)((v >> 8) & 0xffu);
}

static inline void wr_u32le(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffu);
    p[1] = (uint8_t)((v >> 8) & 0xffu);
    p[2] = (uint8_t)((v >> 16) & 0xffu);
    p[3] = (uint8_t)((v >> 24) & 0xffu);
}

static inline void wr_u32be(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)((v >> 24) & 0xffu);
    p[1] = (uint8_t)((v >> 16) & 0xffu);
    p[2] = (uint8_t)((v >> 8) & 0xffu);
    p[3] = (uint8_t)(v & 0xffu);
}

static uint8_t *read_file_all(const char *path, size_t *out_len) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "error: cannot open %s for reading\n", path);
        exit(1);
    }
    size_t cap = 4096, len = 0;
    uint8_t *buf = (uint8_t *)xmalloc(cap + 1);
    for (;;) {
        if (len == cap) {
            cap *= 2;
            buf = (uint8_t *)xrealloc(buf, cap + 1);
        }
        size_t got = fread(buf + len, 1, cap - len, f);
        len += got;
        if (got == 0) {
            if (ferror(f)) {
                fclose(f);
                free(buf);
                fprintf(stderr, "error: read failed on %s\n", path);
                exit(1);
            }
            break;
        }
    }
    fclose(f);
    buf[len] = 0;
    *out_len = len;
    return buf;
}

static void write_file_all(const char *path, const void *data, size_t len) {
    FILE *f = fopen(path, "wb");
    if (!f) {
        fprintf(stderr, "error: cannot open %s for writing\n", path);
        exit(1);
    }
    if (len > 0 && fwrite(data, 1, len, f) != len) {
        fclose(f);
        fprintf(stderr, "error: write failed on %s\n", path);
        exit(1);
    }
    if (fclose(f) != 0) {
        fprintf(stderr, "error: close failed on %s\n", path);
        exit(1);
    }
}

static uint64_t parse_u64(const char *s) {
    if (!s) die("empty integer argument");
    while (*s == ' ' || *s == '\t') s++;
    if (!*s) die("empty integer argument");
    char *end = NULL;
    int base = 10;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) base = 16;
    unsigned long long v = strtoull(s, &end, base);
    if (!end) die("invalid integer");
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') end++;
    if (*end != '\0') {
        fprintf(stderr, "error: invalid integer: %s\n", s);
        exit(1);
    }
    return (uint64_t)v;
}

/* FIPS 180-4 SHA-256 */
typedef struct {
    uint32_t h[8];
    uint64_t bits;
    uint8_t buf[64];
    size_t len;
} Sha256Ctx;

static const uint32_t SHA256_K[64] = {
    0x428a2f98u, 0x71374491u, 0xb5c0fbcfu, 0xe9b5dba5u,
    0x3956c25bu, 0x59f111f1u, 0x923f82a4u, 0xab1c5ed5u,
    0xd807aa98u, 0x12835b01u, 0x243185beu, 0x550c7dc3u,
    0x72be5d74u, 0x80deb1feu, 0x9bdc06a7u, 0xc19bf174u,
    0xe49b69c1u, 0xefbe4786u, 0x0fc19dc6u, 0x240ca1ccu,
    0x2de92c6fu, 0x4a7484aau, 0x5cb0a9dcu, 0x76f988dau,
    0x983e5152u, 0xa831c66du, 0xb00327c8u, 0xbf597fc7u,
    0xc6e00bf3u, 0xd5a79147u, 0x06ca6351u, 0x14292967u,
    0x27b70a85u, 0x2e1b2138u, 0x4d2c6dfcu, 0x53380d13u,
    0x650a7354u, 0x766a0abbu, 0x81c2c92eu, 0x92722c85u,
    0xa2bfe8a1u, 0xa81a664bu, 0xc24b8b70u, 0xc76c51a3u,
    0xd192e819u, 0xd6990624u, 0xf40e3585u, 0x106aa070u,
    0x19a4c116u, 0x1e376c08u, 0x2748774cu, 0x34b0bcb5u,
    0x391c0cb3u, 0x4ed8aa4au, 0x5b9cca4fu, 0x682e6ff3u,
    0x748f82eeu, 0x78a5636fu, 0x84c87814u, 0x8cc70208u,
    0x90befffau, 0xa4506cebu, 0xbef9a3f7u, 0xc67178f2u
};

static inline uint32_t rotr32(uint32_t x, unsigned n) {
    return (x >> n) | (x << (32u - n));
}

static void sha256_init(Sha256Ctx *c) {
    c->h[0] = 0x6a09e667u; c->h[1] = 0xbb67ae85u;
    c->h[2] = 0x3c6ef372u; c->h[3] = 0xa54ff53au;
    c->h[4] = 0x510e527fu; c->h[5] = 0x9b05688cu;
    c->h[6] = 0x1f83d9abu; c->h[7] = 0x5be0cd19u;
    c->bits = 0;
    c->len = 0;
}

static void sha256_block(Sha256Ctx *c, const uint8_t b[64]) {
    uint32_t w[64];
    int i;
    for (i = 0; i < 16; i++) w[i] = rd_u32be(b + i * 4);
    for (i = 16; i < 64; i++) {
        uint32_t s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        uint32_t s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    uint32_t a = c->h[0], bb = c->h[1], cc = c->h[2], d = c->h[3];
    uint32_t e = c->h[4], f = c->h[5], g = c->h[6], h = c->h[7];
    for (i = 0; i < 64; i++) {
        uint32_t S1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + SHA256_K[i] + w[i];
        uint32_t S0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        uint32_t maj = (a & bb) ^ (a & cc) ^ (bb & cc);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = cc; cc = bb; bb = a; a = t1 + t2;
    }
    c->h[0] += a; c->h[1] += bb; c->h[2] += cc; c->h[3] += d;
    c->h[4] += e; c->h[5] += f; c->h[6] += g; c->h[7] += h;
}

static void sha256_update(Sha256Ctx *c, const uint8_t *data, size_t len) {
    c->bits += (uint64_t)len * 8u;
    while (len > 0) {
        size_t take = 64 - c->len;
        if (take > len) take = len;
        memcpy(c->buf + c->len, data, take);
        c->len += take;
        data += take;
        len -= take;
        if (c->len == 64) {
            sha256_block(c, c->buf);
            c->len = 0;
        }
    }
}

static void sha256_final_hex(Sha256Ctx *c, char out[65]) {
    static const char HEX[17] = "0123456789abcdef";
    uint64_t bits = c->bits;
    uint8_t pad = 0x80u;
    sha256_update(c, &pad, 1);
    uint8_t zero = 0;
    while (c->len != 56) sha256_update(c, &zero, 1);
    uint8_t len_be[8];
    wr_u32be(len_be, (uint32_t)(bits >> 32));
    wr_u32be(len_be + 4, (uint32_t)(bits & 0xffffffffu));
    sha256_update(c, len_be, 8);
    for (int i = 0; i < 8; i++) {
        uint32_t v = c->h[i];
        for (int j = 7; j >= 0; j--) {
            out[i * 8 + (7 - j)] = HEX[(v >> (j * 4)) & 0xfu];
        }
    }
    out[64] = '\0';
}

static void sha256_bytes(const uint8_t *data, size_t len, char out[65]) {
    Sha256Ctx c;
    sha256_init(&c);
    sha256_update(&c, data, len);
    sha256_final_hex(&c, out);
}

static void sha256_file(const char *path, char out[65]) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "error: cannot open %s for sha256\n", path);
        exit(1);
    }
    Sha256Ctx c;
    sha256_init(&c);
    uint8_t buf[16384];
    for (;;) {
        size_t got = fread(buf, 1, sizeof(buf), f);
        if (got > 0) sha256_update(&c, buf, got);
        if (got < sizeof(buf)) {
            if (ferror(f)) {
                fclose(f);
                fprintf(stderr, "error: read failed on %s\n", path);
                exit(1);
            }
            break;
        }
    }
    fclose(f);
    sha256_final_hex(&c, out);
}

static int hex_eq_ci(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

static void format_elem(char *dst, size_t cap, uint32_t v, int w, int is_signed, int lang, int upper_hex) {
    if (lang == 2) {
        if (w == 1) snprintf(dst, cap, "$%02X", v & 0xffu);
        else if (w == 2) snprintf(dst, cap, "$%04X", v & 0xffffu);
        else snprintf(dst, cap, "$%08X", v);
        return;
    }
    if (is_signed) {
        if (w == 1) {
            int32_t sv = (v >= 128u) ? (int32_t)v - 256 : (int32_t)v;
            snprintf(dst, cap, "%ld", (long)sv);
        } else if (w == 2) {
            int32_t sv = (v >= 32768u) ? (int32_t)v - 65536 : (int32_t)v;
            snprintf(dst, cap, "%ld", (long)sv);
        } else if (v == 0x80000000u) {
            snprintf(dst, cap, "%s", lang == 0 ? "(-2147483647 - 1)" : "-2147483648");
        } else {
            int32_t sv = (int32_t)v;
            snprintf(dst, cap, "%ld", (long)sv);
        }
        return;
    }
    if (w == 1) snprintf(dst, cap, upper_hex ? "0x%02X" : "0x%02x", v & 0xffu);
    else if (w == 2) snprintf(dst, cap, upper_hex ? "0x%04X" : "0x%04x", v & 0xffffu);
    else snprintf(dst, cap, upper_hex ? "0x%08X" : "0x%08x", v);
}

/* Emit a raw binary buffer as a C or assembly initializer include file.
 * style: "gnu"     (lowercase hex, 16 cols, trailing commas, signed i8/i16/i32) or
 *        "compact" (uppercase hex, width-scaled cols 16/8/4, separator commas only). */
static void emit_data_array(const uint8_t *buf, size_t n, const char *layout, const char *style, const char *out_path) {
    char base[256];
    size_t rows = 0;
    const char *rp = strstr(layout, ", rows of ");
    if (rp) {
        size_t blen = (size_t)(rp - layout);
        if (blen >= sizeof(base)) blen = sizeof(base) - 1;
        memcpy(base, layout, blen);
        base[blen] = '\0';
        rows = (size_t)parse_u64(rp + 10);
    } else {
        snprintf(base, sizeof(base), "%s", layout);
    }

    int compact = (style && strcmp(style, "compact") == 0);
    int lang = 0; /* 0=c, 1=gnu-asm, 2=dollar-asm */
    const char *p = base;
    if (strncmp(p, "asm_dollar ", 11) == 0) {
        lang = 2;
        p += 11;
    } else if (strncmp(p, "asm ", 4) == 0) {
        lang = 1;
        p += 4;
    } else if (strncmp(p, "c ", 2) == 0) {
        lang = 0;
        p += 2;
    } else if (strncmp(p, "u8", 2) == 0 || strncmp(p, "i8", 2) == 0 || strncmp(p, "s8", 2) == 0
            || strncmp(p, "u16", 3) == 0 || strncmp(p, "i16", 3) == 0 || strncmp(p, "s16", 3) == 0
            || strncmp(p, "u32", 3) == 0 || strncmp(p, "i32", 3) == 0 || strncmp(p, "s32", 3) == 0) {
        lang = 0;
    } else {
        lang = 1;
    }

    int w = 1, is_signed = 0, big_endian = (strstr(base, "big-endian") != NULL);
    if (strstr(p, "u16") || strstr(p, "i16") || strstr(p, "s16")) w = 2;
    else if (strstr(p, "u32") || strstr(p, "i32") || strstr(p, "s32")) w = 4;
    if (!compact && (strstr(p, "i8") || strstr(p, "i16") || strstr(p, "i32"))) is_signed = 1;

    size_t cnt = n / (size_t)w;
    size_t cols = compact ? (w == 1 ? 16u : (w == 2 ? 8u : 4u)) : 16u;
    FILE *out = fopen(out_path, "wb");
    if (!out) {
        fprintf(stderr, "error: cannot open %s for writing\n", out_path);
        exit(1);
    }

    char tok[32];
    if (lang == 0 && rows > 0) {
        for (size_t r = 0; r < cnt; r += rows) {
            fputs("    { ", out);
            for (size_t j = 0; j < rows && r + j < cnt; j++) {
                size_t off = (r + j) * (size_t)w;
                uint32_t v = (w == 1) ? buf[off]
                    : (w == 2) ? (big_endian ? rd_u16be(buf + off) : rd_u16le(buf + off))
                    : (big_endian ? rd_u32be(buf + off) : rd_u32le(buf + off));
                format_elem(tok, sizeof(tok), v, w, is_signed, lang, compact);
                fprintf(out, "%s%s", j ? ", " : "", tok);
            }
            if (compact) fprintf(out, " }%s\n", (r + rows < cnt) ? "," : "");
            else fputs(" },\n", out);
        }
    } else if (lang == 0) {
        for (size_t i = 0; i < cnt; i += cols) {
            fputs("    ", out);
            for (size_t j = 0; j < cols && i + j < cnt; j++) {
                size_t off = (i + j) * (size_t)w;
                uint32_t v = (w == 1) ? buf[off]
                    : (w == 2) ? (big_endian ? rd_u16be(buf + off) : rd_u16le(buf + off))
                    : (big_endian ? rd_u32be(buf + off) : rd_u32le(buf + off));
                format_elem(tok, sizeof(tok), v, w, is_signed, lang, compact);
                if (compact) fprintf(out, "%s%s", j ? ", " : "", tok);
                else fprintf(out, "%s%s,", j ? " " : "", tok);
            }
            if (compact) fprintf(out, "%s\n", (i + cols < cnt) ? "," : "");
            else fputc('\n', out);
        }
    } else {
        const char *dir = (lang == 2)
            ? (w == 1 ? "db" : (w == 2 ? "dh" : "dw"))
            : (w == 1 ? ".byte" : (w == 2 ? ".half" : ".word"));
        for (size_t i = 0; i < cnt; i += cols) {
            fprintf(out, "\t%s\t", dir);
            for (size_t j = 0; j < cols && i + j < cnt; j++) {
                size_t off = (i + j) * (size_t)w;
                uint32_t v = (w == 1) ? buf[off]
                    : (w == 2) ? (big_endian ? rd_u16be(buf + off) : rd_u16le(buf + off))
                    : (big_endian ? rd_u32be(buf + off) : rd_u32le(buf + off));
                format_elem(tok, sizeof(tok), v, w, is_signed, lang, compact);
                fprintf(out, "%s%s", j ? ", " : "", tok);
            }
            fputc('\n', out);
        }
    }
    if (fclose(out) != 0) die("close output failed");
}

static int build_tool_common_dispatch(int argc, char **argv) {
    if (argc < 2) return -1;
    if (strcmp(argv[1], "sha256") == 0) {
        if (argc != 3) die("usage: build_tool sha256 <file>");
        char hex[65];
        sha256_file(argv[2], hex);
        printf("%s\n", hex);
        return 0;
    }
    if (strcmp(argv[1], "verify-sha256") == 0) {
        if (argc != 4) die("usage: build_tool verify-sha256 <expected> <file>");
        char hex[65];
        sha256_file(argv[3], hex);
        if (!hex_eq_ci(hex, argv[2])) {
            fprintf(stderr, "error: %s sha256 %s != %s\n", argv[3], hex, argv[2]);
            return 1;
        }
        return 0;
    }
    if (strcmp(argv[1], "slice") == 0) {
        if (argc != 6 && argc != 7) {
            die("usage: build_tool slice <in> <offset> <length> <out> [expected_sha256]");
        }
        size_t in_len = 0;
        uint8_t *in_buf = read_file_all(argv[2], &in_len);
        uint64_t off = parse_u64(argv[3]);
        uint64_t sz = parse_u64(argv[4]);
        if (off > (uint64_t)in_len || sz > (uint64_t)in_len - off) {
            free(in_buf);
            fprintf(stderr, "error: slice [%llu..+%llu] out of bounds (%zu)\n",
                (unsigned long long)off, (unsigned long long)sz, in_len);
            return 1;
        }
        if (argc == 7) {
            char hex[65];
            sha256_bytes(in_buf + (size_t)off, (size_t)sz, hex);
            if (!hex_eq_ci(hex, argv[6])) {
                free(in_buf);
                fprintf(stderr, "error: slice sha256 %s != %s\n", hex, argv[6]);
                return 1;
            }
        }
        write_file_all(argv[5], in_buf + (size_t)off, (size_t)sz);
        free(in_buf);
        return 0;
    }
    if (strcmp(argv[1], "emit-array") == 0) {
        if (argc != 5 && argc != 6) {
            die("usage: build_tool emit-array <raw> <out> <layout> [gnu|compact]");
        }
        size_t len = 0;
        uint8_t *buf = read_file_all(argv[2], &len);
        emit_data_array(buf, len, argv[4], argc == 6 ? argv[5] : "gnu", argv[3]);
        free(buf);
        return 0;
    }
    return -1;
}

typedef struct {
    uint8_t *data;
    size_t len;
    size_t cap;
} ByteBuf;

static void bb_append(ByteBuf *b, const void *src, size_t n) {
    if (n == 0) return;
    if (b->len + n > b->cap) {
        size_t ncap = b->cap ? b->cap : 256u;
        while (ncap < b->len + n) ncap *= 2u;
        b->data = (uint8_t *)xrealloc(b->data, ncap);
        b->cap = ncap;
    }
    memcpy(b->data + b->len, src, n);
    b->len += n;
}

static void bb_push(ByteBuf *b, uint8_t ch) {
    bb_append(b, &ch, 1u);
}

static char *xstrndup(const char *s, size_t n) {
    char *p = (char *)xmalloc(n + 1u);
    if (n > 0) memcpy(p, s, n);
    p[n] = '\0';
    return p;
}

typedef struct {
    uint32_t paddr;
    uint32_t vaddr;
    uint32_t size;
    uint32_t ptr;
    size_t index;
} CoffSection;

static int cmp_coff_section(const void *a, const void *b) {
    const CoffSection *sa = (const CoffSection *)a;
    const CoffSection *sb = (const CoffSection *)b;
    if (sa->paddr < sb->paddr) return -1;
    if (sa->paddr > sb->paddr) return 1;
    if (sa->index < sb->index) return -1;
    if (sa->index > sb->index) return 1;
    return 0;
}

static int cmd_coff_to_bin(int argc, char **argv) {
    if (argc != 5) die("usage: build_tool coff-to-bin <in.coff> <out.bin> <load_addr>");
    size_t len = 0;
    uint8_t *buf = read_file_all(argv[2], &len);
    if (len < 20u) {
        free(buf);
        die("COFF file shorter than 20-byte header");
    }
    int be = 0;
    uint16_t nscns = 0, opt = 0;
    if (buf[0] == 0x05u && buf[1] == 0x00u) {
        be = 1;
        nscns = rd_u16be(buf + 2);
        opt = rd_u16be(buf + 16);
    } else if (buf[0] == 0x50u && buf[1] == 0x05u) {
        be = 0;
        nscns = rd_u16le(buf + 2);
        opt = rd_u16le(buf + 16);
    } else {
        free(buf);
        die("unsupported SH COFF magic");
    }
    size_t off = 20u + (size_t)opt;
    if (off > len || (size_t)nscns > (len - off) / 40u) {
        free(buf);
        die("COFF section table out of bounds");
    }
    CoffSection *secs = (CoffSection *)xmalloc((nscns ? (size_t)nscns : 1u) * sizeof(CoffSection));
    size_t count = 0;
    for (size_t s = 0; s < (size_t)nscns; s++) {
        const uint8_t *h = buf + off + s * 40u;
        uint32_t paddr = be ? rd_u32be(h + 8) : rd_u32le(h + 8);
        uint32_t vaddr = be ? rd_u32be(h + 12) : rd_u32le(h + 12);
        uint32_t sz = be ? rd_u32be(h + 16) : rd_u32le(h + 16);
        uint32_t ptr = be ? rd_u32be(h + 20) : rd_u32le(h + 20);
        uint32_t fl = be ? rd_u32be(h + 36) : rd_u32le(h + 36);
        int is_ro = (memcmp(h, ".rodata\0", 8u) == 0);
        int is_td = ((fl & 0x20u) != 0) || ((fl & 0x40u) != 0);
        if (sz > 0 && ptr > 0 && (is_td || is_ro)) {
            if ((size_t)ptr > len || (size_t)sz > len - (size_t)ptr) {
                free(secs);
                free(buf);
                die("COFF section payload out of bounds");
            }
            secs[count].paddr = paddr;
            secs[count].vaddr = vaddr;
            secs[count].size = sz;
            secs[count].ptr = ptr;
            secs[count].index = s;
            count++;
        }
    }
    if (count == 0) {
        free(secs);
        free(buf);
        die("COFF file contains no loadable sections");
    }
    qsort(secs, count, sizeof(CoffSection), cmp_coff_section);
    uint64_t load = parse_u64(argv[4]);
    if ((uint64_t)secs[0].paddr != load) {
        fprintf(stderr, "error: first COFF section paddr 0x%x != load 0x%llx\n",
            secs[0].paddr, (unsigned long long)load);
        free(secs);
        free(buf);
        return 1;
    }
    FILE *out = fopen(argv[3], "wb");
    if (!out) {
        fprintf(stderr, "error: cannot open %s for writing\n", argv[3]);
        free(secs);
        free(buf);
        return 1;
    }
    static const uint8_t ZEROS[4096] = {0};
    uint64_t pos = 0;
    for (size_t i = 0; i < count; i++) {
        if (secs[i].paddr != secs[i].vaddr) {
            fclose(out); free(secs); free(buf);
            die("COFF section paddr != vaddr");
        }
        if ((uint64_t)secs[i].paddr < load) {
            fclose(out); free(secs); free(buf);
            die("COFF section starts below load address");
        }
        uint64_t start = (uint64_t)secs[i].paddr - load;
        if (start < pos) {
            fclose(out); free(secs); free(buf);
            die("overlapping COFF sections");
        }
        uint64_t gap = start - pos;
        while (gap > 0) {
            size_t chunk = gap > sizeof(ZEROS) ? sizeof(ZEROS) : (size_t)gap;
            if (fwrite(ZEROS, 1u, chunk, out) != chunk) {
                fclose(out); free(secs); free(buf);
                die("failed writing section gap");
            }
            gap -= (uint64_t)chunk;
        }
        if (fwrite(buf + secs[i].ptr, 1u, secs[i].size, out) != secs[i].size) {
            fclose(out); free(secs); free(buf);
            die("failed writing section data");
        }
        pos = start + (uint64_t)secs[i].size;
    }
    if (fclose(out) != 0) {
        free(secs); free(buf);
        die("failed closing output binary");
    }
    free(secs);
    free(buf);
    return 0;
}

typedef struct {
    size_t start;
    size_t len;
} LineSpan;

typedef struct {
    char *name;
    size_t chunk;
} CustomSec;

static void ensure_chunks(ByteBuf **chunks, size_t *n_chunks, size_t need) {
    if (need <= *n_chunks) return;
    *chunks = (ByteBuf *)xrealloc(*chunks, need * sizeof(ByteBuf));
    for (size_t i = *n_chunks; i < need; i++) {
        (*chunks)[i].data = NULL;
        (*chunks)[i].len = 0;
        (*chunks)[i].cap = 0;
    }
    *n_chunks = need;
}

static void emit_span_line(ByteBuf **chunks, size_t *n_chunks, size_t chunk, const uint8_t *buf, size_t start, size_t len) {
    ensure_chunks(chunks, n_chunks, chunk);
    bb_append(&(*chunks)[chunk - 1u], buf + start, len);
    bb_push(&(*chunks)[chunk - 1u], '\n');
}

static void flush_pending(ByteBuf **chunks, size_t *n_chunks, size_t chunk, const uint8_t *buf, LineSpan *pend, size_t *n_pend) {
    for (size_t k = 0; k < *n_pend; k++) {
        emit_span_line(chunks, n_chunks, chunk, buf, pend[k].start, pend[k].len);
    }
    *n_pend = 0;
}

static size_t chunk_for_section(
    const char *sec,
    const char *obj,
    CustomSec **secs,
    size_t *n_secs,
    size_t *cap_secs,
    size_t *max_chunk,
    ByteBuf *pmap
) {
    if (sec[0] == '\0' || strcmp(sec, ".text") == 0 || strcmp(sec, ".data") == 0 || strcmp(sec, ".bss") == 0) {
        return 1u;
    }
    for (size_t i = 0; i < *n_secs; i++) {
        if (strcmp((*secs)[i].name, sec) == 0) return (*secs)[i].chunk;
    }
    if (*n_secs == *cap_secs) {
        *cap_secs = *cap_secs ? (*cap_secs * 2u) : 16u;
        *secs = (CustomSec *)xrealloc(*secs, (*cap_secs) * sizeof(CustomSec));
    }
    size_t idx = *n_secs;
    size_t ch = (idx / 5u) + 1u;
    (*secs)[idx].name = xstrndup(sec, strlen(sec));
    (*secs)[idx].chunk = ch;
    *n_secs = idx + 1u;
    if (ch > *max_chunk) *max_chunk = ch;
    if (ch > 1u) {
        char num[32];
        int n = snprintf(num, sizeof(num), "%zu", ch);
        bb_append(pmap, obj, strlen(obj));
        bb_push(pmap, '\t');
        bb_append(pmap, sec, strlen(sec));
        bb_push(pmap, '\t');
        if (n > 0) bb_append(pmap, num, (size_t)n);
        bb_push(pmap, '\n');
    }
    return ch;
}

static int cmd_split_asm(int argc, char **argv) {
    if (argc != 5) die("usage: build_tool split-asm <in.s> <obj_name> <work_dir>");
    const char *in_path = argv[2];
    const char *obj = argv[3];
    const char *work_dir = argv[4];
    size_t len = 0;
    uint8_t *buf = read_file_all(in_path, &len);

    ByteBuf *chunks = NULL;
    size_t n_chunks = 0;
    ByteBuf pmap = { NULL, 0, 0 };
    CustomSec *secs = NULL;
    size_t n_secs = 0, cap_secs = 0;
    LineSpan *pend = NULL;
    size_t n_pend = 0, cap_pend = 0;
    size_t cur = 1u, max_chunk = 1u;

    size_t pos = 0;
    while (pos < len) {
        size_t end = pos;
        while (end < len && buf[end] != '\n') end++;
        size_t raw_len = end - pos;
        size_t next_pos = (end < len && buf[end] == '\n') ? (end + 1u) : end;
        size_t s_len = raw_len;
        if (s_len > 0 && buf[pos + s_len - 1u] == '\r') s_len--;
        const uint8_t *p = buf + pos;
        size_t rem = s_len;
        while (rem > 0 && (*p == ' ' || *p == '\t')) { p++; rem--; }

        if ((rem >= 8u && memcmp(p, ".global", 7u) == 0 && (p[7] == ' ' || p[7] == '\t'))
            || (rem >= 7u && memcmp(p, ".globl", 6u) == 0 && (p[6] == ' ' || p[6] == '\t'))) {
            if (n_pend == cap_pend) {
                cap_pend = cap_pend ? (cap_pend * 2u) : 16u;
                pend = (LineSpan *)xrealloc(pend, cap_pend * sizeof(LineSpan));
            }
            pend[n_pend].start = pos;
            pend[n_pend].len = raw_len;
            n_pend++;
            pos = next_pos;
            continue;
        }
        if (rem >= 9u && memcmp(p, ".section", 8u) == 0 && (p[8] == ' ' || p[8] == '\t')) {
            const uint8_t *q = p + 8u;
            size_t qrem = rem - 8u;
            while (qrem > 0 && (*q == ' ' || *q == '\t')) { q++; qrem--; }
            char *sec = (char *)xmalloc(qrem + 1u);
            size_t slen = 0;
            while (qrem > 0 && *q != ' ' && *q != '\t' && *q != ',') {
                if (*q != '"') sec[slen++] = (char)*q;
                q++;
                qrem--;
            }
            sec[slen] = '\0';
            cur = chunk_for_section(sec, obj, &secs, &n_secs, &cap_secs, &max_chunk, &pmap);
            free(sec);
            flush_pending(&chunks, &n_chunks, cur, buf, pend, &n_pend);
            emit_span_line(&chunks, &n_chunks, cur, buf, pos, raw_len);
            pos = next_pos;
            continue;
        }
        if ((rem >= 5u && memcmp(p, ".text", 5u) == 0 && (rem == 5u || p[5] == ' ' || p[5] == '\t'))
            || (rem >= 5u && memcmp(p, ".data", 5u) == 0 && (rem == 5u || p[5] == ' ' || p[5] == '\t'))
            || (rem >= 4u && memcmp(p, ".bss", 4u) == 0 && (rem == 4u || p[4] == ' ' || p[4] == '\t'))) {
            cur = 1u;
            flush_pending(&chunks, &n_chunks, cur, buf, pend, &n_pend);
            emit_span_line(&chunks, &n_chunks, cur, buf, pos, raw_len);
            pos = next_pos;
            continue;
        }
        flush_pending(&chunks, &n_chunks, cur, buf, pend, &n_pend);
        emit_span_line(&chunks, &n_chunks, cur, buf, pos, raw_len);
        pos = next_pos;
    }
    flush_pending(&chunks, &n_chunks, cur, buf, pend, &n_pend);
    ensure_chunks(&chunks, &n_chunks, max_chunk);

    size_t path_cap = strlen(work_dir) + 64u;
    char *path = (char *)xmalloc(path_cap);
    for (size_t c = 1u; c <= max_chunk; c++) {
        snprintf(path, path_cap, "%s/unit.p%zu.s", work_dir, c);
        write_file_all(path, chunks[c - 1u].data, chunks[c - 1u].len);
    }
    if (pmap.len > 0) {
        snprintf(path, path_cap, "%s/unit.pmap", work_dir);
        write_file_all(path, pmap.data, pmap.len);
    }
    char count_buf[32];
    int cn = snprintf(count_buf, sizeof(count_buf), "%zu\n", max_chunk);
    snprintf(path, path_cap, "%s/unit.pcount", work_dir);
    write_file_all(path, count_buf, cn > 0 ? (size_t)cn : 0u);

    free(path);
    for (size_t i = 0; i < n_chunks; i++) free(chunks[i].data);
    free(chunks);
    free(pmap.data);
    for (size_t i = 0; i < n_secs; i++) free(secs[i].name);
    free(secs);
    free(pend);
    free(buf);
    return 0;
}

typedef struct {
    char *key;
    size_t key_len;
    char *val;
    size_t val_len;
} LdRule;

static int is_ld_tok(uint8_t ch) {
    return isalnum((unsigned char)ch) || ch == '_' || ch == '.' || ch == '-';
}

static size_t find_bytes(const uint8_t *hay, size_t hay_len, size_t from, const char *needle, size_t nlen) {
    if (nlen == 0 || from + nlen > hay_len) return hay_len + 1u;
    size_t limit = hay_len - nlen;
    for (size_t i = from; i <= limit; i++) {
        if (hay[i] == (uint8_t)needle[0] && memcmp(hay + i, needle, nlen) == 0) {
            return i;
        }
    }
    return hay_len + 1u;
}

static int cmd_rewrite_split_ld(int argc, char **argv) {
    if (argc != 4) die("usage: build_tool rewrite-split-ld <split.map> <layout.ld>");
    size_t map_len = 0;
    uint8_t *map_buf = read_file_all(argv[2], &map_len);

    LdRule *rules = NULL;
    size_t n_rules = 0, cap_rules = 0;
    size_t pos = 0;
    while (pos < map_len) {
        size_t end = pos;
        while (end < map_len && map_buf[end] != '\n') end++;
        size_t line_len = end - pos;
        size_t next_pos = (end < map_len && map_buf[end] == '\n') ? (end + 1u) : end;
        if (line_len > 0 && map_buf[pos + line_len - 1u] == '\r') line_len--;
        if (line_len > 0) {
            const char *line = (const char *)(map_buf + pos);
            const char *t1 = (const char *)memchr(line, '\t', line_len);
            if (!t1) die("malformed split.map line");
            size_t obj_len = (size_t)(t1 - line);
            const char *rest1 = t1 + 1;
            size_t rem1 = line_len - obj_len - 1u;
            const char *t2 = (const char *)memchr(rest1, '\t', rem1);
            if (!t2) die("malformed split.map line");
            size_t sec_len = (size_t)(t2 - rest1);
            const char *chunk = t2 + 1;
            size_t chunk_len = rem1 - sec_len - 1u;
            if (obj_len == 0 || sec_len == 0 || chunk_len == 0) die("empty split.map field");

            size_t key_len = obj_len + 1u + sec_len + 1u;
            char *key = (char *)xmalloc(key_len + 1u);
            memcpy(key, line, obj_len);
            key[obj_len] = '(';
            memcpy(key + obj_len + 1u, rest1, sec_len);
            key[obj_len + 1u + sec_len] = ')';
            key[key_len] = '\0';

            int has_dot_o = (obj_len >= 2u && memcmp(line + obj_len - 2u, ".o", 2u) == 0);
            size_t stem_len = has_dot_o ? (obj_len - 2u) : obj_len;
            size_t part_len = has_dot_o ? (stem_len + 3u + chunk_len + 2u) : obj_len;
            size_t val_len = part_len + 1u + sec_len + 1u;
            char *val = (char *)xmalloc(val_len + 1u);
            size_t w = 0;
            if (has_dot_o) {
                memcpy(val + w, line, stem_len); w += stem_len;
                memcpy(val + w, "__s", 3u); w += 3u;
                memcpy(val + w, chunk, chunk_len); w += chunk_len;
                memcpy(val + w, ".o", 2u); w += 2u;
            } else {
                memcpy(val + w, line, obj_len); w += obj_len;
            }
            val[w++] = '(';
            memcpy(val + w, rest1, sec_len); w += sec_len;
            val[w++] = ')';
            val[w] = '\0';

            size_t found = n_rules;
            for (size_t i = 0; i < n_rules; i++) {
                if (rules[i].key_len == key_len && memcmp(rules[i].key, key, key_len) == 0) {
                    found = i;
                    break;
                }
            }
            if (found < n_rules) {
                free(key);
                free(rules[found].val);
                rules[found].val = val;
                rules[found].val_len = val_len;
            } else {
                if (n_rules == cap_rules) {
                    cap_rules = cap_rules ? (cap_rules * 2u) : 16u;
                    rules = (LdRule *)xrealloc(rules, cap_rules * sizeof(LdRule));
                }
                rules[n_rules].key = key;
                rules[n_rules].key_len = key_len;
                rules[n_rules].val = val;
                rules[n_rules].val_len = val_len;
                n_rules++;
            }
        }
        pos = next_pos;
    }
    free(map_buf);
    if (n_rules == 0) {
        free(rules);
        return 0;
    }

    size_t ld_len = 0;
    uint8_t *ld_buf = read_file_all(argv[3], &ld_len);
    ByteBuf out = { NULL, 0, 0 };
    ByteBuf cur = { NULL, 0, 0 };
    ByteBuf nxt = { NULL, 0, 0 };

    pos = 0;
    while (pos < ld_len) {
        size_t end = pos;
        while (end < ld_len && ld_buf[end] != '\n') end++;
        size_t body_len = end - pos;
        size_t next_pos = (end < ld_len && ld_buf[end] == '\n') ? (end + 1u) : end;
        if (body_len > 0 && ld_buf[pos + body_len - 1u] == '\r') body_len--;
        size_t ending_start = pos + body_len;
        size_t ending_len = next_pos - ending_start;

        cur.len = 0;
        if (body_len > 0) bb_append(&cur, ld_buf + pos, body_len);
        for (size_t r = 0; r < n_rules; r++) {
            nxt.len = 0;
            size_t p = 0;
            for (;;) {
                size_t idx = find_bytes(cur.data, cur.len, p, rules[r].key, rules[r].key_len);
                if (idx > cur.len) {
                    if (cur.len > p) bb_append(&nxt, cur.data + p, cur.len - p);
                    break;
                }
                int blocked = (idx > 0u) && is_ld_tok(cur.data[idx - 1u]);
                if (!blocked) {
                    if (idx > p) bb_append(&nxt, cur.data + p, idx - p);
                    bb_append(&nxt, rules[r].val, rules[r].val_len);
                    p = idx + rules[r].key_len;
                } else {
                    bb_append(&nxt, cur.data + p, (idx + 1u) - p);
                    p = idx + 1u;
                }
            }
            ByteBuf tmp = cur;
            cur = nxt;
            nxt = tmp;
        }
        if (cur.len > 0) bb_append(&out, cur.data, cur.len);
        if (ending_len > 0) bb_append(&out, ld_buf + ending_start, ending_len);
        pos = next_pos;
    }
    write_file_all(argv[3], out.data, out.len);

    free(out.data);
    free(cur.data);
    free(nxt.data);
    free(ld_buf);
    for (size_t i = 0; i < n_rules; i++) {
        free(rules[i].key);
        free(rules[i].val);
    }
    free(rules);
    return 0;
}

typedef struct {
    size_t start;
    size_t body_len;
    size_t raw_len;
} RawLine;

static void trim_hspace(const uint8_t *p, size_t n, const uint8_t **out_p, size_t *out_n) {
    while (n > 0 && (*p == ' ' || *p == '\t')) { p++; n--; }
    while (n > 0 && (p[n - 1u] == ' ' || p[n - 1u] == '\t')) n--;
    *out_p = p;
    *out_n = n;
}

static int is_align_2(const uint8_t *p, size_t n) {
    const uint8_t *t = NULL;
    size_t tn = 0;
    trim_hspace(p, n, &t, &tn);
    if (tn <= 6u || memcmp(t, ".align", 6u) != 0 || (t[6] != ' ' && t[6] != '\t')) return 0;
    const uint8_t *a = NULL;
    size_t an = 0;
    trim_hspace(t + 6u, tn - 6u, &a, &an);
    return an == 1u && a[0] == '2';
}

static int is_pool_label(const uint8_t *p, size_t n) {
    const uint8_t *t = NULL;
    size_t tn = 0;
    trim_hspace(p, n, &t, &tn);
    if (tn < 2u || t[tn - 1u] != ':') return 0;
    tn--;
    if (tn > 0 && t[0] == '.') { t++; tn--; }
    if (tn < 2u || t[0] != 'L') return 0;
    for (size_t i = 1u; i < tn; i++) {
        if (t[i] < '0' || t[i] > '9') return 0;
    }
    return 1;
}

static int is_pool_data(const uint8_t *p, size_t n) {
    const uint8_t *t = NULL;
    size_t tn = 0;
    trim_hspace(p, n, &t, &tn);
    if (tn >= 5u && memcmp(t, ".long", 5u) == 0 && (tn == 5u || t[5] == ' ' || t[5] == '\t')) return 1;
    if (tn >= 5u && memcmp(t, ".word", 5u) == 0 && (tn == 5u || t[5] == ' ' || t[5] == '\t')) return 1;
    return 0;
}

static int cmd_zero_pool_fill(int argc, char **argv) {
    if (argc != 3) die("usage: build_tool zero-pool-fill <file.s>");
    size_t len = 0;
    uint8_t *buf = read_file_all(argv[2], &len);

    RawLine *lines = NULL;
    size_t n_lines = 0, cap_lines = 0;
    size_t pos = 0;
    while (pos < len) {
        size_t end = pos;
        while (end < len && buf[end] != '\n') end++;
        size_t next_pos = (end < len && buf[end] == '\n') ? (end + 1u) : end;
        size_t body_len = end - pos;
        if (body_len > 0 && buf[pos + body_len - 1u] == '\r') body_len--;
        if (n_lines == cap_lines) {
            cap_lines = cap_lines ? (cap_lines * 2u) : 128u;
            lines = (RawLine *)xrealloc(lines, cap_lines * sizeof(RawLine));
        }
        lines[n_lines].start = pos;
        lines[n_lines].body_len = body_len;
        lines[n_lines].raw_len = next_pos - pos;
        n_lines++;
        pos = next_pos;
    }

    static const char REPL[] = "\t.balignw 4,0";
    ByteBuf out = { NULL, 0, 0 };
    for (size_t i = 0; i < n_lines; i++) {
        if (is_align_2(buf + lines[i].start, lines[i].body_len)) {
            size_t j = i + 1u;
            while (j < n_lines && is_pool_label(buf + lines[j].start, lines[j].body_len)) {
                j++;
            }
            if (j < n_lines && is_pool_data(buf + lines[j].start, lines[j].body_len)) {
                bb_append(&out, REPL, sizeof(REPL) - 1u);
                bb_append(
                    &out,
                    buf + lines[i].start + lines[i].body_len,
                    lines[i].raw_len - lines[i].body_len
                );
                continue;
            }
        }
        bb_append(&out, buf + lines[i].start, lines[i].raw_len);
    }
    write_file_all(argv[2], out.data, out.len);
    free(out.data);
    free(lines);
    free(buf);
    return 0;
}

int main(int argc, char **argv) {
    (void)wr_u16le;
    (void)wr_u32le;
    if (argc >= 2) {
        if (strcmp(argv[1], "coff-to-bin") == 0) return cmd_coff_to_bin(argc, argv);
        if (strcmp(argv[1], "split-asm") == 0) return cmd_split_asm(argc, argv);
        if (strcmp(argv[1], "rewrite-split-ld") == 0) return cmd_rewrite_split_ld(argc, argv);
        if (strcmp(argv[1], "zero-pool-fill") == 0) return cmd_zero_pool_fill(argc, argv);
    }
    int r = build_tool_common_dispatch(argc, argv);
    if (r >= 0) return r;
    fprintf(stderr, "usage: build_tool <coff-to-bin|split-asm|rewrite-split-ld|zero-pool-fill|sha256|verify-sha256|slice|emit-array> ...\n");
    return 2;
}
