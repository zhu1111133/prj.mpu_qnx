#!/usr/bin/env bash

script_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" &>/dev/null && pwd -P)

pushd ${script_dir}

curl -s https://raw.githubusercontent.com/schspa/script/master/trigger-gitlab-build.py | python3 - \
      --url http://hznas.hobot.cc/gitlab --project 9 --ref dev-j6 \
      --trigger_token ${HZ_GITLAB_ATF_TRIGGER_TOKEN} \
      --private_token ${HZ_GITLAB_PRIVATE_TOKEN} \
      --jobname build --output test.zip

unzip -o test.zip
cp -rvf build/j6x/debug/bl31.bin ./j6e/debug/
cp -rvf build/j6x/debug/bl31/bl31.elf ./j6e/debug/
cp -rvf build/j6x/release/bl31.bin ./j6e/release/
cp -rvf build/j6x/release/bl31/bl31.elf ./j6e/release/
rm -rf build
rm test.zip

popd
