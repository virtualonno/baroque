#!/bin/sh
# Standalone Sega Saturn verification build. Run from the source root.
# Supply absolute paths to tools in tools.tsv and SATURN_SDK0..N for @sdk roots.
set -eu

IS_WINDOWS=0
case "$(uname -s 2>/dev/null || echo unknown)" in
    MINGW*|MSYS*|CYGWIN*) IS_WINDOWS=1 ;;
    *) [ "${OS:-}" = "Windows_NT" ] && IS_WINDOWS=1 ;;
esac

host_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -w "$1"
    else
        printf '%s\n' "$1"
    fi
}

# Resolve a directory to its physical absolute path with CDPATH suppressed so
# build, tool, header, and kit-library paths survive per-unit and link cwd changes.
resolve_physical_dir() (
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

tool_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -m "$1"
    else
        printf '%s\n' "$1"
    fi
}

ensure_host_tool() {
    _ht_src="$1" _ht_base="$2"
    _ht_exe="$_ht_base"
    [ "$IS_WINDOWS" = "1" ] && _ht_exe="${_ht_base}.exe"
    _ht_stamp="${_ht_exe}.sha256"
    _ht_sha=$(file_sha256 "$_ht_src")
    if [ -x "$_ht_exe" ] && [ -f "$_ht_stamp" ] && [ "$(cat "$_ht_stamp")" = "$_ht_sha" ]; then
        printf '%s\n' "$_ht_exe"
        return 0
    fi
    mkdir -p "$(dirname "$_ht_exe")"
    _ht_tsrc=$(tool_path "$_ht_src")
    _ht_tmp="${_ht_exe}.tmp$$"
    [ "$IS_WINDOWS" = "1" ] && _ht_tmp="${_ht_base}.tmp$$.exe"
    _ht_ttmp=$(tool_path "$_ht_tmp")
    _ht_ok=0
    _ht_pflag=""
    [ "$IS_WINDOWS" != "1" ] && _ht_pflag="-pthread"
    if [ -n "${HOST_CC:-}" ]; then
        # shellcheck disable=SC2086
        case "$HOST_CC" in
            *cl|*cl.exe|*CL|*CL.EXE)
                _ht_cdir="$(dirname "$_ht_exe")/cl.$$"
                mkdir -p "$_ht_cdir"
                (cd "$_ht_cdir" && $HOST_CC /nologo /O2 "/Fe:${_ht_ttmp}" "$_ht_tsrc" >&2) && _ht_ok=1
                rm -rf "$_ht_cdir"
                ;;
            *)
                _ht_hm=$($HOST_CC -dumpmachine 2>/dev/null || true)
                case "$_ht_hm" in *mingw*|*windows*) _ht_hp="" ;; *) _ht_hp="-pthread" ;; esac
                $HOST_CC -std=c99 -O2 -Wall -Wextra $_ht_hp "$_ht_tsrc" -o "$_ht_ttmp" >&2 && _ht_ok=1
                ;;
        esac
    else
        # On Windows prefer a native compiler (MinGW/Clang/Zig/cl) over
        # Cygwin/MSYS so the helper uses CreateProcess rather than emulated fork.
        for _ht_cand in cc gcc clang; do
            if command -v "$_ht_cand" >/dev/null 2>&1; then
                if [ "$IS_WINDOWS" = "1" ]; then
                    case "$("$_ht_cand" -dumpmachine 2>/dev/null || true)" in *cygwin*|*msys*) continue ;; esac
                fi
                if "$_ht_cand" -std=c99 -O2 -Wall -Wextra $_ht_pflag "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                    _ht_ok=1
                    break
                fi
            fi
        done
        if [ "$_ht_ok" = "0" ] && command -v zig >/dev/null 2>&1; then
            if zig cc -std=c99 -O2 -Wall -Wextra $_ht_pflag "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                _ht_ok=1
            fi
        fi
        if [ "$_ht_ok" = "0" ] && command -v cl >/dev/null 2>&1; then
            _ht_cdir="$(dirname "$_ht_exe")/cl.$$"
            mkdir -p "$_ht_cdir"
            if (cd "$_ht_cdir" && cl /nologo /O2 "/Fe:${_ht_ttmp}" "$_ht_tsrc" >&2); then
                _ht_ok=1
            fi
            rm -rf "$_ht_cdir"
        fi
        if [ "$_ht_ok" = "0" ] && [ "$IS_WINDOWS" = "1" ]; then
            for _ht_cand in cc gcc; do
                if command -v "$_ht_cand" >/dev/null 2>&1; then
                    if "$_ht_cand" -std=c99 -O2 -Wall -Wextra -pthread "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                        _ht_ok=1
                        break
                    fi
                fi
            done
        fi
    fi
    if [ "$_ht_ok" != "1" ] || [ ! -f "$_ht_tmp" ]; then
        rm -f "$_ht_tmp"
        echo "error: failed to compile $_ht_src (set HOST_CC to a C99 compiler such as cc, gcc, clang, 'zig cc', or cl)" >&2
        return 1
    fi
    mv "$_ht_tmp" "$_ht_exe"
    printf '%s\n' "$_ht_sha" > "$_ht_stamp"
    printf '%s\n' "$_ht_exe"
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

