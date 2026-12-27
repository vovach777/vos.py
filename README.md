# vos: виртуальная ОС внутри одного Python

Оболочка, 150 команд, файлы, каналы, процессы и сигналы, компилятор C, sqlite3 и ffmpeg. Всё это один процесс CPython:
программы хозяина не запускаются, `fork` и `exec` хозяина не нужны. Годится там, где кроме Python ничего нельзя.

Нужен **CPython 3.13** (64 бита, обычная сборка), только стандартная библиотека.

    cd dist
    python3 vos.pyz 'ls -la | wc -l'
    python3 vos.pyz "sqlite3 a.db 'create table t(x); insert into t values(20),(22)'; sqlite3 a.db 'select sum(x) from t'"
    python3 vos.pyz --put x.jpg --get y.bmp 'ffmpeg -i x.jpg y.bmp'
    python3 vos.pyz --put a.c 'cc a.c -o a && ./a'

## Что лежит

| Файл | Что |
|---|---|
| `dist/vos.pyz` | сама ОС: ядро, библиотека C, BusyBox |
| `dist/tinycc.vpk` | компилятор C: `tcc`, он же `cc`, заголовки и библиотека |
| `dist/sqlite3.vpk` | sqlite3 3.52.0 |
| `dist/ffmpeg.vpk` | ffmpeg 4.4.5, урезанный: mkv mp3 h264 mjpeg bmp ppm rawvideo; scale crop format |
| `dist/text/` | то же самое текстом, для мест, куда бинарные файлы не пускают |
| `src/` | исходники ОС, сборщик, тесты |
| `programs/` | рецепты: как собрать всё с нуля |

Пакет `*.vpk` ставится так: положить рядом с `vos.pyz`. Убрать: удалить файл. Программа читается при первом запуске.
База и `tinycc.vpk` должны быть из одной версии: у них общая библиотека C.

**Где берут только текст** (песочницы агентов): положить `dist/text/vos_base.py` и нужные `*.vpk.txt` в одну папку или в
`attachments/` и запускать `python3 vos_base.py 'команда'`. Переименованные файлы находятся, оборванные при загрузке не ставятся.

## Команды

    python3 vos.pyz 'команда'                файлы остаются в ./vos.tar
    python3 vos.pyz -s work.tar 'команда'    другая сессия
    python3 vos.pyz -n 'команда'             ничего не хранить
    python3 vos.pyz --get y.bmp=results/     вынуть файл в другую папку
    echo 1 2 | python3 vos.pyz -i './a'      отдать команде свой вход
    python3 vos.pyz --list                   пакеты

Из Python:

    import sys; sys.path.insert(0, "dist/vos.pyz")
    import vos
    s = vos.Session("work.tar")
    s.write("a.c", text)
    r = s.run("cc a.c -o a && ./a", stdin="1 2\n")     # r.code, r.out, r.err, r.text, r.errors
    s.read("out.bin")

- Сессия: обычный tar с тем, что изменилось; туда же ложится байткод программ, собранных `cc`. Живут файлы и текущий каталог.
  `export` живёт до конца команды (постоянное: `s.env`). Фоновые задачи кончаются вместе с командой.
- Одну сессию двум процессам сразу не давать: второй получит ошибку и не запишется.
- Сети нет. Локаль «C».
- **Это не защита от злого кода.** Чужой файл сессии открывать нельзя: в нём байткод.

## Как это устроено

tinycc с генератором кода для Python (`vovach777/tinycc`, ветка `vos`) переводит C в промежуточный код, `pymat` делает из него
модуль Python. `cc` внутри ОС пишет ELF с этим кодом; при первом запуске ядро переводит его и запоминает байткод по хешу файла.
Процессы переключаются на системных вызовах.

## Проверка и сборка

    python3 src/test.py dist            проверить готовое
    programs/build.sh ПАПКА             собрать всё с нуля из исходников авторов

Рецепты и подробности: [programs/README.md](programs/README.md). Компилятор и библиотека C живут в
[vovach777/tinycc](https://github.com/vovach777/tinycc/tree/vos), ветка `vos`: `py-tcc`, `tools/pymat.py`, `lib/py` (LibPy),
описание в `docs/PYGEN.md`.

Чужие программы внутри пакетов живут под своими лицензиями: [THIRD_PARTY.md](THIRD_PARTY.md).
