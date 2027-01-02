#!/bin/sh
# Builds distribution packages from this checkout into dist/.
#   packaging/build.sh tarball|deb|rpm|arch
set -eu
top=$(cd "$(dirname "$0")/.." && pwd)
cd "$top"
version=$(sed -n 's/^VERSION=//p' Makefile)
name=qbc-$version
dist=$top/dist
mkdir -p "$dist"
echo '*' > "$dist/.gitignore"

make_tarball() {
    if [ ! -f lib/zopfli/src/zopfli/deflate.c ] || [ ! -f TinyDeflate/gunzip.hh ]; then
        echo "Submodules missing: git submodule update --init --recursive" >&2
        exit 1
    fi
    list=$(mktemp)
    # Separate commands, so that a git failure stops the script.
    git ls-files > "$list"
    git ls-files --others --exclude-standard packaging >> "$list"
    for sub in $(git config -f .gitmodules --get-regexp '\.path$' | cut -d' ' -f2); do
        git -C "$sub" ls-files > "$list.sub"
        sed "s,^,$sub/," "$list.sub" >> "$list"
        # Drop the entry for the submodule itself.
        grep -v -x -F "$sub" "$list" > "$list.sub"
        cp "$list.sub" "$list"
    done
    grep -v -e '^testcases/gorilla\.bas$' -e '^testcases/nibbles\.bas$' "$list" |
        LC_ALL=C sort -u > "$list.sub"
    mv "$list.sub" "$list"
    # One timestamp for every file, so that make does not regenerate lexer.cc.
    tar -cf - --transform "s,^,$name/,S" --owner=0 --group=0 --numeric-owner \
        --mtime="@$(git log -1 --format=%ct)" --no-recursion -T "$list" |
        gzip -9n > "$dist/$name.tar.gz"
    rm -f "$list" "$list.sub"
    echo "Wrote $dist/$name.tar.gz"
}

work=
cleanup() { [ -z "$work" ] || rm -rf "$work"; }
trap cleanup EXIT

unpack() {
    make_tarball
    work=$(mktemp -d)
    tar -xzf "$dist/$name.tar.gz" -C "$work"
}

case "${1:-}" in
tarball)
    make_tarball
    ;;
deb)
    unpack
    cp "$dist/$name.tar.gz" "$work/qbc_$version.orig.tar.gz"
    cp -r packaging/debian "$work/$name/debian"
    mkdir -p "$work/$name/debian/source"
    echo '3.0 (quilt)' > "$work/$name/debian/source/format"
    cat > "$work/$name/debian/changelog" <<END
qbc ($version-1) unstable; urgency=medium

  * Package built from commit $(git rev-parse --short HEAD).

 -- Joel Yliluoma <joel.yliluoma@iki.fi>  $(git log -1 --format=%cD)
END
    # -d: a versioned compiler such as g++-14 does not satisfy "g++ (>= 14)";
    # common.sh checks the compiler itself.
    (cd "$work/$name" && dpkg-buildpackage -us -uc ${DEB_BUILD_FLAGS:-})
    find "$work" -maxdepth 1 -type f -exec cp {} "$dist/" \;
    ;;
rpm)
    make_tarball
    work=$(mktemp -d)
    rpmbuild -ba --define "_topdir $work" --define "_sourcedir $dist" \
        --define "qbc_version $version" ${RPMBUILD_FLAGS:-} packaging/rpm/qbc.spec
    find "$work/RPMS" "$work/SRPMS" -name '*.rpm' -exec cp {} "$dist/" \;
    ;;
arch)
    make_tarball
    work=$(mktemp -d)
    sed "s/^pkgver=.*/pkgver=$version/" packaging/arch/PKGBUILD > "$work/PKGBUILD"
    cp "$dist/$name.tar.gz" "$work/"
    (cd "$work" && PKGDEST="$dist" makepkg -f ${MAKEPKG_FLAGS:-})
    ;;
*)
    echo "usage: $0 tarball|deb|rpm|arch" >&2
    exit 2
    ;;
esac
