# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: find_includes.py
# ----------------------------------------------------------------------------
"""This script finds all source files which include given hpp/inl files,
directly or indirectly.

The main use case for this script is to support local QAC analysis using the
sca_tools script[*], which is able to produce a lightweight PRQA/QAC
solution based only on the files which were modified in a pull request.

However, at the time of writing this script, the prqa_helper (sca_tools)
script had the following limitation: QAC cannot analyze header files
by themselves. It always needs a source file. If a PR only modified a header
file, but not a corresponding source file, the prqa_helper (sca_tools) script
produces a PRQA/QAC solution which does not contain the corresponding source
files. Hence, the changes to the header files might not be analyzed.

The script offers a solution for this problem by taking a list of
file paths relative to a given project root and producing a list of
corresponding source files. This list can then be supplied to the prqa_helper
(sca_tools) script to produce a suitable PRQA/QAC solution.

In detail, this means:
- every source file in the input list is also written to the output list
- for every hpp/inl file in the input list, either
    * _all_ source files which (directly or indirectly) include that header
      file are written to the output list (option "all"), or
    * _one_ such source file is written to the output list (option "minimal").

A "minimal" output list leads to the smallest possible PRQA/QAC solution
where all modified files appear. However, it is currently not 100% certain
whether this would produce all QAC warnings that would have been produced
when analyzing the complete repository (in particular when the header files
contain C++ template code).

A "complete" output list removes these uncertainties at the cost of a slightly
longer PRQA/QAC analysis time. However, in most cases, the analysis time will
still be significantly less than analyzing the whole repository.

By default, the target:
- Assumes that it is called from somewhere within a git repository to
  be analyzed.
- Generates the input file list by producing the name-only git diff between
  the current git branch and its merge-base with origin/develop (like it
  would be done by the prqa_helper script). Note: local modifications which
  have not yet been committed to git are not considered in this list!

The script can be customized to:
- Consider an explicitly specified path to a repository.
- Take the file list from stdin instead of the git diff.


[*] For more information see
https://sourcecode.socialcoding.bosch.com/projects/CDF/repos/sca_tools/browse.
"""

import itertools
import os
import re
import sys

from os import path
from collections import defaultdict

from swq.common.logger import LOGGER
from swq.common.git import git_diff, git_diff_submodule, merge_base
from swq.common.filesystem.filesystem_utils import open_t, \
    create_dirs_if_necessary
from swq.common.return_codes import log_and_exit, RC_GIT_COMMAND_ERROR
from swq.common.file.file_utils import remove_empty_lines_from_file
from swq.find_includes.exporters.reports_exporter import export_mapping_report


def find_includes_entrypoint(config):
    """
    find_includes entrypoint function

    :param config: configuration represented as an object
    """
    find_includes = FindIncludes(config)
    find_includes.run_find_includes()


