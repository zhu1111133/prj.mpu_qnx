#!/bin/bash
set -x

find ../../../_build/tests/BTs_DSOMEIP/ -type f -name 'Machine*.json' -exec echo '{}' \; -exec ./hex2dec.py '{}' \;
