#!/bin/sh
# Shared by all package recipes. Run from the top of the qbc source tree.
#   common.sh compiler          print the C++ compiler qbc will be built with
#   common.sh build             build, honouring CXXFLAGS, CPPFLAGS, LDFLAGS
#   common.sh check             run the regression tests
#   common.sh install DESTDIR   copy the files to be packaged into DESTDIR
set -eu

# qbc and the programs it generates need -std=c++26 and <format> (GCC 14+).
find_cxx() {
    for c in ${QBC_CXX:-c++ g++-16 g++-15 g++-14 g++}; do
        command -v "$c" >/dev/null 2>&1 || continue
        if printf '#include <format>\nstatic_assert(__cpp_lib_format);\n' |
           "$c" -std=c++26 -fsyntax-only -x c++ - >/dev/null 2>&1
        then
            echo "$c"; return
        fi
    done
    echo "qbc: no C++ compiler with -std=c++26 and <format> (GCC 14 or newer)" >&2
    exit 1
}

case "${1:-}" in
compiler)
    find_cxx
    ;;
build)
    cxx=$(find_cxx)
    # The Makefile assigns these variables itself, so distribution flags must
    # go on the command line. CPPFLAGS carries -std and -D options that the
    # build needs, so the distribution's CPPFLAGS travel in CXXFLAGS instead.
    flags="${CPPFLAGS:-} ${CXXFLAGS:--O2} -ffunction-sections"
    ldflags="${LDFLAGS:-} -fopenmp -Wl,--gc-sections"
    case "$cxx" in g++-*) cc=gcc-${cxx#g++-} ;; *) cc=gcc ;; esac
    unset CPPFLAGS CXXFLAGS CFLAGS LDFLAGS
    make ${MAKEFLAGS_EXTRA:-} qbc CXX="$cxx" CPP="$cxx" CC="$cc" \
        DEFAULT_CXX="$cxx" CXXFLAGS="$flags" CFLAGS="$flags" LDFLAGS="$ldflags"
    ;;
check)
    CXX=$(find_cxx) python3 tests/qbc-regressions.py ./qbc
    ;;
install)
    dest=${2:?usage: common.sh install DESTDIR}
    install -Dm755 qbc              "$dest/usr/bin/qbc"
    install -Dm644 packaging/qbc.1  "$dest/usr/share/man/man1/qbc.1"
    install -Dm644 README.md        "$dest/usr/share/doc/qbc/README.md"
    for f in doc/*.txt; do
        install -Dm644 "$f" "$dest/usr/share/doc/qbc/$f"
    done
    ;;
*)
    echo "usage: $0 compiler|build|check|install DESTDIR" >&2
    exit 2
    ;;
esac
