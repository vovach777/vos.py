# Как собрать всё с нуля

    programs/build.sh ПАПКА

Скрипт сам скачает tinycc и исходники с сайтов авторов (с проверкой sha256), наложит правки, соберёт программы и положит в
`ПАПКА/dist` готовые `vos.pyz`, пакеты и их тексты. На двух ядрах это 7–8 минут, почти всё ffmpeg и sqlite.

Нужны: Linux, `git curl tar xz bzip2 unzip patch make gcc`, `python3` версии 3.12, 3.13 или 3.14.
Пакеты получаются для той версии, которая собирала.

По частям: `programs/build.sh ПАПКА sqlite3 vos`, имена `busybox sqlite3 ffmpeg tinycc vos`. Повторный запуск ничего не
удаляет: старая папка программы получает имя `*.old.ВРЕМЯ`.
Свой tinycc вместо скачанного: `PY_TCC=/путь/tinycc programs/build.sh ПАПКА` (ветка `vos`, после `./configure && make py-tcc`).

## Путь программы

    X.c → py-tcc → ELF с промежуточным кодом → pymat.py → X.py → build.py → байткод в пакете

`pycc` это компилятор для этого пути: `py-tcc` с заголовками и библиотекой LibPy.

| Папка | Рецепт | Что там особенного |
|---|---|---|
| `busybox/` | `recipe.sh` | сначала обычная сборка gcc: она делает заголовки и список файлов. `config` это `.config`; `busybox.diff`: правки, где код не держал выравнивание; `musl.diff`: regex из musl с поздними исправлениями и нашей правкой выравнивания; `port/` и `shim/`: чего не хватало в библиотеке |
| `sqlite3/` | `recipe.sh` | исходники без правок |
| `ffmpeg/` | `recipe.sh` | исходники без правок. Другие форматы: списки `--enable-…` в рецепте. `dead_x86.c`: заглушка для вызова в мёртвом коде |
| `tinycc/` | `recipe.sh` | компилятор собирает сам себя в Python |
| `vos/` | `recipe.sh` | `src/build.py` и `src/mktext.py` |

## Своя программа отдельным пакетом

    export PY_TCC=/путь/tinycc
    programs/pycc hello.c libpy.a -o hello.elf         # libpy.a: python3 $PY_TCC/tools/pycabi.py -o libpy.a
    PYTHONPATH=$PY_TCC/lib/py python3 $PY_TCC/tools/pymat.py hello.elf -o hello.py

Дальше строка в `WHAT` и вызов `package(...)` в `src/build.py`. Программу поменьше проще собрать прямо внутри: `cc hello.c -o hello`.
