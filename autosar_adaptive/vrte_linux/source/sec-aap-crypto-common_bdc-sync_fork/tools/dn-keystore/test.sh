#!/bin/bash

set -e

keystore_input_path="../../tests/VRTE_QT/config/seccfg/keystore.json"

# encode keystore.json into keystore_dir/ directory
./dn-keystore encode -o keystore_dir $keystore_input_path

# decode keystore_dir/ directory into output.json
./dn-keystore decode -o output.json keystore_dir/

# keystore.json must be the same as output.json
diff -u $keystore_input_path output.json
