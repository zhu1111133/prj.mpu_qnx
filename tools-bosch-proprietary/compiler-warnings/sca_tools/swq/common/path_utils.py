# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: 	path_utils.py
# ----------------------------------------------------------------------------
"""Helper functions to compare and cleans-up file paths"""

import os
import re

from swq.common.constants import IS_WINDOWS


def cleanup(filepath: str, root: str) -> str:
    """ Converting all kinds of paths to absolute paths of just one format """

    # First, we need to know if the path is relative or absolute.
    # The obvious thing to do is to call os.path.isabs(). But it's
    # not that simple. Because on Windows, a path like C:\ is considered
    # absolute. While on Linux, it'll think it's relative. And yes
    # sometimes we need to parse logs that were generated on different
    # machines. So even if the files do not exist on this machine and
    # even if it's a different OS, we still need to be able to parse it.
    # So we need a regular expression that tells us if this is an absolute
    # windows path. Which usually starts with a letter then a colon:
    windows_drives = re.compile(r"^(\w)\:[\\\/]+")

    # Here determining if a path is relative or absolute. And the only
    # exception is windows paths.
    is_relative = True
    if windows_drives.search(filepath):
        is_relative = False
    elif os.path.isabs(filepath):
        is_relative = False
    else:
        is_relative = True

    # If it's relative, we'll need to attach the root path to it. And now
    # it should be absolute. We assume that the root is always absolute
    if is_relative:
        filepath = os.path.join(root, filepath)

    # We need to unify how the paths look. Window uses backslashes. And
    # sometimes with multiple layers of escape characters. So we're going
    # to remove all that and replace them with forward slashes.
    slashes = re.compile(r"[\\\/]+")
    filepath = slashes.sub("/", filepath)

    # And any windows absolute paths will be replaced with forward slashes
    # as well. So C:\folder becomes /C/folder. Since different windows shells
    # have different styles, we'll unify it to the closest one to Linux which
    # is the git bash style.
    filepath = windows_drives.sub(r"/\1/", filepath)

    # Now we'll normalize the paths. So any ../ or ./ in the path should be
    # resolved so we have a direct path without going in and out of other
    # directories.
    filepath = os.path.normpath(filepath)

    # On Windows normpath converts all forward slashes to backward slashes
    # so converting them back to forward again.
    if IS_WINDOWS:
        filepath = slashes.sub("/", filepath)

    # Returning the cleaned-up absolute path.
    return filepath


def same_file(path1: str, path2: str, root: str) -> bool:
    """ Checking if two file paths are the same file or not """

    # The obvious thing to do is to call os.path.samefile(). But this function
    # requires the file to actually exist on this machine. And we might run the
    # script on a log that's generated on another machine. So we'll need to
    # cleanup both paths using the cleanupPath function and make a
    # case-insensitive comparison. Of course under Linux files should be case
    # sensitive. But there's no way of telling if we're actually on Windows or
    # Linux. Even if a path looks like /c/my_project, it could still be in
    # a folder called "c" in the root directory on Linux. And if someone has
    # two files in the same directory under the same name but different cases,
    # it's their fault. Nobody should do that.
    return cleanup(path1, root).casefold() == cleanup(path2, root).casefold()
