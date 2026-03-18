#!/usr/bin/env bash
# set -x   

debug_log="false"
little_end="true"
rec_suffix=""
json_file=""
PART_BUILD_WITH_KMS_KEYS="n"
LOCAL_KEYIMAGE_BUILD_WITH_KMS_KEYS="y"
CUSTOMER_ARG=""

function help() {
    echo "  Usage: $1 [debug] [bigend|littleend] [recovery] [json_file] --kms [y|n] -P <customer>"
    echo "  debug        : Enable debug logs"
    echo "  bigend       : Use big-endian format"
    echo "  littleend    : Use little-endian format (default)"
    echo "  recovery     : Generate recovery keyimage (affects filenames/params)"
    echo "  json_file    : JSON description file (optional, default: key_image.json)"
    echo "  --kms        : Enable(y) / Disable(n) KMS key derivation"
    echo "  -P           : Customer/Project name (ppj_fvg4|cpj_nissan|cpj_msil|cpj_isuzu|cpj_byd|cpj_chery|cpj_ghac|cpj_gwm|cpj_jetour)"
    exit 1
}

# ---------- Parse arguments ----------
while [[ $# -gt 0 ]]; do
    case "$1" in
        debug)
            debug_log="true"
            shift
            ;;
        bigend)
            little_end="false"
            shift
            ;;
        littleend)
            little_end="true"
            shift
            ;;
        recovery)
            rec_suffix="_r"
            shift
            ;;
        --kms)
            if [[ "$2" == "y" || "$2" == "Y" ]]; then
                PART_BUILD_WITH_KMS_KEYS="y"
            elif [[ "$2" == "n" || "$2" == "N" ]]; then
                PART_BUILD_WITH_KMS_KEYS="n"
            else
                echo "ERR: Invalid value for --kms. Use y or n."
                exit 1
            fi
            shift 2
            ;;
        -P)
            if [ -z "$2" ]; then
                echo "ERR: -P requires a customer name argument"
                help
            fi
            CUSTOMER_ARG="$2"
            shift 2
            ;;
        *.json)
            json_file="$1"
            shift
            ;;
        help|-h|--help)
            help
            ;;
        *)
            echo "WARNING: Unknown argument: $1"
            shift
            ;;
    esac
done

# Set default JSON file if not provided
if [ -z "${json_file}" ]; then
    json_file="key_image.json"
    echo "INFO: Using default JSON file: ${json_file}"
fi

script_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Determine customer name priority: -P argument > environment > customer.conf > default
if [ -n "${CUSTOMER_ARG}" ]; then
    RB_CUSTOMER_NAME="${CUSTOMER_ARG}"
    echo "INFO: Customer selected from -P argument: ${RB_CUSTOMER_NAME}"
elif [ -n "${RB_CUSTOMER_NAME}" ]; then
    echo "INFO: Customer from environment variable: ${RB_CUSTOMER_NAME}"
elif [ -f "${script_dir}/customer.conf" ]; then
    source "${script_dir}/customer.conf"
    RB_CUSTOMER_NAME="${RB_CUSTOMER_NAME:-ppj_fvg4}"
    echo "INFO: Customer from customer.conf: ${RB_CUSTOMER_NAME}"
else
    RB_CUSTOMER_NAME="ppj_fvg4"
    echo "INFO: Using default customer: ${RB_CUSTOMER_NAME}"
fi

export RB_CUSTOMER_NAME
echo "INFO: Selected customer = ${RB_CUSTOMER_NAME}"

# Validate customer and select base path
case "${RB_CUSTOMER_NAME}" in
    ppj_fvg4)
        CUSTOMER_BASE_DIR="${script_dir}/platform"
        ;;
    cpj_nissan)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_nissan"
        ;;
    cpj_msil)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_msil"
        ;;
    cpj_isuzu)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_isuzu"
        ;;
    cpj_byd)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_byd"
        ;;
    cpj_chery)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_chery"
        ;;
    cpj_ghac)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_ghac"
        ;;
    cpj_gwm)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_gwm"
        ;;
    cpj_jetour)
        CUSTOMER_BASE_DIR="${script_dir}/customer/cpj_jetour"
        ;;
    *)
        if [ -d "${script_dir}/customer/${RB_CUSTOMER_NAME}" ]; then
            CUSTOMER_BASE_DIR="${script_dir}/customer/${RB_CUSTOMER_NAME}"
        else
            echo "ERR: Unknown customer '${RB_CUSTOMER_NAME}'"
            echo "Allowed values: ppj_fvg4 | cpj_nissan | cpj_msil | cpj_isuzu | cpj_byd | cpj_chery | cpj_ghac | cpj_gwm | cpj_jetour"
            exit 1
        fi
        ;;
