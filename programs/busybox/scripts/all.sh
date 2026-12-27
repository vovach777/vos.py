# every source of the configuration, by the reference build's objects
cd /tmp/bb/src; (cd ../ref; find . -name '*.o' ! -name 'built-in.o' ! -path './scripts/*' | sed 's/\.o$/.c/') > ../files.txt
: > ../err.txt; ok=0
mkdir -p ../obj; for f in $(cat ../files.txt); do [ -f $f ] || continue; o=../obj/$(echo $f | tr / _ | sed 's/^\._//; s/\.c$/.o/'); b=$(basename $f .c)
/tmp/bb/cc.sh -Iinclude -Ilibbb -include include/autoconf.h -D_GNU_SOURCE -DNDEBUG -D_LARGEFILE_SOURCE -D_LARGEFILE64_SOURCE -D_FILE_OFFSET_BITS=64 "-DBB_VER=\"1.36.1\"" "-DKBUILD_BASENAME=\"$b\"" "-DKBUILD_MODNAME=\"$b\"" -c $f -o $o 2>> ../err.txt && ok=$((ok+1)); done
echo "ok $ok of $(wc -l < ../files.txt)"; grep "error:" ../err.txt | sed -E 's/^([^:]*):[0-9]+: /\1 /' | sort | uniq -c | sort -rn | head -${1:-40} | cut -c1-150
