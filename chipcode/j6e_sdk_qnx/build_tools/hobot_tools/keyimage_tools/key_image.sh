#!/bin/bash
# set -x

debug_log="false"
little_end="true"
rec_suffix=""
function help() {
    echo "Usage: $1 [debug|bigend|littleend] $2 json_file"
    echo "    debug: debug log show"
    echo "    bigend: big-end mode"
    echo "    littleend: little-end mode, default"
    exit 0
}
echo "$@" | grep -wq help && help $0
echo "$@" | grep -wq debug && debug_log="true" && echo "INFO: debug log show"
echo "$@" | grep -wq bigend && little_end="false" && echo "INFO: big-end mode"
echo "$@" | grep -wq littleend && little_end="true" && echo "INFO: little-end mode"
key_image_json=$2
echo "$@" | grep -wq recovery && rec_suffix="_r" && key_image_json=$3 && echo "INFO: gen recovery keyimage.bin"

script_dir="$(dirname "$(realpath "$0")")"
out_dir="${script_dir}/out"
if [ -n "${PART_CRYPT_KEY_PATH}" ]; then
    echo "use other keys in device dir for Qnx"
    key_image_keys_path=${PART_CRYPT_KEY_PATH}/keyimage
else
    echo "use local keys here for linux"
    key_image_keys_path=${script_dir}
fi
echo "key folder: $key_image_keys_path"

target_name="keyimage$rec_suffix.bin"
# json key info
key_image_header_key="key_image_header"
key_image_header_size_key="key_image_header_size"
key_material_header_element_key="key_material_header_element_"
key_material_header_size_key="key_material_header_size"
json=$(cat ${key_image_json})

function get_json_data() {
    echo "${json}" | jq ".$1" | tr -d '"'
}

function out_err() {
    echo "ERR: $1"
    exit 1
}

function cmd_debug() {
    echo "${debug_log}" | grep -wq "true" && bash -c "$1"
}

# $1: value
# $2: size, unit: byte
# $3: file name
function gen_hex_file() {
    local value="$1"
    local size="$2"
    local file="$3"

    local str_len=$((size * 2))
    value=$(printf "%0${str_len}x\n" ${value})
    if [ "${little_end}" == "true" ]; then
        value=$(echo -en "${value}" | sed 's/../& /g' | awk '{ for(i=NF; i>0; i--) printf("%s", $i); }')
    fi
    # echo "size: ${size}, value: $1 to 0x${value}"
    echo -en "0x${value}" | xxd -r -p >>${file}
}

function gen_key_image_header() {
    local element="$1"
    local file="${out_dir}/${element}"
    local header="${element}"
    local size="${key_image_header_size_key}"
    rm ${file} 2>/dev/null
    gen_hex_file $(get_json_data ${header}.Magic) $(get_json_data ${size}.Magic) ${file}
    gen_hex_file $(get_json_data ${header}.KeyCount) $(get_json_data ${size}.KeyCount) ${file}
    gen_hex_file $(get_json_data ${header}.KeyMaterialHeaderOffset) $(get_json_data ${size}.KeyMaterialHeaderOffset) ${file}
    gen_hex_file $(get_json_data ${header}.KeyMaterialHeaderLen) $(get_json_data ${size}.KeyMaterialHeaderLen) ${file}
    gen_hex_file $(get_json_data ${header}.Reserve) $(get_json_data ${size}.Reserve) ${file}
}

function write_key() {
    local key="$1"
    local file="$2"

    cmd_debug "echo key len: $(echo -en ${key} | wc -c | awk '{print $1/2}')"
    # for byte_key in $(echo -en "${key}" | grep -o '..'); do
    #     gen_hex_file "0x${byte_key}" 0x1 ${file}
    # done
    echo -en "${key}" | xxd -r -p >>${file}
}

