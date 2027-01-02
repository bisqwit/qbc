# Building qbc packages

Run on the distribution you are packaging for, from a git checkout with
submodules (`git submodule update --init --recursive`). Results go to `dist/`.

| Command | Produces | Needs |
|---|---|---|
| `packaging/build.sh deb` | `.deb`, `.dsc` and source tarballs | `dpkg-dev debhelper make re2c python3 g++` (or `g++-14`) |
| `packaging/build.sh rpm` | `.rpm`, `.src.rpm` | `rpm-build gcc-c++ make re2c python3` |
| `packaging/build.sh arch` | `.pkg.tar.zst` | `base-devel re2c python` |
| `packaging/build.sh tarball` | `qbc-VERSION.tar.gz` with submodules | `git` |

Notes:

- GCC 14 or newer is required, both to build qbc and on the machine that runs it.
  On Ubuntu 24.04, install `g++-14`; the package then depends on it.
- The tarball leaves out `gorilla.bas` and `nibbles.bas`, which carry a
  Microsoft copyright notice.
- Uncommitted changes to tracked files are included in the tarball.
- The version number comes from `Makefile`.
