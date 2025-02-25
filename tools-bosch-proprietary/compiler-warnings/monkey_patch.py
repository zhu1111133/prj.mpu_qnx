"""
This is a monkey patch for sca_tools
Mainly for compiler-warnings generation with dynamic patches on related objects which would causes errors due to the non-existent path from parameters '--project_root' and '--black_list'.
Use new_sca_tools.py script as a main program instead of sca_tools.py and the usage methods are the same as sca_tools.py
A patch when passing '-pr <project_root_path>' and '-rp true' to convert 'File path' values from absolute paths into relative paths,
Now you can use a independent log file and a codeowners file without checking the project_root path.
A patch when passing '-bl <black_list_path_list>' to filter report lines through a given dirs/files list.
"""
from pathlib import Path as pathlib_Path
import os
import json
import re
from sys import version_info, path as sys_path

# Ensures sys.path is correctly setup
sca_tools_path = pathlib_Path(os.path.join(os.path.dirname(__file__), 'sca_tools'))
sys_path.insert(0, f'{sca_tools_path}')
from swq.common.logger import LOGGER
from swq.common.params.params_utils import validate_choices
import swq.common.path_utils as path_utils
from swq.common.filesystem.filesystem_utils import safe_delete_dirtree, filepath_unify
import pathvalidate.argparse as argparse
from pathvalidate.argparse import validate_filepath_arg

def validate_filepath_arg2(value):
    return value
argparse.validate_filepath_arg = validate_filepath_arg2

import swq.common.git as git
import swq.common.config.common_config as common_config
import swq.common.params.parameter_collector as parameter_collector
import swq.compiler.parse_log.compiler_warnings as compiler_warnings
import swq.compiler.config_compiler as config_compiler

def git_repo2(path_to_repo):
    """This function is used in all git functions and it is needed for
    getting git repo object for executing different methods of python git
    module in different functions"""
    try:
        return git.Repo(path_to_repo, search_parent_directories=True)
    # except git.InvalidGitRepositoryError:
    #     LOGGER.warning("Not a Git repository: %s", path_to_repo)
    except:
        pass

    return None

def check_if_filepath_exists_and_exit_if_not2(parameter_name, file_path):
    """Checks filepath exists and exit if not"""
    pass


def _validate_parameters2(self):
    """Validates parameters type"""
    for config_name in self._merged_config:
        parameter = getattr(self._parameters, config_name.upper())
        config_value = self._merged_config[config_name]
        try:
            pass
            if parameter.choices:
                if not validate_choices(self._merged_config[config_name],
                                        parameter.choices):
                    raise ValueError(
                        'Invalid {} value. Must be any of {}'.format(
                            parameter.alias.upper(), parameter.choices))
        except (ValueError, ArgumentTypeError) as exception:
            LOGGER.error("Invalid value for parameter: {}".format(
                parameter.alias.upper()))
            LOGGER.error(exception)
            #log_and_exit(RC_INVALID_PARAMETER)


def _set_project_root2(self):
    """Sets project_root with 'PROJECT_ROOT' parameter value,
    if parameter is specified, otherwise sets with current working
    directory value"""
    return self._merged_config['project_root']


def read_exclude_patterns2(input_filepaths):
    """ Reads exclude patterns from the list of provided files"""
    exclude_patterns = []
    for filepath in input_filepaths:
        exclude_patterns.append(filepath)
    return exclude_patterns


def black_list_filter2(black_list, warnings, root):
    """
    Filter warnings by black list
    """
    result = []

    for warning in warnings:
        included = True
        for path in black_list:
            if path in warning.file_path:
                included = False
                break
        if included:
            result.append(warning)

    if len(black_list) > 0:
        return result
    return warnings    


def prepare_project2(config):
    """
    Makes project directories preparation/cleanup
    """
    # Always creates the directory structure to avoid path problems
    default_report_dir = os.path.join(os.path.dirname(__file__), 'reports/compiler_warnings')
    try:
        safe_delete_dirtree(config.report_dir)
    except:
        safe_delete_dirtree(default_report_dir)
    try:
        os.makedirs(config.report_dir)
    except:
        safe_delete_dirtree(default_report_dir)
        os.makedirs(default_report_dir)


@property
def report_dir2(self):
    """Gets the property report_dir"""
    if os.path.exists(self.project_root):
        return self.get_absolute_path_or_relative_to_project_root(
        self._get_parameter_value('COMPILER_WARNINGS_REPORT_DIR',
                                  default='reports/compiler_warnings'))
    else: 
        return os.path.join(os.path.dirname(__file__), 'reports/compiler_warnings')


def make_paths_relative2(warnings, root_dir):
    """
        Makes file paths of warning objects relative to
        root directory for the files located in the root
        directory. Otherwise, file path is left unchanged
    """
    root_dir_normcase = os.path.normcase(root_dir)
    pattern =r"^.*%s" % root_dir_normcase
    for warning in warnings:
        warning_filepath_normcase = os.path.normcase(warning.file_path)
        ret = re.match(pattern, warning_filepath_normcase)
        if ret:
            matched_str = ret.group()
            warning.file_path = os.path.relpath(warning.file_path, matched_str)
            

def mk():
    git.git_repo = git_repo2
    common_config.check_if_filepath_exists_and_exit_if_not = check_if_filepath_exists_and_exit_if_not2
    parameter_collector.ParameterCollector._validate_parameters = _validate_parameters2
    parameter_collector.ParameterCollector._set_project_root = _set_project_root2
    compiler_warnings.read_exclude_patterns = read_exclude_patterns2
    compiler_warnings.black_list_filter = black_list_filter2
    compiler_warnings.prepare_project = prepare_project2
    compiler_warnings.make_paths_relative = make_paths_relative2
    config_compiler.CompilerConfig.report_dir = report_dir2

 
