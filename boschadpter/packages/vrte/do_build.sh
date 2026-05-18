#!/bin/bash

. core-utils.sh

cd $(dirname $0)

current_path=`pwd`
relative_path=${current_path#${ROOT_PATH}/}
export OUT_DIR="${OUTPUT_BUILD_DIR}/${relative_path}"
echo "${OUT_DIR} out of source build"
mkdir -p ${OUT_DIR}

export BUILD_OPTIONS="-experimental"

if [ -d $OUT_DIR/ ]; then
    rm -rf $OUT_DIR/
fi

set -e -o pipefail
vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --c -DCMAKE_C_COMPILER_LAUNCHER=$CCACHE_COMMAND -DCMAKE_CXX_COMPILER_LAUNCHER=$CCACHE_COMMAND --cb



