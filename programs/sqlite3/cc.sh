#!/bin/bash
D=/home/claude/w/dev; exec $D/py-tcc -w -nostdlib -nostdinc "$@" -I/tmp/sl/inc -I$D/lib/py/libpy/include -I$D/include