function write_key_by_openssl() {
    local key_name="$1"
    local write_file="$2"
    local key_file="$3"
    local keylen="$4"
    local keyword1="$5"
    local keyword2="$6"
    local key=""
    local pubin=""
    echo "$@" | grep -q onlypub && pubin="-pubin"
    # openssl pkey -in ${key_file} -text | awk '/'"${keyword1}"'/{flag=1; next} /'"${keyword2}"'/{flag=0} flag' | tr -d ' \n:'
    if [ -z "${keyword2}" ]; then
        key=$(openssl pkey -in ${key_file} ${pubin} -text | grep "${keyword1}" -A 1000 | grep -v "${keyword1}" | tr -d ' \n:')
    else
        key=$(openssl pkey -in ${key_file} ${pubin} -text | grep "${keyword1}" -A 1000 | grep -v "${keyword1}" | grep "${keyword2}" -B 1000 |  grep -v "${keyword2}" | tr -d ' \n:')
    fi
    echo "$@" | grep -wq removeflag && key=$(echo -en "${key}" | cut -c 3-)
    echo "$@" | grep -q RSA && echo -en "${key}" | grep -q ^00 && key=$(echo -en "${key}" | cut -c 3-)
    key=$(printf "%0$((${keylen} * 2))s" "$key" | tr ' ' '0')
    echo "$@" | grep -q RSA && key=$(echo "$key" | rev | fold -w 2 | rev | tr -d '\n')

    cmd_debug "echo ${key_name} ${key}"
    write_key ${key} ${write_file}
}

