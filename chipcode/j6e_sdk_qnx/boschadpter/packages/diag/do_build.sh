#!/bin/bash

. core-utils.sh

source ${HR_TOP_DIR}/boschadpter/scripts/bosch_build_api.sh

cd $(dirname $0)

set_out_path


if [ -d $OUT_DIR/ ]; then
    rm -rf $OUT_DIR/
fi

vrte_build_module $OUT_DIR $BUILD_OPTIONS



