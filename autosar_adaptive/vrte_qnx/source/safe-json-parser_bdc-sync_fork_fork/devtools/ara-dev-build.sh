#! /bin/sh
set -e

doTest () {
    ara-dev build-test-binaries -t $1 --install
    ara-dev build-test-environment -t $1
    ara-dev run-tests -t $1
}

ara-dev variants install -e [^2.0.0]@vrte-ci/stable
ara-dev setup -b ara-dev-config.yaml -v prp_class1_qnx_qemu_x86 -d VRTEonQNX
ara-dev build-software-binaries --install

doTest "binary"
#doTest "component"
doTest "unit"

ara-dev cc run
ara-dev sca run
