#!/bin/bash


cat << EOF
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2017. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
EOF

echo -e "Script:\t"    $0
echo -e "Date:\t"      `date`
echo -e "Node:\t"      `hostname`
echo -e "User:\t"      $USER
echo

# todo get the number of cores
# MAKE_OPTS= VERBOSE=1 -j%NUMBER_OF_PROCESSORS%
MAKE_OPTS=

APP_NAME=rb-ExM

ROOT_DIR=`pwd`
echo ROOT_DIR=$ROOT_DIR
cd $ROOT_DIR

SRC_DIR=$ROOT_DIR

#####################################################################
# exm build                                                         #
#####################################################################

OS=`uname`
ARCH=`uname -m`
TARGET=$OS"_"$ARCH
bin_dir=$SRC_DIR"/_bin_"$TARGET
build_dir=$SRC_DIR"/_build_"$TARGET
CONFIG_PATH=$SRC_DIR/test/demo/integration_demo/exm_config
APPL_PATH=$SRC_DIR
LIB_PATH=$SRC_DIR"/_bin_"$TARGET

if [ ! -d $bin_dir ] ; then
 mkdir $bin_dir
fi

if [ ! -d $build_dir ] ; then
 mkdir $build_dir
fi
cd $build_dir

echo Call cmake for LINUX ...
cmake -DDEBUG_LEVEL=DEBUG_LEVEL_INFO -DEM_CONF=$CONFIG_PATH  -DTESTING=1 -DTARGET=LINUX $SRC_DIR
if [ "$?" -ne "0" ]; then
  exit 1
fi

echo Build ...
make $MAKE_OPTS
if [ "$?" -ne "0" ]; then
  exit 1
fi

echo Install ...
make install DESTDIR=$bin_dir
if [ "$?" -ne "0" ]; then
  exit 1
fi
cd ..

#####################################################################
# integration test build                                            #
#####################################################################

OS=`uname`
ARCH=`uname -m`
TARGET=$OS"_"$ARCH
bin_dir=$SRC_DIR"/_bin_"$TARGET
build_dir=$SRC_DIR"/_build_"$TARGET"_integration"
CONFIG_PATH=$SRC_DIR/test/demo/integration_demo/exm_config
APPL_PATH=$SRC_DIR
LIB_PATH=$SRC_DIR"/_bin_"$TARGET

if [ ! -d $bin_dir ] ; then
 mkdir $bin_dir
fi 

if [ ! -d $build_dir ] ; then
 mkdir $build_dir
fi

cd $build_dir

echo Call cmake for LINUX ...
cmake -DCMAKE_TOOLCHAIN_FILE=../_misc/cmake-toolchain/qnx_toolchain_file_gcc_ntox86_64 -DDEBUG_LEVEL=DEBUG_LEVEL_INFO -DEM_LIB=$LIB_PATH -DEM_APPL=$APPL_PATH -DEM_CONF=$CONFIG_PATH -DTARGET=LINUX ../test/demo/integration_demo
if [ "$?" -ne "0" ]; then
  exit 1
fi

echo Build ...
make $MAKE_OPTS

if [ "$?" -ne "0" ]; then
  exit 1
fi

echo Install ...
make install DESTDIR=$bin_dir
if [ "$?" -ne "0" ]; then
  exit 1
fi
cd ..

