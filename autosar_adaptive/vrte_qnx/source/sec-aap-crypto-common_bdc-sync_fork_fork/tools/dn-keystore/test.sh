#!/bin/bash

set -ex

test_keystore() {
    keystore_input_path="../../tests/VRTE_BT/config/seccfg/keystore.json"

    rm -rf out/

    # encode keystore.json into keystore_dir/ directory
    ./dn-keystore encode -o out $keystore_input_path

    # decode keystore_dir/ directory into output.json
    ./dn-keystore decode -o output.json out/keystore

    # keystore.json must be the same as output.json
    diff -u $keystore_input_path output.json
}

test_crypto_provider() {
    ./dn-keystore gen-cp-map -v -o out ../../tests/VRTE_BT/CryptoQtManifest/Manifest/
    strings out/crypto_provider/crypto_provider_mappings.bin
}

test_keystore
test_crypto_provider
