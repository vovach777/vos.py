#!/bin/bash
# gcc-like face of py-tcc for BusyBox' Kbuild
: ${BBW:=-w}
D=/home/claude/w/dev; a=(); dep=
for x in "$@"; do case $x in
  -Wp,-MD,*) dep=${x#-Wp,-MD,};; -W*|-f*|-O*|-g*|-m*|-pipe|-static|-Os|--param*|-lm|-lc|-lcrypt|-lresolv|-lrt|-falign*) ;;
  *) a+=("$x");; esac; done
[ -n "$dep" ] && echo "x: " > "$dep"
exec $D/py-tcc $BBW -std=c11 -U__STDC_NO_ATOMICS__ -U__STDC_NO_THREADS__ -nostdlib -nostdinc -I/tmp/bb/shim -include /tmp/bb/shim/pre.h -I$D/lib/py/libpy/include -I$D/include "${a[@]}"
