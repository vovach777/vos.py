#!/bin/sh
# Builds vos.pyz and its packages from the sources of their authors.
#
#   programs/build.sh WORK [busybox] [sqlite3] [ffmpeg] [tinycc] [vos]      nothing named: all of them
#
# WORK is a folder for everything: sources, objects, WORK/dist.  Needed: git, curl, tar, xz, bzip2, unzip,
# patch, make, gcc with the headers of the system, CPython 3.12, 3.13 or 3.14 as python3:
# the packages are for the version that builds them.
# PY_TCC=folder: a tinycc of yours, the branch vos, built (make py-tcc); else it is cloned.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
[ $# -gt 0 ] || { sed -n '2,10s/^# \{0,1\}//p' "$0"; exit 2; }
mkdir -p "$1"; WORK=$(cd "$1" && pwd); shift
[ $# -gt 0 ] || set -- busybox sqlite3 ffmpeg tinycc vos
JOBS=${JOBS:-$(nproc 2>/dev/null || echo 2)}
python3 -c 'import sys; sys.exit(sys.version_info[:2] not in ((3, 12), (3, 13), (3, 14)))' || { echo "python3 must be CPython 3.12, 3.13 or 3.14"; exit 1; }

say() { echo "== $*"; }
fetch() {   # url sha256: into WORK/src
    f=$WORK/src/${1##*/}; mkdir -p "$WORK/src"
    [ -f "$f" ] || { say "get $1"; curl -fsSL -o "$f.part" "$1" && mv "$f.part" "$f"; }
    echo "$2  $f" | sha256sum -c --quiet || { echo "$f: not the file it should be"; exit 1; }
}
fresh() { [ ! -d "$1" ] || mv "$1" "$1.old.$(date +%s)"; mkdir -p "$1"; }      # nothing is deleted
materialize() { PYTHONHASHSEED=0 PYTHONPATH="$PY_TCC/lib/py" python3 "$PY_TCC/tools/pymat.py" "$1" -o "$2"; }

if [ -z "${PY_TCC:-}" ]; then
    PY_TCC=$WORK/tinycc
    [ -d "$PY_TCC" ] || git clone -q --depth 1 -b vos https://github.com/vovach777/tinycc "$PY_TCC"
    [ -x "$PY_TCC/py-tcc" ] || { say "tinycc for Python"; (cd "$PY_TCC" && ./configure > /dev/null && make py-tcc > make.log 2>&1); }
fi
PY_TCC=$(cd "$PY_TCC" && pwd); LIBPY_A=$WORK/libpy.a; PYCC=$here/pycc
export PY_TCC LIBPY_A PYCC
python3 "$PY_TCC/tools/pycabi.py" -o "$LIBPY_A"

for p in "$@"; do say "$p"; . "$here/$p/recipe.sh"; done
