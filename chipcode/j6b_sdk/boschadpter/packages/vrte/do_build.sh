#!/bin/bash

. core-utils.sh

cd $(dirname $0)

set_out_path

export BUILD_OPTIONS="-experimental"

if [ -d $OUT_DIR/ ]; then
    rm -rf $OUT_DIR/
fi
set -x
set -e -o pipefail
vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
echo "#########################################################"
echo "pwd: $(pwd)"
echo "vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --cb -DCMAKE_EXPORT_COMPILE_COMMANDS=ON"
echo "#########################################################"

