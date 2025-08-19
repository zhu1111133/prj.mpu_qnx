#!/usr/bin/env python
# Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
import sys
from pathlib import Path
from typing import Optional
from typing import Tuple

class FileCompare:
    """
    Class to compare two files. If patterns are set, only content between start to end pattern will be compared.
    Multiple patterns or regex are not allowed.

    :param: source_file: source file to compare
    :param: target_file: target file to compare
    :param: start_pattern: start pattern to compare
    :param: end_pattern: end pattern to compare
    """
    def __init__(self, source_file : Path, target_file : Path ,
                 start_pattern : Optional[str] = None, end_pattern : Optional[str] = None):
        self.source_file = source_file
        self.target_file = target_file
        self.start_pattern = start_pattern
        self.end_pattern = end_pattern

    def compare(self) -> bool:
        """
        Compare the source file with target file.
        In case start_pattern and end_pattern is provided, compare the content between the patterns
        :return: Returns true if files, resp. sections, are identical and vice versa
        """
        first_line_source = 0
        last_line_source = 0
        first_line_target = 0
        last_line_target = 0
        if self.start_pattern != None:
            first_line_source, first_line_target = self.__find_pattern_in_files(self.start_pattern)
        
        if self.end_pattern != None:
            last_line_source, last_line_target = self.__find_pattern_in_files(self.end_pattern)
        
        return self.__compare_line_by_line(first_line_source, last_line_source, first_line_target, last_line_target)

    def __compare_line_by_line(self, source_first_line, source_last_line, target_first_line, target_last_line) -> bool:
        """
        Compare sections in two files line by line

        :param: source_first_line The first line in the source file which should be compared, if 0 the first line will be used
        :param: source_last_line The last line in the source file which should be compared, if 0 the last line will be used
        :param: target_first_line The first line in the target file which should be compared, if 0 the first line will be used
        :param: target_last_line The last line in the target file which should be compared, if 0 the last line will be used
        :return: Returns true if sections are identical and vice versa
        :rtype: bool
        """
        source_lines = []
        target_lines = []

        with open(self.source_file, 'r') as source_fp:
            source_lines = source_fp.readlines()

        with open(self.target_file, 'r') as target_fp:
            target_lines = target_fp.readlines()
        
        if source_last_line == 0:
            source_last_line = len(source_lines)
        
        if target_last_line == 0:
            target_last_line = len(target_lines)

        # print(f"TRACE: Comparing lines from {source_first_line + 1} to {source_last_line + 1} in {self.source_file} with lines from {target_first_line + 1} to {target_last_line + 1} in {self.target_file}")

        if source_last_line - source_first_line != target_last_line - target_first_line:
            print('ERROR: Sections differ, as they are of a different amount of lines of code!')
            return False
        
        line_count = source_last_line - source_first_line

        for i in range(line_count):
            if source_lines[source_first_line + i] != target_lines[target_first_line + i]:
                suffix = '';
                if self.__strings_differ_in_whitespaces_only(source_lines[source_first_line + i], target_lines[target_first_line + i]):
                    suffix = ' in nonprintable characters'

                print(f'ERROR: First line which differs between source {self.source_file}:{source_first_line + i + 1} and target {self.target_file}:{target_first_line + i + 1}{suffix}:', file=sys.stderr)
                print(f'source: {source_lines[source_first_line + i]}', end ="", file=sys.stderr)
                print(f'target: {target_lines[target_first_line + i]}', end ="", file=sys.stderr)
                return False
        
        return True
    
    def __strings_differ_in_whitespaces_only(self, a, b):
        """
        Returns true if the two given strings do only differ in whitespaces/tabs and vice versa

        :param: a The first string to be compared
        :param: b The second string to be compared
        :return: true if the two given strings do only differ in whitespaces/tabs and vice versa
        :rtype: bool
        """
        printable_a = a.translate(str.maketrans('', '', ' \n\t\r'))
        printable_b = b.translate(str.maketrans('', '', ' \n\t\r'))
        return printable_a == printable_b and a != b

    def __find_pattern_in_files(self, pattern) -> Tuple[int, int]:
        """
        Search the pattern in both source and target file. If pattern could not be found, exception is thrown.
        :return: Returns the line numbers, first source then target file
        """
        begin_source_line = self.__find_pattern_in_file(self.source_file, pattern)
        begin_target_line = self.__find_pattern_in_file(self.target_file, pattern)
        return begin_source_line, begin_target_line

    def __find_pattern_in_file(self, file_path, pattern) -> int:
        """
        Search for the given pattern in the given file. If pattern could not be found, exception is thrown.

        :param: file_path The path to the file which should be searched for the given pattern
        :param: pattern The pattern which should be searched for in the given file
        :return: Returns the line number
        :rtype: int
        """
        with open(file_path, 'r') as fp:
            # read all lines in a list
            lines = fp.readlines()
            for line in lines:
                # check if string present on a current line
                if line.find(pattern) != -1:
                    return lines.index(line) + 1 # index starts at 0, line numbers at 1
        
        message = f"ERROR: Cannot find pattern (\"{pattern}\") in file \"{file_path}\""
        raise Exception(message)
