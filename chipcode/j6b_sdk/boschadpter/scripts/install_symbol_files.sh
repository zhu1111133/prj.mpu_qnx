#!/bin/bash

source $HR_TOP_DIR/out/tmp_environment_variables.sh

DST_SYMBOL_PATH=${TARGET_PRODUCT_DIR}/symbols

function install_vrte_symbols
{
    echo "Install VRTE symbol files..."
    #install vrte sdk ...
    local vrte_dst_path=${DST_SYMBOL_PATH}/vrte
    local vrte_dst_lib_path=${vrte_dst_path}/lib
    local vrte_dst_bin_path=${vrte_dst_path}/bin
    mkdir -p ${vrte_dst_lib_path} ${vrte_dst_bin_path}

    #install vrte sdk symbols
    # local vrte_symbol_src_path=${ROOT_VRTE_PATH}/prebuilds/${RB_TARGET_ARCHITECTURE}/symbolfiles
    # echo "vrte_symbol_src_path=${vrte_symbol_src_path}"
    # local result=$(find "${vrte_symbol_src_path}/" -type f -name "*.sym")
    # IFS=$'\n' read -r -d '' -a symbol_list < <(echo "$result" | xargs -0 printf '%s\n')
    # for item in "${symbol_list[@]}"; do
    #     filename=$(basename ${item})
    #     if [[ ${filename} == *".so"* ]]; then
    #         cp -af ${item} ${vrte_dst_lib_path}/"${filename%.*}"
    #     else
    #         cp -af ${item} ${vrte_dst_bin_path}/"${filename%.*}"
    #     fi
    # done
    
    #install vrte apps symbols
    vrte_symbol_src_path=${OUTPUT_BUILD_DIR}/boschadpter/packages
    result=$(find "${vrte_symbol_src_path}/" -type f -not \( -name "*.cmake" -o -name "*.o" -o -name "*.d" -o -name "*.h" -o -name "*.json" -o -name "*.make" -o -name "*.cpp" -o -name "*.log" -o -name "*.txt" -o -name "*.ts" -o -name "*.out" -o -name "*.c" -o -name "*.hpp" -o -name "*.internal" -o -name "*.a" -o -name "*.conf" -o -name "*.bin" -o -name "*.sh" -o -name "*.fbs" -o -name "*.marks" -o -name "*.opt" -o -name "*.stamp" -o -name "*.check_cache" -o -name "*.ulf" -o -name "*Makefile*" -o -name "*control" -o -name "*.cache*" -o -name "*.ini" -o -name "*.ttf" -o -name "*.vs" -o -name "*.crt" -o -name "*.pem" -o -name "*.lua" -o -name "*.key" -o -name "*prerm" -o -name "*postinst" -o -name "*.service" -o -name "*codemodel*" -o -name "*.py" -o -name "*opt_proxy_skeleton_gen*" -o -name "*.fs" -o -name "*.config" \) )
    array=(${result// / })
    for item in ${array[@]}
    do
        filename=$(basename ${item})
        fileinfo=$(file $item)
        if [[ ${fileinfo} == *"dynamically linked"* ]] && [[ ${fileinfo} == *", not stripped"* ]]; then
            if [[ ${filename} == *".so" ]] ||  [[ ${filename} == *".so."* ]]; then
                cp -af ${item} ${vrte_dst_lib_path}/"${filename}"
            else
                cp -af ${item} ${vrte_dst_bin_path}/"${filename}"
            fi
        fi
    done
    
}

cmd=$1

if type install_${cmd}_symbols > /dev/null 2>&1; then
    install_${cmd}_symbols
else
    echo "Function install_${cmd}_symbols does not exist..."
fi


