# Чужие программы внутри пакетов

| Где | Что | Лицензия | Исходники |
|---|---|---|---|
| `vos.pyz` | BusyBox 1.36.1 с правками | GPL-2.0 | https://busybox.net/downloads/busybox-1.36.1.tar.bz2, правки и настройка в `programs/busybox` |
| `vos.pyz` | из musl 1.2.6: регулярные выражения, `glob`, `getopt`, `strverscmp` (внутри BusyBox) | MIT | https://musl.libc.org/releases/musl-1.2.6.tar.gz, правки `programs/busybox/musl.diff` |
| `tinycc.vpk` | TinyCC с генератором для Python | LGPL-2.1 | https://github.com/vovach777/tinycc, ветка `vos` |
| `ffmpeg.vpk` | FFmpeg 4.4.5 без правок | LGPL-2.1 или новее | https://ffmpeg.org/releases/ffmpeg-4.4.5.tar.xz, настройка `programs/ffmpeg/recipe.sh` |
| `sqlite3.vpk` | SQLite 3.52.0 | общественное достояние | https://sqlite.org/2026/sqlite-amalgamation-3520000.zip, сборка `programs/sqlite3/recipe.sh` |

Тексты лицензий: папка `licenses`.