run_parallel_jobs() {
    _rp_max="$1" _rp_list="$2" _rp_fn="$3"
    case "$_rp_max" in
        ''|*[!0-9]*) _rp_max=1 ;;
    esac
    [ "$_rp_max" -ge 1 ] || _rp_max=1
    if [ "$_rp_max" -eq 1 ]; then
        while IFS= read -r _rp_item; do
            [ -n "$_rp_item" ] || continue
            "$_rp_fn" "$_rp_item" || return $?
        done < "$_rp_list"
        return 0
    fi
    _rp_pids="" _rp_count=0 _rp_fail=0
    while IFS= read -r _rp_item; do
        [ -n "$_rp_item" ] || continue
        ( "$_rp_fn" "$_rp_item" ) &
        _rp_pids="${_rp_pids:+$_rp_pids }$!"
        _rp_count=$((_rp_count + 1))
        if [ "$_rp_count" -ge "$_rp_max" ]; then
            _rp_head="${_rp_pids%% *}"
            if [ "$_rp_head" = "$_rp_pids" ]; then
                _rp_pids=""
            else
                _rp_pids="${_rp_pids#* }"
            fi
            _rp_count=$((_rp_count - 1))
            wait "$_rp_head" || _rp_fail=1
            if [ "$_rp_fail" != "0" ]; then
                for _rp_rest in $_rp_pids; do wait "$_rp_rest" || true; done
                return 1
            fi
        fi
    done < "$_rp_list"
    for _rp_rest in $_rp_pids; do
        wait "$_rp_rest" || _rp_fail=1
    done
    [ "$_rp_fail" = "0" ]
}

usage() {
    cat <<'EOF'
Usage: sh build.sh [--build-dir DIR] [-j|--jobs N] [--report DIR] [PROGRAM...]
Required environment variables (absolute paths; see tools.tsv and headers.sha256):
  SATURN_CPP, SATURN_CC1, SATURN_AS, SATURN_LD, SATURN_CC1_95Q3, SATURN_SDK0
Build native Cygnus SH-2 96Q3 tools from upstream SOA-960904.src.tar.gz:
  sh config/baroque/tools/build-sh-96q3.sh <SOA-960904.src.tar.gz|src-dir>
Optional environment variables:
  SATURN_OUT   output directory (default: ./build; overridden by --build-dir)
  HOST_CC      C99 compiler for build_tool.c (default: auto-detect)
  JOBS         parallel compile jobs (default: CPU count)
EOF
}

BUILD_DIR="${SATURN_OUT:-}"
REPORT_DIR=""
WANT_PROGS=""
while [ $# -gt 0 ]; do
    case "$1" in
        -h|--help) usage; exit 0 ;;
        --build-dir) [ $# -ge 2 ] || { echo "error: --build-dir requires a value" >&2; exit 2; }; BUILD_DIR="$2"; shift 2 ;;
        --build-dir=*) BUILD_DIR="${1#*=}"; shift ;;
        -j|--jobs) [ $# -ge 2 ] || { echo "error: $1 requires a value" >&2; exit 2; }; JOBS="$2"; shift 2 ;;
        --jobs=*) JOBS="${1#*=}"; shift ;;
        -j*) JOBS="${1#-j}"; shift ;;
        --report) [ $# -ge 2 ] || { echo "error: --report requires a value" >&2; exit 2; }; REPORT_DIR="$2"; shift 2 ;;
        --report=*) REPORT_DIR="${1#*=}"; shift ;;
        --) shift; while [ $# -gt 0 ]; do WANT_PROGS="${WANT_PROGS:+$WANT_PROGS }$1"; shift; done ;;
        -*) echo "error: unknown option: $1" >&2; exit 2 ;;
        *) WANT_PROGS="${WANT_PROGS:+$WANT_PROGS }$1"; shift ;;
    esac
done

