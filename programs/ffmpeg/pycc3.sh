#!/bin/bash
# py-tcc as a cross cc for ./configure and make; nothing but LibPy
D=/home/claude/w/dev; a=(); link=1; for x in "$@"; do case "$x" in -c|-E|-S) link=0; a+=("$x");; -lm|-lpthread|-ldl|-O*|-g|-march*|-std=*|-pipe) ;; *) a+=("$x");; esac; done
[ $link = 1 ] && a+=(/tmp/libpy3.a)
exec /tmp/ff/py-tcc3 -w -nostdlib -nostdinc "-D_Pragma(x)=" "-Dav_always_inline=__attribute__((always_inline)) inline" "${a[@]}" -I$D/lib/py/libpy/include -I$D/include
