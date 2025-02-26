#!/bin/bash

set -x
echo "Make sure that the login is done correctly (on az) before running!"

## first setup: ensure ara-dev is installed with the latest version
pip install ara-dev --upgrade
ara-dev --install-completion bash
source ~/.bashrc

## second... install conan dependencies
#linux_qemu_x86
ara-dev setup --install-variant-package --variant prp_class1_linux_qemu_x86 && ara-dev install-deps
#qnx_qemu_x86
ara-dev setup --install-variant-package --variant prp_class1_qnx_qemu_x86 && ara-dev install-deps
#linux_rcarh3
ara-dev setup --install-variant-package --variant prp_class1_linux_rcarh3 && ara-dev install-deps
#qnx_rcarh3
ara-dev setup --install-variant-package --variant prp_class1_qnx_rcarh3 && ara-dev install-deps

file=$(tar -xzvf coverity-license-token.tar.gz)

## cleanup bosch license.config (existing)

rm -fr /home/$USER/.conan/data/coverity/2023.6.0/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/bin/license.config

## add denso license file

cp "${file}" /home/$USER/.conan/data/coverity/2023.6.0/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/bin/
