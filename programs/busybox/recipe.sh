# BusyBox 1.36.1 -> WORK/busybox.py.  Sourced by build.sh.
fetch https://busybox.net/downloads/busybox-1.36.1.tar.bz2 b8cc24c9574d809e7279c3be349795c5d5ceb6fdf19ca709f80cde50e47de314
fetch https://musl.libc.org/releases/musl-1.2.6.tar.gz d585fd3b613c66151fc3249e8ed44f77020cb5e6c1e635a616d3f9f82460512a
B=$WORK/busybox; fresh "$B"
tar xf "$WORK/src/busybox-1.36.1.tar.bz2" -C "$B"; tar xf "$WORK/src/musl-1.2.6.tar.gz" -C "$B"
S=$B/busybox-1.36.1; M=$B/musl-1.2.6; O=$B/obj; mkdir "$O"
patch -s -p1 -d "$S" < "$here/busybox/busybox.diff"
patch -s -p1 -d "$M" < "$here/busybox/musl.diff"
cp "$here/busybox/config" "$S/.config"

# An ordinary build first: it makes the generated headers, and its objects are the list of what to compile.
# Its ./busybox is what ours is compared with.
(cd "$S" && yes '' | make oldconfig > "$B/make.log" 2>&1; make -j"$JOBS" SKIP_STRIP=y busybox_unstripped >> "$B/make.log" 2>&1) \
    || { tail -n 20 "$B/make.log"; exit 1; }

cc_bb() { "$PYCC" -std=c11 -U__STDC_NO_ATOMICS__ -U__STDC_NO_THREADS__ -I"$here/busybox/shim" \
    -include "$here/busybox/shim/pre.h" -D_GNU_SOURCE "$@"; }
src_bb() {  # file object [flags]
    f=$1; o=$2; n=$(basename "$f" .c); shift 2
    (cd "$S" && cc_bb "$@" -Iinclude -Ilibbb -include include/autoconf.h -DNDEBUG -D_LARGEFILE_SOURCE \
        -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64 '-DBB_VER="1.36.1"' "-DKBUILD_BASENAME=\"$n\"" \
        "-DKBUILD_MODNAME=\"$n\"" -c "$f" -o "$O/$o")
}
(cd "$S" && find . -name '*.o' ! -name built-in.o ! -path './scripts/*' | sed 's/\.o$/.c/' | sort) > "$B/files.txt"
while read -r f; do
    case $f in
        ./libbb/appletlib.c) continue;;             # below
        ./libbb/herror_msg.c|./libbb/inet_common.c|./libbb/xconnect.c|./libbb/login.c|./libbb/speed_table.c)
            continue;;                              # the network and terminals: LibPy has none, nobody here calls them
    esac
    [ ! -f "$S/$f" ] || src_bb "$f" "$(echo "$f" | sed 's,^\./,,; s,/,_,g; s,\.c$,.o,')"
done < "$B/files.txt"
src_bb ./libbb/appletlib.c appletlib.o -Dmain=bb_main        # port.c has the main: it puts environ in its place
for f in "$here"/busybox/port/*.c "$M"/src/regex/reg*.c "$M"/src/regex/tre-mem.c "$M"/src/regex/glob.c; do
    [ -f "$f" ] || continue
    cc_bb -Dhidden= -I"$M/src/regex" -c "$f" -o "$O/port_$(basename "$f" .c).o"
done
"$PY_TCC/py-tcc" -ar rcs "$B/all.a" "$O"/*.o
"$PY_TCC/py-tcc" -w -nostdlib "$O/appletlib.o" "$O/port_port.o" "$B/all.a" "$LIBPY_A" -o "$B/busybox.elf"
materialize "$B/busybox.elf" "$WORK/busybox.py"
