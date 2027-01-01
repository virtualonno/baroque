#!/bin/sh
# Build the native Sega Saturn SH-2 Cygnus 96Q3 toolchain from the upstream
# Cygnus SOA-960904.src.tar.gz source archive:
#   cpp-sh-96q3, cc1-sh-96q3, as-sh-96q3, ld-sh-96q3
#
# Patches applied from ./patches/ beside this script:
#   01-gcc-64bit-host.patch            - 64-bit LP64/LLP64 host portability for Cygnus GCC 2.7-96Q3
#   02-binutils-64bit-host-and-coff.patch - 64-bit COFF pointer width and deterministic timestamps
#   03-linux-aarch64.patch             - aarch64/arm64 host recognition in config.sub and configure
#
# Supports Linux (x86_64/aarch64), macOS (x86_64/arm64), and Windows (MinGW-w64).
set -eu

UPSTREAM_TGZ_SHA256='c72a3786b106aff42deb37510a520c13d3b7e30d838ea4645fe223ccecab593e'

usage() {
    cat <<'EOF'
Usage: sh build-sh-96q3.sh [OPTIONS] <SOA-960904.src.tar.gz|src-dir>

Build native Cygnus GNU SH-2 GCC 2.7-96Q3 and binutils cygnus-2.6-96q3
(target sh-unknown-coff) into <prefix>/bin/{cpp,cc1,as,ld}-sh-96q3[.exe].

Options:
  --prefix DIR     Install prefix (default: ./sh-96q3; installs bin/*-sh-96q3)
  --work-dir DIR   Scratch build directory (default: temporary directory removed on exit)
  -j, --jobs N     Parallel compilation jobs (default: detected CPU count)
  -h, --help       Show this help text

Environment:
  CC               Host C compiler (default: gcc on Linux, clang on macOS, x86_64-w64-mingw32-gcc on Windows)
  MAKE             GNU Make (default: make)
  BYACC            Berkeley yacc for omitted 1996 Cygnus grammars (default: byacc)
  BYACC_WSL        Set to 1 on Windows to invoke BYACC and FLEX through WSL
  FLEX, M4, STRIP  Lexer/macro/strip tools (default: flex, m4, strip)

Upstream archive:
  SOA-960904.src.tar.gz
  SHA-256: c72a3786b106aff42deb37510a520c13d3b7e30d838ea4645fe223ccecab593e
EOF
}

resolve_dir() (
    [ -n "${1:-}" ] || exit 1
    case "$1" in -*) set -- "./$1" ;; esac
    CDPATH= cd -P "$1" && pwd -P
)

file_sha256() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | awk '{print tolower($1)}'
    elif command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$1" | awk '{print tolower($1)}'
    else
        echo "error: sha256sum or shasum is required" >&2
        exit 1
    fi
}

detect_jobs() {
    if [ -n "${JOBS:-}" ]; then
        printf '%s\n' "$JOBS"
    elif command -v nproc >/dev/null 2>&1; then
        nproc
    elif command -v sysctl >/dev/null 2>&1 && sysctl -n hw.ncpu >/dev/null 2>&1; then
        sysctl -n hw.ncpu
    elif command -v getconf >/dev/null 2>&1 && getconf _NPROCESSORS_ONLN >/dev/null 2>&1; then
        getconf _NPROCESSORS_ONLN
    elif [ -n "${NUMBER_OF_PROCESSORS:-}" ]; then
        printf '%s\n' "$NUMBER_OF_PROCESSORS"
    else
        printf '4\n'
    fi
}

SCRIPT_DIR=$(resolve_dir "$(dirname "$0")")
PATCH_DIR="$SCRIPT_DIR/patches"
PREFIX=""
WORK_DIR=""
JOBS="${JOBS:-}"
INPUT=""

while [ "$#" -gt 0 ]; do
    case "$1" in
        -h|--help) usage; exit 0 ;;
        --prefix) PREFIX="$2"; shift 2 ;;
        --prefix=*) PREFIX="${1#*=}"; shift ;;
        --work-dir) WORK_DIR="$2"; shift 2 ;;
        --work-dir=*) WORK_DIR="${1#*=}"; shift ;;
        -j|--jobs) JOBS="$2"; shift 2 ;;
        --jobs=*) JOBS="${1#*=}"; shift ;;
        -j*) JOBS="${1#-j}"; shift ;;
        -*) echo "error: unknown option $1" >&2; usage >&2; exit 2 ;;
        *)
            if [ -n "$INPUT" ]; then
                echo "error: unexpected extra argument: $1" >&2
                usage >&2
                exit 2
            fi
            INPUT="$1"
            shift ;;
    esac
done

if [ -z "$INPUT" ]; then
    echo "error: missing path to upstream SOA-960904.src.tar.gz archive or source directory" >&2
    usage >&2
    exit 2
fi

[ -d "$PATCH_DIR" ] || { echo "error: missing patch directory $PATCH_DIR" >&2; exit 1; }

MAKE_BIN="${MAKE:-make}"
BYACC_BIN="${BYACC:-byacc}"
FLEX_BIN="${FLEX:-flex}"
M4_BIN="${M4:-m4}"
STRIP_BIN="${STRIP:-strip}"

for _req in patch tar "$MAKE_BIN"; do
    command -v "$_req" >/dev/null 2>&1 || { echo "error: required build tool '$_req' not found on PATH" >&2; exit 1; }
done
if [ "${BYACC_WSL:-0}" != "1" ]; then
    for _req in "$BYACC_BIN" "$FLEX_BIN" "$M4_BIN"; do
        command -v "$_req" >/dev/null 2>&1 || { echo "error: required build tool '$_req' not found on PATH" >&2; exit 1; }
    done
fi

UNAME_S=$(uname -s 2>/dev/null || echo unknown)
UNAME_M=$(uname -m 2>/dev/null || echo unknown)
EXE_EXT=""
GCC_LDFLAGS=""
BU_LDFLAGS=""
HOST_EXTRA_FLAGS=""
case "$UNAME_S" in
    Linux*)
        TRIPLE="${UNAME_M}-unknown-linux-gnu"
        CC_BIN="${CC:-gcc}"
        [ "$UNAME_M" = "aarch64" ] && HOST_EXTRA_FLAGS=" -fsigned-char"
        ;;
    Darwin*)
        _mach="$UNAME_M"
        [ "$_mach" != "arm64" ] || _mach="aarch64"
        TRIPLE="${_mach}-apple-darwin"
        CC_BIN="${CC:-clang}"
        ;;
    MINGW*|MSYS*|CYGWIN*|Windows*)
        EXE_EXT=".exe"
        TRIPLE="i386-pc-winntmingw64"
        CC_BIN="${CC:-x86_64-w64-mingw32-gcc}"
        GCC_LDFLAGS="-static -Wl,--stack,268435456"
        BU_LDFLAGS="-static -Wl,--stack,67108864"
        ;;
    *)
        echo "error: unsupported host $UNAME_S-$UNAME_M" >&2
        exit 1
        ;;
esac
command -v "$CC_BIN" >/dev/null 2>&1 || { echo "error: C compiler '$CC_BIN' not found (set CC)" >&2; exit 1; }

JOBS=$(detect_jobs)
[ -n "$PREFIX" ] || PREFIX="./sh-96q3"
mkdir -p "$PREFIX"
PREFIX=$(resolve_dir "$PREFIX")

if [ -z "$WORK_DIR" ]; then
    WORK_DIR=$(mktemp -d "${TMPDIR:-/tmp}/sh-96q3.XXXXXX")
    trap 'rm -rf "$WORK_DIR"' EXIT
else
    mkdir -p "$WORK_DIR"
    WORK_DIR=$(resolve_dir "$WORK_DIR")
fi

SRC_DIR="$WORK_DIR/src"
rm -rf "$SRC_DIR"
mkdir -p "$SRC_DIR"

if [ -d "$INPUT" ]; then
    _in_dir=$(resolve_dir "$INPUT")
    cp -R "$_in_dir"/. "$SRC_DIR"/
elif [ -f "$INPUT" ]; then
    _got_sha=$(file_sha256 "$INPUT")
    if [ "$_got_sha" != "$UPSTREAM_TGZ_SHA256" ]; then
        echo "error: $INPUT sha256 mismatch: got $_got_sha, expected $UPSTREAM_TGZ_SHA256" >&2
        exit 1
    fi
    echo "Verified upstream SOA-960904.src.tar.gz SHA-256."
    tar xzf "$INPUT" -C "$SRC_DIR" \
        gcc bfd gas include libiberty ld opcodes config.sub config.guess config move-if-change Makefile.in 2>/dev/null \
        || tar xzf "$INPUT" -C "$SRC_DIR"
else
    echo "error: input not found: $INPUT" >&2
    exit 1
fi

if [ ! -d "$SRC_DIR/gcc" ] && [ -d "$SRC_DIR/src/gcc" ]; then
    SRC_DIR="$SRC_DIR/src"
fi
[ -f "$SRC_DIR/gcc/toplev.c" ] && [ -f "$SRC_DIR/gas/config/tc-sh.c" ] || {
    echo "error: unpacked source at $SRC_DIR does not look like Cygnus SOA-960904" >&2
    exit 1
}

for _patch in "$PATCH_DIR"/*.patch; do
    [ -f "$_patch" ] || continue
    echo "Applying $(basename "$_patch")..."
    patch -p1 -N -t -d "$SRC_DIR" < "$_patch"
done

# Stage minimal 64-bit host compatibility headers and libiberty helpers.
cat > "$SRC_DIR/gcc/hostfix.h" <<'EOF'
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifdef _WIN32
#include <malloc.h>
#include <io.h>
#endif
EOF

cat > "$SRC_DIR/include/host-compat.h" <<'EOF'
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <io.h>
#define bcopy(a, b, n) memmove ((b), (a), (n))
#define bcmp(a, b, n) memcmp ((a), (b), (n))
#define bzero(a, n) memset ((a), 0, (n))
#define index strchr
#define rindex strrchr
#endif
EOF

cat > "$SRC_DIR/libiberty/host-compat.c" <<'EOF'
#include <time.h>
#ifdef _WIN32
int getuid (void) { return 0; }
int getgid (void) { return 0; }
#endif
long get_run_time (void) {
  return (long) (clock () * (1000000.0 / CLOCKS_PER_SEC));
}
EOF

run_yacc() {
    if [ "${BYACC_WSL:-0}" = "1" ]; then
        MSYS_NO_PATHCONV=1 wsl -- "$BYACC_BIN" "$@"
    else
        "$BYACC_BIN" "$@"
    fi
}

# 1. Generate omitted Cygnus GCC parsers and build cc1 + cpp.
(
    cd "$SRC_DIR/gcc"
    if [ ! -f c-parse.c ] || [ ! -f cexp.c ] || [ ! -f bi-parser.c ]; then
        sed -e '/^ifobjc$/,/^end ifobjc$/d' -e '/^ifc$/d' -e '/^end ifc$/d' c-parse.in > c-parse.y
        run_yacc -d c-parse.y && mv y.tab.c c-parse.c && mv y.tab.h c-parse.h
        run_yacc cexp.y && mv y.tab.c cexp.c
        run_yacc -d bi-parser.y && mv y.tab.c bi-parser.c && mv y.tab.h bi-parser.h
    fi
    CC="$CC_BIN" sh ./configure --host="$TRIPLE" --build="$TRIPLE" --target=sh-unknown-coff
)

GCC_FLAGS="-O2 -g0 -std=gnu89 -fcommon -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -Wno-format -Wno-implicit-int -Wno-return-type -Wno-builtin-declaration-mismatch -Wno-incompatible-pointer-types -Wno-int-conversion -include hostfix.h -Wint-to-pointer-cast -Wpointer-to-int-cast -Wimplicit-function-declaration${HOST_EXTRA_FLAGS}"

"$MAKE_BIN" -C "$SRC_DIR/gcc" -j"$JOBS" stamp-config stamp-flags stamp-codes stamp-attr \
    "CC=$CC_BIN" "HOST_CC=$CC_BIN" "CFLAGS=$GCC_FLAGS" "HOST_CFLAGS=$GCC_FLAGS" "LDFLAGS=$GCC_LDFLAGS" \
    -o c-parse.c -o c-parse.h -o c-parse.y -o c-gperf.h -o bi-parser.c -o bi-parser.h -o cexp.c
"$MAKE_BIN" -C "$SRC_DIR/gcc" -j"$JOBS" cc1 cpp \
    "CC=$CC_BIN" "HOST_CC=$CC_BIN" "CFLAGS=$GCC_FLAGS" "HOST_CFLAGS=$GCC_FLAGS" "LDFLAGS=$GCC_LDFLAGS" \
    -o c-parse.c -o c-parse.h -o c-parse.y -o c-gperf.h -o bi-parser.c -o bi-parser.h -o cexp.c

# 2. Configure and generate headers/parsers for gas, bfd, and ld.
for _d in gas bfd ld; do
    {
        for _f in ALLOCA DIRENT_H ERRNO_H FCNTL_H MEMORY_H REMOVE STDARG_H STDDEF_H \
            STDLIB_H STRING_H SYS_TYPES_H TIME_H UNISTD_H UNLINK; do
            printf '#define HAVE_%s 1\n' "$_f"
        done
        printf '#define USE_BINARY_FOPEN 1\n'
    } > "$SRC_DIR/$_d/config.h"
done

cat >> "$SRC_DIR/gas/config.h" <<'EOF'
#define GAS_VERSION "cygnus-2.6-96q3"
#define CROSS_COMPILE 1
#define TARGET_ALIAS "sh-unknown-coff"
#define TARGET_CANONICAL "sh-unknown-coff"
#define TARGET_CPU "sh"
#define TARGET_OS "coff"
#define TARGET_VENDOR "unknown"
#define MANY_SEGMENTS 1
EOF

cp "$SRC_DIR/gas/config/tc-sh.h" "$SRC_DIR/gas/targ-cpu.h"
cp "$SRC_DIR/gas/config/te-generic.h" "$SRC_DIR/gas/targ-env.h"
cp "$SRC_DIR/gas/config/obj-coff.h" "$SRC_DIR/gas/obj-format.h"
cp "$SRC_DIR/libiberty/alloca-norm.h" "$SRC_DIR/libiberty/alloca-conf.h"

sed 's/@VERSION@/cygnus-2.6-96q3/g;s/@WORDSIZE@/32/g;s/@BFD_HOST_64BIT_LONG@/0/g' \
    "$SRC_DIR/bfd/bfd-in2.h" > "$SRC_DIR/bfd/bfd.h"

cat >> "$SRC_DIR/bfd/config.h" <<'EOF'
#define DEFAULT_VECTOR shcoff_vec
#define SELECT_VECS &shcoff_vec,&shlcoff_vec
#define SELECT_ARCHITECTURES &bfd_sh_arch
EOF

cat >> "$SRC_DIR/ld/config.h" <<'EOF'
#define DEFAULT_EMULATION "sh"
#define SCRIPTDIR "."
EOF

cat > "$SRC_DIR/ld/ldemul-list.h" <<'EOF'
extern ld_emulation_xfer_type ld_sh_emulation, ld_shl_emulation;
#define EMULATION_LIST &ld_sh_emulation, &ld_shl_emulation, 0
EOF

(
    cd "$SRC_DIR/ld"
    for _em in sh shl; do
        sh genscripts.sh . /usr/local/lib "$TRIPLE" sh-unknown-coff sh-unknown-coff sh '' "$_em"
    done
    run_yacc -d ldgram.y
    if [ "${BYACC_WSL:-0}" = "1" ]; then
        MSYS_NO_PATHCONV=1 wsl -- env M4="$M4_BIN" "$FLEX_BIN" -I -Cem ldlex.l
    else
        M4="$M4_BIN" "$FLEX_BIN" -I -Cem ldlex.l
    fi
    mv y.tab.c ldgram.c
    mv y.tab.h ldgram.h
    mv lex.yy.c ldlex.c
)

# 3. Compile gas, bfd, ld, and libiberty objects and link as + ld.
GAS_UNITS="config/tc-sh config/obj-coff config/atof-ieee app as atof-generic bignum-copy cond expr flonum-konst flonum-copy flonum-mult frags hash input-file input-scrub literal messages output-file read subsegs symbols write listing ecoff stabs sb macro"
BFD_UNITS="archive archures bfd cache coffgen corefile format init libbfd opncls reloc section syms targets hash linker elf srec binary tekhex ihex stabs coff-sh cofflink cpu-sh"
LD_UNITS="ldgram ldlex lexsup ldlang mri ldctor ldmain ldwrite ldexp ldemul ldver ldmisc ldfile esh eshl"
LIBIBERTY_UNITS="host-compat argv basename concat cplus-dem hex obstack spaces xatexit xexit xmalloc xstrdup xstrerror getopt getopt1"

BU_FLAGS="-std=gnu89 -fcommon -fwrapv -fno-strict-aliasing -O2 -g0 -Wno-int-conversion -Wno-incompatible-pointer-types -Wno-implicit-function-declaration -Wno-builtin-declaration-mismatch -Wno-return-type -Wno-implicit-int -include host-compat.h -I$SRC_DIR -I$SRC_DIR/include -I$SRC_DIR/bfd -I$SRC_DIR/gas/config${HOST_EXTRA_FLAGS}"

COMPILE_LIST="$WORK_DIR/binutils-units.txt"
: > "$COMPILE_LIST"
for _u in $GAS_UNITS; do printf 'gas %s\n' "$_u" >> "$COMPILE_LIST"; done
for _u in $BFD_UNITS; do printf 'bfd %s\n' "$_u" >> "$COMPILE_LIST"; done
for _u in $LD_UNITS; do printf 'ld %s\n' "$_u" >> "$COMPILE_LIST"; done
for _u in $LIBIBERTY_UNITS; do printf 'libiberty %s\n' "$_u" >> "$COMPILE_LIST"; done

export SATURN_CC="$CC_BIN"
export SATURN_SRC="$SRC_DIR"
export SATURN_BU_FLAGS="$BU_FLAGS"
xargs -P "$JOBS" -n 2 sh -c '
    set -eu
    d="$1"; f="$2"
    "$SATURN_CC" $SATURN_BU_FLAGS "-I$SATURN_SRC/$d" -c "$SATURN_SRC/$d/$f.c" -o "$SATURN_SRC/$d/$f.o"
' _ < "$COMPILE_LIST"

GAS_OBJS=""; for _u in $GAS_UNITS; do GAS_OBJS="$GAS_OBJS $SRC_DIR/gas/$_u.o"; done
BFD_OBJS=""; for _u in $BFD_UNITS; do BFD_OBJS="$BFD_OBJS $SRC_DIR/bfd/$_u.o"; done
LD_OBJS=""; for _u in $LD_UNITS; do LD_OBJS="$LD_OBJS $SRC_DIR/ld/$_u.o"; done
LIB_OBJS=""; for _u in $LIBIBERTY_UNITS; do LIB_OBJS="$LIB_OBJS $SRC_DIR/libiberty/$_u.o"; done

# shellcheck disable=SC2086
"$CC_BIN" $BU_LDFLAGS -o "$WORK_DIR/as$EXE_EXT" $GAS_OBJS $BFD_OBJS $LIB_OBJS
# shellcheck disable=SC2086
"$CC_BIN" $BU_LDFLAGS -o "$WORK_DIR/ld$EXE_EXT" $LD_OBJS $BFD_OBJS $LIB_OBJS

mkdir -p "$PREFIX/bin"
for _t in as ld; do
    if command -v "$STRIP_BIN" >/dev/null 2>&1; then
        "$STRIP_BIN" -o "$PREFIX/bin/${_t}-sh-96q3$EXE_EXT" "$WORK_DIR/${_t}$EXE_EXT"
    else
        cp "$WORK_DIR/${_t}$EXE_EXT" "$PREFIX/bin/${_t}-sh-96q3$EXE_EXT"
    fi
    chmod 755 "$PREFIX/bin/${_t}-sh-96q3$EXE_EXT"
done
for _t in cc1 cpp; do
    if command -v "$STRIP_BIN" >/dev/null 2>&1; then
        "$STRIP_BIN" -o "$PREFIX/bin/${_t}-sh-96q3$EXE_EXT" "$SRC_DIR/gcc/${_t}$EXE_EXT"
    else
        cp "$SRC_DIR/gcc/${_t}$EXE_EXT" "$PREFIX/bin/${_t}-sh-96q3$EXE_EXT"
    fi
    chmod 755 "$PREFIX/bin/${_t}-sh-96q3$EXE_EXT"
done

echo "Installed native Cygnus SH-2 96Q3 toolchain in $PREFIX/bin:"
echo "  SATURN_CPP=\"$PREFIX/bin/cpp-sh-96q3$EXE_EXT\""
echo "  SATURN_CC1=\"$PREFIX/bin/cc1-sh-96q3$EXE_EXT\""
echo "  SATURN_AS=\"$PREFIX/bin/as-sh-96q3$EXE_EXT\""
echo "  SATURN_LD=\"$PREFIX/bin/ld-sh-96q3$EXE_EXT\""