class FindIncludes:
    """Class for the find_includes functionalities"""
    def __init__(self, config):
        """Initializes FindIncludes class using FIConfig
        configuration class using SCA Tools configuration methods.
        """
        self.__config = config
        self.include_search_pattern = r'^\s*#\s*include\s+["<](.*)[>"]'
        # By default search the repo dir for folder to search,
        # otherwise use "whitelist"
        self._log_configuration_information()
        self.initialize_search_directories()
        self.create_output_producer()
        self.__all_direct_includers_map_func = None

    def _log_configuration_information(self):
        if self.__config.blacklist_pattern is None:
            LOGGER.info("No file_blacklist_pattern specified")
        else:
            LOGGER.info("file_blacklist_pattern: {}".format(
                self.__config.blacklist_pattern))

        LOGGER.info('third party includes = %s',
                    self.__config.thirdparty_prefixes)
        LOGGER.info('project_root path = %s', self.__config.project_root)

    def _get_changed_files(self, repo_root, commit):
        """Returns list of absolute paths of changed files in the repository
        (excluding submodules) between given commit and HEAD.

        :param repo_root: Absolute path to either main repository or submodule
        :param commit: Commit to get list of changed files between it and HEAD.
                        Either reference name or commit hash

        :return: list of absolute paths of the changed files
        """
        diff_out, git_diff_rc = git_diff(
            repo_root, commit, diff_filter=self.__config.git_diff_filter)
        _exit_on_error_code(git_diff_rc)

        changed_files = [
            path.join(repo_root, path.normpath(filepath.strip()))
            for filepath in diff_out.strip().split()
        ]

        if self.__config.git_local_changes:
            local_diff_out, local_git_diff_rc = git_diff(
                repo_root, None, diff_filter=self.__config.git_diff_filter)
            _exit_on_error_code(local_git_diff_rc)
            local_changed_files = [
                path.join(repo_root, path.normpath(filepath.strip()))
                for filepath in local_diff_out.strip().split()
            ]
            changed_files.extend(local_changed_files)

        return changed_files

    def initialize_search_directories(self):
        """Initializes search directories according to the
        provided script parameters. If no search directories provided
        then all names of the directories located in the project root
        excluding .git will be used as values.
        Initializes search_directories field as a set of normalized directory
        paths
        """
        if self.__config.code_dirs_file:
            search_directories = self.__config.code_dirs_file
        else:
            search_directories = (
                name for name in next(os.walk(self.__config.project_root))[1]
                if ".git" not in name)

        normalized_paths = map(path.normpath, search_directories)
        self.search_directories = set(normalized_paths)
        LOGGER.info('search directories = %s', self.search_directories)

    def create_output_producer(self):
        """Create a function to produce the computed output list, depending
        on the parsed command line arguments.

        If config.to_stdout is True, the created function will print
        the output to stdout. Otherwise, it will write result list of
        source files to specified output file.

        :return: A function which takes a list of source file paths,
        and writes them to the defined output.
        """
        def _output_producer_to_stdout(source_paths):
            for source_path in source_paths:
                print(source_path)

        def _output_producer_to_file(source_paths):
            LOGGER.info('project_root = %s', self.__config.project_root)
            list_file_path = path.normpath(
                path.join(self.__config.project_root,
                          self.__config.output_file))
            create_dirs_if_necessary(list_file_path)
            with open_t(list_file_path, mode='w') as list_file:
                list_file.write('\n'.join(source_paths).replace('\\', '/'))
            LOGGER.info('source paths have been written to %s', list_file_path)

            remove_empty_lines_from_file(list_file_path)
            LOGGER.debug('Removed empty lines from output file.')

        if self.__config.to_stdout:
            self.output_producer = _output_producer_to_stdout
        else:
            self.output_producer = _output_producer_to_file

    def get_changed_files_for_merge(self, cwd, target_hash):
        """The function gets paths of changed files in the repository
        and submodules, if enabled, between HEAD (current branch) and target.
        It uses merge base for diff generation.
        Recursive walk the submodules is supported

        :param cwd: Current working directory for git commands.
                    It is equal to repository (or submodule) root.
        :param target_hash: Target commit (hash or reference) to merge
                            the current branch with.
        :return: List of absolute paths of changed files and directories
                 including changes from submodules (if enabled)
        """
        merge_base_hash, merge_base_rc = merge_base(cwd, target_hash)
        _exit_on_error_code(merge_base_rc)

        normed_diff_as_list = self._get_changed_files(cwd, merge_base_hash)
        LOGGER.debug(
            'File diff from HEAD to merge-base with %s:\n%s',
            self.__config.merge_base,
            '\n'.join('    {}'.format(path) for path in normed_diff_as_list))

        if self.__config.git_submodules:
            submodules = filter(os.path.isdir, normed_diff_as_list)
            submodule_paths = []
            for submodule in submodules:
                LOGGER.info("Going into submodule {}".format(submodule))
                old_commit = _get_submodule_old_commit(cwd, submodule,
                                                       merge_base_hash)
                if old_commit is not None:
                    submodule_paths += self.get_changed_files_for_merge(
                        submodule, old_commit)
                else:
                    LOGGER.warning(
                        "There was no old commit found for the submodule")
            normed_diff_as_list += submodule_paths
        else:
            LOGGER.info("Git diff for submodules is disabled")
        return _read_filepaths_from_lines(normed_diff_as_list)

    def convert_to_repo_relative_path(self, filepath):
        """Convert a given path (as specified in an #include) to a path
        relative to the top level of a repository.

        :param filepath: Path to convert.
        :return: Path relative to top level of repository.
        """
        relpath = path.normpath(filepath)
        try:
            common_relative_path = path.commonpath(
                [self.__config.project_root, relpath])
        except ValueError:
            common_relative_path = ''

        try:
            relpath = path.relpath(filepath, common_relative_path)
        except ValueError as error:
            # this can happen if for example replath is used on files
            # on different harddrives
            LOGGER.error('Normalizing file %s with root %s failed due to %s',
                         filepath, common_relative_path, error)

        return relpath

    def get_includes_from_content(self, file_content_as_list_of_lines):
        """Return all paths occurring in #include statements
        in the given file content.

        :param file_content_as_list_of_lines: Content of a file, \
        given as a list of lines.
        :return: A sequence of paths included in the given file content.
        """
        for line in file_content_as_list_of_lines:
            match = re.search(self.include_search_pattern, line)
            if match:
                yield match.group(1).strip()

    def is_3rd_party_include(self, include_path):
        """Check whether an include path points to a 3rd party component
        (vfc, Daddy, VMC).

        :param include_path: Include path string to check.
        :return: True if the path points to a 3rd party component, False else.
        """
        return_value = any(prefix in include_path
                           for prefix in self.__config.thirdparty_prefixes)
        LOGGER.debug(
            "is_3rd_party_include include_path: {}  result: {}".format(
                include_path, return_value))
        return return_value

    def is_file_blacklisted(self, file_path, blacklist_pattern=None):
        """Check whether a given path denotes a black listed file.

        :param file_path: Path to be checked.
        :param blacklist_pattern: optional, to provide a custom filter string.
        :return: True if the file is blacklisted file (according to naming
        conventions), False else.
        """
        if blacklist_pattern:
            pattern = blacklist_pattern
        else:
            pattern = self.__config.blacklist_pattern

        if pattern is not None:
            result = bool(re.match(pattern, file_path))
            LOGGER.debug("is_file_blacklisted: checking file: {} "
                         "with pattern: {} result: {}".format(
                             file_path, pattern, result))
            return result

        return False

    def is_code_file(self, file_path):
        """Check whether a given path denotes a C/C++ code file.
        It means the file has an extension from list of defined by either
        source_extensions or header_extensions, and its filename
        does not match patterns defined in blacklist_pattern.

        :param file_path: Path to be checked.
        :return: True if the file has an acceptable extension and
        is not filtered out by blacklist_pattern, False otherwise.
        """
        has_code_extension = path.splitext(
            file_path)[1] in self.__config.code_extensions
        return has_code_extension and not self.is_file_blacklisted(file_path)

    def is_header_code_file(self, file_path):
        """Check whether a given path denotes a C/C++ header file.
        It means the file has an extension from list of defined
        by header_extensions, and its filename does not match patterns
        defined in blacklist_pattern.

        :param file_path: Path to be checked.
        :return: True if the file has an acceptable extension and
        is not filtered out by blacklist_pattern, False otherwise.
        """
        has_header_extension = path.splitext(
            file_path)[1] in self.__config.header_extensions
        return has_header_extension and not self.is_file_blacklisted(file_path)

    def is_source_code_file(self, file_path):
        """Check whether a given path denotes a C/C++ source file.
        It means the file has an extension from list of defined
        by source_extensions, and its filename does not match patterns
        defined in blacklist_pattern.

        :param file_path: Path to be checked.
        :return: True if the file has an acceptable extension and
        is not filtered out by blacklist_pattern, False otherwise.
        """
        has_source_extension = path.splitext(
            file_path)[1] in self.__config.source_extensions
        return has_source_extension and not self.is_file_blacklisted(file_path)

    def is_output_filter_satisfied(self, file_path):
        """Check whether a given path denotes a source file.

        :param file_path: Path to be checked.
        :return: True if the file has specified extension, False otherwise.
        """
        is_satisfied = path.splitext(
            file_path)[1] in self.__config.source_output_extensions
        return is_satisfied

    def _list_file_paths(self, comparator):
        """Returns list of paths of the files located in
        __config.project_root which satisfy the condition defined by
        the comparator function

        :param comparator: The function which implements test condition
        and return either True or False
        :return: List of file paths after filtering
        """
        file_paths = []
        for code_dir in self.search_directories:
            search_directory = path.join(self.__config.project_root, code_dir)
            LOGGER.debug(
                "Collecting files from directory {}".format(search_directory))
            for parent_directory, _, file_names in os.walk(search_directory):
                resolved_file_paths = (path.join(parent_directory, f)
                                       for f in file_names)
                filtered_file_paths = filter(comparator, resolved_file_paths)
                file_paths.extend(filtered_file_paths)
        return file_paths

    def _get_include_relative_paths(self, file_path):
        # looks if the path not in the find_cpp_3rd_party_prefixes.txt data
        with open_t(file_path) as code_file:
            # Read the content of the *.c/*.cpp/*.h/*.hpp files
            code_file_content = code_file.readlines()
            include_paths = self.get_includes_from_content(code_file_content)

            not_3rd_party_includes = filter(
                lambda x: not self.is_3rd_party_include(x), include_paths)
            relevant_include_paths_relative_to_repo = map(
                self.convert_to_repo_relative_path, not_3rd_party_includes)
        return relevant_include_paths_relative_to_repo

    def get_includers_mapping_function(self):
        """Create a mapping function which takes a file and returns a set of
        all files which include that given file.

        A direct includer of a given file is a C/C++ code file which contains
        an #include statement referring to the given file.

        :return: A function which takes a repo-relative file path and
        returns a set of repo-relative file paths which denote direct
        includers of the specified file.
        """
        if self.__all_direct_includers_map_func is None:
            all_direct_includers_map = defaultdict(set)

            for code_file_path in self._list_file_paths(self.is_code_file):
                LOGGER.debug("Processing {}".format(code_file_path))
                code_file_path_relative_to_repo = \
                    self.convert_to_repo_relative_path(code_file_path)

                relevant_include_paths_relative_to_repo = \
                    self._get_include_relative_paths(code_file_path)
                # Saves the abs. path of the h/hpp and c/cpp
                # which are included in the c/cpp files
                for relevant_include_path \
                        in relevant_include_paths_relative_to_repo:
                    all_direct_includers_map[_get_fileid_from_path(
                        relevant_include_path)].add(
                            code_file_path_relative_to_repo)
            # Sort and save the included path in a with the argument file_path
            # and the expression all_direct_includers_map
            self.__all_direct_includers_map_func = lambda file_path: \
                all_direct_includers_map[_get_fileid_from_path(file_path)]
        return self.__all_direct_includers_map_func

    def find_sources_which_include_header_file(self, header_file_path):
        """Get a sequence of source files which include a given header file
        directly or indirectly.

        :param header_file_path: A repo-relative path to a C++ header
        file (hpp/h/inl).
        :return: A generator object which produces a new source file
        including the given header file (directly or indirectly) with
        each iteration.
        """
        if not self.is_header_code_file(header_file_path):
            raise ValueError(
                '`header_file_path` is not a supported header file format.')

        found_sources = set()
        # files_to_process contains files to process within one cycle.
        # Initially keeps all files which include header file directly
        mapping_function = self.get_includers_mapping_function()
        files_to_process = mapping_function(header_file_path)
        while True:
            source_files_to_return = filter(self.is_source_code_file,
                                            files_to_process)
            for source_file in source_files_to_return:
                if source_file not in found_sources:
                    # Save the file in found_sources set and return it
                    found_sources.add(source_file)
                    yield source_file

            # Files which include files, which in turn include given header
            files_include_header_indirectly = set(
                itertools.chain.from_iterable(
                    map(mapping_function, files_to_process)))
            files_to_process = files_include_header_indirectly.difference(
                found_sources)
            if len(files_to_process) == 0:
                return None

    def _source_paths_generators(self, header_files):
        return map(self.find_sources_which_include_header_file, header_files)

    def find_sources_for_header_files(self, header_files):
        """ The function find_sources_for_header_files calls the functions
            which are responsible to find the files and to create the generator
                Input:
                    header_files... Struct of Paths which has been changed
                    from the user
                    find_include_strategy... String of the Setting which
                    have been to use
                Output:
                    found_source_files... Struct of a list which contains
                    the filenames/path which header influenced sources """
        # Detect all included files and writes the abs. path in that var.
        source_paths_generators = self._source_paths_generators(header_files)

        if self.__config.find_include_strategy == 'all':
            return set(itertools.chain.from_iterable(source_paths_generators))

        # find_include_strategy == 'minimal'
        return set(
            next(source_paths_generator, '')
            for source_paths_generator in source_paths_generators)

    def map_source_files_with_headers(self, header_files):
        """ Finds source files which include given header files \
            and returns mapping as dictionary"""
        mapping_source_paths_dict = {
            self.convert_to_repo_relative_path(header_file):
            set(
                filter(
                    self.is_output_filter_satisfied,
                    self.find_sources_which_include_header_file(header_file)))
            for header_file in header_files
        }

        return mapping_source_paths_dict

    def norm_filepaths(self, filepaths):
        """Normalized a list of filepaths by applying
        convert_to_repo_relative_path to each line"""
        return list(map(self.convert_to_repo_relative_path, filepaths))

    def get_input_files(self):
        """Return the list of input files, depending on configuration"""
        if self.__config.from_stdin:
            filepath_lines = sys.stdin.readlines()
            return _read_filepaths_from_lines(
                self.norm_filepaths(filepath_lines))

        if self.__config.from_list:
            return self.norm_filepaths(self.__config.from_list)

        return list(
            map(
                self.convert_to_repo_relative_path,
                self.get_changed_files_for_merge(self.__config.project_root,
                                                 self.__config.merge_base)))

    def _filter_by_search_directories(self, filepaths):
        """Returns list of files located in search directories"""
        def is_in_search_directories(filepath):
            return any(sd_filepath in filepath
                       for sd_filepath in self.search_directories)

        filtered_filepaths = set(filter(is_in_search_directories, filepaths))
        LOGGER.info('input files to process = %s', filtered_filepaths)
        return filtered_filepaths

    def _group_code_files(self, input_files):
        """Takes list of files as an input, takes only those which located
        in search_directories and returns a tuple consists of
        source and header files
        """
        LOGGER.info('input files = %s', input_files)
        input_files = self._filter_by_search_directories(input_files)

        # Filtering and finding relevant filenames
        source_files = set(filter(self.is_source_code_file, input_files))
        header_files = list(filter(self.is_header_code_file, input_files))
        LOGGER.info('input source files = %s', source_files)
        return (source_files, header_files)

    def _map_compilation_units_with_headers(self):
        LOGGER.info("### MAP COMPILATION UNITS WITH HEADERS ### ")
        input_files = self._list_file_paths(self.is_header_code_file)
        mapped_files_dict = self.map_source_files_with_headers(input_files)

        export_mapping_report(self.__config.with_mapping_report,
                              mapped_files_dict)

        if self.__config.to_stdout:
            mapped_files_list = []
            for header, compilation_units in mapped_files_dict.items():
                for compilation_unit in compilation_units:
                    mapped_files_list.append("{}, {}".format(
                        header, compilation_unit))
            self.output_producer(mapped_files_list)

    def _find_compilation_units_for_headers(self):
        initial_input_files = self.get_input_files()
        (input_source_files, input_header_files) = \
            self._group_code_files(initial_input_files)

        LOGGER.info("### FINDING COMPILATION UNITS FOR HEADERS ### ")
        found_source_files = self.find_sources_for_header_files(
            input_header_files)

        LOGGER.info('found source files = %s', found_source_files)

        output_source_files = input_source_files | found_source_files

        filtered_output_source_files = list(
            filter(self.is_output_filter_satisfied, output_source_files))
        LOGGER.info('output paths = %s', filtered_output_source_files)
        self.output_producer(filtered_output_source_files)

    def run_find_includes(self):
        """Entrypoint method for FindIncludes class.
        It performs actual search"""
        if self.__config.with_mapping_report:
            self._map_compilation_units_with_headers()
        else:
            self._find_compilation_units_for_headers()