esac

exec > >(tee "${script_dir}/customer/${RB_CUSTOMER_NAME}/log.txt") 2>&1

export RB_CUSTOMER_NAME
export CUSTOMER_BASE_DIR

echo "INFO: Customer base dir = ${CUSTOMER_BASE_DIR}"
echo "INFO: Exported RB_CUSTOMER_NAME=${RB_CUSTOMER_NAME} for KMS auto-detection"

if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
    echo "INFO: Build with KMS ON"
    out_dir="${CUSTOMER_BASE_DIR}/out/kmson"
else
    echo "INFO: Build with KMS keys OFF"
    out_dir="${CUSTOMER_BASE_DIR}/out/kmsoff"
fi

target_name="keyimage${rec_suffix}.bin"
json_path="${CUSTOMER_BASE_DIR}/keys/${json_file}"
echo "INFO: little-end mode: ${little_end}"
echo "target name: ${target_name}"
echo "key_image_json: ${json_file}"

# check JSON file exists
if [ ! -f "${json_path}" ]; then
    echo "ERR: JSON file not found: ${json_file}"
    exit 1
fi

# read JSON into a variable
json="$(cat "${json_path}")"

# keys used in JSON
key_image_header_key="key_image_header"
key_image_header_size_key="key_image_header_size"
key_material_header_element_prefix="key_material_header_element_"
key_material_header_size_key="key_material_header_size"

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

function get_key_file() {
    local header="$1"
    local key_name="$(get_json_data "${header}.KeyFileName")"

    local file="${CUSTOMER_BASE_DIR}/keys/${key_name}"

    [ -f "${file}" ] || out_err "${file} nonexistent"

    echo "${file}"
}

function gen_key_image_header() {
    local element="$1"
    local file="${out_dir}/${element}"
    local header="${element}"
    local size="${key_image_header_size_key}"

    rm -f "${file}" 2>/dev/null

    gen_hex_file "$(get_json_data "${header}.Magic")" "$(get_json_data "${size}.Magic")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyCount")" "$(get_json_data "${size}.KeyCount")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyMaterialHeaderOffset")" "$(get_json_data "${size}.KeyMaterialHeaderOffset")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyMaterialHeaderLen")" "$(get_json_data "${size}.KeyMaterialHeaderLen")" "${file}"
    gen_hex_file "$(get_json_data "${header}.Reserve")" "$(get_json_data "${size}.Reserve")" "${file}"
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
    local start_marker="$5"
    local end_marker="$6"
    local key=""
    local pubin=""
    echo "$@" | grep -q onlypub && pubin="-pubin"
    if [ -z "${end_marker}" ]; then
        key=$(openssl pkey -in ${key_file} ${pubin} -text | grep "${start_marker}" -A 1000 | grep -v "${start_marker}" | tr -d ' \n:')
    else
        key=$(openssl pkey -in ${key_file} ${pubin} -text | grep "${start_marker}" -A 1000 | grep -v "${start_marker}" | grep "${end_marker}" -B 1000 |  grep -v "${end_marker}" | tr -d ' \n:')
    fi
    echo "$@" | grep -wq removeflag && key=$(echo -en "${key}" | cut -c 3-)
    echo "$@" | grep -q RSA && echo -en "${key}" | grep -q ^00 && key=$(echo -en "${key}" | cut -c 3-)
    key=$(printf "%0$((${keylen} * 2))s" "$key" | tr ' ' '0')
    echo "$@" | grep -q RSA && key=$(echo "$key" | rev | fold -w 2 | rev | tr -d '\n')
    cmd_debug "printf '%s\n' \"${key_name} ${key}\""
    write_key ${key} ${write_file}
}

