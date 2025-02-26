#!/usr/bin/env bash
set -euxo pipefail

TOOLS_DIR=yocto-tools

mkdir -p yocto-tools
pushd yocto-tools

az artifacts universal download \
  --organization "https://dev.azure.com/bosch-denso-common/" \
  --project "1e6234f2-6108-4c10-bf3b-6e741ea55ee6" \
  --scope project \
  --feed "yocto-development-tools" \
  --name "yocto-dev-tools-qemux86-64" \
  --version "3.5.0-202206b4" \
  --path .

popd
