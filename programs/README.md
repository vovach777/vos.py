# Из чего собраны программы пакетов

Общий путь: `py-tcc` (tinycc, ветка `vos`) собирает исходники в ELF с промежуточным кодом, `tools/pymat.py X.elf -o X.py` делает
модуль Python, `src/build.py` кладёт его байткод в пакет.

Скрипты здесь рабочие, как были: пути `/tmp/...` и `/home/claude/...` в них прописаны прямо, перед запуском их надо заменить.

- `busybox/`: `config` (это `.config`), `busybox.diff` и `musl_regexec.diff` (правки), `port/` (чего не было в библиотеке),
  `shim/` (заголовки), `scripts/`.
- `ffmpeg/`: `configure.txt` (ключи `./configure`), `pycc3.sh` (компилятор для него).
- `sqlite3/`: `shell.c` и `sqlite3.c` амальгамы, `cc.sh`, `inc/` (заголовки).