def _get_fileid_from_path(header_filepath):
    """Returns base name of the filepath provided"""
    return path.basename(header_filepath)


def _read_filepaths_from_lines(line_or_lines):
    """Read filepaths one or several lines. These filepaths must be \
    whitespace separated"""
    lines = None

    if isinstance(line_or_lines, list):
        lines = line_or_lines
    else:
        lines = [line_or_lines]

    # Converts a list of lists into a list leaving the empty strings out
    def flatten(list_of_lists):
        return [item for a_list in list_of_lists for item in a_list if item]

    return flatten(
        [filepaths_line.rstrip("\'\"\n").split() for filepaths_line in lines])


def _get_submodule_old_commit(repo_root, submodule, commit):
    """Get commit hash of the previous state of submodule

    :param repo_root: Absolute path of the parent repository
                        of the submodule
    :param submodule: Path of the submodule in the repository
    :param commit: Commit to get difference between it and HEAD
    :return: Commit hash which submodule had before the change
    """
    sb_diff, sb_diff_rc = git_diff_submodule(repo_root, commit, submodule)
    _exit_on_error_code(sb_diff_rc)
    old_commit = None
    for line in sb_diff.split("\n"):
        # What to do if it is a new submodule? List all files from it?
        if re.match(r"\-Subproject\s+commit\s+[0-9a-f]{40}", line):
            old_commit = re.findall(r"[0-9a-f]{40}", line)[0]
            break

    return old_commit


def _exit_on_error_code(return_code):
    if return_code != 0:
        log_and_exit(RC_GIT_COMMAND_ERROR)
