#!/usr/bin/env python3

"""
Module to check if binary tests from CMake
are included in the py test files.
"""

from pathlib import Path


TEST_NAME_START = 'IT_DSOMEIP_'


def get_cmake_tests(cmake_lists):
    """
    Get list of tests from a given CMakeLists.txt.
    """
    tests = []
    with open(cmake_lists) as cmake_file:
        for line in cmake_file:
            line = line.strip()
            test_line_start = f'add_subdirectory("{TEST_NAME_START}'
            if line.startswith(test_line_start):
                line = line[len(test_line_start) - len(TEST_NAME_START):]
                line = line[:line.index('"')]
                tests.append(line)
    return tests


def get_py_tests(py_tests_path):
    """
    Get lines from test_*.py files where BTs are referenced
    as part of the execution list (normal or xfail).
    """
    test_files = {}
    for path in Path(py_tests_path).rglob('test_*.py'):
        path = path.resolve()
        test_files[path] = []
        with open(path) as py_file:
            for line in py_file:
                line = line.strip()
                if '#' in line:
                    line = line[:line.index('#')]
                if TEST_NAME_START in line:
                    test_files[path].append(line)
    return test_files


def print_disabled_tests(build_py):
    """
    Print tests from CMakeLists.txt which are not referenced in
    the test_*.py files.
    """
    for test, found_in in build_py.items():
        if not found_in:
            print(test)


def main():
    """
    Program entrypoint.
    """
    cmake_tests = get_cmake_tests('./tests/BTs_DSOMEIP/CMakeLists.txt')
    py_tests = get_py_tests('./tests/COMMON_BT/scapy')
    build_py = {}
    for cmake_test in cmake_tests:
        build_py[cmake_test] = []
        for py_file, py_lines in py_tests.items():
            for line in py_lines:
                if cmake_test in line:
                    build_py[cmake_test].append((py_file, line))
    print_disabled_tests(build_py)


if __name__ == "__main__":
    main()
