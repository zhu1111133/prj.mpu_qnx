#!/bin/bash

JSON_FILE="efuse_keyregion.json"
SLOTNAME=AES_MidTrim_CHERY_HRK_V01
print_usage () {
    echo -en "Use -P to define the vendor. jetour/zeekr/dongfeng/baic/ghac/lynkco\n"
}

while getopts :P: OPT
do
    case $OPT in
        P)
            CUSTOMER=$OPTARG
            ;;
        ?)
            echo "ERROR: unknown parameter \"$OPT\""
            exit 1
            ;;
    esac
done

if [[ "$CUSTOMER" == dongfeng ]]; then
    SLOTNAME=AES_MidTrim_DFL_HRK_V01
elif  [[ "$CUSTOMER" == zeekr ]]; then
    SLOTNAME=AES_MidTrim_GEELY_HRK_V01
elif  [[ "$CUSTOMER" == baic ]]; then
    SLOTNAME=AES_MidTrim_BAIC_HRK_V01
elif  [[ "$CUSTOMER" == jetour ]]; then
    SLOTNAME=AES_MidTrim_CHERY_HRK_V01
else
    echo "Unknow project."
    exit 1
fi

if [ -f "${PART_CRYPT_KEY_PATH}/efuse/efuse_keyregion.json" ];then
	cp ${PART_CRYPT_KEY_PATH}/efuse/efuse_keyregion.json ./
fi

echo "SLOTNAME is " "${SLOTNAME}"
password=$(/usr/bin/testpbdpclient --get-password --slot-name ${SLOTNAME} --context 48534D494D4147455F454E4352595054494F4E5F4B4559 --token-passwd <<< "your_token_password")

if [[ -z "$password" ]]; then
    echo "Failed to retrieve the password."
    exit 1
fi

hex_array=()
length=${#password}

for ((i = 0; i < length; i += 8)); do
    chunk=${password:i:8}

    little_endian_chunk="${chunk:6:2}${chunk:4:2}${chunk:2:2}${chunk:0:2}"

    hex_array+=("0x${little_endian_chunk:0:2}" "0x${little_endian_chunk:2:2}" "0x${little_endian_chunk:4:2}" "0x${little_endian_chunk:6:2}")
done

new_keystr=$(IFS=", "; echo "${hex_array[*]}")

cp "$JSON_FILE" "${JSON_FILE}.bak"

jq --arg newKeyStr "$new_keystr" '
  .HRKRegion[].KeyStr = $newKeyStr
' "$JSON_FILE" > temp.json && mv temp.json "$JSON_FILE"

if [[ $? -eq 0 ]]; then
    echo "Updated HRK in JSON successfully!"
    ./run.sh
    mv "${JSON_FILE}.bak" "$JSON_FILE" 
else
    echo "Failed to update JSON."
    mv "${JSON_FILE}.bak" "$JSON_FILE"
fi

