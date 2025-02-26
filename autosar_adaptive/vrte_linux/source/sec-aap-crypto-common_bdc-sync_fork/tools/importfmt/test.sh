#!/bin/bash

set -e
set -x

./cmd/importfmt/importfmt encode -o output.bin example.json
cat output.bin | ./cmd/importfmt/importfmt decode -o output.json

diff -u example.json output.json
