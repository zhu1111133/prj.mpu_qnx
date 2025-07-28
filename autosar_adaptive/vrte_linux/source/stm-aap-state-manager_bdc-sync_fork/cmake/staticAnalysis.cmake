#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

if(CPPCHECK)
    find_program(CMAKE_CXX_CPPCHECK NAMES cppcheck)
    if(CMAKE_CXX_CPPCHECK)
        list(APPEND CMAKE_CXX_CPPCHECK
            "-q"                # Do not show progress reports.
            "--enable=all"      # Enable all checks.
            "--inconclusive"    # Report potential false-positives.
            "--force"           # Force checking of all possible preprocessor configurations.
            "--inline-suppr"    # Parse inline suppression rules.
            "--suppressions-list=${CMAKE_CURRENT_SOURCE_DIR}/scripts/check/cppcheck_suppressions.txt")
    else()
        message(ERROR "cppcheck executable not found! (hint: apt install cppcheck)")
    endif()
endif()

if(CPPLINT)
    find_program(CMAKE_CXX_CPPLINT NAMES cpplint)

    if(CMAKE_CXX_CPPLINT)
        list(APPEND CMAKE_CXX_CPPLINT
            "--quiet"
            "--recursive"
            # -whitespace           Lets not enfore the whitespace rules from google.
            # +whitespace/tab       Tabs are not allowed for indentation.
            # -build/c++11          We have no reason to not allow c++11 headers.
            # -build/header_guard   Our header guards look different.
            "--filter=-whitespace,+whitespace/tab,-build/c++11,-build/header_guard")
    else()
        message(ERROR "cpplint executable not found! (hint: apt install cpplint)")
    endif()
endif()

if(CLANG_TIDY)
    find_program(CMAKE_CXX_CLANG_TIDY NAMES clang-tidy)

    if(NOT CMAKE_CXX_CLANG_TIDY)
        message(ERROR "clang-tidy executable not found! (hint: apt install clang-tidy)")
    endif()
endif()