function gen_key_material() {
    local element="$1"
    local file="${out_dir}/${element}"
    local header="${element}"
    local key_type="$(get_json_data "${header}.KeyTypeName")"
    local KeyLen=$(($(get_json_data ${header}.KeyBitLen) / 8))
    cmd_debug "printf '%s\n' \"Processing key element ${element} type ${key_type}\""

    if [ "${key_type}" == "AES" ]; then
        local key_file="$(get_key_file "${header}")"
        local key_file_basename
        key_file_basename="$(basename "${key_file}")"

        local param=""
        if [ "${PART_BUILD_WITH_KMS_KEYS}" == "y" ]; then
            # use kms
            # choose KMS param based on basename and recovery suffix
            if [[ "${key_file_basename}" == *"AES_256_for_sbl_in_keyimage"* ]] && ["${LOCAL_KEYIMAGE_BUILD_WITH_KMS_KEYS}" == "n"]; then
                if [ -z "${rec_suffix}" ]; then
                    param='sbl_encrypt'
                else
                    param='sbl_r_encrypt'
                fi
            elif [[ "${key_file_basename}" == *"AES_256_for_keystore_in_keyimage"* ]] && [ "${LOCAL_KEYIMAGE_BUILD_WITH_KMS_KEYS}" == "y" ]; then
                if [ -z "${rec_suffix}" ]; then
                    param='keystore_encrypt'
                else
                    param=''
                fi
            fi
        fi

        if [ -n "${param}" ]; then
            echo "INFO: deriving key using KMS param: ${param}"
            export PYTHONPATH="${script_dir}/../kms/script:${PYTHONPATH}"
            python -u - <<PYEOF
import sys, os
script_dir = os.path.dirname(os.path.abspath(__file__))
#sys.path.append(os.path.join(script_dir, "script"))
sys.path.insert(0, "${script_dir}/../kms/script")
from kms_keyderive_mcu import do_key_deriving_kms
print("imported kms_keyderive_mcu from:", __import__("kms_keyderive_mcu").__file__)
key_hex = do_key_deriving_kms("${param}")
print("KMS returned key_hex:", key_hex)   
with open("${out_dir}/temp.txt", "w") as f:
    f.write(key_hex or "")
PYEOF
            status=$?
            if [ $status -eq 0 ] && [ -f "${out_dir}/temp.txt" ]; then
                key="$(cat "${out_dir}/temp.txt")"
                rm -f "${out_dir}/temp.txt"
                echo "kimg get sbl key value successfully"
            else
                out_err "Failed to derive key from KMS (status ${status})"
            fi
        else
            # use local key
            if [[ "${key_file_basename}" == *"AES_256_for_sbl_in_keyimage"* ]] && [ -n "${rec_suffix}" ]; then
                key_file="${key_file/AES_256_for_sbl/AES_256_for_sbl_r}"
            fi
            local key="$(cat "${key_file}")"
        fi

        cmd_debug "echo ${key_type} ${key}"
        write_key "${key}" "${file}" 
        local key_len=$(echo -en "${key}" | wc -c | awk '{print $1/2}')
        local add_len=$((32 - key_len))
        gen_hex_file 0x00 "${add_len}" "${file}"

    elif [ "${key_type}" == "SM4" ]; then
        local key_file="$(get_key_file "${header}")"
        local key="$(cat ${key_file})"
        cmd_debug "echo ${key_type} ${key}"
        write_key ${key} ${file}
	    local key_len=$(echo -en ${key} | wc -c | awk '{print $1/2}')
        local add_len=$((32 - key_len))
        gen_hex_file 0x00 ${add_len} ${file}

    elif [ "${key_type}" == "CERT" ]; then
        local key_file="$(get_key_file "${header}")"
        local key="$(xxd -p "${key_file}" | tr -d '\n')"
        cmd_debug "echo ${key_type} ${key}"
        write_key "${key}" "${file}"
        # 0 at the end of the key
        local key_len=$(echo -en ${key} | wc -c | awk '{print $1/2}')
        local add_len=$((1024 - key_len))
        gen_hex_file 0x00 ${add_len} ${file}

    elif [ "${key_type}" == "ECDSA" ]; then
        local key_file="$(get_key_file "${header}")"
        write_key_by_openssl "pub_key" "${file}" "${key_file}" "$((${KeyLen} * 2))"  "pub:" "ASN1 OID:" removeflag
        write_key_by_openssl "priv_key" "${file}" "${key_file}" "${KeyLen}" "priv:" "pub:"

    elif [ "${key_type}" == "ECDSA_PUB" ]; then
        local key_file="$(get_key_file "${header}")"
        write_key_by_openssl "pub_key" "${file}" "${key_file}" "$((${KeyLen} * 2))"  "pub:" "ASN1 OID:" removeflag onlypub

    elif [ "${key_type}" == "RSA" ]; then
        local key_file="$(get_key_file "${header}")"
        write_key_by_openssl "RSAmodulus" "${file}" "${key_file}" "${KeyLen}"  "modulus:" "publicExponent:" RSA
        local publicExponent="$(openssl pkey -in "${key_file}" -text 2>/dev/null | grep "publicExponent:" | tr -d '()' | awk '{print $NF}')"
        cmd_debug "printf '%s\n' \"publicExponent: ${publicExponent}\""
        gen_hex_file "${publicExponent}" 0x20 "${file}"
        write_key_by_openssl "RSAprime1" "${file}" "${key_file}" "$((${KeyLen} / 2))"  "prime1:" "prime2:" RSA
        write_key_by_openssl "RSAprime2" "${file}" "${key_file}" "$((${KeyLen} / 2))"  "prime2:" "exponent1:" RSA
        write_key_by_openssl "RSAexponent1" "${file}" "${key_file}" "$((${KeyLen} / 2))"  "exponent1:" "exponent2:" RSA
        write_key_by_openssl "RSAexponent2" "${file}" "${key_file}" "$((${KeyLen} / 2))"  "exponent2:" "coefficient:" RSA
        write_key_by_openssl "RSAcoefficient" ${file} ${key_file} $((${KeyLen} / 2)) "coefficient:" RSA
        write_key_by_openssl "RSAprivateExponent" "${file}" "${key_file}" "${KeyLen}"  "privateExponent:" "prime1:" RSA

    elif [ "${key_type}" == "RSA_PUB" ]; then
        local key_file="$(get_key_file "${header}")"
        write_key_by_openssl "RSAmodulus" "${file}" "${key_file}" "${KeyLen}"  "Modulus:" "Exponent:" onlypub
        local publicExponent="$(openssl pkey -in "${key_file}" -pubin -text 2>/dev/null | grep "Exponent:" | tr -d '()' | awk '{print $NF}')"
        cmd_debug "printf '%s\n' \"publicExponent: ${publicExponent}\""
        gen_hex_file "${publicExponent}" 0x20 "${file}"
    else
        out_err "Unknown key type: ${key_type}"
    fi
}

