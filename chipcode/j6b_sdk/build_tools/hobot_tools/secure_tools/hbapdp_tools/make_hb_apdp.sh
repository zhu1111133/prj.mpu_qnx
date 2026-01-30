#!/bin/bash


while read line; do
        echo $line | rev | fold -w 2 | rev | tr -d '\n' | rev | fold -w 8 | rev | tr -d '\n' | xxd -p -r >> uidlist
done < uidlist.txt

echo -n -e '\x70\x64\x70\x61' > output.bin
cat perm >> output.bin
file_length=$(stat -c%s "uidlist")
uid_length=$(expr ${file_length} / 16)
hex_length=$(printf '%08x' "$uid_length")
hex_length=$(echo "$hex_length" | rev | fold -w 2 | rev | tr -d '\n')
echo "$hex_length" | xxd -r -p >> output.bin

cat uidlist >> output.bin

echo -n -e '\x2a\x86\x48\xce' >> output.bin
echo -n -e '\x3d\x04\x03\x02' >> output.bin

xxd output.bin
openssl sha256 output.bin

openssl dgst -sha256 -sign ${PART_CRYPT_KEY_PATH}/keyimage/ec_cert.key -out hb_apdp.sig output.bin
openssl asn1parse -inform DER -in hb_apdp.sig | awk 'NR==2 {print $7}' | cut -c 2- | xxd -r -p > hb_apdp.data
openssl asn1parse -inform DER -in hb_apdp.sig | awk 'NR==3 {print $7}' | cut -c 2- | xxd -r -p >> hb_apdp.data
cat output.bin > hb_apdp.bin
cat hb_apdp.data >> hb_apdp.bin
ls -l hb_apdp.bin
dd if=/dev/zero of=hb_apdp.img bs=256k count=1
dd if=hb_apdp.bin of=hb_apdp.img conv=notrunc
rm hb_apdp.data hb_apdp.sig output.bin hb_apdp.bin uidlist
