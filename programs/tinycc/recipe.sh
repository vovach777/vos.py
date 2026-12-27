# The compiler made into Python by itself -> WORK/tcc.py.  Sourced by build.sh.
# Inside of vos its headers and its library lie in /usr/lib/tcc.
C=$PY_TCC
"$PYCC" -I"$C" -DTCC_TARGET_PY '-DCONFIG_TCCDIR="/usr/lib/tcc"' -DCONFIG_TCC_STATIC -DCONFIG_TCC_SEMLOCK=0 \
    -DCONFIG_TCC_BACKTRACE=0 "$PY_TCC/tcc.c" "$LIBPY_A" -o "$WORK/tcc.elf"
materialize "$WORK/tcc.elf" "$WORK/tcc.py"