function gen_key_material_header() {
    local element="$1"
    local file="${out_dir}/${element}"
    local header="${element}"
    local size="${key_material_header_size_key}"

    rm -f "${file}" 2>/dev/null
    gen_hex_file "$(get_json_data "${header}.KeyNo")" "$(get_json_data "${size}.KeyNo")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyVersion")" "$(get_json_data "${size}.KeyVersion")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyType")" "$(get_json_data "${size}.KeyType")" "${file}"
    gen_hex_file "$(get_json_data "${header}.CurveType")" "$(get_json_data "${size}.CurveType")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyBitLen")" "$(get_json_data "${size}.KeyBitLen")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyElmLen0")" "$(get_json_data "${size}.KeyElmLen0")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyElmLen1")" "$(get_json_data "${size}.KeyElmLen1")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyElmLen2")" "$(get_json_data "${size}.KeyElmLen2")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyUsage")" "$(get_json_data "${size}.KeyUsage")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyFlags")" "$(get_json_data "${size}.KeyFlags")" "${file}"
    gen_hex_file "$(get_json_data "${header}.KeyOwner")" "$(get_json_data "${size}.KeyOwner")" "${file}"
    gen_hex_file "$(get_json_data "${header}.Reserve")" "$(get_json_data "${size}.Reserve")" "${file}"
}

function scan_key_image_json() {
    echo "generate ${key_image_header_key} ..."
    gen_key_image_header "${key_image_header_key}"

    key_material_header_element=$(get_json_data | grep ${key_material_header_element_prefix} | grep { | awk -F ':' '{print $1}')

    for element in ${key_material_header_element}; do
        echo "generate ${element} ..."
        gen_key_material_header "${element}"
        gen_key_material "${element}"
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

function depend_on_tool_check() {
    tools="jq xxd hexdump"
    for tool in $(echo ${tools}); do
        which ${tool} &>/dev/null || out_err "no ${tool} found, please install ${tool} first"
    done
}

depend_on_tool_check
gen_key_image
