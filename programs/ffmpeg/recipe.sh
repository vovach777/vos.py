# FFmpeg 4.4.5, a small one -> WORK/ffmpeg.py.  Sourced by build.sh.  More formats: the --enable lists.
fetch https://ffmpeg.org/releases/ffmpeg-4.4.5.tar.xz f9514e0d3515aee5a271283df71636e1d1ff7274b15853bcd84e144be416ab07
B=$WORK/ffmpeg; fresh "$B"; mkdir "$B/build"
tar xf "$WORK/src/ffmpeg-4.4.5.tar.xz" -C "$B"
"$PYCC" -c "$here/ffmpeg/dead_x86.c" -o "$B/dead_x86.o"
(cd "$B/build" && ../ffmpeg-4.4.5/configure --cc="$here/ffmpeg/cc" --ld="$here/ffmpeg/cc" --ar="$here/ffmpeg/ar" --nm=nm --ranlib=true \
    --enable-cross-compile --target-os=none --arch=generic --disable-asm --disable-inline-asm --disable-x86asm \
    --disable-pthreads --disable-w32threads --disable-os2threads --disable-network --disable-autodetect --disable-doc \
    --disable-debug --disable-stripping --disable-runtime-cpudetect --disable-ffplay --disable-ffprobe --disable-iconv \
    --disable-everything --disable-avdevice --disable-postproc --disable-swscale-alpha --enable-protocol=file,pipe \
    --enable-demuxer=matroska,mp3,h264,mjpeg,image2,rawvideo --enable-muxer=matroska,mp3,h264,mjpeg,image2,rawvideo \
    --enable-decoder=mp3,h264,mjpeg,bmp,ppm,rawvideo --enable-encoder=mjpeg,bmp,ppm,rawvideo \
    --enable-parser=h264,mpegaudio,mjpeg,bmp --enable-bsf=h264_mp4toannexb,extract_extradata \
    --enable-filter=scale,crop,format --extra-libs="$B/dead_x86.o" > configure.log 2>&1 && make -j"$JOBS" ffmpeg > make.log 2>&1) \
    || { tail -n 5 "$B/build/configure.log"; tail -n 15 "$B/build/make.log"; exit 1; }
materialize "$B/build/ffmpeg" "$WORK/ffmpeg.py"
