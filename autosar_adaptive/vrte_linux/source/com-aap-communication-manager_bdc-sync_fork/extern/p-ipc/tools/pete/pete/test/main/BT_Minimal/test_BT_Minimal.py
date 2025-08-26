
import pete

import os


def test_BT_Minimal_qemu_qnx_standalone():
    """Run BT_Minimal with a standalone machine server."""
    os.chdir(os.path.dirname(__file__))
    argv = "-m ../machines_qemu_qnx_standalone.json -o _test_qemu_qnx_standalone".split(" ")
    assert pete.run(argv=argv) == 0


def test_BT_Minimal_qemu_qnx_vvc():
    """Run BT_Minimal with a vvc machine server."""
    os.chdir(os.path.dirname(__file__))
    argv = "-m ../machines_qemu_qnx_vvc.json -o _test_qemu_qnx_vvc".split(" ")
    assert pete.run(argv=argv) == 0


if __name__ == "__main__":
    test_BT_Minimal_qemu_qnx_standalone()
    test_BT_Minimal_qemu_qnx_vvc()
