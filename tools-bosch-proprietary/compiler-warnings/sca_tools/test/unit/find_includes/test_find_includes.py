"""Test find_includes/find_includes.py"""
import os
import builtins
import re

import test.unit.find_includes.file_system_mock as fs_mock

from os import path
from unittest import TestCase, mock
from unittest.mock import patch, mock_open, call
from swq.find_includes import find_includes
from swq.find_includes.find_includes import FindIncludes

# pylint: disable=R0904


class TestFindIncludes(TestCase):
    """ Test FindIncludes Class"""
    RELATIVE_INCLUDE_TEMPLATE = '#include "{}"\n'
    SYSTEM_INCLUDE_TEMPLATE = '#include <{}>\n'
    source_extension_values = [".cpp", ".c", ".inl"]
    header_extension_values = [".hpp", ".h", ".inl"]
    code_extension_values = source_extension_values + header_extension_values

    def setUp(self):
        self.config = mock.Mock(source_extensions=self.source_extension_values,
                                header_extensions=self.header_extension_values,
                                code_extensions=self.code_extension_values,
                                source_output_extensions=[".cpp", ".c"],
                                git_diff_filter="rd",
                                git_local_changes=False,
                                blacklist_pattern=None,
                                merge_base="repo",
                                thirdparty_prefixes=[],
                                code_dirs_file=['dir1', 'dir2'],
                                project_root=fs_mock.REPO_PATH)
        self.find_includes = FindIncludes(self.config)

    def test_create_mapping_of_file_to_all_direct_includers(self):
        """Test create_mapping_of_file_to_all_direct_includers()"""
        with mock.patch('swq.common.filesystem.filesystem_utils.open',
                        fs_mock.my_mocked_open):
            with mock.patch('os.walk', new=fs_mock.my_mocked_os_walk):
                self.find_includes.search_directories = [
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_INTERFACES_REL_PATH
                ]

                mapping = self.find_includes.get_includers_mapping_function()

                for file_name in fs_mock.DIRECT_INCLUDERS_OF:
                    expected_file_paths = {
                        fs_mock.REPO_RELATIVE_FILE_PATHS[path]
                        for path in fs_mock.DIRECT_INCLUDERS_OF[file_name]
                    }
                    actual_file_paths = mapping(
                        fs_mock.REPO_RELATIVE_FILE_PATHS[file_name])
                    self.assertEqual(expected_file_paths, actual_file_paths)

                self.assertEqual(set(), mapping('non/existing/path'))

    def test_find_sources_for_header_files(self):
        """"Method that runs the test for the mock header files"""
        with mock.patch('swq.common.filesystem.filesystem_utils.open',
                        fs_mock.my_mocked_open):
            with mock.patch('os.walk', new=fs_mock.my_mocked_os_walk):
                # find_include_strategy='all'
                self.config.find_include_strategy = 'all'

                self.find_includes.search_directories = [
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_INTERFACES_REL_PATH
                ]
                header_files = ''
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual(set(), source_result_set)

                header_files = [fs_mock.REPO_RELATIVE_FILE_PATHS['a.hpp']]
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual({fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp']},
                                 source_result_set)

                header_files = [fs_mock.REPO_RELATIVE_FILE_PATHS['b.hpp']]
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual(
                    {
                        fs_mock.REPO_RELATIVE_FILE_PATHS[file_name]
                        for file_name in ('a.cpp', 'c.cpp')
                    }, source_result_set)

                header_files = [
                    fs_mock.REPO_RELATIVE_FILE_PATHS[file_name]
                    for file_name in fs_mock.INDIRECT_CPP_INCLUDERS_OF
                ]
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual(
                    {
                        fs_mock.REPO_RELATIVE_FILE_PATHS[file_name]
                        for file_name in ('a.cpp', 'a.inl', 'c.cpp', 'e.cpp')
                    }, source_result_set)

                # find_include_strategy='minimal'
                self.config.find_include_strategy = 'minimal'

                header_files = ''
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual(set(), source_result_set)

                header_files = [fs_mock.REPO_RELATIVE_FILE_PATHS['a.hpp']]
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual({fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp']},
                                 source_result_set)

                header_files = [fs_mock.REPO_RELATIVE_FILE_PATHS['b.hpp']]
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertEqual(1, len(source_result_set))
                self.assertEqual(
                    1,
                    len(
                        source_result_set & {
                            fs_mock.REPO_RELATIVE_FILE_PATHS[file_name]
                            for file_name in ('a.cpp', 'c.cpp')
                        }))

                header_files = [
                    fs_mock.REPO_RELATIVE_FILE_PATHS[file_name]
                    for file_name in fs_mock.INDIRECT_CPP_INCLUDERS_OF
                ]
                source_result_set = \
                    self.find_includes.find_sources_for_header_files(
                        header_files)
                self.assertIn(fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp'],
                              source_result_set)

    def test_map_source_files_with_headers(self):
        """ Test map_source_files_with_headers() """
        with mock.patch('swq.common.filesystem.filesystem_utils.open',
                        fs_mock.my_mocked_open):
            with mock.patch('os.walk', new=fs_mock.my_mocked_os_walk):
                self.find_includes.search_directories = [
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_INTERFACES_REL_PATH
                ]
                header_files = ''
                result = self.find_includes.map_source_files_with_headers(
                    header_files)
                self.assertEqual(dict(), result)

                header_files = [fs_mock.REPO_RELATIVE_FILE_PATHS['a.hpp']]
                result = \
                    self.find_includes.map_source_files_with_headers(
                        header_files)
                expexted_result = {
                    fs_mock.REPO_RELATIVE_FILE_PATHS['a.hpp']:
                    {fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp']}
                }
                self.assertEqual(expexted_result, result)

    def test_find_sources_which_include_header_file(self):
        """ Test find_sources_which_include_header_file()"""
        with mock.patch('swq.common.filesystem.filesystem_utils.open',
                        fs_mock.my_mocked_open):
            with mock.patch('os.walk', new=fs_mock.my_mocked_os_walk):
                self.find_includes.search_directories = [
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_INTERFACES_REL_PATH
                ]

                for filename in fs_mock.INDIRECT_CPP_INCLUDERS_OF:
                    expected_file_paths = {
                        fs_mock.REPO_RELATIVE_FILE_PATHS[path]
                        for path in fs_mock.INDIRECT_CPP_INCLUDERS_OF[filename]
                    }
                    actual_file_paths = set(
                        self.find_includes.
                        find_sources_which_include_header_file(
                            fs_mock.REPO_RELATIVE_FILE_PATHS[filename]))

                    self.assertEqual(expected_file_paths, actual_file_paths)

                self.assertEqual(
                    set(),
                    set(
                        self.find_includes.
                        find_sources_which_include_header_file(
                            '/non/existing/path.hpp')))

    def test_get_repo_relative_path_absolute_path(self):
        """Test convert_to_repo_relative_path()"""
        repo_relative_path_input = os.path.join('dc_fw', 'src', 'sit', 'foo',
                                                'bar', 'baz')
        root = os.path.abspath(os.sep)
        self.config.project_root = os.path.join(root, 'my', 'repo', 'path',
                                                repo_relative_path_input)
        self.find_includes = FindIncludes(self.config)
        repo_relative_path = self.find_includes.convert_to_repo_relative_path(
            'xyz')
        expected_result = os.path.normpath('xyz')
        self.assertEqual(expected_result, repo_relative_path)

    @patch('swq.find_includes.find_includes.LOGGER', create=True)
    @patch('os.path.relpath')
    def test_get_repo_relative_path_absolute_path_with_exception(
            self, relpath, logger):
        """Test convert_to_repo_relative_path()"""

        relpath.side_effect = ValueError('test')
        repo_relative_path_input = os.path.join('dc_fw', 'src', 'sit', 'foo',
                                                'bar', 'baz')
        root = os.path.abspath(os.sep)
        self.config.project_root = os.path.join(root, 'my', 'repo', 'path',
                                                repo_relative_path_input)
        self.find_includes = FindIncludes(self.config)

        repo_relative_path = self.find_includes.\
            convert_to_repo_relative_path('xyz')

        expected_result = os.path.normpath('xyz')
        logger.error.assert_called()

        self.assertEqual(expected_result, repo_relative_path)

    def test_get_repo_relative_path_absolute_path_with_subdirectories(self):
        """Test convert_to_repo_relative_path() with subdirectories"""
        repo_relative_path_input = os.path.join('dc_fw', 'inc')
        root = os.path.abspath(os.sep)
        self.config.project_root = os.path.join(root, 'my', 'repo', 'path',
                                                repo_relative_path_input)
        self.find_includes = FindIncludes(self.config)
        repo_relative_path = self.find_includes.convert_to_repo_relative_path(
            os.path.join('xyz', 'wyz', 'bla.hpp'))
        expected_result = os.path.normpath(
            os.path.join('xyz', 'wyz', 'bla.hpp'))
        self.assertEqual(expected_result, repo_relative_path)

    def test_is_code_file(self):
        """Test is_code_file()"""
        self.assertTrue(self.find_includes.is_code_file('foo/bar/baz.hpp'))
        self.assertTrue(self.find_includes.is_code_file('/foo/baz.cpp'))
        self.assertTrue(self.find_includes.is_code_file('file.h'))
        self.assertTrue(self.find_includes.is_code_file(r'C:\foo\baz.inl'))
        self.assertTrue(self.find_includes.is_code_file(r'C:\baz.c'))
        self.assertFalse(self.find_includes.is_code_file(r'C:\baz\foo'))
        self.assertFalse(self.find_includes.is_code_file(r'C:\baz\foo.txt'))
        self.assertFalse(self.find_includes.is_code_file(r'C:\baz\foo.cmake'))
        self.assertTrue(
            self.find_includes.is_source_code_file('/foo/bar/baz.cpp'))
        self.assertFalse(
            self.find_includes.is_source_code_file('/foo/bar/baz.hpp'))

    def test_get_includes_from_content(self):
        """Test get_includes_from_content()"""
        file_content = []
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([], included_files_result)

    def test_is_header_code_file_hpp(self):
        """Test is_header_code_file() for baz.hpp"""
        self.assertTrue(
            self.find_includes.is_header_code_file('/foo/bar/baz.hpp'))

    def test_is_header_code_file_h(self):
        """Test is_header_code_file() for baz.h"""
        self.assertTrue(self.find_includes.is_header_code_file('/foo/baz.h'))

    def test_is_header_code_file_inl(self):
        """Test is_header_code_file() for baz.inl"""
        self.assertTrue(self.find_includes.is_header_code_file('baz.inl'))

    def test_is_header_code_file_nonheader(self):
        """Test is_header_code_file() for baz.cpp/baz.c/baz/cxx"""
        self.assertFalse(
            self.find_includes.is_header_code_file('/foo/bar/baz.cpp'))
        self.assertFalse(
            self.find_includes.is_header_code_file('/foo/bar/baz.c'))
        self.assertFalse(
            self.find_includes.is_header_code_file('/foo/bar/baz.cxx'))

    def test_is_test_file(self):
        """Test is_file_blacklisted()"""
        self.assertTrue(
            self.find_includes.is_file_blacklisted(
                r'C:\foo\bar\sit_test_foo.cpp', ".*(_test_).*"))
        self.assertFalse(
            self.find_includes.is_file_blacklisted(r'C:\foo\bar\per_xyz.cpp'))
        self.config.blacklist_pattern = r"cpp"
        self.assertFalse(
            self.find_includes.is_file_blacklisted(r'C:\foo\bar\per_xyz.cpp'))

    def test_get_includes_from_content_empty_file(self):
        """Test get_includes_from_content() without file content"""
        file_content = []
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([], included_files_result)

    def test_get_includes_from_content_file_without_includes(self):
        """Test get_includes_from_content() with file content"""
        file_content = ['my line 1', 'my line 2\n', 'whatever']
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([], included_files_result)

    def test_get_includes_from_content_file_invalid_includes(self):
        """Test get_includes_from_content() with invalid includes"""
        file_content = [
            'my line 1', 'my line 2\n', "#include 'foo/bar.baz'",
            '#include "foo/bar.baz', '#include >foo/bar.baz"'
        ]
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([], included_files_result)

    def test_get_includes_from_content_file_one_relative_include(self):
        """Test get_includes_from_content() with relative include"""
        file_path_1 = 'someFile.hpp'
        file_content = [
            'my line 1', '#my line 2\n',
            self.RELATIVE_INCLUDE_TEMPLATE.format(file_path_1)
        ]
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([file_path_1], included_files_result)

    def test_get_includes_from_content_file_two_relative_includes(self):
        """Test get_includes_from_content() with two relative
        includes"""
        file_path_1 = 'someFileA.hpp'
        file_path_2 = 'someFileB.hpp'
        file_content = [
            'my line 1', '#my line 2\n',
            self.RELATIVE_INCLUDE_TEMPLATE.format(file_path_1), '\n',
            self.RELATIVE_INCLUDE_TEMPLATE.format(file_path_2)
        ]
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([file_path_1, file_path_2], included_files_result)

    def test_get_includes_from_content_file_mixed_includes(self):
        """Test get_includes_from_content() with mixed includes"""
        file_path_1 = 'vfc/core/someFileA.hpp'
        file_path_2 = 'dc_interfaces/sit/someFileB.hpp'
        file_path_3 = 'sit/modules/someFileC.hpp'
        file_path_4 = 'someFileD.hpp'
        file_content = [
            'my line 1', '#my line 2\n',
            self.SYSTEM_INCLUDE_TEMPLATE.format(file_path_1), '\n',
            self.RELATIVE_INCLUDE_TEMPLATE.format(file_path_2),
            self.RELATIVE_INCLUDE_TEMPLATE.format(file_path_3),
            self.RELATIVE_INCLUDE_TEMPLATE.format(file_path_4)
        ]
        included_files_result = list(
            self.find_includes.get_includes_from_content(file_content))
        self.assertEqual([file_path_1, file_path_2, file_path_3, file_path_4],
                         included_files_result)

    @patch('swq.find_includes.find_includes.LOGGER', create=True)
    @patch('os.path.normpath')
    def test_get_changed_files_for_merge(self, normpath_method, logger):
        """Test get_changed_files_for_merge()"""
        normpath_method.return_value = 'some/path'

        with patch.object(find_includes, 'merge_base') \
                as mock_merge_base,\
                patch.object(find_includes, '_read_filepaths_from_lines')\
                as mock_find_includes_read_filepaths_from_lines,\
                patch.object(find_includes, 'git_diff')\
                as mock_git_diff, \
                patch.object(find_includes, 'git_diff_submodule') \
                as mock_git_diff_submodule:
            mock_merge_base.return_value = ['hash', 0]
            mock_git_diff.return_value = \
                ['some/path', 0]
            mock_find_includes_read_filepaths_from_lines.return_value = \
                ['some/path']

            value = self.find_includes.get_changed_files_for_merge(
                self.config.project_root, 'hash')

            mock_merge_base.assert_called()
            mock_git_diff.assert_called_with(
                self.config.project_root,
                'hash',
                diff_filter=self.config.git_diff_filter)
            mock_find_includes_read_filepaths_from_lines.assert_called_with(
                [os.path.join(self.config.project_root, 'some/path')])
            logger.debug.assert_called()
            normpath_method.assert_called()
            self.assertEqual(value, ['some/path'])

            mock_merge_base.reset_mock()
            mock_git_diff.reset_mock()
            mock_find_includes_read_filepaths_from_lines.reset_mock()
            normpath_method.reset_mock()

            self.config.git_local_changes = True
            value = self.find_includes.get_changed_files_for_merge(
                self.config.project_root, 'hash')

            mock_merge_base.assert_called()
            mock_git_diff.assert_has_calls([
                mock.call(self.config.project_root,
                          'hash',
                          diff_filter=self.config.git_diff_filter),
                mock.call(self.config.project_root,
                          None,
                          diff_filter=self.config.git_diff_filter)
            ])
            expected_path_in_call = os.path.join(self.config.project_root,
                                                 'some/path')
            mock_find_includes_read_filepaths_from_lines.assert_called_with(
                [expected_path_in_call, expected_path_in_call])
            normpath_method.assert_called()
            self.assertEqual(value, ['some/path'])

            # Test with submodules
            mock_git_diff_submodule. \
                return_value = ("-Subproject\t\tcommit\t\tadcfe123 \
                                345678908765431acdf1234567898765\n", 0)
            with patch.object(builtins, "filter") as mocked_filter, \
                patch.object(re, "findall") as mocked_findall:
                mocked_findall.return_value = [None]
                mocked_filter.return_value = ["FakeSubmodule"]
                value = self.find_includes.get_changed_files_for_merge(
                    self.config.project_root, 'hash')
                mock_git_diff_submodule.assert_called()

    def test_read_filepaths_from_lines(self):
        """Test read_filepaths_from_lines()"""
        line_or_lines = 'line'
        return_value = find_includes._read_filepaths_from_lines(line_or_lines)
        self.assertEqual(return_value, ['line'])
        line_or_lines = ['line', 'line', 'line']
        return_value = find_includes._read_filepaths_from_lines(line_or_lines)
        self.assertEqual(return_value, ['line', 'line', 'line'])

    @patch('os.walk')
    def test_initialize_search_directories(self, walk):
        """Test initialize_search_directories()"""
        def generator():
            yield ('current_folder', ['.git', 'dir1',
                                      'dir2'], ['file1', 'file2'])

        self.find_includes.initialize_search_directories()

        self.config = mock.Mock(source_extensions=[".cpp", ".c", ".inl"],
                                header_extensions=[".hpp", ".h", ".inl"],
                                blacklist_pattern="",
                                code_dirs_file=False,
                                project_root="foo/bar")

        self.find_includes = FindIncludes(self.config)
        walk.return_value = generator()

        self.find_includes.initialize_search_directories()

        walk.assert_called()

        self.assertEqual(self.find_includes.search_directories,
                         {'dir1', 'dir2'})

    @patch.object(FindIncludes, 'convert_to_repo_relative_path')
    def test_norm_filepaths(self, convert):
        """Test norm_filepaths()"""
        convert.return_value = 'bar/foo'

        return_value = \
            self.find_includes.norm_filepaths(
                ['root/foo/bar', 'root/bar/foo'])

        self.assertEqual(return_value, ['bar/foo', 'bar/foo'])
        convert.has_calls(
            [call('root', 'root/foo/bar'),
             call('root', 'root/bar/foo')])

    # pylint: disable=R0913
    @patch.object(find_includes, '_read_filepaths_from_lines')
    @patch.object(FindIncludes, 'norm_filepaths')
    @patch.object(FindIncludes, 'get_changed_files_for_merge')
    @patch('sys.stdin.readlines')
    def test_get_input_files(self, stdin_read, get_diff, norm_filepaths,
                             read_filepaths):
        """Test get_input_files()"""
        get_diff.return_value = ['foo']
        stdin_read.return_value = ['root/foo/bar', 'root/bar/foo']
        norm_filepaths.return_value = ['root/foo/bar', 'root/bar/foo']

        self.config = mock.Mock(source_extensions=[".cpp", ".c", ".inl"],
                                header_extensions=[".hpp", ".h", ".inl"],
                                blacklist_pattern="",
                                code_dirs_file=["root"],
                                from_stdin=True,
                                project_root="root")
        self.find_includes = FindIncludes(self.config)

        return_value = \
            self.find_includes.get_input_files()
        stdin_read.assert_called()
        read_filepaths.assert_called_with(['root/foo/bar', 'root/bar/foo'])
        norm_filepaths.assert_called_with(['root/foo/bar', 'root/bar/foo'])
        # self.assertEqual(return_value, ['root/foo/bar', 'root/bar/foo'])

        self.config = mock.Mock(source_extensions=[".cpp", ".c", ".inl"],
                                header_extensions=[".hpp", ".h", ".inl"],
                                blacklist_pattern="",
                                code_dirs_file=["root"],
                                from_stdin=False,
                                from_list=True,
                                project_root="root")
        self.find_includes = FindIncludes(self.config)
        return_value = \
            self.find_includes.get_input_files()
        # norm_filepaths.assert_called_with(0, 'root')
        self.assertEqual(return_value, ['root/foo/bar', 'root/bar/foo'])

        self.config = mock.Mock(source_extensions=[".cpp", ".c", ".inl"],
                                header_extensions=[".hpp", ".h", ".inl"],
                                blacklist_pattern="",
                                code_dirs_file=["root"],
                                from_stdin=False,
                                from_list=False,
                                project_root="root")
        self.find_includes = FindIncludes(self.config)
        return_value = \
            self.find_includes.get_input_files()
        get_diff.assert_called()
        self.assertEqual(return_value, ['foo'])

    @patch('swq.find_includes.find_includes.LOGGER', create=True)
    @patch('swq.find_includes.find_includes.remove_empty_lines_from_file')
    @patch('builtins.print')
    @patch('os.path.join')
    def test_create_output_producer(self, join, mocked_print, remove_lines,
                                    logger):
        """Test create_output_producer()"""
        mocked_print.return_value = 0

        self.config = mock.Mock(source_extensions=[".cpp", ".c", ".inl"],
                                header_extensions=[".hpp", ".h", ".inl"],
                                blacklist_pattern="",
                                code_dirs_file=["root"],
                                to_stdout=True,
                                project_root="root")
        with patch('swq.find_includes.find_includes.create_dirs_if_necessary'):
            self.find_includes = FindIncludes(self.config)
        self.find_includes.output_producer(['foo', 'bar'])

        mocked_print.has_calls([call('foo'), call('bar')])

        join.return_value = os.path.normpath('root/foo')
        expected_output_file = join.return_value
        remove_lines.return_value = 0

        with patch('swq.common.filesystem.filesystem_utils.open',
                   new=mock_open(read_data=""),
                   create=True) as _file, \
            patch('swq.find_includes.find_includes.create_dirs_if_necessary'):
            self.config = mock.Mock(source_extensions=[".cpp", ".c", ".inl"],
                                    header_extensions=[".hpp", ".h", ".inl"],
                                    blacklist_pattern="",
                                    code_dirs_file=["root"],
                                    to_stdout=False,
                                    output_file="foo",
                                    project_root="root")
            self.find_includes = FindIncludes(self.config)
            self.find_includes.output_producer(['foo', 'bar'])
            logger.info.assert_called()
            logger.debug.assert_called()
            remove_lines.assert_called_with(expected_output_file)
            _file.assert_called_with(expected_output_file,
                                     mode='wt',
                                     buffering=mock.ANY,
                                     encoding='utf-8',
                                     errors=mock.ANY,
                                     newline=mock.ANY,
                                     closefd=mock.ANY,
                                     opener=mock.ANY)

    def test_is_3rd_party_include_contains(self):
        """Test is_3rd_party_include()"""

        include_path = ['vmc', 'dir']
        self.config.thirdparty_prefixes = ['vmc']

        return_value = self.find_includes.is_3rd_party_include(include_path)

        self.assertEqual(return_value, True)

    def test_is_3rd_party_include_not_contains(self):
        """Test is_3rd_party_include()"""

        include_path = ['dir']
        self.config.thirdparty_prefixes = ['vmc']

        return_value = self.find_includes.is_3rd_party_include(include_path)

        self.assertEqual(return_value, False)

    def test_map_compilation_units_with_headers(self):
        """Test map_compilation_units_with_headers() function"""
        with mock.patch('swq.common.filesystem.filesystem_utils.open',
                        fs_mock.my_mocked_open), \
            patch.object(find_includes, "export_mapping_report") \
                as mocked_export_mapping:
            with mock.patch.object(FindIncludes,
                                   "map_source_files_with_headers") \
                as mocked_map_source_files_with_headers, \
                mock.patch('os.walk', new=fs_mock.my_mocked_os_walk), \
                mock.patch('builtins.print') as mocked_print:
                self.find_includes.search_directories = [
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_SIT_SRC_REL_PATH,
                    fs_mock.DC_FW_INTERFACES_REL_PATH
                ]
                self.config = \
                    mock.Mock(to_stdout=True,
                              with_mapping_report=True,
                              source_extensions=self.
                                  source_extension_values,
                              code_extensions=self.code_extension_values,
                              source_output_extensions=[".cpp", ".c"],
                              header_extensions=[".hpp"],
                              blacklist_pattern=None,
                              code_dirs_file=['src'],
                              project_root="dc_fw")
                self.find_includes = FindIncludes(self.config)

                result_list_files = \
                    [path.join(fs_mock.REPO_PATH,
                               fs_mock.REPO_RELATIVE_FILE_PATHS['b.hpp']),
                     path.join(fs_mock.REPO_PATH,
                               fs_mock.REPO_RELATIVE_FILE_PATHS['c.hpp'])]

                result_source_files = \
                    {'b.hpp': [path.join(fs_mock.REPO_PATH,
                                         fs_mock.
                                         REPO_RELATIVE_FILE_PATHS['a.cpp'])],
                     'c.hpp': [path.join(fs_mock.REPO_PATH,
                                         fs_mock.
                                         REPO_RELATIVE_FILE_PATHS['c.cpp'])]}

                mocked_map_source_files_with_headers.return_value = \
                    result_source_files
                self.find_includes.run_find_includes()
                mocked_map_source_files_with_headers. \
                    assert_called_with(result_list_files)
                mocked_export_mapping.assert_called_once()
                mocked_print.assert_called()

    def test_find_includes_entrypoint(self):
        """Test of find_includes_entrypoint"""
        with patch.object(FindIncludes,
                          "_map_compilation_units_with_headers") \
            as mocked_map_compilation_units_with_headers, \
            patch.object(FindIncludes, "_find_compilation_units_for_headers") \
            as mocked_find_compilation_units_for_headers:
            # Test with with_mapping_report is True
            self.config = \
                mock.Mock(with_mapping_report=True,
                          source_extensions=self.source_extension_values,
                          code_extensions=self.code_extension_values,
                          source_output_extensions=[".cpp", ".c"],
                          header_extensions=[".hpp"],
                          blacklist_pattern=None,
                          code_dirs_file=['src'],
                          project_root="dc_fw")
            find_includes.find_includes_entrypoint(self.config)
            mocked_find_compilation_units_for_headers.assert_not_called()
            mocked_map_compilation_units_with_headers.assert_called_once()
            mocked_find_compilation_units_for_headers.reset_mock()
            mocked_map_compilation_units_with_headers.reset_mock()
            # Test with with_mapping_report is false
            self.config = \
                mock.Mock(with_mapping_report=False,
                          source_extensions=self.source_extension_values,
                          code_extensions=self.code_extension_values,
                          source_output_extensions=[".cpp", ".c"],
                          header_extensions=[".hpp"],
                          blacklist_pattern=None,
                          code_dirs_file=['src'],
                          project_root="dc_fw")
            find_includes.find_includes_entrypoint(self.config)
            mocked_find_compilation_units_for_headers.assert_called_once()
            mocked_map_compilation_units_with_headers.assert_not_called()

    def test_find_compilation_units_for_headers(self):
        """Test find_compilation_units_for_headers method"""
        # Call get_input_fil
        with mock.patch.object(FindIncludes, "get_input_files") \
            as mocked_get_input_files, \
            mock.patch.object(FindIncludes,
                              "find_sources_for_header_files") \
            as mocked_find_sources_for_header_files:
            self.config = \
                    mock.Mock(with_mapping_report=False,
                              source_extensions=self.source_extension_values,
                              code_extensions=self.code_extension_values,
                              source_output_extensions=[".cpp", ".c"],
                              header_extensions=[".hpp"],
                              blacklist_pattern=None,
                              code_dirs_file=['src'],
                              project_root="dc_fw")

            self.find_includes.search_directories = \
                [fs_mock.DC_FW_INTERFACES_REL_PATH]
            all_files = \
                [fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp'],
                 fs_mock.REPO_RELATIVE_FILE_PATHS['d.hpp'],
                 fs_mock.REPO_RELATIVE_FILE_PATHS['b.hpp'],
                 fs_mock.REPO_RELATIVE_FILE_PATHS['c.hpp'],
                 fs_mock.REPO_RELATIVE_FILE_PATHS['e.hpp']]

            sources_files = \
                [fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp']]
            sources_files_output = \
                [fs_mock.REPO_RELATIVE_FILE_PATHS['a.cpp']]
            mocked_find_sources_for_header_files.return_value = \
                set(sources_files)

            mocked_get_input_files.return_value = all_files
            self.find_includes = FindIncludes(self.config)
            mocked_output_producer = mock.Mock()
            self.find_includes.output_producer = mocked_output_producer

            self.find_includes.run_find_includes()
            mocked_get_input_files.assert_called_once()
            mocked_find_sources_for_header_files.assert_called_once()
            mocked_output_producer.assert_called_with(sources_files_output)

    def test_filter_by_search_directories(self):
        """Test of _filter_by_search_directories method"""
        with mock.patch.object(FindIncludes, "get_input_files") \
            as mocked_get_input_files, \
            mock.patch.object(FindIncludes,
                              "find_sources_for_header_files") \
            as mocked_find_sources_for_header, \
            mock.patch('builtins.print') as mocked_print:
            self.config = \
                    mock.Mock(with_mapping_report=False,
                              to_stdout=True,
                              source_extensions=self.source_extension_values,
                              code_extensions=self.code_extension_values,
                              source_output_extensions=[".cpp", ".c"],
                              header_extensions=[".hpp"],
                              blacklist_pattern=None,
                              code_dirs_file=['src'],
                              project_root="dc_fw")

            self.find_includes.search_directories = \
                [fs_mock.DC_FW_INTERFACES_REL_PATH,
                 fs_mock.DC_FW_SRC_REL_PATH]
            file_paths = []
            for _, file_path in fs_mock.REPO_RELATIVE_FILE_PATHS.items():
                file_paths.append(file_path)
            self.find_includes = FindIncludes(self.config)
            mocked_get_input_files.return_value = file_paths
            mocked_find_sources_for_header.return_value = set(file_paths)
            self.find_includes.run_find_includes()
            mocked_find_sources_for_header.assert_called_once()
            mocked_get_input_files.assert_called_once()
            mocked_print.assert_called()

    def test_group_code_files(self):
        """Test of group_code_files method"""
        with mock.patch.object(FindIncludes, "get_input_files") \
            as mocked_get_input_files, \
            mock.patch.object(FindIncludes,
                              "find_sources_for_header_files") \
            as mocked_find_sources_for_header, \
            mock.patch('builtins.print') as mocked_print, \
            mock.patch.object(FindIncludes,
                              "_filter_by_search_directories") \
            as mocked_filter_by_search_directories:
            self.config = \
                    mock.Mock(with_mapping_report=False,
                              to_stdout=True,
                              source_extensions=self.source_extension_values,
                              code_extensions=self.code_extension_values,
                              source_output_extensions=[".cpp", ".c"],
                              header_extensions=[".hpp"],
                              blacklist_pattern=None,
                              code_dirs_file=['src'],
                              project_root="dc_fw")

            self.find_includes.search_directories = \
                [fs_mock.DC_FW_INTERFACES_REL_PATH]
            file_paths = []
            header_files = [
                fs_mock.REPO_RELATIVE_FILE_PATHS['a.hpp'],
                fs_mock.REPO_RELATIVE_FILE_PATHS['d.hpp'],
                fs_mock.REPO_RELATIVE_FILE_PATHS['b.hpp'],
                fs_mock.REPO_RELATIVE_FILE_PATHS['c.hpp'],
                fs_mock.REPO_RELATIVE_FILE_PATHS['e.hpp']
            ]
            for _, file_path in fs_mock.REPO_RELATIVE_FILE_PATHS.items():
                file_paths.append(file_path)
            self.find_includes = FindIncludes(self.config)
            mocked_get_input_files.return_value = file_paths
            mocked_filter_by_search_directories.return_value = file_paths
            mocked_find_sources_for_header.return_value = set(file_paths)
            self.find_includes.run_find_includes()
            mocked_find_sources_for_header.assert_called_with(header_files)
            mocked_get_input_files.assert_called_once()
            mocked_print.assert_called()