function gen_key_material() {
    local element="$1"
    local file="${out_dir}/${element}"
    local header="${element}"
    local key_type="$(get_json_data ${header}.KeyTypeName)"
    local KeyLen=$(($(get_json_data ${header}.KeyBitLen) / 8))
    local key_Num="$(get_json_data ${header}.KeyNo)"
    local key=""
    local key_file="${key_image_keys_path}/$(get_json_data ${header}.KeyFileName)"
    ls "${key_file}" 1>/dev/null || out_err "${key_file} nonexistent"
    echo "key_file: $key_file"
    if [ "${key_type}" == "AES" ]; then

        key_file_basename=$(basename "$key_file")
        if [[ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]]; then
            echo "kms enabled"
            if [[ "$key_file_basename" == *"AES_256_for_sbl_in_keyimage"* ]]; then
                if [[ -z "$rec_suffix" ]]; then
                    param='sbl_encrypt'
                else
                    param='sbl_r_encrypt'
                fi
            elif [[ "$key_file_basename" == *"AES_256_for_keystore_in_keyimage"* ]]; then
                if [[ -z "$rec_suffix" ]]; then
                    param='keystore_encrypt'
                else
                    param='' #key store key in keyimg_r
                fi
            else
                param=''
            fi
            echo "param: $param"
            if [[ -n "$param" ]]; then
                (python -u -c"
import sys
import os
current_file_path = '$script_dir'
for _ in range(5):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
target_directory = os.path.join(prj_root_dir, 'system/security/platform/kms_sign/script/')
target_directory = os.path.realpath(target_directory)
sys.path.append(target_directory)
from kms_keyderive_mcu import do_key_deriving_kms
key_hex=do_key_deriving_kms('${param}')
with open('${out_dir}/temp.txt', 'w') as file:
    file.write(key_hex)
")
                status=$?
                if [ $status -eq 0 ]; then
                    key="$(cat ${out_dir}/temp.txt)"
                    #echo "kimg use sbl key value: ${key}"
                    echo "kimg get sbl key value successfully"
                    rm ${out_dir}/temp.txt
                else
                    out_err "Failed to get sbl header encrypt key from kms"
                fi
            else
                key="$(cat ${key_file})"
            fi
        else
            echo "kms off"
            echo "recovery:$rec_suffix"
            if [[ "$key_file_basename" == *"AES_256_for_sbl_in_keyimage"* ]] && [[ -n "$rec_suffix" ]]; then
                key_file="${key_file/AES_256_for_sbl/AES_256_for_sbl_r}"
                echo "key_file: $key_file"
            fi
            key="$(cat ${key_file})"
        fi
        cmd_debug "echo ${key_type} ${key}"
        write_key ${key} ${file}
        local key_len=$(echo -en ${key} | wc -c | awk '{print $1/2}')
        local add_len=$((32 - key_len))
        gen_hex_file 0x00 ${add_len} ${file}

    elif [ "${key_type}" == "SM4" ]; then
        local key="$(cat ${key_file})"
        cmd_debug "echo ${key_type} ${key}"
        write_key ${key} ${file}
        local key_len=$(echo -en ${key} | wc -c | awk '{print $1/2}')
        local add_len=$((32 - key_len))
        gen_hex_file 0x00 ${add_len} ${file}

    elif [ "${key_type}" == "CERT" ]; then
        local key="$(xxd -p ${key_file} | tr -d '\n')"
        cmd_debug "echo ${key_type} ${key}"
        write_key ${key} ${file}
        # 0 at the end of the key
        local key_len=$(echo -en ${key} | wc -c | awk '{print $1/2}')
        local add_len=$((1024 - key_len))
        gen_hex_file 0x00 ${add_len} ${file}

    elif [ "${key_type}" == "ECDSA" ]; then
        write_key_by_openssl "pub_key" "${file}" ${key_file} $((${KeyLen} * 2)) "pub:" "ASN1 OID:" "removeflag"
        write_key_by_openssl "priv_key" "${file}" ${key_file} ${KeyLen} "priv:" "pub:"

    elif [ "${key_type}" == "ECDSA_PUB" ]; then
        if [[ "$(basename "$key_file")" == *"EC_P256_for_host_secureboot_verity_pub"* ]] && [ "${PART_BUILD_WITH_KMS_KEYS}" = "y" ]; then
            temp_filename=$(basename -- "$key_file")
            extension="${temp_filename##*.}"
            filename_without_extension="${temp_filename%.*}"
            new_filename="${filename_without_extension}_kms.${extension}"
            directory=$(dirname -- "$key_file")
            key_file="${directory}/${new_filename}"
            echo "kimg ECCPUB: ${key_file}"
            (python -u -c"
import sys
import os
current_file_path = '$script_dir'
for _ in range(5):
    current_file_path = os.path.dirname(current_file_path)
prj_root_dir=current_file_path
target_directory = os.path.join(prj_root_dir, 'system/security/platform/kms_sign/script/')
target_directory = os.path.realpath(target_directory)
sys.path.append(target_directory)
from kms_sign_mcu import get_pub_key_by_KeyId
from kms_sign_mcu import SigKey_use_case_id
key_file = '${key_file}'
get_pub_key_by_KeyId(SigKey_use_case_id.PATITION_IA_SIGN_KEY, key_file)
")
            status=$?
            if [ $status -eq 0 ]; then
                echo "pubKey got okay"
            else
                out_err "Failed to get sbl header encrypt key from kms"
            fi
        fi
        write_key_by_openssl "pub_key" "${file}" ${key_file} $((${KeyLen} * 2)) "pub:" "ASN1 OID:" "removeflag" "onlypub"

    elif [ "${key_type}" == "RSA" ]; then
        write_key_by_openssl "RSAmodulus" ${file} ${key_file} ${KeyLen} "modulus:" "publicExponent:"
        local publicExponent=$(openssl pkey -in ${key_file} -text | grep "publicExponent:" | tr -d '()' | awk '{print $NF}')
        cmd_debug "echo publicExponent ${publicExponent}"
        gen_hex_file ${publicExponent} 0x20 ${file}
        write_key_by_openssl "RSAprime1" ${file} ${key_file} $((${KeyLen} / 2)) "prime1:" "prime2:"
        write_key_by_openssl "RSAprime2" ${file} ${key_file} $((${KeyLen} / 2)) "prime2:" "exponent1:"
        write_key_by_openssl "RSAexponent1" ${file} ${key_file} $((${KeyLen} / 2)) "exponent1:" "exponent2:"
        write_key_by_openssl "RSAexponent2" ${file} ${key_file} $((${KeyLen} / 2)) "exponent2:" "coefficient:"
        write_key_by_openssl "RSAcoefficient" ${file} ${key_file} $((${KeyLen} / 2)) "coefficient:"
        write_key_by_openssl "RSAprivateExponent" ${file} ${key_file} ${KeyLen} "privateExponent:" "prime1:"

    elif [ "${key_type}" == "RSA_PUB" ]; then
        write_key_by_openssl "RSAmodulus" ${file} ${key_file} ${KeyLen} "Modulus:" "Exponent:" "onlypub"
        local publicExponent=$(openssl pkey -in ${key_file} -pubin -text | grep "Exponent:" | tr -d '()' | awk '{print $NF}')
        cmd_debug "echo publicExponent ${publicExponent}"
        gen_hex_file ${publicExponent} 0x20 ${file}
    fi
}

function gen_key_material_header() {
    local element="$1"
    local file="${out_dir}/${element}"
    local header="${element}"
    local size="${key_material_header_size_key}"
    rm ${file} 2>/dev/null
    gen_hex_file $(get_json_data ${header}.KeyNo) $(get_json_data ${size}.KeyNo) ${file}
    gen_hex_file $(get_json_data ${header}.KeyVersion) $(get_json_data ${size}.KeyVersion) ${file}
    gen_hex_file $(get_json_data ${header}.KeyType) $(get_json_data ${size}.KeyType) ${file}
    gen_hex_file $(get_json_data ${header}.CurveType) $(get_json_data ${size}.CurveType) ${file}
    gen_hex_file $(get_json_data ${header}.KeyBitLen) $(get_json_data ${size}.KeyBitLen) ${file}
    gen_hex_file $(get_json_data ${header}.KeyElmLen0) $(get_json_data ${size}.KeyElmLen0) ${file}
    gen_hex_file $(get_json_data ${header}.KeyElmLen1) $(get_json_data ${size}.KeyElmLen1) ${file}
    gen_hex_file $(get_json_data ${header}.KeyElmLen2) $(get_json_data ${size}.KeyElmLen2) ${file}
    gen_hex_file $(get_json_data ${header}.KeyUsage) $(get_json_data ${size}.KeyUsage) ${file}
    gen_hex_file $(get_json_data ${header}.KeyFlags) $(get_json_data ${size}.KeyFlags) ${file}
    gen_hex_file $(get_json_data ${header}.KeyOwner) $(get_json_data ${size}.KeyOwner) ${file}
    gen_hex_file $(get_json_data ${header}.Reserve) $(get_json_data ${size}.Reserve) ${file}
}

function scan_key_image_json() {
    echo "generate ${key_image_header_key} ..."
    gen_key_image_header ${key_image_header_key}

    key_material_header_element=$(get_json_data | grep ${key_material_header_element_key} | grep { | awk -F ':' '{print $1}')
    for element in $(echo "${key_material_header_element}"); do
        echo "generate ${element} ..."
        gen_key_material_header ${element}
        gen_key_material ${element}
        len_check=$(ls -l ${out_dir}/${element} | awk '{print $5}')
        ((len_check % 8 == 0)) || out_err "file ${out_dir}/${element} size incorrectness"
        # hexdump -C ${out_dir}/${element}
    done
}

function gen_key_image() {
    mkdir -p ${out_dir} && rm ${out_dir}/* 2>/dev/null
    scan_key_image_json
    echo "generate ${target_name} ..."
    cat $(ls -tr ${out_dir}/*) >${out_dir}/${target_name}
    cmd_debug "hexdump -C ${out_dir}/${target_name}"
    echo "destination file path: $(ls ${out_dir}/${target_name})"
}

function deepend_on_tool_check() {
    tools="jq xxd hexdump"
    for tool in $(echo ${tools}); do
        which ${tool} &>/dev/null || out_err "no ${tool} found, please install ${tool} first"
    done
}

deepend_on_tool_check
gen_key_image
