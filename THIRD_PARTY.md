# Чужие программы внутри пакетов

| Где | Что | Лицензия | Исходники |
|---|---|---|---|
| `vos.pyz` | BusyBox 1.36.1 с правками | GPL-2.0 | https://busybox.net/downloads/busybox-1.36.1.tar.bz2, правки и настройка в `programs/busybox` |
| `vos.pyz` | из musl 1.2.6: регулярные выражения, `getopt`, `strverscmp` (внутри BusyBox) | MIT | https://musl.libc.org/releases/musl-1.2.6.tar.gz, правка `programs/busybox/musl_regexec.diff` |
| `tinycc.vpk` | TinyCC с генератором для Python | LGPL-2.1 | https://github.com/vovach777/tinycc, ветка `vos` |
| `ffmpeg.vpk` | FFmpeg 4.4.5 без правок | LGPL-2.1 или новее | https://ffmpeg.org/releases/ffmpeg-4.4.5.tar.xz, настройка `programs/ffmpeg/configure.txt` |
| `sqlite3.vpk` | SQLite 3.52.0 | общественное достояние | https://sqlite.org |

Тексты лицензий: папка `licenses`.
