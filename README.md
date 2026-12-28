# vos: виртуальная ОС внутри одного Python

Оболочка, 150 команд, файлы, каналы, процессы и сигналы, компилятор C, sqlite3 и ffmpeg. Всё это один процесс CPython:
программы хозяина не запускаются, `fork` и `exec` хозяина не нужны. Годится там, где кроме Python ничего нельзя.

## Скачать

**[Готовые файлы: ветка download](https://github.com/vovach777/vos.py/tree/download)**, отдельно для Python 3.12, 3.13 и 3.14: `python3 -V`.

| Файл | Что |
|---|---|
| `vos-python3.12.zip`, `vos-python3.13.zip`, `vos-python3.14.zip` | всё сразу: `vos.pyz` и пакеты |
| `vos_base-python3.X.py` | одна ОС текстом: оболочка и 150 команд |
| `tinycc-python3.X.vpk.txt` | пакет: компилятор C (`tcc`, он же `cc`), заголовки и библиотека |
| `sqlite3-python3.X.vpk.txt` | пакет: sqlite3 3.52.0 |
| `ffmpeg-python3.X.vpk.txt` | пакет: ffmpeg 4.4.5, урезанный: mkv mp3 h264 mjpeg bmp ppm rawvideo; scale crop format |

Нужен обычный CPython, 64 бита (не сборка без GIL), только стандартная библиотека.

    unzip vos-python3.13.zip && cd vos-python3.13
    python3 vos.pyz 'ls -la | wc -l'
    python3 vos.pyz "sqlite3 a.db 'create table t(x); insert into t values(20),(22)'; sqlite3 a.db 'select sum(x) from t'"
    python3 vos.pyz --put x.jpg --get y.bmp 'ffmpeg -i x.jpg y.bmp'
    python3 vos.pyz --put a.c 'cc a.c -o a && ./a'

Пакет ставится так: положить рядом. Убрать: удалить файл. Программа читается при первом запуске. ОС и пакет tinycc берите из
одной сборки: у них общая библиотека C.

**Где берут только текст** (песочницы агентов): `vos_base-python3.X.py` и нужные `*.vpk.txt` в одну папку или в `attachments/`,
запуск `python3 vos_base-python3.X.py 'команда'`. Имена файлов не важны, оборванные при загрузке не ставятся.

## Что в репозитории

`src/` исходники ОС, сборщик и тесты; `programs/` рецепты, как собрать всё с нуля; `licenses/` лицензии чужих программ.
Исходники одни для всех версий Python.

## Команды

    python3 vos.pyz 'команда'                файлы остаются в ./vos.tar
    python3 vos.pyz -s work.tar 'команда'    другая сессия
    python3 vos.pyz -n 'команда'             ничего не хранить
    python3 vos.pyz --get y.bmp=results/     вынуть файл в другую папку
    echo 1 2 | python3 vos.pyz -i './a'      отдать команде свой вход
    python3 vos.pyz --list                   пакеты

Из Python:

    import sys; sys.path.insert(0, "vos.pyz")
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

    programs/build.sh ПАПКА             собрать всё с нуля из исходников авторов, для того Python, который python3
    python3 src/test.py ПАПКА/dist      проверить

Рецепты и подробности: [programs/README.md](programs/README.md). Переезд на новую версию Python: [programs/PYTHON.md](programs/PYTHON.md). Компилятор и библиотека C живут в
[vovach777/tinycc](https://github.com/vovach777/tinycc/tree/vos), ветка `vos`: `py-tcc`, `tools/pymat.py`, `lib/py` (LibPy),
описание в `docs/PYGEN.md`.

Чужие программы внутри пакетов живут под своими лицензиями: [THIRD_PARTY.md](THIRD_PARTY.md).
