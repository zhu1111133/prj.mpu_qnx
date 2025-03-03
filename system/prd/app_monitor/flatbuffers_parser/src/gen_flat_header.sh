#! /bin/bash
CUR_SCRIPT_PATH=$(dirname $(readlink -f $0))
# echo $CUR_SCRIPT_PATH

OUTPUT_DIR=$CUR_SCRIPT_PATH/../include/
FBS_FULL_PATH=$CUR_SCRIPT_PATH/prd_flatcfg.fbs

which flatc > /dev/null
flatc_exist=$(echo $?)
# echo $flatc_exist

if [ $flatc_exist -eq 0 ];then
    flatc -o ${OUTPUT_DIR} --cpp $FBS_FULL_PATH
    echo "Done"
else
    echo "flatc not found in \$PATH"
fi
