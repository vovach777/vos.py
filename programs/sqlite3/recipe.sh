# SQLite 3.52.0 and its shell -> WORK/sqlite3.py.  Sourced by build.sh.
fetch https://sqlite.org/2026/sqlite-amalgamation-3520000.zip 45d0fea15971dd1300e5b509f48ca134621e10d9297713b64618fbca21b325fa
B=$WORK/sqlite3; fresh "$B"
unzip -q "$WORK/src/sqlite-amalgamation-3520000.zip" -d "$B"
S=$B/sqlite-amalgamation-3520000
for n in sqlite3 shell; do
    "$PYCC" -I"$S" -DSQLITE_THREADSAFE=0 -DSQLITE_OMIT_LOAD_EXTENSION -c "$S/$n.c" -o "$B/$n.o"
done
"$PY_TCC/py-tcc" -w -nostdlib "$B/shell.o" "$B/sqlite3.o" "$LIBPY_A" -o "$B/sqlite3.elf"
materialize "$B/sqlite3.elf" "$WORK/sqlite3.py"
