""" Tests for qac/filesystem/filesystem_utils.py """
from os import getcwd
from os.path import join as path_join, normpath as path_normpath

from unittest import TestCase
from unittest.mock import patch
from swq.common.filesystem.filesystem_utils import check_if_project_exists, \
    get_files_with_extensions
from swq.common.return_codes import RC_PROJECT_DOES_NOT_EXIST


def mock_walk(path):
    """ Mock for os.walk function """
    result = []

    def func(entrypoint, struct):
        cwd = path_normpath(entrypoint)
        dirs = list(struct["dirs"].keys())
        files = struct["files"]
        result.append((cwd, dirs, files))

        for dir_name in struct["dirs"]:
            entry = path_join(cwd, dir_name)
            substruct = struct["dirs"][dir_name]
            func(entry, substruct)

    content = {
        "dirs": {
            "code": {
                "dirs": {
                    "module1": {
                        "dirs": {},
                        "files":
                        ["mod1.cpp", "mod1.c", "mod1h.h", "mod1hpp.hpp"]
                    },
                    "module2": {
                        "dirs": {},
                        "files":
                        ["mod2.cpp", "mod2.c", "mod2h.h", "mod2hpp.hpp"]
                    }
                },
                "files": [
                    "fileA.cpp", "fileB.c", "fileC.h", "fileD.hpp",
                    "testDrive.c"
                ]
            },
            "test": {
                "dirs": {
                    "testModule1": {
                        "dirs": {},
                        "files": ["test_mod1.cpp", "test_mod1.c"]
                    },
                    "testModule2": {
                        "dirs": {},
                        "files": ["test_mod2.cpp", "test_mod2.c"]
                    }
                },
                "files": ["test_common.cpp", "test_commonC.c"]
            }
        },
        "files": ["readme.md", "changelog.md"]
    }

    func(path, content)
    return result


class TestFilesystemUtils(TestCase):
    """Test filesystem utils"""
    @patch('swq.common.filesystem.filesystem_utils.LOGGER', create=True)
    def test_check_if_project_exists(self, logger):
        """ Test check_if_project_exists() with real path """
        self.assertIsNone(check_if_project_exists(getcwd()))
        logger.assert_not_called()

    @patch('swq.common.filesystem.filesystem_utils.LOGGER', create=True)
    def test_check_if_project_not_exists(self, logger):
        """ Test check_if_project_exists() with unexisting path """
        with self.assertRaises(SystemExit) as expected_exception:
            check_if_project_exists('directory/not/exist')
        self.assertEqual(expected_exception.exception.code,
                         RC_PROJECT_DOES_NOT_EXIST)
        logger.error.assert_called()

    def test_get_files_with_extensions(self):
        """ Test get_files_with_extensions() """
        repo_root = path_normpath('repo/root')

        with patch('swq.common.filesystem.filesystem_utils.walk',
                   new=mock_walk):
            actual = get_files_with_extensions(repo_root, ['.c'])
            self.assertEqual(len(actual), 7)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(repo_root, ['.c', '.cpp'])
            self.assertEqual(len(actual), 13)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(
                repo_root, ['.c', '.cpp'],
                excludes=['test_common.cpp', 'test_commonC.c'])
            self.assertEqual(len(actual), 11)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(
                repo_root, ['.c', '.cpp'],
                excludes=['test_common.cpp', 'testModule2'])
            self.assertEqual(len(actual), 10)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(repo_root, ['.c', '.cpp'],
                                               excludes=['test/testModule2'])
            self.assertEqual(len(actual), 11)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(repo_root, ['.c', '.cpp'],
                                               excludes=['test/'])
            self.assertEqual(len(actual), 7)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(repo_root, ['.c', '.cpp'],
                                               excludes=['test'])
            self.assertEqual(len(actual), 6)
            self.assertEqual(
                all(item.startswith(repo_root) for item in actual), True)

            actual = get_files_with_extensions(repo_root, ['.c', '.cpp'],
                                               excludes=['test'],
                                               relative=True)
            self.assertEqual(len(actual), 6)
            self.assertEqual(
                all(not item.startswith(repo_root) for item in actual), True)
