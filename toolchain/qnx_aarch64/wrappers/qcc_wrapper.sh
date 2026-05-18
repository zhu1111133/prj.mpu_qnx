#!/bin/bash
if [[ -z "$QNX_HOST" ]]; then
    for d in "$HOME"/.conan2/p/qnx_*/p; do
        [[ -d "$d/host/linux/x86_64/usr/bin" ]] && { QNX_HOST="$d/host/linux/x86_64"; QNX_TARGET="$d/target/qnx"; break; }
    done
fi
export QNX_HOST QNX_TARGET
export QNX_CONFIGURATION="$HOME/.qnx"
# Use ntoaarch64-gcc directly (qcc's license check serializes parallel
# builds via a global lockfile — kills Bazel throughput).  qcc's job is
# normally to apply a spec file that adds -lm/-lc/-lgcc_s on link steps;
# replicate that here for link steps (no -c flag) so consumers don't have
# to declare those system libs explicitly.
is_compile=0
for arg in "$@"; do
    if [[ "$arg" == "-c" ]]; then
        is_compile=1
        break
    fi
done
# QNX BSP-specific include paths.  The QNX SDP installs driver / kernel
# helper headers under usr/include/devs/, usr/include/devs/sys-nto/, etc.
# These are needed only by genuine FreeBSD-style driver sources (the
# `bsp-qnx/.../devs/dwceqos/*` family), which reference <sys/systm.h>,
# <sys/kernel.h>, <sys/mbuf.h>, etc.  Adding the devs/ tree as `-isystem`
# for *every* bsp-qnx compile breaks targets that #include <sys/queue.h>
# (sdmmc/sdiodi) because devs/sys/queue.h is a different (BSD-style)
# version than libc's MISRA-compliant copy.  Limit the -isystem injection
# to compiles whose source path lives under bsp-qnx/src/hardware/devs/.
needs_bsp=0
for arg in "$@"; do
    case "$arg" in
        *bsp-qnx/src/hardware/devs/*) needs_bsp=1; break ;;
    esac
done
QNX_BSP_INCS=()
if (( needs_bsp )); then
    # -isystem (not -idirafter) so devs/sys/errno.h's `#include_next
    # <errno.h>` falls through to libc's <errno.h> in the standard
    # sysroot search order.
    QNX_BSP_INCS=(
        "-isystem" "$QNX_TARGET/usr/include/devs"
        "-isystem" "$QNX_TARGET/usr/include/devs/sys-nto"
        "-isystem" "$QNX_TARGET/usr/include/devs/qnx"
        "-isystem" "$QNX_TARGET/usr/include/devs/qnx-gen"
        "-isystem" "$QNX_TARGET/usr/include/devs/include_aarch64"
        "-isystem" "$QNX_TARGET/usr/include/devs/contrib/ck/include"
    )
fi

# Detect C++ source for compile step.  gcc accepts `.cc/.cpp/.cxx` but
# does not pull in libc++ headers correctly on QNX; the matching
# `ntoaarch64-g++` driver does.
is_cxx_compile=0
if (( is_compile )); then
    for arg in "$@"; do
        case "$arg" in
            *.cc|*.cpp|*.cxx|*.C) is_cxx_compile=1; break ;;
        esac
    done
fi
if (( is_compile )); then
    if (( is_cxx_compile )); then
        exec "$QNX_HOST/usr/bin/ntoaarch64-g++" "--sysroot=$QNX_TARGET" \
            "${QNX_BSP_INCS[@]}" "$@"
    else
        exec "$QNX_HOST/usr/bin/ntoaarch64-gcc" "--sysroot=$QNX_TARGET" \
            "${QNX_BSP_INCS[@]}" "$@"
    fi
fi
# Partial-link (`-r`) and `-nostdlib` invocations build relocatable objects
# without libc — skip the implicit -lm/-lc/-lgcc_s spec libs in that case.
# Bazel passes link flags via `@params-file`, so we need to inspect the file
# content too, not just $@.
is_relocatable=0
for arg in "$@"; do
    case "$arg" in
        -r|-nostdlib|-nostartfiles) is_relocatable=1; break ;;
        @*)
            pf="${arg#@}"
            if [[ -f "$pf" ]] && grep -qE '^(-r|-nostdlib|-nostartfiles)$' "$pf"; then
                is_relocatable=1
                break
            fi
            ;;
    esac
done
if (( is_relocatable )); then
    exec "$QNX_HOST/usr/bin/ntoaarch64-gcc" "--sysroot=$QNX_TARGET" "$@"
fi
# Detect C++ inputs in the link command (either `.cc`/`.cpp`/`.cxx`
# sources or `.o` files compiled from them).  C++ programs need the
# C++ runtime (`-lstdc++ -lc++abi`) for exception unwinding etc.
# QNX's `q++` link driver pulls these in automatically; mirror that
# behavior when the link step involves C++ objects.
is_cxx=0
for arg in "$@"; do
    case "$arg" in
        @*)
            pf="${arg#@}"
            if [[ -f "$pf" ]] && grep -qE '\.(cc|cpp|cxx|C)\b|/_objs/[^/]+/main\.o\b|/_objs/[^/]+/[A-Za-z0-9_]+_test\.o\b' "$pf"; then
                # Heuristic: presence of C++ extensions OR conventional
                # test object names usually indicates C++ link.
                is_cxx=1
            fi
            ;;
        *.cc|*.cpp|*.cxx|*.C) is_cxx=1 ;;
    esac
done
if (( is_cxx )); then
    # C++ link: use g++ so it auto-links libstdc++/libc++ runtime and
    # exception unwinding (`__cxa_*` symbols).  Mirrors `q++` driver.
    exec "$QNX_HOST/usr/bin/ntoaarch64-g++" "--sysroot=$QNX_TARGET" \
        "$@" -lm -lc -lgcc_s
fi
exec "$QNX_HOST/usr/bin/ntoaarch64-gcc" "--sysroot=$QNX_TARGET" \
    "$@" -lm -lc -lgcc_s
