import pete_com

import os


def test_BT_FakeSomeIp_qemu_qnx_standalone():
    os.chdir(os.path.dirname(__file__))
    argv = "-m ../machines_qemu_qnx_standalone.json -o _test_qemu_qnx_standalone".split(" ")
    assert pete_com.run(argv=argv) == 0


def test_BT_FakeSomeIp_qemu_qnx_vvc():
    """Run BT_FakeSomeIp with a vvc machine server."""
    os.chdir(os.path.dirname(__file__))
    argv = "-m ../machines_qemu_qnx_vvc.json -o _test_qemu_qnx_vvc".split(" ")
    assert pete_com.run(argv=argv) == 0


if __name__ == "__main__":
    test_BT_FakeSomeIp_qemu_qnx_standalone()
    test_BT_FakeSomeIp_qemu_qnx_vvc()
