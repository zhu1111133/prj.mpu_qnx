""" Tests for coverity/coverity_commands.py """

import os

from unittest import TestCase, mock
from unittest.mock import patch
from coverity import coverity_commands


class TestCoverityCommands(TestCase):
    """ TestCoverityCommands class """
    def setUp(self):
        self.config = mock.Mock(coverity_bin_path='/foo/bar',
                                platform_command_extension='',
                                coverity_commit_stream='TestStream',
                                coverity_commit_host='localhost',
                                coverity_commit_dataport='8080',
                                coverity_project_path='/cov/project',
                                project_root='/cov',
                                cov_export_blacklist=None,
                                cov_export_whitelist=None,
                                cov_analyze_option_list=None,
                                cov_build_option_list=None,
                                build_command=None)
        self.fast_fail = True
        self.build_shell = False
        self.use_logger = True
        self.silent = False
        self.output_filepath = None
        self.cwd = None

    def test_get_os_command_exe(self):
        """ Test get_os_command_exe """
        executable_name = 'cov'
        expected_return = os.path.normpath('/foo/bar/cov')
        return_value = coverity_commands.get_os_command_exe(
            self.config, executable_name)
        self.assertEqual(expected_return, return_value)

        self.config.platform_command_extension = '.exe'
        expected_return = os.path.normpath('/foo/bar/cov.exe')
        return_value = coverity_commands.get_os_command_exe(
            self.config, executable_name)
        self.assertEqual(expected_return, return_value)

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_cov_commit_defects(self, run_command, get_os_command_exe):
        """ Test cov_commit_defects """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-commit-defects'
        command_string = \
            "{} --stream {} --host {} --dataport {} --dir {}".format(
                get_os_command_exe.return_value,
                self.config.coverity_commit_stream,
                self.config.coverity_commit_host,
                self.config.coverity_commit_dataport,
                self.config.coverity_project_path)
        coverity_commands.cov_commit_defects(self.config, '')
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)
        run_command.reset_mock()

        output_path = 'report.csv'
        command_string += " --preview-report-v2 {}".format(output_path)
        coverity_commands.cov_commit_defects(self.config, output_path)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_coverity_export_errors(self, run_command, get_os_command_exe):
        """ Test coverity_export_errors """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-format-errors'
        json_file = 'foo.json'
        command_begins = "{} --dir {}".format(
            get_os_command_exe.return_value, self.config.coverity_project_path)
        command_ends = " --json-output-v6 {} --strip-path {}".format(
            json_file, os.path.normpath(self.config.project_root))
        command_string = command_begins + command_ends
        coverity_commands.coverity_export_errors(self.config, json_file)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)
        run_command.reset_mock()

        self.config.cov_export_blacklist = 'blacklist.txt'
        command_string = command_begins
        command_string += " --exclude-files {}".format(
            self.config.cov_export_blacklist)
        command_string += command_ends
        coverity_commands.coverity_export_errors(self.config, json_file)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)
        run_command.reset_mock()

        self.config.cov_export_whitelist = 'whitelist.txt'
        command_string = command_begins
        command_string += " --exclude-files {} --include-files {}".format(
            self.config.cov_export_blacklist, self.config.cov_export_whitelist)
        command_string += command_ends
        coverity_commands.coverity_export_errors(self.config, json_file)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)
        run_command.reset_mock()

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_run_coverity_analyze(self, run_command, get_os_command_exe):
        """ Test run_coverity_analyze """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-analyze'
        command_string = "{} --dir {}".format(
            get_os_command_exe.return_value, self.config.coverity_project_path)
        coverity_commands.run_coverity_analyze(self.config)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)
        run_command.reset_mock()

        self.config.cov_analyze_option_list = ['option1', 'option2']
        for item in self.config.cov_analyze_option_list:
            command_string += " {}".format(item)
        coverity_commands.run_coverity_analyze(self.config)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_list_coverity_translation_units(self, run_command,
                                             get_os_command_exe):
        """ Test list_coverity_translation_units """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-manage-emit'
        command_string = "{} --dir {} --tus-per-psf=latest list".format(
            get_os_command_exe.return_value, self.config.coverity_project_path)
        coverity_commands.list_coverity_translation_units(self.config)
        run_command.assert_called_once_with(
            command_string,
            fast_fail=self.fast_fail,
            build_shell=self.build_shell,
            use_logger=self.use_logger,
            silent=self.silent,
            output_filepath=self.output_filepath,
            cwd=self.cwd)

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_create_coverity_config_for_compiler(self, run_command,
                                                 get_os_command_exe):
        """ Test create_coverity_config_for_compiler """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-configure'
        with patch('os.chdir'), patch('os.path.normpath') as normpath:
            coverity_config = '/cov/config/coverity_config.xml'
            compiler = '--gcc'
            normpath.return_value = coverity_config
            command_string = "{} --config {} {}".format(
                get_os_command_exe.return_value, coverity_config, compiler)
            coverity_commands.create_coverity_config_for_compiler(
                self.config, compiler)
            run_command.assert_called_once_with(
                command_string,
                fast_fail=self.fast_fail,
                build_shell=self.build_shell,
                use_logger=self.use_logger,
                silent=self.silent,
                output_filepath=self.output_filepath,
                cwd=self.cwd)

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_coverity_filter_translation_unit(self, run_command,
                                              get_os_command_exe):
        """ Test coverity_filter_translation_unit """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-manage-emit'
        filter_line = 'line1\nline2'
        command_string = "{} --dir {} --tu-pattern file('{}') delete".format(
            get_os_command_exe.return_value, self.config.coverity_project_path,
            filter_line)
        with patch('coverity.coverity_commands.LOGGER'):
            coverity_commands.coverity_filter_translation_unit(
                self.config, filter_line)
            run_command.assert_called_once_with(
                command_string,
                fast_fail=self.fast_fail,
                build_shell=self.build_shell,
                use_logger=self.use_logger,
                silent=self.silent,
                output_filepath=self.output_filepath,
                cwd=self.cwd)

    @patch.object(coverity_commands, 'get_os_command_exe')
    @patch('common.command.command_decorator.run_command')
    def test_run_coverity_build(self, run_command, get_os_command_exe):
        """ Test run_coverity_build """
        self.fast_fail = False
        get_os_command_exe.return_value = 'cov-build'
        self.config.build_command = 'build.sh'
        coverity_config = os.path.normpath(
            os.path.join(self.config.project_root,
                         self.config.coverity_project_path, "config",
                         "coverity_config.xml"))
        build_command = os.path.normpath(
            os.path.join(self.config.project_root, self.config.build_command))
        command_string = "{} --dir {} --config {} {}".format(
            get_os_command_exe.return_value, self.config.coverity_project_path,
            coverity_config, build_command)
        with patch('os.chdir'):
            coverity_commands.run_coverity_build(self.config)
            run_command.assert_called_once_with(
                command_string,
                fast_fail=self.fast_fail,
                build_shell=self.build_shell,
                use_logger=self.use_logger,
                silent=self.silent,
                output_filepath=self.output_filepath,
                cwd=self.cwd)
            run_command.reset_mock()
            self.config.cov_build_option_list = ['option']
            command_string = "{} --dir {} option --config {} {}".format(
                get_os_command_exe.return_value,
                self.config.coverity_project_path, coverity_config,
                build_command)
            coverity_commands.run_coverity_build(self.config)
            run_command.assert_called_once_with(
                command_string,
                fast_fail=self.fast_fail,
                build_shell=self.build_shell,
                use_logger=self.use_logger,
                silent=self.silent,
                output_filepath=self.output_filepath,
                cwd=self.cwd)

    @patch('common.command.command_decorator.run_command')
    def test_git_rev_parse(self, run_command):
        """ Test git_rev_parse """
        self.fast_fail = False
        command_string = 'git rev-parse --verify HEAD'
        with patch('os.chdir'):
            coverity_commands.git_rev_parse(self.config)
            run_command.assert_called_once_with(
                command_string,
                fast_fail=self.fast_fail,
                build_shell=self.build_shell,
                use_logger=self.use_logger,
                silent=self.silent,
                output_filepath=self.output_filepath,
                cwd=self.cwd)
