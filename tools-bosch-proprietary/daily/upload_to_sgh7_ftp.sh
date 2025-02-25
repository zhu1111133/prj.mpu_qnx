#!/bin/bash
#

for i in "$@"; do
    echo $i
done
sgh7_ftp_public_USER=$1
sgh7_ftp_public_PASSWORD=$2
sgh7_ftp_host=$3
source_file=$4
target_path=$5

lftp -u ${sgh7_ftp_public_USER},${sgh7_ftp_public_PASSWORD} ftp://${sgh7_ftp_host}<<EOF
mkdir -p ${target_path}
put ${source_file} -o  ${target_path}
bye
EOF
