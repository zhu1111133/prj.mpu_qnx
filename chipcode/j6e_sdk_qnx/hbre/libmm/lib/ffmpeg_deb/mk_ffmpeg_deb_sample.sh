#!/bin/bash

version="5.1.5"
TAG="n$version"
echo "------ 1. download ffmpeg ${TAG} ------"
FFMPEG_SRC_PATH=FFmpeg-${TAG}
if [ ! -d $FFMPEG_SRC_PATH ]; then
    #git clone https://github.com/FFmpeg/FFmpeg.git -b ${TAG} --depth 1
    wget https://codeload.github.com/FFmpeg/FFmpeg/zip/refs/TAGs/${TAG}
    unzip ${TAG}
fi

echo "------ 2. build ffmpeg ${TAG} source ------"
cd ${FFMPEG_SRC_PATH}
./configure --enable-shared --enable-cross-compile --target-os=linux --arch=aarch64 --cc=${CROSS_COMPILE}gcc --strip=${CROSS_COMPILE}strip --disable-filters --prefix=${OUT_DIRECT} --disable-everything --enable-gray --enable-safe-bitstream-reader --enable-encoder=adpcm_g726le --enable-encoder=flac --enable-encoder=pcm_alaw --enable-encoder=pcm_mulaw --enable-encoder=adpcm_ima_wav --enable-encoder=srt --enable-encoder=subrip --enable-encoder=text --enable-encoder=movtext --enable-encoder=ass --enable-decoder=adpcm_g726le --enable-decoder=flac --enable-decoder=pcm_alaw --enable-decoder=pcm_mulaw --enable-decoder=adpcm_ima_wav --enable-decoder=h264 --enable-decoder=hevc --enable-muxer=adts --enable-muxer=mpegts --enable-muxer=rtsp --enable-muxer=rtp --enable-muxer=avi --enable-muxer=flv --enable-muxer=hls --enable-muxer=mp4 --enable-muxer=flac --enable-demuxer=flac --enable-demuxer=aac --enable-demuxer=mpegts --enable-demuxer=h264 --enable-demuxer=hevc --enable-demuxer=mjpeg --enable-demuxer=image2 --enable-demuxer=mov --enable-demuxer=rtsp --enable-demuxer=hls --enable-demuxer=rtp --enable-demuxer=flv --enable-demuxer=mpegps --enable-demuxer=mpegtsraw --enable-demuxer=mpegvideo --enable-parser=h264 --enable-parser=hevc --enable-parser=aac --enable-parser=flac --enable-parser=mjpeg --enable-parser=mpeg4video --enable-parser=mpegvideo --enable-parser=mpegaudio --enable-bsf=h264_mp4toannexb --enable-bsf=aac_adtstoasc --enable-bsf=null --enable-bsf=extract_extradata --enable-protocol=file --enable-protocol=http --enable-protocol=rtp --enable-protocol=rtmpts --enable-protocol=https --enable-protocol=hls --enable-protocol=data --disable-armv5te --disable-armv6 --disable-mmx --disable-optimizations --disable-asm --cross-prefix=aarch64-linux-gnu- --extra-cflags="-Os -fPIC"
make clean; make -j16
mkdir out -p; make install DESTDIR=./out/

TMP_DEB_PATH=./tmp_deb

if [ "$#" -eq 0 ] || [ "$1" == "runtime" ]; then
	echo "------ 3. make ffmpeg ${TAG} runtime deb ------"
	mkdir -p ${TMP_DEB_PATH}/usr/lib/aarch64-linux-gnu/
	mkdir -p ${TMP_DEB_PATH}/DEBIAN/;
	cp -arf out/usr/local/lib/lib*.so* ${TMP_DEB_PATH}/usr/lib/aarch64-linux-gnu/
	cp ../control.txt ${TMP_DEB_PATH}/DEBIAN/control
	sed -i "1i Package: hb-ffmpeg-runtime" ${TMP_DEB_PATH}/DEBIAN/control
	sed -i "2i Version: $version" ${TMP_DEB_PATH}/DEBIAN/control
	dpkg-deb -b --root-owner-group ${TMP_DEB_PATH} ../hb-ffmpeg-runtime_${version}_arm64.deb || exit 1
	rm $TMP_DEB_PATH -rf;
else
	echo "------ 3. ignore make ffmpeg ${TAG} runtime deb ------"
fi


if [ "$#" -eq 0 ] || [ "$1" == "dev" ]; then
	echo "------ 4. make ffmpeg ${TAG} dev deb ------"
	mkdir -p ${TMP_DEB_PATH}/include/
	mkdir -p ${TMP_DEB_PATH}/usr/lib/aarch64-linux-gnu/
	mkdir -p ${TMP_DEB_PATH}/DEBIAN/;
	cp -rf out/usr/local/include/* ${TMP_DEB_PATH}/include/
	cp -arf out/usr/local/lib/lib*.so* ${TMP_DEB_PATH}/usr/lib/aarch64-linux-gnu/
	cp ../control.txt ${TMP_DEB_PATH}/DEBIAN/control
	sed -i "1i Package: hb-ffmpeg-dev" ${TMP_DEB_PATH}/DEBIAN/control
	sed -i "2i Version: $version" ${TMP_DEB_PATH}/DEBIAN/control
	dpkg-deb -b --root-owner-group ${TMP_DEB_PATH} ../hb-ffmpeg-dev_${version}_arm64.deb || exit 1
	rm $TMP_DEB_PATH -rf;
else
	echo "------ 4. ignore make ffmpeg ${TAG} dev deb ------"
fi

cd - ; rm -rf ${FFMPEG_SRC_PATH}