root=$(resolve_physical_dir .)
CONFIG_DIR="$root/"'config/baroque'
out="${BUILD_DIR:-$root/build}"
mkdir -p "$out"
out=$(resolve_physical_dir "$out")
JOBS=$(detect_jobs)
TAB=$(printf '\t')
CR=$(printf '\r')
ORIG_IFS="$IFS"
HOST_TOOL=$(ensure_host_tool "$CONFIG_DIR/build_tool.c" "$out/host/build_tool")
[ -n "${SATURN_CPP:-}" ] || SATURN_CPP=$(command -v cpp-sh-96q3 2>/dev/null || true)
[ -n "${SATURN_CC1:-}" ] || SATURN_CC1=$(command -v cc1-sh-96q3 2>/dev/null || true)
[ -n "${SATURN_AS:-}" ] || SATURN_AS=$(command -v as-sh-96q3 2>/dev/null || true)
[ -n "${SATURN_LD:-}" ] || SATURN_LD=$(command -v ld-sh-96q3 2>/dev/null || true)

append_quoted() {
    case "$2" in
        *"'"*) _aq=$(printf '%s' "$2" | sed "s/'/'\\\\''/g") ;;
        *) _aq="$2" ;;
    esac
    eval "$1=\"\${$1:+\${$1} }'\$_aq'\""
}

run_cpp() {
    _rc_in="$1" _rc_out="$2" _rc_args="$3" _rc_incs="$4"
    _rc_iargs=""
    if [ "$_rc_args" = "-" ]; then _rc_args=""; fi
    if [ "$_rc_incs" != "-" ]; then
        eval "set -- $_rc_incs"
        _rc_st=0
        for _rc_d in "$@"; do
            case "$_rc_d" in
                @sdk*)
                    _rc_n="${_rc_d#@sdk}"
                    eval "_rc_p=\"\${SATURN_SDK${_rc_n}:-}\""
                    if [ -z "$_rc_p" ]; then echo "error: SATURN_SDK${_rc_n} is not set" >&2; return 1; fi
                    ;;
                .) _rc_p="$root" ;;
                *) _rc_p="$root/$_rc_d" ;;
            esac
            if [ "$_rc_st" -eq 0 ]; then
                append_quoted _rc_iargs "-I$_rc_p"
                _rc_st=1
            else
                if [ "$_rc_st" -eq 1 ]; then _rc_iargs="$_rc_iargs -iprefix ''"; _rc_st=2; fi
                _rc_iargs="$_rc_iargs -iwithprefixbefore"
                append_quoted _rc_iargs "$_rc_p"
            fi
        done
    fi
    eval "set -- $_rc_args $_rc_iargs"
    "${SATURN_CPP:?set SATURN_CPP}" "$@" "$_rc_in" "$_rc_out"
}

compile_unit() (
    set -f; IFS="$TAB"; set -- $1; set +f; IFS="$ORIG_IFS"
    _u_idx="$1" _u_src="$2" _u_obj="$3" _u_kind="$4" _u_cpp="$5" _u_incs="$6" _u_cc="$7" _u_cc1="$8" _u_zpf="${9%"$CR"}"
    _u_dir="$pdir/u_${_u_idx}"
    rm -rf "$_u_dir"
    mkdir -p "$_u_dir"
    cd "$_u_dir"
    case "$_u_kind" in
        s) cp "$root/$_u_src" unit.s ;;
        S) cp "$root/$_u_src" unit.S; run_cpp unit.S unit.s "$_u_cpp" "$_u_incs" ;;
        c)
            cp "$root/$_u_src" unit.c
            run_cpp unit.c unit.i "$_u_cpp" "$_u_incs"
            eval "_u_cc_bin=\"\${${_u_cc}:-}\""
            if [ -z "$_u_cc_bin" ]; then echo "error: ${_u_cc} is not set" >&2; exit 1; fi
            eval "set -- $_u_cc1"
            "$_u_cc_bin" "$@"
            if [ "$_u_zpf" = "1" ]; then "$HOST_TOOL" zero-pool-fill unit.s; fi
            ;;
        *) echo "error: unknown unit kind $_u_kind" >&2; exit 1 ;;
    esac
    if "${SATURN_AS:?set SATURN_AS}" -o "$_u_obj" unit.s 2>/dev/null; then
        mv "$_u_obj" "$pdir/$_u_obj"
        exit 0
    fi
    "$HOST_TOOL" split-asm unit.s "$_u_obj" .
    _a_n=$(cat unit.pcount)
    _a_n="${_a_n%"$CR"}"
    if [ "$_a_n" -le 1 ]; then
        "$SATURN_AS" -o "$_u_obj" unit.s
        mv "$_u_obj" "$pdir/$_u_obj"
        exit 0
    fi
    "$SATURN_AS" -o "$_u_obj" unit.p1.s
    mv "$_u_obj" "$pdir/$_u_obj"
    : > extra.list
    _a_i=2
    while [ "$_a_i" -le "$_a_n" ]; do
        _a_part="${_u_obj%.o}__s${_a_i}.o"
        "$SATURN_AS" -o "$_a_part" "unit.p${_a_i}.s"
        mv "$_a_part" "$pdir/$_a_part"
        printf '%s\n' "$_a_part" >> extra.list
        _a_i=$((_a_i + 1))
    done
)

