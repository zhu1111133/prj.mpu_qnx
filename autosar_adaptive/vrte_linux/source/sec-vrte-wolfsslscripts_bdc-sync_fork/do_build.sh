#!/bin/bash -e
cat << EOF
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
EOF
echo Script: $(realpath $0)
echo Date: $(date)
echo Node: $(hostname)
echo User: $USER

APP_NAME=wolfssl

ROOT_DIR=$(pwd)
VRTE_OS=$1
VRTE_ARCH=$2

TARGET=${VRTE_OS}_${VRTE_ARCH}
BIN_DIR=_bin
BUILD_DIR=_build_${TARGET}

echo ROOT_DIR=${ROOT_DIR}

cd ${ROOT_DIR}/wolfssl

chmod +x *.sh
chmod +x configure
autoreconf -f -i

cd ${ROOT_DIR}

echo "Setting variable for toolchain file (${BIN_DIR}) ..."
mkdir -p ${BIN_DIR}

echo "If not exist "build" mkdir "build" (${BUILD_DIR}) ..."
mkdir -p ${BUILD_DIR}

cp -r wolfssl/* $BUILD_DIR/
cd ${BUILD_DIR}

if [ "${VRTE_OS}" == "qnx" ]; then
	if [ ${VRTE_ARCH} == "aarch64" ]; then
		TMPCFLAGS="-Os -mcpu=cortex-a53+crypto"
	else
		TMPCFLAGS="-Os "
	fi	
	
	export CFLAGS=${TMPCFLAGS}
	export CPPFLAGS=${TMPCFLAGS}

	MY_TC=${QNX_HOST}/usr/bin/nto${VRTE_ARCH}
	echo $MY_TC

	echo "running configure for aarch64"
  	chmod +x ./configure
	./configure CC="$MY_TC-gcc" AR="$MY_TC-ar" AS="$MY_TC-as" RANLIB="$MY_TC-ranlib" LD="$MY_TC-ld"  CFLAGS="-DWOLFSSL_PUBLIC_MP -DWOLFSSL_HAVE_MIN -DWOLFSSL_HAVE_MAX -DFP_MAX_BITS=8192" --host=aarch64-qnx --enable-asm=no --enable-certgen --enable-certext --enable-opensslextra --enable-ed25519 --enable-rsa --enable-rng --enable-rsapss --enable-keygen  --enable-opensslall --enable-des3 --enable-camellia --enable-nullcipher --enable-psk --enable-idea --enable-aesccm --enable-anon --enable-cmac --enable-curve25519 --enable-pkcs7 --enable-aesctr --enable-pwdbased --enable-aeskeywrap
else
 	if [ "$TARGET" == "linux_x86_64" ]
 	then
  	 chmod +x ./configure
  	 ./configure CC="gcc" AR="gcc-ar" AS="as" RANLIB="gcc-ranlib" LD="ld" LDFLAGS="-lm -lc" CFLAGS=-DWOLFSSL_PUBLIC_MP --host=x86_64-linux --enable-asm=no --enable-certgen --enable-certext --enable-opensslextra --enable-ed25519 --enable-rsa --enable-rng --enable-rsapss --enable-keygen --enable-opensslall --enable-des3 --enable-camellia --enable-nullcipher --enable-psk --enable-idea --enable-aesccm --enable-anon --enable-cmac --enable-curve25519 --enable-pkcs7 --enable-aesctr --enable-pwdbased --enable-aeskeywrap
 	else
  	 echo "$TARGET needs poky 3.1.9"
     SDK_PATH_WOLFSSL="${SDKTARGETSYSROOT}/../.."
  	 SYSROOT_WOLFSSL=$SDK_PATH_WOLFSSL/sysroots/cortexa57-poky-linux
  	 TOOLCHAIN_WOLFSLL=$SDK_PATH_WOLFSSL/sysroots/x86_64-pokysdk-linux/usr/bin/aarch64-poky-linux/aarch64-poky-linux
  	 echo "SDK_PATH_WOLFSSL $SDK_PATH_WOLFSSL"
  	 echo "SYSROOT_WOLFSSL $SYSROOT_WOLFSSL"
  	 echo "TOOLCHAIN_WOLFSLL $TOOLCHAIN_WOLFSLL"
  	 unset LD_LIBRARY_PATH
  	 source $SDK_PATH_WOLFSSL/environment-setup-cortexa57-poky-linux
  	 chmod +x ./configure
  	 ./configure CC="$TOOLCHAIN_WOLFSLL-gcc" AR="$TOOLCHAIN_WOLFSLL-gcc-ar" AS="$TOOLCHAIN_WOLFSLL-as" RANLIB="$TOOLCHAIN_WOLFSLL-gcc-ranlib" LD="$TOOLCHAIN_WOLFSLL-ld" CPPFLAGS="-I$SYSROOT_WOLFSSL/usr/include/" CFLAGS="-DWOLFSSL_PUBLIC_MP" LDFLAGS="-lm -lc --sysroot=$SYSROOT_WOLFSSL" --host=arm-linux --enable-asm=no --enable-certgen --enable-certext --enable-opensslextra --enable-ed25519 --enable-rsa --enable-rng --enable-rsapss --enable-keygen --enable-static --enable-opensslall --enable-des3 --enable-camellia --enable-nullcipher --enable-psk --enable-idea --enable-aesccm --enable-anon --enable-dtls --enable-tls13 --enable-cmac --enable-curve25519 --enable-pkcs7 --enable-aesctr --enable-pwdbased --enable-aeskeywrap --enable-sha512 --enable-sha224
  	fi	
fi

echo "Build..."
make 
if [ "$?" -ne "0" ]; then
	exit 1
fi

echo "Install ..."
make install DESTDIR=${ROOT_DIR}/$BIN_DIR/

cd ..
cp -r ${BIN_DIR}/usr/local/* ${BIN_DIR}/
echo "removing empty local folders"
rm -rf ${BIN_DIR}/usr/local/
rm -rf _bin/bin
mkdir -p ${BIN_DIR}/lib/cmake/${APP_NAME}
cp -r ${ROOT_DIR}/cmake/* ${BIN_DIR}/lib/cmake/${APP_NAME}

if [ "${VRTE_OS}" == "linux" ]; then
	# When built with YOCTO, options.h is not updated, patch to update the file manually
	cp ${ROOT_DIR}/do_patch_wolfssloptions.txt ${ROOT_DIR}/_bin/include/wolfssl/options.h
	cp ${ROOT_DIR}/do_patch_cyassloptions.txt ${ROOT_DIR}/_bin/include/cyassl/options.h
fi