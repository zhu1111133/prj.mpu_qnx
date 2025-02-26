import pytest
import os

import pete.lib.utils as utils

test_tmp_dir = os.path.join(os.path.dirname(__file__), "_test")


def test_run_shell_cmd_no_error():
    """Initialize TokenReplacer with constructor params and do some replacements."""
    utils.run_cmd("echo This is stdout;>&2 echo This is stderr", shell=True)


def test_run_shell_cmd_error():
    """Initialize TokenReplacer with constructor params and do some replacements."""
    with pytest.raises(Exception):
        utils.run_cmd("echo This is stdout;>&2 echo This is stderr;exit 1", shell=True)


if __name__ == "__main__":
    test_run_shell_cmd_no_error()
    test_run_shell_cmd_error()