want_program() {
    [ -n "$WANT_PROGS" ] || return 0
    for _wp in $WANT_PROGS; do if [ "$_wp" = "$1" ]; then return 0; fi; done
    return 1
}

PROGS_TSV="$CONFIG_DIR/link/programs.tsv"
if [ -n "$WANT_PROGS" ]; then
    for _wp in $WANT_PROGS; do
        _wf=0 _fh=1
        while IFS="$TAB" read -r _cp _cr; do
            if [ "$_fh" -eq 1 ]; then _fh=0; continue; fi
            if [ "$_cp" = "$_wp" ]; then _wf=1; fi
        done < "$PROGS_TSV"
        if [ "$_wf" -ne 1 ]; then echo "error: unknown program: $_wp" >&2; exit 2; fi
    done
fi

VERIFIED=0 _fh=1
while IFS="$TAB" read -r _p_prog _p_load _p_ldflags _p_sha; do
    if [ "$_fh" -eq 1 ]; then _fh=0; continue; fi
    [ -n "$_p_prog" ] || continue
    _p_sha="${_p_sha%"$CR"}"
    want_program "$_p_prog" || continue
    printf '==> %s\n' "$_p_prog"
    pdir="$out/$_p_prog"
    mkdir -p "$pdir"
    rm -f "$pdir/split.map" "$pdir/linked.coff" "$pdir/linked.bin"
    sed '1d' "$CONFIG_DIR/link/${_p_prog}.units.tsv" > "$pdir/units.list"
    run_parallel_jobs "$JOBS" "$pdir/units.list" compile_unit
    (
        cd "$pdir"
        cp "$CONFIG_DIR/link/${_p_prog}.ld" layout.ld
        _objs="" _extra=""
        while IFS="$TAB" read -r _m_idx _m_src _m_obj _m_rest; do
            [ -n "$_m_idx" ] || continue
            append_quoted _objs "$_m_obj"
            if [ -f "u_${_m_idx}/extra.list" ]; then
                while IFS= read -r _m_part; do
                    _m_part="${_m_part%"$CR"}"
                    [ -n "$_m_part" ] || continue
                    append_quoted _extra "$_m_part"
                done < "u_${_m_idx}/extra.list"
            fi
            if [ -f "u_${_m_idx}/unit.pmap" ]; then cat "u_${_m_idx}/unit.pmap" >> split.map; fi
        done < "$pdir/units.list"
        if [ -f split.map ]; then "$HOST_TOOL" rewrite-split-ld split.map layout.ld; fi
        _ld_args="$_objs"
        if [ -n "$_extra" ]; then _ld_args="$_ld_args $_extra"; fi
        if [ "$_p_ldflags" != "-" ]; then _ld_args="$_ld_args $_p_ldflags"; fi
        eval "set -- $_ld_args"
        "${SATURN_LD:?set SATURN_LD}" -L"$root" -T layout.ld -o linked.coff "$@"
        "$HOST_TOOL" coff-to-bin linked.coff linked.bin "$_p_load"
        "$HOST_TOOL" verify-sha256 "$_p_sha" linked.bin
    )
    VERIFIED=$((VERIFIED + 1))
done < "$PROGS_TSV"

if [ "$VERIFIED" -eq 0 ]; then
    echo "error: no matching program selected ($WANT_PROGS)" >&2
    exit 1
fi
printf 'Verified %d executable(s) cleanly.\n' "$VERIFIED"

if [ -n "$REPORT_DIR" ]; then
    if [ "$VERIFIED" -eq 5 ]; then
        for _repstem in 'BRIGHT.BIN'; do
            _rep="$CONFIG_DIR/reports/${_repstem}.json"
            if [ -f "$_rep" ]; then
                mkdir -p "$REPORT_DIR"
                cp "$_rep" "$REPORT_DIR/${_repstem}.json"
                echo "  committed report: $REPORT_DIR/${_repstem}.json"
            fi
        done
    else
        echo "  committed reports not copied: only $VERIFIED of 5 executables verified"
    fi
fi
