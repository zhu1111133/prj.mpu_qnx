#!/bin/bash

function decode() {
    local root_type=$1
    local input=$2

    ./flatc \
        --strict-json \
        --root-type $root_type \
        -o json \
        --raw-binary \
        --defaults-json \
        -t \
        dn_keystore_schema.fbs -- output/$input
}

rm -rf json/

decode dn.keystore.Header1 header1
decode dn.keystore.Header2 header2
