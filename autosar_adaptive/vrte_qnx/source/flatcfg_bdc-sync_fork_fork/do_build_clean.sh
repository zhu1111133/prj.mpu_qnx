#!/bin/bash -e
set -euo pipefail
# @copyright 2021 Robert Bosch GmbH. All rights reserved.

echo -e "Script:\t"    $0
echo -e "Date:\t"      $(date)
echo -e "Node:\t"      $(hostname)
echo -e "User:\t"      $USER
echo

ROOT_DIR=$(git rev-parse --show-toplevel)

rm -rf "${ROOT_DIR}"/_build_*
rm -rf "${ROOT_DIR}"/_bin_*

echo "done"
