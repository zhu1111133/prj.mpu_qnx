#=============================================================================
#  C O P Y R I G H T
#-----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
#=============================================================================
# Maintainer(s): EXTERNAL Vladislav Tsendrovskii (XC-DX/ESW4)
# ----------------------------------------------------------------------------

set(_separator =============================================================================================================)

# Adds target with provided name. ARGN(rest arguments) used as target source files.
function(qual_add_target _target_name)
    add_executable(${_target_name} ${ARGN})
    target_include_directories(${_target_name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/source/include)
    target_compile_definitions(${_target_name} PRIVATE ${QUAL_DEFINES})
    target_link_libraries(${_target_name} PRIVATE GTest::gtest_main GTest::gmock_main)
endfunction()

# Print git repository info.
function(qual_print_repo_info)
    find_package(Git REQUIRED)

    macro(_qual_git_cmd VAR)
        execute_process(COMMAND ${GIT_EXECUTABLE} ${ARGN} OUTPUT_VARIABLE ${VAR})
        string(STRIP "${${VAR}}" ${VAR})
    endmacro()

    _qual_git_cmd(_dirty diff --stat)
    _qual_git_cmd(_gtest_commit rev-parse HEAD)
    _qual_git_cmd(
        _gtest_tag
        tag
        --points-at
        HEAD)

    message("\nQualification Repository Info:")
    message("${_separator}")
    if(_dirty)
        message(WARNING "Repository is dirty. Please clean up it!!!\n${_dirty}")
    endif()
    message(STATUS "GoogleTest Baremetal Commit: ${_gtest_commit}")
    message(STATUS "GoogleTest Baremetal Tag:    ${_gtest_tag}")
    message("${_separator}\n")
endfunction()

# Print various info such as cmake version, platform, compiler, flags, etc.
function(qual_print_config_info)
    message("\nConfiguration Info:")
    message("${_separator}")
    message(STATUS "CMake:                 ${CMAKE_COMMAND} (${CMAKE_VERSION})")
    message(STATUS "CMake Generator:       ${CMAKE_GENERATOR} (${CMAKE_MAKE_PROGRAM})")
    message(STATUS "Host Platform:         ${CMAKE_HOST_SYSTEM_NAME} (${CMAKE_HOST_SYSTEM_VERSION})")
    message(STATUS "Target Platform:       ${CMAKE_SYSTEM_PROCESSOR}")
    message(STATUS "Compiler (CXX):        ${CMAKE_CXX_COMPILER}")
    message(STATUS "Compiler Version:      ${CMAKE_CXX_COMPILER_VERSION}")
    message(STATUS "Compiler Flags:        ${CMAKE_CXX_FLAGS}")
    message(STATUS "Linker Flags:          ${CMAKE_EXE_LINKER_FLAGS}")
    string(REPLACE ";"
                   " "
                   _gtestDefines
                   "${GTEST_DEFINES}")
    string(REPLACE ";"
                   " "
                   _qualDefines
                   "${QUAL_DEFINES}")
    message(STATUS "GoogleTest Defines:    ${_gtestDefines}")
    if(QUAL_DEFINES)
        message(STATUS "Qualification Test Defines:\n" "                       ${_qualDefines}")
    endif()
    message(STATUS "System PATH:           $ENV{PATH}")
    message("${_separator}\n")
endfunction()

# Calculate & print fingerprint for all executables(including GTest).
function(qual_print_executable_sha)
    add_custom_command(
        TARGET ${PROJECT_NAME}
        POST_BUILD
        COMMAND @${CMAKE_COMMAND} -E echo
        COMMAND @${CMAKE_COMMAND} -E echo "SHA256 Checksum"
        COMMAND @${CMAKE_COMMAND} -E echo "${_separator}"
        COMMAND @${CMAKE_COMMAND} -E sha256sum $<TARGET_FILE:GTest::gtest> $<TARGET_FILE:GTest::gmock>
                $<TARGET_FILE:GTest::gtest_main> $<TARGET_FILE:GTest::gmock_main> $<TARGET_FILE:${PROJECT_NAME}>
        COMMAND @${CMAKE_COMMAND} -E echo "${_separator}"
        COMMAND @${CMAKE_COMMAND} -E echo)
endfunction()
