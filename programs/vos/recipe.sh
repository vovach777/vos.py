# vos.pyz, the packages and their texts -> WORK/dist.  Sourced by build.sh.
python3 "$here/../src/build.py" "$PY_TCC" "$WORK/dist" busybox="$WORK/busybox.py" sqlite3="$WORK/sqlite3.py" \
    ffmpeg="$WORK/ffmpeg.py" tcc="$WORK/tcc.py" libpy.a="$LIBPY_A"
python3 "$here/../src/mktext.py" "$WORK/dist" "$WORK/dist/text"
