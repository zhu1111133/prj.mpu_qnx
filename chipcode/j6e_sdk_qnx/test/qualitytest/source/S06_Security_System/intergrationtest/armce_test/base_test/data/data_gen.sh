#! /bin/sh

blk_size=$1
blk_count=$2
file_name=$3
#dd if=/dev/zero bs=$1 count=$2 | tr "\000" "1" > $3
dd if=/dev/urandom bs=$1 count=$2 > tmp1.txt
xxd -p tmp1.txt > tmp2.txt

cat tmp2.txt | xargs echo -n > tmp3.txt
sed 's/ //g' tmp3.txt > tmp4.txt
dd if=./tmp4.txt bs=$1 count=$2 > $3

rm tmp1.txt tmp2.txt tmp3.txt tmp4.txt
