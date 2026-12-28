#!/bin/sh
# Run from the source root. Supply absolute paths to the tools in tools.tsv
# and SATURN_SDK0, SATURN_SDK1, ... for the @sdk roots in headers.sha256.
set -eu
case "${1-}" in
  -h|--help)
    cat <<'EOF'
Usage: sh build.sh
Required environment variables (absolute paths; see tools.tsv and headers.sha256):
  SATURN_CPP, SATURN_CC1, SATURN_AS, SATURN_LD, SATURN_CC1_95Q3, SATURN_SDK0
Optional:
  SATURN_OUT (default: ./build)
EOF
    exit 0
    ;;
esac
root=$(pwd)
out=${SATURN_OUT:-"$root/build"}
mkdir -p "$out"
out=$(cd "$out" && pwd)
coff_to_bin() (
  in=$1; out=$2; load=$3
  hdr=$(od -An -v -tu1 -N 20 "$in" | LC_ALL=C awk '
    { for (i = 1; i <= NF; i++) b[n++] = $i }
    END {
      if (n < 20) exit 1
      if (b[0] == 5 && b[1] == 0) {
        nscns = b[2] * 256 + b[3]; opt = b[16] * 256 + b[17]; be = 1
      } else if (b[0] == 80 && b[1] == 5) {
        nscns = b[3] * 256 + b[2]; opt = b[17] * 256 + b[16]; be = 0
      } else exit 1
      printf "%d %d %d\n", be, nscns, 20 + opt
    }')
  set -- $hdr
  be=$1; nscns=$2; off=$3
  secs=$(od -An -v -tu1 -j "$off" -N $((nscns * 40)) "$in" | LC_ALL=C awk -v be="$be" -v nscns="$nscns" '
    function u32(k) {
      return be ? ((b[k]*256 + b[k+1])*256 + b[k+2])*256 + b[k+3] \
                : ((b[k+3]*256 + b[k+2])*256 + b[k+1])*256 + b[k]
    }
    { for (i = 1; i <= NF; i++) b[n++] = $i }
    END {
      for (s = 0; s < nscns; s++) {
        o = s * 40
        paddr = u32(o + 8); vaddr = u32(o + 12); sz = u32(o + 16); ptr = u32(o + 20); fl = u32(o + 36)
        ro = (b[o]==46 && b[o+1]==114 && b[o+2]==111 && b[o+3]==100 && b[o+4]==97 && b[o+5]==116 && b[o+6]==97 && b[o+7]==0)
        is_td = (int(fl / 32) % 2 == 1) || (int(fl / 64) % 2 == 1)
        if (sz > 0 && ptr > 0 && (is_td || ro)) printf "%.0f %.0f %.0f %.0f\n", paddr, vaddr, sz, ptr
      }
    }' | sort -n -k1,1)
  [ -n "$secs" ] || exit 1
  : > "$out"
  pos=0; first=1
  printf '%s\n' "$secs" | while IFS=' ' read -r paddr vaddr sz ptr; do
    [ -n "$paddr" ] || continue
    [ "$paddr" = "$vaddr" ] || exit 1
    if [ "$first" -eq 1 ]; then [ "$paddr" = "$load" ] || exit 1; first=0; fi
    start=$((paddr - load))
    [ "$start" -ge "$pos" ] || exit 1
    gap=$((start - pos))
    if [ "$gap" -gt 0 ]; then dd if=/dev/zero bs=1 count="$gap" >> "$out" 2>/dev/null; fi
    tail -c +"$((ptr + 1))" "$in" | head -c "$sz" >> "$out"
    pos=$((start + sz))
  done
)
zero_pool_fill() {
  LC_ALL=C awk '
function flush(r, k) {
  if (!p) return
  print (r ? "\t.balignw 4,0" ac : al)
  for (k = 1; k <= nl; k++) print lb[k]
  p = 0; nl = 0
}
{
  s = $0; c = ""
  if (sub(/\r$/, "", s)) c = "\r"
  if (p) {
    if (s ~ /^[ \t]*\.?L[0-9]+:[ \t]*$/) { lb[++nl] = $0; next }
    if (s ~ /^[ \t]*\.(long|word)([ \t].*)?$/) { flush(1); print $0; next }
    flush(0)
  }
  if (s ~ /^[ \t]*\.align[ \t]+2[ \t]*$/) { p = 1; al = $0; ac = c; nl = 0; next }
  print $0
}
END { flush(0) }
' "$1" > "$1.tmp" && mv "$1.tmp" "$1"
}
mkdir -p "$out/BRIGHT"
cd "$out/BRIGHT"
cp "$root/"'src/BRIGHT/bright_main.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRIGHT' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bright_main.o' unit.s
cp "$root/"'src/BRIGHT/dma_cpu.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRIGHT' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_cpu.o' unit.s
cp "$root/"'src/BRIGHT/scl_color.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRIGHT' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_color.o' unit.s
cp "$root/"'src/BRIGHT/text_renderer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRIGHT' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'text_renderer.o' unit.s
printf '%s' 'OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)
ENTRY(_bright_main)

INCLUDE "link/aaa_syms.ld"

SECTIONS {
    . = 0x06058000;

    .text : {
bright_main.o(.text)
text_renderer.o(.text)
scl_color.o(.text)
dma_cpu.o(.text)
        *(.text)
    }

    . = ALIGN(16);

    .data : {
bright_main.o(.data)
text_renderer.o(.data)
scl_color.o(.data)
dma_cpu.o(.data)
        *(.data)
    }

    . = ALIGN(16);

    .bss : {
bright_main.o(.bss)
text_renderer.o(.bss)
scl_color.o(.bss)
dma_cpu.o(.bss)
        *(.bss)
        *(COMMON)
    }
}
' >layout.ld
"$SATURN_LD" -L"$root" -T layout.ld -o linked.coff 'bright_main.o' 'dma_cpu.o' 'scl_color.o' 'text_renderer.o' 
coff_to_bin linked.coff linked.bin 101023744
printf '%s\n' '120eab50d9bdc1d038f86c3ec73030d6541f6b55932bb5c1baac13e9144e0d70  linked.bin' | sha256sum -c -
mkdir -p "$out/AAA"
cd "$out/AAA"
cp "$root/"'src/AAA/adx_cd.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_cd.o' unit.s
cp "$root/"'src/AAA/adx_command.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_command.o' unit.s
cp "$root/"'src/AAA/adx_file.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_file.o' unit.s
cp "$root/"'src/AAA/adx_hdr.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_hdr.o' unit.s
cp "$root/"'src/AAA/adx_header_fields.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_header_fields.o' unit.s
cp "$root/"'src/AAA/adx_load.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_load.o' unit.s
cp "$root/"'src/AAA/adx_open.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_open.o' unit.s
cp "$root/"'src/AAA/adx_pd.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_pd.o' unit.s
cp "$root/"'src/AAA/adx_playback.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_playback.o' unit.s
cp "$root/"'src/AAA/adx_player.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_player.o' unit.s
cp "$root/"'src/AAA/adx_ring.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_ring.o' unit.s
cp "$root/"'src/AAA/adx_snd.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_snd.o' unit.s
cp "$root/"'src/AAA/adx_sound_pool.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_sound_pool.o' unit.s
cp "$root/"'src/AAA/adx_stream.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_stream.o' unit.s
cp "$root/"'src/AAA/adx_stream_api.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'adx_stream_api.o' unit.s
cp "$root/"'src/AAA/adx_unpack.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'adx_unpack.o' unit.s
cp "$root/"'src/AAA/audio.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'audio.o' unit.s
cp "$root/"'src/AAA/boot.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'boot.o' unit.s
cp "$root/"'src/AAA/cygnus/abort.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'abort.o' unit.s
cp "$root/"'src/AAA/cygnus/ashiftlt.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'ashiftlt.o' unit.s
cp "$root/"'src/AAA/cygnus/ashiftrt.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'ashiftrt.o' unit.s
cp "$root/"'src/AAA/cygnus/ashiftrt_n.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'ashiftrt_n.o' unit.s
cp "$root/"'src/AAA/cygnus/atexit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'atexit.o' unit.s
cp "$root/"'src/AAA/cygnus/lshiftrt.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'lshiftrt.o' unit.s
cp "$root/"'src/AAA/cygnus/main_ctors.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'main_ctors.o' unit.s
cp "$root/"'src/AAA/cygnus/malloc.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'malloc.o' unit.s
cp "$root/"'src/AAA/cygnus/mallocr.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'mallocr.o' unit.s
cp "$root/"'src/AAA/cygnus/memcmp.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'memcmp.o' unit.s
cp "$root/"'src/AAA/cygnus/memcpy.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'memcpy.o' unit.s
cp "$root/"'src/AAA/cygnus/memset.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'memset.o' unit.s
cp "$root/"'src/AAA/cygnus/raise.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'raise.o' unit.s
cp "$root/"'src/AAA/cygnus/sbrkr.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'sbrkr.o' unit.s
cp "$root/"'src/AAA/cygnus/sdivsi3.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'sdivsi3.o' unit.s
cp "$root/"'src/AAA/cygnus/signalr.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'signalr.o' unit.s
cp "$root/"'src/AAA/cygnus/strncmp.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'strncmp.o' unit.s
cp "$root/"'src/AAA/cygnus/strncpy.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'strncpy.o' unit.s
cp "$root/"'src/AAA/cygnus/syscalls.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' '-fno-builtin' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'syscalls.o' unit.s
cp "$root/"'src/AAA/cygnus/trap.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'trap.o' unit.s
cp "$root/"'src/AAA/cygnus/udivsi3.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'udivsi3.o' unit.s
cp "$root/"'src/AAA/gfs_util.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_util.o' unit.s
cp "$root/"'src/AAA/image_end.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'image_end.o' unit.s
cp "$root/"'src/AAA/render_params.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'render_params.o' unit.s
cp "$root/"'src/AAA/render_pipeline.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'render_pipeline.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_drive.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_drive.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_file.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_file.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_filter.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_filter.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_host.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_host.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_play.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_play.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_sector.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_sector.o' unit.s
cp "$root/"'src/AAA/sbl/cdc/cdc_status.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/cdc' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cdc_status.o' unit.s
cp "$root/"'src/AAA/sbl/dma/csh.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'csh.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma_channel.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_channel.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma_copy.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_copy.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma_halfword.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_halfword.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma_interrupt.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_interrupt.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma_result.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_result.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dma_scu.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_scu.o' unit.s
cp "$root/"'src/AAA/sbl/dma/dsp.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/dma' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dsp.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_access.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_access.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_async.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_async.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_buffer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_buffer.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_cd.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_cd.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_cd_init.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_cd_init.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_cd_request.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_cd_request.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_cd_server.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_cd_server.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_cd_step.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_cd_step.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_copy.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_copy.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_directory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_directory.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_drive.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_drive.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_error.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_error.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_file.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_file.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_init.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_init.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_iso.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_iso.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_mount.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_mount.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_partition.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_partition.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_poll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_poll.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_prepare.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_prepare.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_read.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_read.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_reader.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_reader.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_record.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_record.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_source.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_source.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_transfer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_transfer.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_volume.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_volume.o' unit.s
cp "$root/"'src/AAA/sbl/gfs/gfs_work.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/gfs' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'gfs_work.o' unit.s
cp "$root/"'src/AAA/sbl/int/int_dispatch.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/sbl/int' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'int_dispatch.o' unit.s
cp "$root/"'src/AAA/sbl/int/int_entries.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/int' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'int_entries.o' unit.s
cp "$root/"'src/AAA/sbl/int/int_set_vector.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/sbl/int' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'int_set_vector.o' unit.s
cp "$root/"'src/AAA/sbl/int/int_vector.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/int' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'int_vector.o' unit.s
cp "$root/"'src/AAA/sbl/per/per.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/per' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'per.o' unit.s
cp "$root/"'src/AAA/sbl/per/per_frame.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/per' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'per_frame.o' unit.s
cp "$root/"'src/AAA/sbl/per/per_sample.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/per' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'per_sample.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_color.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_color.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_config.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_config.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_display.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_display.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_map.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_map.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_page.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_page.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_plane.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_plane.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_plane_copy.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_plane_copy.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_rotation.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_rotation.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_schedule.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_schedule.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_scroll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_scroll.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_table.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_table.o' unit.s
cp "$root/"'src/AAA/sbl/scl/scl_transfer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/scl' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_transfer.o' unit.s
cp "$root/"'src/AAA/sbl/snd/snd.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/snd' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'snd.o' unit.s
cp "$root/"'src/AAA/sbl/spr/spr.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/spr' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spr.o' unit.s
cp "$root/"'src/AAA/sbl/spr/spr_close.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/spr' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spr_close.o' unit.s
cp "$root/"'src/AAA/sbl/spr/spr_command.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/spr' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spr_command.o' unit.s
cp "$root/"'src/AAA/sbl/spr/spr_display.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/spr' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spr_display.o' unit.s
cp "$root/"'src/AAA/sbl/spr/spr_dma.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/spr' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spr_dma.o' unit.s
cp "$root/"'src/AAA/sbl/spr/spr_init.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/spr' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spr_init.o' unit.s
cp "$root/"'src/AAA/sbl/sys/fixed.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/sbl/sys' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'fixed.o' unit.s
cp "$root/"'src/AAA/sbl/sys/task_start.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA/sbl/sys' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'task_start.o' unit.s
cp "$root/"'src/AAA/sbl/sys/task_switch.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/sbl/sys' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'task_switch.o' unit.s
cp "$root/"'src/AAA/sbl/sys/task_sync.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/sbl/sys' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'task_sync.o' unit.s
cp "$root/"'src/AAA/sbl/sys/trig.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA/sbl/sys' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'trig.o' unit.s
cp "$root/"'src/AAA/scene.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scene.o' unit.s
cp "$root/"'src/AAA/scl_util.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_util.o' unit.s
cp "$root/"'src/AAA/start.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/AAA' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'start.o' unit.s
printf '%s' 'OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)
ENTRY(_aaa_entry)

SECTIONS {
    . = 0x06004000;

    /* COFF input sections start on longword boundaries. Halfword-ending
       modules use .balignw 4,0 to make that same alignment visible in the
       object. Plain .align in SH text would emit an extra NOP instead. */
    .text : {
        start.o(.text)
        boot.o(.text)
        render_params.o(.text)
        scene.o(.text)
        render_pipeline.o(.text)
        audio.o(.text)
        adx_player.o(.text)
        adx_playback.o(.text)
        adx_stream_api.o(.text)
        adx_sound_pool.o(.text)
        adx_snd.o(.text)
        adx_stream.o(.text)
        adx_hdr.o(.text)
        adx_ring.o(.text)
        adx_command.o(.text)
        adx_pd.o(.text)
        adx_header_fields.o(.text)
        adx_unpack.o(.text)
        adx_cd.o(.text)
        adx_open.o(.text)
        gfs_util.o(.text)
        adx_file.o(.text)
        adx_load.o(.text)
        task_sync.o(.text)
        task_start.o(.text)
        task_switch.o(.text)
        per_frame.o(.text)
        per.o(.text)
        spr_init.o(.text)
        spr_display.o(.text)
        spr.o(.text)
        spr_close.o(.text)
        spr_command.o(.text)
        spr_dma.o(.text)
        scl_table.o(.text)
        scl_util.o(.text)
        scl_transfer.o(.text)
        scl_display.o(.text)
        scl_schedule.o(.text)
        scl_map.o(.text)
        scl_config.o(.text)
        scl_page.o(.text)
        scl_plane.o(.text)
        scl_plane_copy.o(.text)
        scl_scroll.o(.text)
        scl_color.o(.text)
        scl_rotation.o(.text)
        fixed.o(.text)
        trig.o(.text)
        dma_channel.o(.text)
        dma_interrupt.o(.text)
        dma_halfword.o(.text)
        dma_copy.o(.text)
        dma_result.o(.text)
        per_sample.o(.text)
        gfs_init.o(.text)
        gfs_directory.o(.text)
        gfs_file.o(.text)
        gfs_read.o(.text)
        gfs_async.o(.text)
        gfs_error.o(.text)
        gfs_work.o(.text)
        gfs.o(.text)
        gfs_volume.o(.text)
        gfs_poll.o(.text)
        gfs_access.o(.text)
        gfs_drive.o(.text)
        gfs_source.o(.text)
        gfs_mount.o(.text)
        gfs_iso.o(.text)
        gfs_record.o(.text)
        gfs_transfer.o(.text)
        gfs_prepare.o(.text)
        gfs_copy.o(.text)
        gfs_buffer.o(.text)
        gfs_reader.o(.text)
        gfs_partition.o(.text)
        gfs_cd_init.o(.text)
        gfs_cd_request.o(.text)
        gfs_cd_server.o(.text)
        gfs_cd_step.o(.text)
        gfs_cd.o(.text)
        dma_scu.o(.text)
        dma.o(.text)
        int_entries.o(.text)
        int_set_vector.o(.text)
        int_vector.o(.text)
        int_dispatch.o(.text)
        cdc_host.o(.text)
        cdc_drive.o(.text)
        cdc_filter.o(.text)
        cdc_play.o(.text)
        cdc_sector.o(.text)
        cdc_file.o(.text)
        cdc_status.o(.text)
        csh.o(.text)
        snd.o(.text)
        dsp.o(.text)
        main_ctors.o(.text)
        ashiftrt.o(.text)
        sdivsi3.o(.text)
        ashiftrt_n.o(.text)
        lshiftrt.o(.text)
        udivsi3.o(.text)
        memcpy.o(.text)
        memset.o(.text)
        memcmp.o(.text)
        strncmp.o(.text)
        strncpy.o(.text)
        atexit.o(.text)
        malloc.o(.text)
        mallocr.o(.text)
        sbrkr.o(.text)
        syscalls.o(.text)
        trap.o(.text)
        abort.o(.text)
        raise.o(.text)
        signalr.o(.text)
        ashiftlt.o(.text)
        image_end.o(.text)
    }

    . = ALIGN(16);
    .data : {
        per_frame.o(.data)
        audio.o(.data)
        adx_command.o(.data)
        spr_init.o(.data)
        boot.o(.data)
    }

    . = ALIGN(16);
    .bss (NOLOAD) : {
        _aaa_audio_bss = .;
        gfs_util.o(.b0)
        audio.o(.bss)
        audio.o(.cbss)
        . = ALIGN(8);
        adx_snd.o(.b0)
        . = ALIGN(16);
        adx_snd.o(.b1)
        . = ALIGN(8);
        adx_snd.o(.b2)
        . = ALIGN(8);
        adx_snd.o(.b3)
        _aaa_per_frame_bss = .;
        per_frame.o(.bss)
        per_frame.o(.cbss)
        _aaa_per_bss = .;
        per.o(.bss)
        per.o(.cbss)
        _aaa_spr_display_bss = .;
        spr_display.o(.bss)
        spr_display.o(.cbss)
        _aaa_spr_init_bss = .;
        spr_init.o(.bss)
        spr_init.o(.cbss)
        _aaa_scl_transfer_bss = .;
        scl_transfer.o(.bss)
        scl_transfer.o(.cbss)
        . = . + 0x04;
        scl_transfer.o(.b0)
        _aaa_per_sample_bss = .;
        per_sample.o(.bss)
        per_sample.o(.cbss)
        . = . + 0x08;
        per_sample.o(.b0)
        . = . + 0x04;
        per_sample.o(.b2)
        _aaa_gfs_copy_bss = .;
        gfs_copy.o(.bss)
        gfs_copy.o(.cbss)
        _aaa_dma_scu_bss = .;
        dma_scu.o(.bss)
        dma_scu.o(.cbss)
        . = ALIGN(8);
        dma_scu.o(.b0)
        _aaa_cdc_host_bss = .;
        cdc_host.o(.bss)
        cdc_host.o(.cbss)
        _aaa_cdc_status_bss = .;
        cdc_status.o(.bss)
        cdc_status.o(.cbss)
        _aaa_snd_bss = .;
        snd.o(.bss)
        snd.o(.cbss)
        _aaa_ctors_bss = .;
        main_ctors.o(.bss)
        _aaa_syscalls_bss = .;
        syscalls.o(.bss)
        _aaa_boot_common = .;
        boot.o(.cbss)
        . = . + 0x40;
        boot.o(.b0)
        boot.o(.xbss)
        _aaa_render_params_common = .;
        render_params.o(.cbss)
        . = . + 0x28;
        render_params.o(.b0)
        . = . + 0x08;
        render_params.o(.b1)
        . = . + 0x0E;
        render_params.o(.b2)
        . = ALIGN(16);
        render_params.o(.b3)
        . = . + 0x28;
        render_params.o(.b4)
        . = ALIGN(16);
        render_params.o(.b5)
        . = . + 0x0C;
        scene.o(.b0)
        . = . + 0x44;
        scene.o(.b1)
        . = . + 0x0C;
        scene.o(.b2)
        . = ALIGN(16);
        scene.o(.b3)
        . = . + 0x08;
        scene.o(.b4)
        . = . + 0x0C;
        scene.o(.b5)
        . = ALIGN(16);
        _aaa_audio_common = .;
        audio.o(COMMON)
        audio.o(.xbss)
        . = ALIGN(16);
        adx_snd.o(.b5)
        . = ALIGN(16);
        audio.o(.b1)
        . = ALIGN(16);
        audio.o(.b2)
        . = ALIGN(16);
        audio.o(.b3)
        . = ALIGN(16);
        audio.o(.b4)
        . = . + 0x10;
        audio.o(.b5)
        . = ALIGN(16);
        adx_snd.o(.b4)
        . = ALIGN(16);
        adx_snd.o(.cbss)
        _aaa_adx_player_common = .;
        adx_player.o(COMMON)
        adx_player.o(.cbss)
        adx_player.o(.xbss)
        _aaa_adx_stream_common = .;
        adx_stream.o(COMMON)
        adx_stream.o(.xbss)
        _aaa_adx_sound_pool_common = .;
        adx_sound_pool.o(COMMON)
        adx_sound_pool.o(.xbss)
        _aaa_adx_hdr_common = .;
        adx_hdr.o(COMMON)
        adx_hdr.o(.xbss)
        _aaa_adx_ring_common = .;
        adx_ring.o(COMMON)
        adx_ring.o(.xbss)
        _aaa_adx_command_common = .;
        adx_command.o(COMMON)
        adx_command.o(.xbss)
        _aaa_adx_pd_common = .;
        adx_pd.o(COMMON)
        adx_pd.o(.xbss)
        _aaa_adx_cd_common = .;
        adx_cd.o(COMMON)
        adx_cd.o(.xbss)
        . = ALIGN(16);
        adx_cd.o(.b0)
        adx_cd.o(.b1)
        . = ALIGN(16);
        adx_cd.o(.b2)
        . = ALIGN(16);
        _aaa_task_start_common = .;
        task_start.o(COMMON)
        task_start.o(.xbss)
        . = . + 0x0C;
        task_start.o(.b0)
        . = . + 0x04;
        task_start.o(.b1)
        . = . + 0x0C;
        task_start.o(.b2)
        . = . + 0x08;
        task_start.o(.b3)
        _aaa_per_frame_common = .;
        per_frame.o(COMMON)
        per_frame.o(.xbss)
        _aaa_per_common = .;
        per.o(COMMON)
        per.o(.xbss)
        . = ALIGN(16);
        _aaa_spr_init_common = .;
        spr_init.o(COMMON)
        spr_init.o(.xbss)
        . = ALIGN(16);
        spr_init.o(.b0)
        . = ALIGN(16);
        spr_init.o(.b1)
        . = ALIGN(16);
        spr_init.o(.b2)
        . = ALIGN(16);
        spr_init.o(.b3)
        . = ALIGN(16);
        _aaa_scl_transfer_common = .;
        scl_transfer.o(COMMON)
        scl_transfer.o(.xbss)
        . = ALIGN(16);
        scl_transfer.o(.b5)
        . = . + 0x0C;
        scl_transfer.o(.b1)
        . = . + 0x08;
        scl_transfer.o(.b2)
        . = . + 0x0E;
        scl_transfer.o(.b3)
        . = . + 0x0E;
        scl_transfer.o(.b4)
        _aaa_dma_interrupt_common = .;
        dma_interrupt.o(COMMON)
        dma_interrupt.o(.xbss)
        . = ALIGN(8);
        dma_interrupt.o(.b1)
        . = ALIGN(8);
        dma_interrupt.o(.b2)
        . = . + 0x08;
        dma_interrupt.o(.b0)
        . = ALIGN(16);
        _aaa_per_sample_common = .;
        per_sample.o(COMMON)
        per_sample.o(.xbss)
        . = . + 0x08;
        per_sample.o(.b1)
        . = . + 0x04;
        _aaa_gfs_init_common = .;
        gfs_init.o(COMMON)
        gfs_init.o(.xbss)
        _aaa_gfs_async_common = .;
        gfs_async.o(COMMON)
        gfs_async.o(.xbss)
        _aaa_gfs_source_common = .;
        gfs_source.o(COMMON)
        gfs_source.o(.xbss)
        _aaa_gfs_common = .;
        gfs.o(COMMON)
        gfs.o(.xbss)
        _aaa_gfs_cd_init_common = .;
        gfs_cd_init.o(COMMON)
        gfs_cd_init.o(.xbss)
        _aaa_gfs_cd_request_common = .;
        gfs_cd_request.o(COMMON)
        gfs_cd_request.o(.xbss)
        _aaa_int_vector_common = .;
        int_vector.o(COMMON)
        int_vector.o(.xbss)
        _aaa_snd_common = .;
        snd.o(COMMON)
        snd.o(.xbss)
        . = ALIGN(8);
        _aaa_errno_common = .;
        sbrkr.o(COMMON)
        signalr.o(COMMON)
        syscalls.o(COMMON)
    }
}

/* The startup descriptor and newlib agree on the section bounds. */
_g_aaa_data_begin = ADDR(.data);
_g_aaa_data_limit = ADDR(.data) + SIZEOF(.data);
_g_aaa_bss_begin = ADDR(.bss);
_end = ADDR(.bss) + SIZEOF(.bss);

/* Empty libgcc constructor and destructor lists. */
___ctors = ADDR(.data);
___ctors_end = ADDR(.data);
___dtors = ADDR(.data);
___dtors_end = ADDR(.data);

/* Relocatable interior entry points within assembly routines. */
_TASK_Dispatch = _TASK_Schedule + 0x52;
_TASK_MasterIdleLoop = _TASK_SlaveEntry + 0x2A;
_TASK_SwitchMaster = _TASK_SlaveEntry + 0xA0;
_TASK_SwitchSlave = _TASK_SlaveEntry + 0x134;
_MTH_Cross = _MTH_Dot + 0x10;

/* Resident work areas are C-owned; only the hardware DMA arena is absolute. */
_g_spr_dma_table = 0x060FC000;
' >layout.ld
"$SATURN_LD" -L"$root" -T layout.ld -o linked.coff 'adx_cd.o' 'adx_command.o' 'adx_file.o' 'adx_hdr.o' 'adx_header_fields.o' 'adx_load.o' 'adx_open.o' 'adx_pd.o' 'adx_playback.o' 'adx_player.o' 'adx_ring.o' 'adx_snd.o' 'adx_sound_pool.o' 'adx_stream.o' 'adx_stream_api.o' 'adx_unpack.o' 'audio.o' 'boot.o' 'abort.o' 'ashiftlt.o' 'ashiftrt.o' 'ashiftrt_n.o' 'atexit.o' 'lshiftrt.o' 'main_ctors.o' 'malloc.o' 'mallocr.o' 'memcmp.o' 'memcpy.o' 'memset.o' 'raise.o' 'sbrkr.o' 'sdivsi3.o' 'signalr.o' 'strncmp.o' 'strncpy.o' 'syscalls.o' 'trap.o' 'udivsi3.o' 'gfs_util.o' 'image_end.o' 'render_params.o' 'render_pipeline.o' 'cdc_drive.o' 'cdc_file.o' 'cdc_filter.o' 'cdc_host.o' 'cdc_play.o' 'cdc_sector.o' 'cdc_status.o' 'csh.o' 'dma.o' 'dma_channel.o' 'dma_copy.o' 'dma_halfword.o' 'dma_interrupt.o' 'dma_result.o' 'dma_scu.o' 'dsp.o' 'gfs.o' 'gfs_access.o' 'gfs_async.o' 'gfs_buffer.o' 'gfs_cd.o' 'gfs_cd_init.o' 'gfs_cd_request.o' 'gfs_cd_server.o' 'gfs_cd_step.o' 'gfs_copy.o' 'gfs_directory.o' 'gfs_drive.o' 'gfs_error.o' 'gfs_file.o' 'gfs_init.o' 'gfs_iso.o' 'gfs_mount.o' 'gfs_partition.o' 'gfs_poll.o' 'gfs_prepare.o' 'gfs_read.o' 'gfs_reader.o' 'gfs_record.o' 'gfs_source.o' 'gfs_transfer.o' 'gfs_volume.o' 'gfs_work.o' 'int_dispatch.o' 'int_entries.o' 'int_set_vector.o' 'int_vector.o' 'per.o' 'per_frame.o' 'per_sample.o' 'scl_color.o' 'scl_config.o' 'scl_display.o' 'scl_map.o' 'scl_page.o' 'scl_plane.o' 'scl_plane_copy.o' 'scl_rotation.o' 'scl_schedule.o' 'scl_scroll.o' 'scl_table.o' 'scl_transfer.o' 'snd.o' 'spr.o' 'spr_close.o' 'spr_command.o' 'spr_display.o' 'spr_dma.o' 'spr_init.o' 'fixed.o' 'task_start.o' 'task_switch.o' 'task_sync.o' 'trig.o' 'scene.o' 'scl_util.o' 'start.o' 
coff_to_bin linked.coff linked.bin 100679680
printf '%s\n' '9c5cbe6dbaf3ff7a530af9b5bff22d4e82eb8e2996739f74087c8f6c17f528e5  linked.bin' | sha256sum -c -
mkdir -p "$out/CPK"
cd "$out/CPK"
cp "$root/"'src/CPK/bup_rtc.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bup_rtc.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_bits.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_bits.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_byte_time.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_byte_time.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_channels.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_channels.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_codebook.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_codebook.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_complete_disp.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_complete_disp.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_copy.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_copy.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_create_memory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_create_memory.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_create_stream.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_create_stream.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_debug.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_debug.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_debug_buffer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_debug_buffer.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_debug_log.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_debug_log.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_decode16.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'cpk_decode16.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_destroy_memory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_destroy_memory.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_destroy_stream.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_destroy_stream.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_disp_time.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_disp_time.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_dispatch.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_dispatch.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_draw.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_draw.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_dsp.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'cpk_dsp.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_elapsed_samples.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_elapsed_samples.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_err.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cpk_err.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_execute.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_execute.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_fill_words.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_fill_words.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_finish.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_finish.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_frame.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_frame.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_frame_ready.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_frame_ready.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_frt.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_frt.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_jobs.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_jobs.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_key.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_key.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_lib.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_lib.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_load.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_load.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_memory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_memory.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_memory_load.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_memory_load.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_mng.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cpk_mng.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_move.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_move.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_move_words.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_move_words.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_pcm_bridge.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cpk_pcm_bridge.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_play_times.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_play_times.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_preload_header.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_preload_header.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_raw.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_raw.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_rotate.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_rotate.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_run_jobs.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_run_jobs.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_serial.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_serial.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_single_batch.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_single_batch.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_slave.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_slave.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_slave_loop.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_slave_loop.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_slave_start.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_slave_start.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_snd.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'cpk_snd.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_status.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_status.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stock.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stock.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stream.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stream.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stream_alloc.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stream_alloc.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stream_preload.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stream_preload.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stream_read.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stream_read.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stream_stock.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stream_stock.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_stream_task.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_stream_task.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_tables.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_tables.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_task.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_task.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_time_scale.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_time_scale.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_timer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1_95Q3" '-quiet' '-m2' '-O2' '-fno-omit-frame-pointer' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_timer.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_transfer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_transfer.o' unit.s
cp "$root/"'src/CPK/cpk/cpk_write_buffer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/cpk' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
zero_pool_fill unit.s
"$SATURN_AS" -o 'cpk_write_buffer.o' unit.s
cp "$root/"'src/CPK/cygnus/dp_bit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/CPK/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dp_bit.o' unit.s
cp "$root/"'src/CPK/cygnus/fp_bit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/CPK/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fp_bit.o' unit.s
cp "$root/"'src/CPK/cygnus/lshrdi3.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/CPK/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'lshrdi3.o' unit.s
cp "$root/"'src/CPK/cygnus/muldi3.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/CPK/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'muldi3.o' unit.s
cp "$root/"'src/CPK/cygnus/mulsi3.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/CPK/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'mulsi3.o' unit.s
cp "$root/"'src/CPK/dma_copy.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_copy.o' unit.s
cp "$root/"'src/CPK/dma_cpu.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dma_cpu.o' unit.s
cp "$root/"'src/CPK/movie/backup_helpers.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'backup_helpers.o' unit.s
cp "$root/"'src/CPK/movie/backup_resume.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'backup_resume.o' unit.s
cp "$root/"'src/CPK/movie/backup_save.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'backup_save.o' unit.s
cp "$root/"'src/CPK/movie/menu_buttons.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'menu_buttons.o' unit.s
cp "$root/"'src/CPK/movie/menu_options.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'menu_options.o' unit.s
cp "$root/"'src/CPK/movie/menu_prompts.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'menu_prompts.o' unit.s
cp "$root/"'src/CPK/movie/movie_bup_util.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_bup_util.o' unit.s
cp "$root/"'src/CPK/movie/movie_display.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_display.o' unit.s
cp "$root/"'src/CPK/movie/movie_display.commands.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_display.commands.o' unit.s
cp "$root/"'src/CPK/movie/movie_display.rotation.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' '-O0' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_display.rotation.o' unit.s
cp "$root/"'src/CPK/movie/movie_main.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_main.o' unit.s
cp "$root/"'src/CPK/movie/movie_mem.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_mem.o' unit.s
cp "$root/"'src/CPK/movie/movie_menu.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_menu.o' unit.s
cp "$root/"'src/CPK/movie/movie_pixels.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_pixels.o' unit.s
cp "$root/"'src/CPK/movie/movie_records.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_records.o' unit.s
cp "$root/"'src/CPK/movie/movie_slots.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_slots.o' unit.s
cp "$root/"'src/CPK/movie/movie_spr.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_spr.o' unit.s
cp "$root/"'src/CPK/movie/movie_vdp.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_vdp.o' unit.s
cp "$root/"'src/CPK/movie/name_controls.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'name_controls.o' unit.s
cp "$root/"'src/CPK/movie/name_display.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'name_display.o' unit.s
cp "$root/"'src/CPK/movie/name_entry.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'name_entry.o' unit.s
cp "$root/"'src/CPK/movie/record_view.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'record_view.o' unit.s
cp "$root/"'src/CPK/movie/slot_actions.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'slot_actions.o' unit.s
cp "$root/"'src/CPK/movie/slot_select.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK/movie' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'slot_select.o' unit.s
cp "$root/"'src/CPK/overlay_tail.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/CPK' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'overlay_tail.o' unit.s
printf '%s' 'OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)
ENTRY(_cpk_overlay_entry)

INCLUDE "link/aaa_syms.ld"

SECTIONS {
    . = 0x06058000;

    /* Each input is a whole COFF section. ld aligns halfword-ending
       sections to a longword. Only the missing Cinepak spans are reserved. */
    .text : {
        movie_main.o(.text)
        movie_vdp.o(.text)
        movie_pixels.o(.text)
        movie_spr.o(.text)
        movie_mem.o(.text)
        movie_bup_util.o(.text)
        bup_rtc.o(.text)
        backup_helpers.o(.text)
        movie_menu.o(.text)
        slot_select.o(.text)
        name_display.o(.text)
        name_entry.o(.text)
        name_controls.o(.text)
        movie_slots.o(.text)
        slot_actions.o(.text)
        backup_save.o(.text)
        menu_prompts.o(.text)
        record_view.o(.text)
        menu_options.o(.text)
        backup_resume.o(.text)
        menu_buttons.o(.text)
        movie_records.o(.text)

        cpk_err.o(.text)
        cpk_mng.o(.text)
        cpk_snd.o(.text)
        cpk_pcm_bridge.o(.text)
        cpk_finish.o(.text)
        cpk_create_memory.o(.text)
        cpk_destroy_memory.o(.text)
        cpk_task.o(.text)
        cpk_lib.o(.text)
        cpk_load.o(.text)
        cpk_time_scale.o(.text)
        cpk_status.o(.text)
        cpk_disp_time.o(.text)
        cpk_frame_ready.o(.text)
        cpk_complete_disp.o(.text)
        cpk_write_buffer.o(.text)
        cpk_memory.o(.text)
        cpk_memory_load.o(.text)
        cpk_preload_header.o(.text)
        cpk_channels.o(.text)
        cpk_transfer.o(.text)
        cpk_stock.o(.text)
        cpk_debug_buffer.o(.text)
        cpk_debug.o(.text)
        cpk_debug_log.o(.text)
        cpk_slave.o(.text)
        cpk_slave_start.o(.text)
        cpk_slave_loop.o(.text)
        cpk_frt.o(.text)
        cpk_timer.o(.text)
        cpk_elapsed_samples.o(.text)
        cpk_play_times.o(.text)
        cpk_byte_time.o(.text)
        cpk_tables.o(.text)
        cpk_codebook.o(.text)
        cpk_key.o(.text)
        cpk_draw.o(.text)
        cpk_run_jobs.o(.text)
        cpk_serial.o(.text)
        cpk_single_batch.o(.text)
        cpk_execute.o(.text)
        cpk_jobs.o(.text)
        cpk_dispatch.o(.text)
        cpk_frame.o(.text)
        cpk_raw.o(.text)
        cpk_bits.o(.text)
        cpk_fill_words.o(.text)
        cpk_copy.o(.text)
        cpk_move_words.o(.text)
        cpk_move.o(.text)
        cpk_rotate.o(.text)
        cpk_dsp.o(.text)
        cpk_create_stream.o(.text)
        cpk_destroy_stream.o(.text)
        cpk_stream_alloc.o(.text)
        cpk_stream.o(.text)
        cpk_stream_task.o(.text)
        cpk_stream_read.o(.text)
        cpk_stream_preload.o(.text)
        cpk_stream_stock.o(.text)
        cpk_decode16.o(.text)

        movie_display.o(.text)
        movie_display.rotation.o(.text)
        movie_display.commands.o(.text)
        dma_cpu.o(.text)
        dma_copy.o(.text)

        dp_bit.o(.text)
        lshrdi3.o(.text)
        muldi3.o(.text)
        fp_bit.o(.text)
        mulsi3.o(.text)
        overlay_tail.o(.text)
    }

    . = ALIGN(16);
    .data : {
        movie_main.o(.data)
        name_entry.o(.data)
        movie_menu.o(.data)
        movie_records.o(.data)
        movie_spr.o(.data)
        cpk_pcm_bridge.o(.data)
        movie_display.o(.data)
    }

    . = ALIGN(16);
    .bss (NOLOAD) : {
        movie_main.o(.bss)
        movie_pixels.o(.bss)
        movie_bup_util.o(.cbss)
        cpk_frt.o(.cbss)
        cpk_execute.o(.cbss)
        cpk_frame.o(.cbss)
        movie_display.o(.bss)
        movie_display.rotation.o(.bss)
        dp_bit.o(.bss)
        fp_bit.o(.bss)
        movie_vdp.o(.cbss)
        movie_pixels.o(.cbss)

        . = ALIGN(16);
        movie_mem.o(.b0)
        . = ALIGN(16);
        movie_mem.o(.b1)
        . = ALIGN(16);
        movie_mem.o(.b2)
        . = ALIGN(16);
        movie_mem.o(.b3)
        movie_mem.o(.b4)
        . = ALIGN(16);
        movie_mem.o(.b5)

        . = ALIGN(16);
        movie_menu.o(.b0)
        . = ALIGN(8);
        movie_menu.o(.b1)

        . = ALIGN(16);
        movie_main.o(.b0)
        . = ALIGN(16);
        movie_main.o(.b1)
        . = ALIGN(8);
        movie_main.o(.b2)
        . = ALIGN(16);
        movie_main.o(.b3)
        . = ALIGN(16);
        movie_main.o(.b4)

        . = ALIGN(16);
        movie_spr.o(.b0)
        . = ALIGN(8);
        movie_spr.o(.b1)
        . = ALIGN(16);
        movie_spr.o(.b2)
        . = ALIGN(16);
        movie_spr.o(.b3)

        cpk_mng.o(.cbss)
        . = ALIGN(8);
        cpk_mng.o(.b0)
        cpk_tables.o(.cbss)

        . = ALIGN(16);
        movie_display.o(.b0)
        . = ALIGN(16);
        movie_display.o(.b1)
        . = ALIGN(16);
        movie_display.o(.b2)
        . = ALIGN(16);
        movie_display.o(.b3)
        . = ALIGN(8);
        movie_display.o(.b4)
        . = ALIGN(8);
        movie_display.o(.b5)

        . = ALIGN(16);
        movie_display.commands.o(.b0)

        . = ALIGN(16);
        movie_display.rotation.o(.b0)
        . = ALIGN(8);
        movie_display.rotation.o(.b1)
        . = ALIGN(16);
        movie_display.rotation.o(.b2)
        . = ALIGN(16);
        movie_display.rotation.o(.b3)
        . = ALIGN(16);
        movie_display.rotation.o(.b4)
        . = ALIGN(8);
        movie_display.rotation.o(.b5)
    }

    _g_cpk_slv_func_uc = ABSOLUTE(_g_cpk_slv_func + 0x20000000);
}
' >layout.ld
"$SATURN_LD" -L"$root" -T layout.ld -o linked.coff 'bup_rtc.o' 'cpk_bits.o' 'cpk_byte_time.o' 'cpk_channels.o' 'cpk_codebook.o' 'cpk_complete_disp.o' 'cpk_copy.o' 'cpk_create_memory.o' 'cpk_create_stream.o' 'cpk_debug.o' 'cpk_debug_buffer.o' 'cpk_debug_log.o' 'cpk_decode16.o' 'cpk_destroy_memory.o' 'cpk_destroy_stream.o' 'cpk_disp_time.o' 'cpk_dispatch.o' 'cpk_draw.o' 'cpk_dsp.o' 'cpk_elapsed_samples.o' 'cpk_err.o' 'cpk_execute.o' 'cpk_fill_words.o' 'cpk_finish.o' 'cpk_frame.o' 'cpk_frame_ready.o' 'cpk_frt.o' 'cpk_jobs.o' 'cpk_key.o' 'cpk_lib.o' 'cpk_load.o' 'cpk_memory.o' 'cpk_memory_load.o' 'cpk_mng.o' 'cpk_move.o' 'cpk_move_words.o' 'cpk_pcm_bridge.o' 'cpk_play_times.o' 'cpk_preload_header.o' 'cpk_raw.o' 'cpk_rotate.o' 'cpk_run_jobs.o' 'cpk_serial.o' 'cpk_single_batch.o' 'cpk_slave.o' 'cpk_slave_loop.o' 'cpk_slave_start.o' 'cpk_snd.o' 'cpk_status.o' 'cpk_stock.o' 'cpk_stream.o' 'cpk_stream_alloc.o' 'cpk_stream_preload.o' 'cpk_stream_read.o' 'cpk_stream_stock.o' 'cpk_stream_task.o' 'cpk_tables.o' 'cpk_task.o' 'cpk_time_scale.o' 'cpk_timer.o' 'cpk_transfer.o' 'cpk_write_buffer.o' 'dp_bit.o' 'fp_bit.o' 'lshrdi3.o' 'muldi3.o' 'mulsi3.o' 'dma_copy.o' 'dma_cpu.o' 'backup_helpers.o' 'backup_resume.o' 'backup_save.o' 'menu_buttons.o' 'menu_options.o' 'menu_prompts.o' 'movie_bup_util.o' 'movie_display.o' 'movie_display.commands.o' 'movie_display.rotation.o' 'movie_main.o' 'movie_mem.o' 'movie_menu.o' 'movie_pixels.o' 'movie_records.o' 'movie_slots.o' 'movie_spr.o' 'movie_vdp.o' 'name_controls.o' 'name_display.o' 'name_entry.o' 'record_view.o' 'slot_actions.o' 'slot_select.o' 'overlay_tail.o' 
coff_to_bin linked.coff linked.bin 101023744
printf '%s\n' '8787af79ea6b35430b550b39c8455ca2de1733ab612985773b3a726525c30468  linked.bin' | sha256sum -c -
mkdir -p "$out/BRQ"
cd "$out/BRQ"
cp "$root/"'src/BRQ/actor/combat/contact_damage.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'contact_damage.o' unit.s
cp "$root/"'src/BRQ/actor/combat/contact_message.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'contact_message.o' unit.s
cp "$root/"'src/BRQ/actor/combat/hit_response.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'hit_response.o' unit.s
cp "$root/"'src/BRQ/actor/combat/item_contact.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_contact.o' unit.s
cp "$root/"'src/BRQ/actor/combat/item_hit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_hit.o' unit.s
cp "$root/"'src/BRQ/actor/combat/knockback.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'knockback.o' unit.s
cp "$root/"'src/BRQ/actor/combat/queued_hits.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'queued_hits.o' unit.s
cp "$root/"'src/BRQ/actor/combat/status.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'status.o' unit.s
cp "$root/"'src/BRQ/actor/combat/status_effects.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'status_effects.o' unit.s
cp "$root/"'src/BRQ/actor/combat/status_marker.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'status_marker.o' unit.s
cp "$root/"'src/BRQ/actor/combat/status_tick.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/combat' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'status_tick.o' unit.s
cp "$root/"'src/BRQ/actor/core/actor_script.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'actor_script.o' unit.s
cp "$root/"'src/BRQ/actor/core/actor_setup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'actor_setup.o' unit.s
cp "$root/"'src/BRQ/actor/core/dialog_sequence.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dialog_sequence.o' unit.s
cp "$root/"'src/BRQ/actor/core/dispatch.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dispatch.o' unit.s
cp "$root/"'src/BRQ/actor/core/floor_position.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'floor_position.o' unit.s
cp "$root/"'src/BRQ/actor/core/motion.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'motion.o' unit.s
cp "$root/"'src/BRQ/actor/core/nearest_in_arc.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'nearest_in_arc.o' unit.s
cp "$root/"'src/BRQ/actor/core/pool.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'pool.o' unit.s
cp "$root/"'src/BRQ/actor/core/pursuit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'pursuit.o' unit.s
cp "$root/"'src/BRQ/actor/core/radius_search.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'radius_search.o' unit.s
cp "$root/"'src/BRQ/actor/core/retreat.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'retreat.o' unit.s
cp "$root/"'src/BRQ/actor/core/rotate_offset.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'rotate_offset.o' unit.s
cp "$root/"'src/BRQ/actor/core/shape_queries.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'shape_queries.o' unit.s
cp "$root/"'src/BRQ/actor/core/spawn.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spawn.o' unit.s
cp "$root/"'src/BRQ/actor/core/spawn_rooms.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spawn_rooms.o' unit.s
cp "$root/"'src/BRQ/actor/core/state.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'state.o' unit.s
cp "$root/"'src/BRQ/actor/core/target.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'target.o' unit.s
cp "$root/"'src/BRQ/actor/core/turn.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'turn.o' unit.s
cp "$root/"'src/BRQ/actor/core/visibility.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/core' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'visibility.o' unit.s
cp "$root/"'src/BRQ/actor/effect/burst_charge.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'burst_charge.o' unit.s
cp "$root/"'src/BRQ/actor/effect/burst_effects.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'burst_effects.o' unit.s
cp "$root/"'src/BRQ/actor/effect/burst_pair.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'burst_pair.o' unit.s
cp "$root/"'src/BRQ/actor/effect/compound_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'compound_effect.o' unit.s
cp "$root/"'src/BRQ/actor/effect/drop_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'drop_effect.o' unit.s
cp "$root/"'src/BRQ/actor/effect/effects.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'effects.o' unit.s
cp "$root/"'src/BRQ/actor/effect/hit_burst.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'hit_burst.o' unit.s
cp "$root/"'src/BRQ/actor/effect/hit_flare.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'hit_flare.o' unit.s
cp "$root/"'src/BRQ/actor/effect/hit_scatter.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'hit_scatter.o' unit.s
cp "$root/"'src/BRQ/actor/effect/hit_spokes.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'hit_spokes.o' unit.s
cp "$root/"'src/BRQ/actor/effect/impact_projectile.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'impact_projectile.o' unit.s
cp "$root/"'src/BRQ/actor/effect/lift_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'lift_effect.o' unit.s
cp "$root/"'src/BRQ/actor/effect/lift_ring.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'lift_ring.o' unit.s
cp "$root/"'src/BRQ/actor/effect/lift_spokes.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'lift_spokes.o' unit.s
cp "$root/"'src/BRQ/actor/effect/paired_ring.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'paired_ring.o' unit.s
cp "$root/"'src/BRQ/actor/effect/radial_spark.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'radial_spark.o' unit.s
cp "$root/"'src/BRQ/actor/effect/ring_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'ring_effect.o' unit.s
cp "$root/"'src/BRQ/actor/effect/ring_emitter.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'ring_emitter.o' unit.s
cp "$root/"'src/BRQ/actor/effect/ring_shard.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'ring_shard.o' unit.s
cp "$root/"'src/BRQ/actor/effect/scatter_shards.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scatter_shards.o' unit.s
cp "$root/"'src/BRQ/actor/effect/scatter_trail.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scatter_trail.o' unit.s
cp "$root/"'src/BRQ/actor/effect/sweeping_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'sweeping_effect.o' unit.s
cp "$root/"'src/BRQ/actor/effect/wave_fragments.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'wave_fragments.o' unit.s
cp "$root/"'src/BRQ/actor/effect/wave_sequence.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'wave_sequence.o' unit.s
cp "$root/"'src/BRQ/actor/effect/wave_trail.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/effect' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'wave_trail.o' unit.s
cp "$root/"'src/BRQ/actor/item/equipment_roll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'equipment_roll.o' unit.s
cp "$root/"'src/BRQ/actor/item/item_flags.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_flags.o' unit.s
cp "$root/"'src/BRQ/actor/item/item_transfer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_transfer.o' unit.s
cp "$root/"'src/BRQ/actor/item/item_trap.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_trap.o' unit.s
cp "$root/"'src/BRQ/actor/item/item_updates.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_updates.o' unit.s
cp "$root/"'src/BRQ/actor/item/launch_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'launch_item.o' unit.s
cp "$root/"'src/BRQ/actor/item/object_equipment.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'object_equipment.o' unit.s
cp "$root/"'src/BRQ/actor/item/thrown_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'thrown_item.o' unit.s
cp "$root/"'src/BRQ/actor/item/thrown_weapon.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/item' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'thrown_weapon.o' unit.s
cp "$root/"'src/BRQ/actor/particle/bouncing_pair.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bouncing_pair.o' unit.s
cp "$root/"'src/BRQ/actor/particle/debris.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'debris.o' unit.s
cp "$root/"'src/BRQ/actor/particle/debris_burst.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'debris_burst.o' unit.s
cp "$root/"'src/BRQ/actor/particle/drain_ring.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'drain_ring.o' unit.s
cp "$root/"'src/BRQ/actor/particle/drifting_fan.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'drifting_fan.o' unit.s
cp "$root/"'src/BRQ/actor/particle/drifting_mesh.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'drifting_mesh.o' unit.s
cp "$root/"'src/BRQ/actor/particle/expanding_particle.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'expanding_particle.o' unit.s
cp "$root/"'src/BRQ/actor/particle/fade_start.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fade_start.o' unit.s
cp "$root/"'src/BRQ/actor/particle/fan_ray.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fan_ray.o' unit.s
cp "$root/"'src/BRQ/actor/particle/flash.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'flash.o' unit.s
cp "$root/"'src/BRQ/actor/particle/flutter.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'flutter.o' unit.s
cp "$root/"'src/BRQ/actor/particle/lift_columns.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'lift_columns.o' unit.s
cp "$root/"'src/BRQ/actor/particle/particle_burst.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'particle_burst.o' unit.s
cp "$root/"'src/BRQ/actor/particle/rising_flash.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'rising_flash.o' unit.s
cp "$root/"'src/BRQ/actor/particle/rising_mote.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'rising_mote.o' unit.s
cp "$root/"'src/BRQ/actor/particle/scale_sequence.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scale_sequence.o' unit.s
cp "$root/"'src/BRQ/actor/particle/trail_marker.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'trail_marker.o' unit.s
cp "$root/"'src/BRQ/actor/particle/trail_pair.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/actor/particle' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'trail_pair.o' unit.s
cp "$root/"'src/BRQ/brq_accessory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_accessory.o' unit.s
cp "$root/"'src/BRQ/brq_alternate.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_alternate.o' unit.s
cp "$root/"'src/BRQ/brq_area_effects.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_area_effects.o' unit.s
cp "$root/"'src/BRQ/brq_attribute_keys.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_attribute_keys.o' unit.s
cp "$root/"'src/BRQ/brq_conversion.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_conversion.o' unit.s
cp "$root/"'src/BRQ/brq_drain.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_drain.o' unit.s
cp "$root/"'src/BRQ/brq_equipment.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_equipment.o' unit.s
cp "$root/"'src/BRQ/brq_floor_drop.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_floor_drop.o' unit.s
cp "$root/"'src/BRQ/brq_gather.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_gather.o' unit.s
cp "$root/"'src/BRQ/brq_initialize_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_initialize_item.o' unit.s
cp "$root/"'src/BRQ/brq_inventory_tick.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_inventory_tick.o' unit.s
cp "$root/"'src/BRQ/brq_item_targets.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_item_targets.o' unit.s
cp "$root/"'src/BRQ/brq_item_timers.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_item_timers.o' unit.s
cp "$root/"'src/BRQ/brq_pulse.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_pulse.o' unit.s
cp "$root/"'src/BRQ/brq_refresh.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_refresh.o' unit.s
cp "$root/"'src/BRQ/brq_room_conversion.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_room_conversion.o' unit.s
cp "$root/"'src/BRQ/brq_scatter.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_scatter.o' unit.s
cp "$root/"'src/BRQ/brq_scatter_inventory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_scatter_inventory.o' unit.s
cp "$root/"'src/BRQ/brq_siphon.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_siphon.o' unit.s
cp "$root/"'src/BRQ/brq_spoil.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_spoil.o' unit.s
cp "$root/"'src/BRQ/brq_trap_items.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_trap_items.o' unit.s
cp "$root/"'src/BRQ/brq_warp.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_warp.o' unit.s
cp "$root/"'src/BRQ/brq_warp_targets.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_warp_targets.o' unit.s
cp "$root/"'src/BRQ/brq_weapon_stats.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'brq_weapon_stats.o' unit.s
cp "$root/"'src/BRQ/bup_rtc.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bup_rtc.o' unit.s
cp "$root/"'src/BRQ/cygnus/dp_bit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/BRQ/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'dp_bit.o' unit.s
cp "$root/"'src/BRQ/cygnus/fp_bit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/BRQ/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fp_bit.o' unit.s
cp "$root/"'src/BRQ/cygnus/muldi3.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/BRQ/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'muldi3.o' unit.s
cp "$root/"'src/BRQ/cygnus/mulsi3.S' unit.S
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' '-lang-asm' '-P' '-D__ASSEMBLER__' -I"$root/"'src/BRQ/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.S unit.s
"$SATURN_AS" -o 'mulsi3.o' unit.s
cp "$root/"'src/BRQ/cygnus/wide_integer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' -I"$root/"'src/BRQ/cygnus' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'wide_integer.o' unit.s
cp "$root/"'src/BRQ/discard_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'discard_item.o' unit.s
cp "$root/"'src/BRQ/entity.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'entity.o' unit.s
cp "$root/"'src/BRQ/equipment_read.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'equipment_read.o' unit.s
cp "$root/"'src/BRQ/equipped_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'equipped_effect.o' unit.s
cp "$root/"'src/BRQ/event_script.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'event_script.o' unit.s
cp "$root/"'src/BRQ/fade.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fade.o' unit.s
cp "$root/"'src/BRQ/floor_result.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'floor_result.o' unit.s
cp "$root/"'src/BRQ/floor_setup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'floor_setup.o' unit.s
cp "$root/"'src/BRQ/game_loop.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'game_loop.o' unit.s
cp "$root/"'src/BRQ/heal_room.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'heal_room.o' unit.s
cp "$root/"'src/BRQ/initial_sprites.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'initial_sprites.o' unit.s
cp "$root/"'src/BRQ/input_poll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'input_poll.o' unit.s
cp "$root/"'src/BRQ/input_sync.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'input_sync.o' unit.s
cp "$root/"'src/BRQ/inventory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory.o' unit.s
cp "$root/"'src/BRQ/inventory_pickup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_pickup.o' unit.s
cp "$root/"'src/BRQ/inventory_reserve.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_reserve.o' unit.s
cp "$root/"'src/BRQ/inventory_reset.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_reset.o' unit.s
cp "$root/"'src/BRQ/item_key_lookup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_key_lookup.o' unit.s
cp "$root/"'src/BRQ/item_roll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_roll.o' unit.s
cp "$root/"'src/BRQ/main.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'main.o' unit.s
cp "$root/"'src/BRQ/mark_inventory.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'mark_inventory.o' unit.s
cp "$root/"'src/BRQ/movie_dialogs.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_dialogs.o' unit.s
cp "$root/"'src/BRQ/movie_sequence.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_sequence.o' unit.s
cp "$root/"'src/BRQ/player/apply_to_equipment.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'apply_to_equipment.o' unit.s
cp "$root/"'src/BRQ/player/area_items.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'area_items.o' unit.s
cp "$root/"'src/BRQ/player/area_recovery.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'area_recovery.o' unit.s
cp "$root/"'src/BRQ/player/consume_equipment.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'consume_equipment.o' unit.s
cp "$root/"'src/BRQ/player/duplicate.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'duplicate.o' unit.s
cp "$root/"'src/BRQ/player/experience.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'experience.o' unit.s
cp "$root/"'src/BRQ/player/floor_exit.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'floor_exit.o' unit.s
cp "$root/"'src/BRQ/player/item_activation.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_activation.o' unit.s
cp "$root/"'src/BRQ/player/item_cures.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_cures.o' unit.s
cp "$root/"'src/BRQ/player/item_gambles.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_gambles.o' unit.s
cp "$root/"'src/BRQ/player/item_hits.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_hits.o' unit.s
cp "$root/"'src/BRQ/player/item_use.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_use.o' unit.s
cp "$root/"'src/BRQ/player/launched_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'launched_item.o' unit.s
cp "$root/"'src/BRQ/player/level_gain.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'level_gain.o' unit.s
cp "$root/"'src/BRQ/player/level_items.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'level_items.o' unit.s
cp "$root/"'src/BRQ/player/melee.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'melee.o' unit.s
cp "$root/"'src/BRQ/player/menu_actions.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'menu_actions.o' unit.s
cp "$root/"'src/BRQ/player/recovery.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'recovery.o' unit.s
cp "$root/"'src/BRQ/player/selected_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'selected_item.o' unit.s
cp "$root/"'src/BRQ/player/spawn_selection.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'spawn_selection.o' unit.s
cp "$root/"'src/BRQ/player/traps.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'traps.o' unit.s
cp "$root/"'src/BRQ/player/update.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'update.o' unit.s
cp "$root/"'src/BRQ/player/vitals.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/player' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'vitals.o' unit.s
cp "$root/"'src/BRQ/random_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'random_item.o' unit.s
cp "$root/"'src/BRQ/random_range.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'random_range.o' unit.s
cp "$root/"'src/BRQ/render/actor.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'actor.o' unit.s
cp "$root/"'src/BRQ/render/actor_frame.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'actor_frame.o' unit.s
cp "$root/"'src/BRQ/render/actor_links.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'actor_links.o' unit.s
cp "$root/"'src/BRQ/render/bg_map.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bg_map.o' unit.s
cp "$root/"'src/BRQ/render/bg_plane.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bg_plane.o' unit.s
cp "$root/"'src/BRQ/render/bg_upload.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'bg_upload.o' unit.s
cp "$root/"'src/BRQ/render/erode_sprite.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'erode_sprite.o' unit.s
cp "$root/"'src/BRQ/render/fixture_init.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fixture_init.o' unit.s
cp "$root/"'src/BRQ/render/floor_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'floor_item.o' unit.s
cp "$root/"'src/BRQ/render/frame_setup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'frame_setup.o' unit.s
cp "$root/"'src/BRQ/render/lighting.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'lighting.o' unit.s
cp "$root/"'src/BRQ/render/linked_sprite.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'linked_sprite.o' unit.s
cp "$root/"'src/BRQ/render/palette.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'palette.o' unit.s
cp "$root/"'src/BRQ/render/sprite_region.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'sprite_region.o' unit.s
cp "$root/"'src/BRQ/render/sprite_staging.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'sprite_staging.o' unit.s
cp "$root/"'src/BRQ/render/tiles.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'tiles.o' unit.s
cp "$root/"'src/BRQ/render/visible_mesh.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'visible_mesh.o' unit.s
cp "$root/"'src/BRQ/render/visible_tiles.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'visible_tiles.o' unit.s
cp "$root/"'src/BRQ/render/windows.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/render' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'windows.o' unit.s
cp "$root/"'src/BRQ/save/backup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/save' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'backup.o' unit.s
cp "$root/"'src/BRQ/save/load_player.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/save' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'load_player.o' unit.s
cp "$root/"'src/BRQ/save/load_state.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/save' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'load_state.o' unit.s
cp "$root/"'src/BRQ/save/records.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/save' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'records.o' unit.s
cp "$root/"'src/BRQ/save/save_options.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/save' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'save_options.o' unit.s
cp "$root/"'src/BRQ/save/transfer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/save' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'transfer.o' unit.s
cp "$root/"'src/BRQ/scatter_room.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scatter_room.o' unit.s
cp "$root/"'src/BRQ/scl_color.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'scl_color.o' unit.s
cp "$root/"'src/BRQ/script_vm.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'script_vm.o' unit.s
cp "$root/"'src/BRQ/script_wait.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'script_wait.o' unit.s
cp "$root/"'src/BRQ/sequence_callbacks.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'sequence_callbacks.o' unit.s
cp "$root/"'src/BRQ/text_alignment.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'text_alignment.o' unit.s
cp "$root/"'src/BRQ/text_renderer.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'text_renderer.o' unit.s
cp "$root/"'src/BRQ/texture_pack.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'texture_pack.o' unit.s
cp "$root/"'src/BRQ/ui/attribute_action.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'attribute_action.o' unit.s
cp "$root/"'src/BRQ/ui/attribute_apply.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'attribute_apply.o' unit.s
cp "$root/"'src/BRQ/ui/attribute_pair.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'attribute_pair.o' unit.s
cp "$root/"'src/BRQ/ui/attribute_target.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'attribute_target.o' unit.s
cp "$root/"'src/BRQ/ui/close_overlay.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'close_overlay.o' unit.s
cp "$root/"'src/BRQ/ui/digits.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'digits.o' unit.s
cp "$root/"'src/BRQ/ui/equip_attribute.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'equip_attribute.o' unit.s
cp "$root/"'src/BRQ/ui/equipment_feedback.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'equipment_feedback.o' unit.s
cp "$root/"'src/BRQ/ui/equipment_targets.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'equipment_targets.o' unit.s
cp "$root/"'src/BRQ/ui/full_restore.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'full_restore.o' unit.s
cp "$root/"'src/BRQ/ui/give_item.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'give_item.o' unit.s
cp "$root/"'src/BRQ/ui/hud.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'hud.o' unit.s
cp "$root/"'src/BRQ/ui/identify_next.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'identify_next.o' unit.s
cp "$root/"'src/BRQ/ui/inventory_menu.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_menu.o' unit.s
cp "$root/"'src/BRQ/ui/inventory_page.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_page.o' unit.s
cp "$root/"'src/BRQ/ui/inventory_setup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_setup.o' unit.s
cp "$root/"'src/BRQ/ui/inventory_sort.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'inventory_sort.o' unit.s
cp "$root/"'src/BRQ/ui/invert_vitals.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'invert_vitals.o' unit.s
cp "$root/"'src/BRQ/ui/item_browse.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_browse.o' unit.s
cp "$root/"'src/BRQ/ui/item_category.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_category.o' unit.s
cp "$root/"'src/BRQ/ui/item_choice.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_choice.o' unit.s
cp "$root/"'src/BRQ/ui/item_condition.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_condition.o' unit.s
cp "$root/"'src/BRQ/ui/item_condition_cycle.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_condition_cycle.o' unit.s
cp "$root/"'src/BRQ/ui/item_cycle.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_cycle.o' unit.s
cp "$root/"'src/BRQ/ui/item_cycle_start.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_cycle_start.o' unit.s
cp "$root/"'src/BRQ/ui/item_details.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_details.o' unit.s
cp "$root/"'src/BRQ/ui/item_dispatch.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_dispatch.o' unit.s
cp "$root/"'src/BRQ/ui/item_exchange.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_exchange.o' unit.s
cp "$root/"'src/BRQ/ui/item_feedback.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_feedback.o' unit.s
cp "$root/"'src/BRQ/ui/item_flag_queries.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_flag_queries.o' unit.s
cp "$root/"'src/BRQ/ui/item_full_restore.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_full_restore.o' unit.s
cp "$root/"'src/BRQ/ui/item_launch_check.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_launch_check.o' unit.s
cp "$root/"'src/BRQ/ui/item_limit_recovery.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_limit_recovery.o' unit.s
cp "$root/"'src/BRQ/ui/item_overlay.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_overlay.o' unit.s
cp "$root/"'src/BRQ/ui/item_pair_check.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_pair_check.o' unit.s
cp "$root/"'src/BRQ/ui/item_prompts.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_prompts.o' unit.s
cp "$root/"'src/BRQ/ui/item_recovery_roll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_recovery_roll.o' unit.s
cp "$root/"'src/BRQ/ui/item_removal.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_removal.o' unit.s
cp "$root/"'src/BRQ/ui/item_resets.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_resets.o' unit.s
cp "$root/"'src/BRQ/ui/item_results.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_results.o' unit.s
cp "$root/"'src/BRQ/ui/item_selection.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_selection.o' unit.s
cp "$root/"'src/BRQ/ui/item_target_choice.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_target_choice.o' unit.s
cp "$root/"'src/BRQ/ui/item_transform.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_transform.o' unit.s
cp "$root/"'src/BRQ/ui/item_use_mode.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'item_use_mode.o' unit.s
cp "$root/"'src/BRQ/ui/map.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'map.o' unit.s
cp "$root/"'src/BRQ/ui/movie_stats.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'movie_stats.o' unit.s
cp "$root/"'src/BRQ/ui/overlay_text.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'overlay_text.o' unit.s
cp "$root/"'src/BRQ/ui/pair_result.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'pair_result.o' unit.s
cp "$root/"'src/BRQ/ui/prompt_window.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'prompt_window.o' unit.s
cp "$root/"'src/BRQ/ui/random_transform.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'random_transform.o' unit.s
cp "$root/"'src/BRQ/ui/selected_name.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'selected_name.o' unit.s
cp "$root/"'src/BRQ/ui/split_attribute.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'split_attribute.o' unit.s
cp "$root/"'src/BRQ/ui/stat_restore.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'stat_restore.o' unit.s
cp "$root/"'src/BRQ/ui/status_panel.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'status_panel.o' unit.s
cp "$root/"'src/BRQ/ui/timed_prompt.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'timed_prompt.o' unit.s
cp "$root/"'src/BRQ/ui/transform_roll.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'transform_roll.o' unit.s
cp "$root/"'src/BRQ/ui/unequip.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/ui' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'unequip.o' unit.s
cp "$root/"'src/BRQ/unarmed_effect.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'unarmed_effect.o' unit.s
cp "$root/"'src/BRQ/util.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'util.o' unit.s
cp "$root/"'src/BRQ/work_area.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'work_area.o' unit.s
cp "$root/"'src/BRQ/world/actor_contact.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'actor_contact.o' unit.s
cp "$root/"'src/BRQ/world/collision.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'collision.o' unit.s
cp "$root/"'src/BRQ/world/connecting_room.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'connecting_room.o' unit.s
cp "$root/"'src/BRQ/world/contact_slots.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'contact_slots.o' unit.s
cp "$root/"'src/BRQ/world/fixture_sides.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fixture_sides.o' unit.s
cp "$root/"'src/BRQ/world/fixture_sparks.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fixture_sparks.o' unit.s
cp "$root/"'src/BRQ/world/fixture_variants.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fixture_variants.o' unit.s
cp "$root/"'src/BRQ/world/fixtures.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'fixtures.o' unit.s
cp "$root/"'src/BRQ/world/geometry_contact.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'geometry_contact.o' unit.s
cp "$root/"'src/BRQ/world/grid_contact.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'grid_contact.o' unit.s
cp "$root/"'src/BRQ/world/grid_corners.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'grid_corners.o' unit.s
cp "$root/"'src/BRQ/world/junctions.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'junctions.o' unit.s
cp "$root/"'src/BRQ/world/mesh_contact.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'mesh_contact.o' unit.s
cp "$root/"'src/BRQ/world/neighbor_tiles.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'neighbor_tiles.o' unit.s
cp "$root/"'src/BRQ/world/place_room.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'place_room.o' unit.s
cp "$root/"'src/BRQ/world/pulsing_fixture.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'pulsing_fixture.o' unit.s
cp "$root/"'src/BRQ/world/room_chain.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'room_chain.o' unit.s
cp "$root/"'src/BRQ/world/room_filter.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'room_filter.o' unit.s
cp "$root/"'src/BRQ/world/room_fits.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'room_fits.o' unit.s
cp "$root/"'src/BRQ/world/room_marker.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'room_marker.o' unit.s
cp "$root/"'src/BRQ/world/room_setup.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'room_setup.o' unit.s
cp "$root/"'src/BRQ/world/rooms.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'rooms.o' unit.s
cp "$root/"'src/BRQ/world/route.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'route.o' unit.s
cp "$root/"'src/BRQ/world/tile_probe.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/BRQ/world' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'tile_probe.o' unit.s
printf '%s' 'OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)

INCLUDE "link/aaa_syms.ld"

/* Overlay work RAM is owned by C storage definitions in the BRQ units. */

SECTIONS {
    . = 0x06058000;

    .text : {
        main.o(.text)
        initial_sprites.o(.text)
        fixture_init.o(.text)
        load_state.o(.text)
        floor_result.o(.text)
        util.o(.text)
        texture_pack.o(.text)
        floor_setup.o(.text)
        room_setup.o(.text)
        sprite_staging.o(.text)
        game_loop.o(.text)
        input_poll.o(.text)
        input_sync.o(.text)
        frame_setup.o(.text)
        fade.o(.text)
        work_area.o(.text)
        movie_sequence.o(.text)
        movie_dialogs.o(.text)
        movie_stats.o(.text)
        digits.o(.text)
        sequence_callbacks.o(.text)
        script_wait.o(.text)
        script_vm.o(.text)
        update.o(.text)
        drop_effect.o(.text)
        close_overlay.o(.text)
        overlay_text.o(.text)
        sprite_region.o(.text)
        dispatch.o(.text)
        pool.o(.text)
        entity.o(.text)
        random_range.o(.text)
        visibility.o(.text)
        actor.o(.text)
        actor_frame.o(.text)
        linked_sprite.o(.text)
        actor_links.o(.text)
        floor_position.o(.text)
        room_filter.o(.text)
        neighbor_tiles.o(.text)
        tile_probe.o(.text)
        spawn_rooms.o(.text)
        target.o(.text)
        nearest_in_arc.o(.text)
        radius_search.o(.text)
        pursuit.o(.text)
        retreat.o(.text)
        scale_sequence.o(.text)
        actor_script.o(.text)
        state.o(.text)
        spawn.o(.text)
        random_item.o(.text)
        status.o(.text)
        status_tick.o(.text)
        contact_message.o(.text)
        bg_upload.o(.text)
        bg_map.o(.text)
        bg_plane.o(.text)
        item_transfer.o(.text)
        melee.o(.text)
        contact_damage.o(.text)
        level_gain.o(.text)
        experience.o(.text)
        actor_setup.o(.text)
        hit_response.o(.text)
        knockback.o(.text)
        floor_exit.o(.text)
        fade_start.o(.text)
        turn.o(.text)
        erode_sprite.o(.text)
        equipped_effect.o(.text)
        unarmed_effect.o(.text)
        shape_queries.o(.text)
        effects.o(.text)
        wave_fragments.o(.text)
        hit_flare.o(.text)
        ring_emitter.o(.text)
        debris_burst.o(.text)
        debris.o(.text)
        trail_marker.o(.text)
        drifting_fan.o(.text)
        impact_projectile.o(.text)
        flutter.o(.text)
        hit_burst.o(.text)
        ring_shard.o(.text)
        hit_spokes.o(.text)
        burst_charge.o(.text)
        burst_pair.o(.text)
        lift_columns.o(.text)
        lift_effect.o(.text)
        drain_ring.o(.text)
        lift_ring.o(.text)
        rising_mote.o(.text)
        bouncing_pair.o(.text)
        rotate_offset.o(.text)
        room_marker.o(.text)
        ring_effect.o(.text)
        paired_ring.o(.text)
        hit_scatter.o(.text)
        scatter_shards.o(.text)
        rising_flash.o(.text)
        wave_sequence.o(.text)
        radial_spark.o(.text)
        trail_pair.o(.text)
        particle_burst.o(.text)
        fan_ray.o(.text)
        lift_spokes.o(.text)
        status_effects.o(.text)
        flash.o(.text)
        scatter_trail.o(.text)
        expanding_particle.o(.text)
        burst_effects.o(.text)
        status_marker.o(.text)
        wave_trail.o(.text)
        sweeping_effect.o(.text)
        compound_effect.o(.text)
        visible_mesh.o(.text)
        motion.o(.text)
        fixtures.o(.text)
        fixture_sparks.o(.text)
        fixture_variants.o(.text)
        pulsing_fixture.o(.text)
        dialog_sequence.o(.text)
        drifting_mesh.o(.text)
        fixture_sides.o(.text)
        contact_slots.o(.text)
        actor_contact.o(.text)
        geometry_contact.o(.text)
        queued_hits.o(.text)
        collision.o(.text)
        item_contact.o(.text)
        grid_corners.o(.text)
        grid_contact.o(.text)
        mesh_contact.o(.text)
        rooms.o(.text)
        room_chain.o(.text)
        room_fits.o(.text)
        place_room.o(.text)
        connecting_room.o(.text)
        route.o(.text)
        junctions.o(.text)
        lighting.o(.text)
        visible_tiles.o(.text)
        tiles.o(.text)
        text_renderer.o(.text)
        hud.o(.text)
        status_panel.o(.text)
        map.o(.text)
        event_script.o(.text)
        inventory_reset.o(.text)
        inventory_sort.o(.text)
        inventory_page.o(.text)
        item_selection.o(.text)
        attribute_action.o(.text)
        item_pair_check.o(.text)
        brq_item_targets.o(.text)
        item_choice.o(.text)
        inventory_menu.o(.text)
        inventory_setup.o(.text)
        item_overlay.o(.text)
        item_browse.o(.text)
        item_launch_check.o(.text)
        item_category.o(.text)
        item_details.o(.text)
        item_condition.o(.text)
        unequip.o(.text)
        item_prompts.o(.text)
        item_resets.o(.text)
        item_removal.o(.text)
        prompt_window.o(.text)
        item_flag_queries.o(.text)
        item_limit_recovery.o(.text)
        timed_prompt.o(.text)
        item_use_mode.o(.text)
        item_results.o(.text)
        item_activation.o(.text)
        launched_item.o(.text)
        item_exchange.o(.text)
        random_transform.o(.text)
        item_recovery_roll.o(.text)
        transform_roll.o(.text)
        item_gambles.o(.text)
        item_transform.o(.text)
        item_feedback.o(.text)
        item_dispatch.o(.text)
        full_restore.o(.text)
        consume_equipment.o(.text)
        equipment_targets.o(.text)
        level_items.o(.text)
        item_cures.o(.text)
        item_full_restore.o(.text)
        item_cycle_start.o(.text)
        invert_vitals.o(.text)
        item_cycle.o(.text)
        equipment_feedback.o(.text)
        stat_restore.o(.text)
        apply_to_equipment.o(.text)
        item_condition_cycle.o(.text)
        selected_name.o(.text)
        recovery.o(.text)
        item_target_choice.o(.text)
        attribute_apply.o(.text)
        selected_item.o(.text)
        menu_actions.o(.text)
        identify_next.o(.text)
        attribute_target.o(.text)
        pair_result.o(.text)
        attribute_pair.o(.text)
        split_attribute.o(.text)
        equip_attribute.o(.text)
        discard_item.o(.text)
        give_item.o(.text)
        spawn_selection.o(.text)
        launch_item.o(.text)
        thrown_weapon.o(.text)
        object_equipment.o(.text)
        equipment_roll.o(.text)
        item_flags.o(.text)
        thrown_item.o(.text)
        item_hit.o(.text)
        item_updates.o(.text)
        floor_item.o(.text)
        inventory_pickup.o(.text)
        inventory_reserve.o(.text)
        item_roll.o(.text)
        item_key_lookup.o(.text)
        brq_initialize_item.o(.text)
        brq_attribute_keys.o(.text)
        brq_refresh.o(.text)
        brq_weapon_stats.o(.text)
        equipment_read.o(.text)
        brq_equipment.o(.text)
        brq_accessory.o(.text)
        inventory.o(.text)
        vitals.o(.text)
        brq_inventory_tick.o(.text)
        brq_item_timers.o(.text)
        area_items.o(.text)
        brq_warp_targets.o(.text)
        brq_gather.o(.text)
        brq_pulse.o(.text)
        scatter_room.o(.text)
        brq_scatter.o(.text)
        brq_siphon.o(.text)
        brq_alternate.o(.text)
        heal_room.o(.text)
        brq_conversion.o(.text)
        brq_floor_drop.o(.text)
        brq_room_conversion.o(.text)
        mark_inventory.o(.text)
        brq_drain.o(.text)
        brq_area_effects.o(.text)
        brq_spoil.o(.text)
        area_recovery.o(.text)
        brq_warp.o(.text)
        item_hits.o(.text)
        item_use.o(.text)
        duplicate.o(.text)
        traps.o(.text)
        brq_trap_items.o(.text)
        brq_scatter_inventory.o(.text)
        item_trap.o(.text)
        palette.o(.text)
        transfer.o(.text)
        load_player.o(.text)
        backup.o(.text)
        bup_rtc.o(.text)
        save_options.o(.text)
        records.o(.text)
        scl_color.o(.text)
        windows.o(.text)
        dp_bit.o(.text)
        wide_integer.o(.text)
        muldi3.o(.text)
        fp_bit.o(.text)
        mulsi3.o(.text)
        text_alignment.o(.text)
    }

    . = ALIGN(16);

    .data : {
        texture_pack.o(.data)
        work_area.o(.data)
        movie_stats.o(.data)
        script_vm.o(.data)
        dispatch.o(.data)
        actor.o(.data)
        effects.o(.data)
        hit_response.o(.data)
        grid_contact.o(.data)
        hud.o(.data)
        inventory_setup.o(.data)
        event_script.o(.data)
        item_dispatch.o(.data)
        inventory_menu.o(.data)
        item_key_lookup.o(.data)
        spawn_selection.o(.data)
        thrown_item.o(.data)
        brq_item_timers.o(.data)
        area_recovery.o(.data)
        backup.o(.data)
    }

    . = ALIGN(16);

    .bss (NOLOAD) : {
        util.o(.b0)
        movie_sequence.o(.b0)
        linked_sprite.o(.b0)
        spawn_rooms.o(.b0)
        . = ALIGN(8);
        rooms.o(.b0)
        . = ALIGN(16);
        rooms.o(.b1)
        _brq_text_renderer_bss = .;
        text_renderer.o(.bss)
        hud.o(.b0)
        brq_item_timers.o(.b0)
        palette.o(.b0)
        backup.o(.b0)
        save_options.o(.b0)
        dp_bit.o(.bss)
        fp_bit.o(.bss)
        . = ALIGN(16);
        main.o(.b0)
        movie_sequence.o(.b1)
        update.o(.b0)
        . = ALIGN(16);
        update.o(.b1)
        . = . + 4;
        event_script.o(.b0)
        . = ALIGN(16);
        event_script.o(.b1)
        event_script.o(.b2)
        . = ALIGN(16);
        event_script.o(.b3)
        dispatch.o(.b0)
        . = ALIGN(16);
        dispatch.o(.b1)
        dispatch.o(.b2)
        . = ALIGN(16);
        dispatch.o(.b3)
        dispatch.o(.b4)
        . = ALIGN(16);
        dispatch.o(.b5)
        dispatch.o(.cbss)
        . = ALIGN(16);
        collision.o(.b0)
        . = ALIGN(16);
        collision.o(.b1)
        rooms.o(.xbss)
        rooms.o(.b2)
        . = ALIGN(16);
        rooms.o(.b3)
        event_script.o(.b4)
        . = ALIGN(16);
        event_script.o(.b5)
        backup.o(.xbss)
    }
}

/* Interior data references within C-owned BRQ work objects. */
_g_brq_text_start_address = _brq_text_renderer_bss + 4;
_g_brq_object_stats = _g_brq_object_stats_pool - 0x68;
_g_brq_pad_trigger = _g_brq_pads + 2;
_g_brq_overlay_timer = _g_brq_overlay_state + 4;
_g_brq_item_choice = _g_brq_overlay_state + 5;
_g_brq_selected_item_key = _g_brq_overlay_state + 6;
_g_brq_target_item_cursor = _g_brq_overlay_state + 8;
_g_brq_item_cycle_delay = _g_brq_overlay_state + 12;
_g_brq_cancel_button = _g_brq_player_work + 4;
_g_brq_map_button = _g_brq_player_work + 6;
_g_brq_stage_key = _g_brq_player_work + 0x10;
_g_brq_run_count = _g_brq_player_work + 0x1C;
_g_brq_room_choice_flags = _g_brq_player_work + 0x32;
_g_brq_record_data = _g_brq_player_work + 0x3C;
_g_brq_depth_four_route_flags = _g_brq_player_work + 0x1FF;
_g_brq_surface_route_flags = _g_brq_player_work + 0x38C;
_g_brq_surface_route_state = _g_brq_player_work + 0x38F;
_g_brq_load_state = _g_brq_player_work + 0x7A8;
_g_brq_inventory_slots = _g_brq_player_work + 0x7D8;
_g_brq_pickup_slot = _g_brq_player_work + 0xB48;
_g_brq_reserve_slots = _g_brq_player_work + 0xB74;
_g_brq_entities = _g_brq_entity_slots;
_g_brq_text_value_word = _g_brq_text_value + 2;
_g_brq_text_value_byte = _g_brq_text_value + 3;

_g_brq_item_sounds = ABSOLUTE(_g_brq_floor_sounds + 12);
_g_brq_base_recovery = ABSOLUTE(_g_brq_object_types + 24);
_g_brq_hud_digit_base = ABSOLUTE(_g_brq_hud_digit_tiles - 4);
_g_brq_thrown_height_adjust = ABSOLUTE(_g_brq_launch_parameters + 22);
_g_brq_launch_setup_base = ABSOLUTE(_g_brqLaunchSetup - 4);
_g_brq_prompt_responses = ABSOLUTE(_g_brq_prompt_text + 4);
_g_brq_spawn_z_offsets = ABSOLUTE(_g_brq_spawn_offsets + 4);
_g_brq_trap_notice_base = ABSOLUTE(_g_brqTrapNoticeModes - 2);

/* Fixed High-WRAM scratch arenas above overlay BSS */
PROVIDE (_g_brq_texture_scratch = 0x060B0000);
PROVIDE (_g_brq_fixture_arena = 0x060B8000);
PROVIDE (_g_brq_bup_work_buf = 0x060C8000);
PROVIDE (_g_brq_work_area_last = 0x060FBBFF);
' >layout.ld
"$SATURN_LD" -L"$root" -T layout.ld -o linked.coff 'contact_damage.o' 'contact_message.o' 'hit_response.o' 'item_contact.o' 'item_hit.o' 'knockback.o' 'queued_hits.o' 'status.o' 'status_effects.o' 'status_marker.o' 'status_tick.o' 'actor_script.o' 'actor_setup.o' 'dialog_sequence.o' 'dispatch.o' 'floor_position.o' 'motion.o' 'nearest_in_arc.o' 'pool.o' 'pursuit.o' 'radius_search.o' 'retreat.o' 'rotate_offset.o' 'shape_queries.o' 'spawn.o' 'spawn_rooms.o' 'state.o' 'target.o' 'turn.o' 'visibility.o' 'burst_charge.o' 'burst_effects.o' 'burst_pair.o' 'compound_effect.o' 'drop_effect.o' 'effects.o' 'hit_burst.o' 'hit_flare.o' 'hit_scatter.o' 'hit_spokes.o' 'impact_projectile.o' 'lift_effect.o' 'lift_ring.o' 'lift_spokes.o' 'paired_ring.o' 'radial_spark.o' 'ring_effect.o' 'ring_emitter.o' 'ring_shard.o' 'scatter_shards.o' 'scatter_trail.o' 'sweeping_effect.o' 'wave_fragments.o' 'wave_sequence.o' 'wave_trail.o' 'equipment_roll.o' 'item_flags.o' 'item_transfer.o' 'item_trap.o' 'item_updates.o' 'launch_item.o' 'object_equipment.o' 'thrown_item.o' 'thrown_weapon.o' 'bouncing_pair.o' 'debris.o' 'debris_burst.o' 'drain_ring.o' 'drifting_fan.o' 'drifting_mesh.o' 'expanding_particle.o' 'fade_start.o' 'fan_ray.o' 'flash.o' 'flutter.o' 'lift_columns.o' 'particle_burst.o' 'rising_flash.o' 'rising_mote.o' 'scale_sequence.o' 'trail_marker.o' 'trail_pair.o' 'brq_accessory.o' 'brq_alternate.o' 'brq_area_effects.o' 'brq_attribute_keys.o' 'brq_conversion.o' 'brq_drain.o' 'brq_equipment.o' 'brq_floor_drop.o' 'brq_gather.o' 'brq_initialize_item.o' 'brq_inventory_tick.o' 'brq_item_targets.o' 'brq_item_timers.o' 'brq_pulse.o' 'brq_refresh.o' 'brq_room_conversion.o' 'brq_scatter.o' 'brq_scatter_inventory.o' 'brq_siphon.o' 'brq_spoil.o' 'brq_trap_items.o' 'brq_warp.o' 'brq_warp_targets.o' 'brq_weapon_stats.o' 'bup_rtc.o' 'dp_bit.o' 'fp_bit.o' 'muldi3.o' 'mulsi3.o' 'wide_integer.o' 'discard_item.o' 'entity.o' 'equipment_read.o' 'equipped_effect.o' 'event_script.o' 'fade.o' 'floor_result.o' 'floor_setup.o' 'game_loop.o' 'heal_room.o' 'initial_sprites.o' 'input_poll.o' 'input_sync.o' 'inventory.o' 'inventory_pickup.o' 'inventory_reserve.o' 'inventory_reset.o' 'item_key_lookup.o' 'item_roll.o' 'main.o' 'mark_inventory.o' 'movie_dialogs.o' 'movie_sequence.o' 'apply_to_equipment.o' 'area_items.o' 'area_recovery.o' 'consume_equipment.o' 'duplicate.o' 'experience.o' 'floor_exit.o' 'item_activation.o' 'item_cures.o' 'item_gambles.o' 'item_hits.o' 'item_use.o' 'launched_item.o' 'level_gain.o' 'level_items.o' 'melee.o' 'menu_actions.o' 'recovery.o' 'selected_item.o' 'spawn_selection.o' 'traps.o' 'update.o' 'vitals.o' 'random_item.o' 'random_range.o' 'actor.o' 'actor_frame.o' 'actor_links.o' 'bg_map.o' 'bg_plane.o' 'bg_upload.o' 'erode_sprite.o' 'fixture_init.o' 'floor_item.o' 'frame_setup.o' 'lighting.o' 'linked_sprite.o' 'palette.o' 'sprite_region.o' 'sprite_staging.o' 'tiles.o' 'visible_mesh.o' 'visible_tiles.o' 'windows.o' 'backup.o' 'load_player.o' 'load_state.o' 'records.o' 'save_options.o' 'transfer.o' 'scatter_room.o' 'scl_color.o' 'script_vm.o' 'script_wait.o' 'sequence_callbacks.o' 'text_alignment.o' 'text_renderer.o' 'texture_pack.o' 'attribute_action.o' 'attribute_apply.o' 'attribute_pair.o' 'attribute_target.o' 'close_overlay.o' 'digits.o' 'equip_attribute.o' 'equipment_feedback.o' 'equipment_targets.o' 'full_restore.o' 'give_item.o' 'hud.o' 'identify_next.o' 'inventory_menu.o' 'inventory_page.o' 'inventory_setup.o' 'inventory_sort.o' 'invert_vitals.o' 'item_browse.o' 'item_category.o' 'item_choice.o' 'item_condition.o' 'item_condition_cycle.o' 'item_cycle.o' 'item_cycle_start.o' 'item_details.o' 'item_dispatch.o' 'item_exchange.o' 'item_feedback.o' 'item_flag_queries.o' 'item_full_restore.o' 'item_launch_check.o' 'item_limit_recovery.o' 'item_overlay.o' 'item_pair_check.o' 'item_prompts.o' 'item_recovery_roll.o' 'item_removal.o' 'item_resets.o' 'item_results.o' 'item_selection.o' 'item_target_choice.o' 'item_transform.o' 'item_use_mode.o' 'map.o' 'movie_stats.o' 'overlay_text.o' 'pair_result.o' 'prompt_window.o' 'random_transform.o' 'selected_name.o' 'split_attribute.o' 'stat_restore.o' 'status_panel.o' 'timed_prompt.o' 'transform_roll.o' 'unequip.o' 'unarmed_effect.o' 'util.o' 'work_area.o' 'actor_contact.o' 'collision.o' 'connecting_room.o' 'contact_slots.o' 'fixture_sides.o' 'fixture_sparks.o' 'fixture_variants.o' 'fixtures.o' 'geometry_contact.o' 'grid_contact.o' 'grid_corners.o' 'junctions.o' 'mesh_contact.o' 'neighbor_tiles.o' 'place_room.o' 'pulsing_fixture.o' 'room_chain.o' 'room_filter.o' 'room_fits.o' 'room_marker.o' 'room_setup.o' 'rooms.o' 'route.o' 'tile_probe.o' 
coff_to_bin linked.coff linked.bin 101023744
printf '%s\n' '6376e643a57b431739fee95d260df26074ee5171534902038bc4879a75002d57  linked.bin' | sha256sum -c -
mkdir -p "$out/IN_OUT"
cd "$out/IN_OUT"
cp "$root/"'src/SCSP/in_out.c' unit.c
"$SATURN_CPP" '-nostdinc' '-undef' '-D__sh__' '-D__BIG_ENDIAN__' '-D__GNUC__=2' '-D__GNUC_MINOR__=7' '-D__sh2__' '-D__SH2__' -I"$root/"'src/SCSP' -iprefix '' -iwithprefixbefore "$root/"'include' -iwithprefixbefore "$SATURN_SDK0"  unit.c unit.i
"$SATURN_CC1" '-quiet' '-m2' '-O2' 'unit.i' '-o' 'unit.s'
"$SATURN_AS" -o 'in_out.o' unit.s
printf '%s' 'OUTPUT_FORMAT("coff-sh")
OUTPUT_ARCH(sh)

SECTIONS {
    . = 0x25A0B000;
    .data : {
        in_out.o(.data)
    }
}
' >layout.ld
"$SATURN_LD" -L"$root" -T layout.ld -o linked.coff 'in_out.o' 
coff_to_bin linked.coff linked.bin 631287808
printf '%s\n' 'cdb32dd3e6604928bb988d7e7a1f3b6a1432a4a33d032df28cb3b9302c180141  linked.bin' | sha256sum -c -
