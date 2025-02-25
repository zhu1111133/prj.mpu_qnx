# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_path_utils.py
# ----------------------------------------------------------------------------
"""Tests for path utils"""

from unittest import TestCase

from swq.common import path_utils


class TestPathUtils(TestCase):
    """TestPathUtils class"""

    def setUp(self) -> None:
        pass

    def test_01(self):
        """Tests Linux absolute path conversions"""
        self.assertEqual(
            path_utils.cleanup(
                r"/home/user1/dir1/../dir2/../../user2/dir3/./file.txt",
                r""),
            r"/home/user2/dir3/file.txt")

    def test_02(self):
        """Tests Linux relative path conversions"""
        self.assertEqual(
            path_utils.cleanup(
                r"./../../user2/dir3/file.txt",
                r"/home/user1/project/"),
            r"/home/user2/dir3/file.txt")

    def test_03(self):
        """Tests Windows absolute path conversions"""
        self.assertEqual(
            path_utils.cleanup(
                r"C:\\\\workspace/project\\src\\\\../test\file.txt",
                r""),
            r"/C/workspace/project/test/file.txt")

    def test_04(self):
        """Tests Windows relative path conversions"""
        self.assertEqual(
            path_utils.cleanup(
                r"src\\\\..\test/file.txt",
                r"C:/workspace\project"),
            r"/C/workspace/project/test/file.txt")

    def test_05(self):
        """Tests the compare function with equal absolute paths"""
        self.assertEqual(
            path_utils.same_file(
                r"C:\\\\workspace/readme.txt",
                r"/c/WORKSPACE/src/../README.txt",
                r""
            ), True)

    def test_06(self):
        """Tests the compare function with non-equal absolute paths"""
        self.assertEqual(
            path_utils.same_file(
                r"C:\\\\workspace/src/readme.txt",
                r"/c/WORKSPACE/src/../README.txt",
                r""
            ), False)

    def test_07(self):
        """Tests the compare function with equal relative paths"""
        self.assertEqual(
            path_utils.same_file(
                r"/C/workspace/project/src\\\\readme.txt",
                r"src\\\\readme.txt",
                r"C:/workspace\\\\project/src/.."
            ), True)

    def test_08(self):
        """Tests the compare function with non-equal relative paths"""
        self.assertEqual(
            path_utils.same_file(
                r"/C/workspace/project/src\\\\../readme.txt",
                r"src\\\\readme.txt",
                r"C:/workspace\\\\project/src/.."
            ), False)
