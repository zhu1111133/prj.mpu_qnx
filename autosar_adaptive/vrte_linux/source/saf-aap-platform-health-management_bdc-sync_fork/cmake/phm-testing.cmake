#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# Find GMock libraries
find_library(GMOCK gmock)
if(GMOCK)
    message(STATUS "GMOCK was found")
else()
    message(FATAL_ERROR, "GMOCK was not found!")
endif()

# Find Gtest libraries
find_package(GTest REQUIRED)
if(GTEST_FOUND)
    message(STATUS "GTEST was found")
else()
    message(FATAL_ERROR, "GTEST was not found!")
endif()
get_filename_component(GTest_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)
message("GTest_LIBRARY_DIR=${GTest_LIBRARY_DIR}")

# Libraries from GMock
set(GMOCK_LIBS gmock gmock_main)

set(GMOCK_LIBS ${GMOCK_LIBS} CACHE STRING "Gtest/Gmock libraries")

# Interface library which holds the targets as properties and all tested cpp files as sources
add_library(ut-coverage INTERFACE)

#
# UT helper function.
# - Add an executable with NAME
# - Add cpp files specified in SRC
# - Include standard repository directories 'source','include' and 'mocks
# - Include additional directories specified by INCLUDES
# - include additional directories with option BEFORE specified by arg "INCLUDES_BEFORE"
# - add a target dependencies specified by arg "DEPENDS"
# - Add to CTC_TARGETS List automatically
# - Maintain list of UT targets
# - Install UT Binaries
function(phm_ut)
    cmake_parse_arguments(PHM_UT
        ""
        "NAME"
        "SRC_FILE;TESTED_FILES;INCLUDES;INCLUDES_BEFORE;DEPENDS"
        ${ARGN}
        )

    add_executable(
        ${PHM_UT_NAME}
        ${PHM_UT_SRC_FILE}
        ${PHM_UT_TESTED_FILES}
        )
    if("${PHM_UT_DEPENDS}" STRGREATER "")
        add_dependencies(${PHM_UT_NAME} ${PHM_UT_DEPENDS})
    endif()

    target_include_directories(
        ${PHM_UT_NAME}
        BEFORE
        PRIVATE
        ${PHM_UT_INCLUDES_BEFORE}
        )

    target_include_directories(
        ${PHM_UT_NAME}
        PUBLIC
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}/mocks
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests/framework/source
        ${PHM_UT_INCLUDES}
        ${GTEST_INCLUDE_DIRS}
        )

    target_link_libraries(
        ${PHM_UT_NAME}
        vrte::core-types
        GTest::gtest_main
        GTest::gmock_main
        )

    # Add tested files to sources to be checked later
    target_sources(ut-coverage INTERFACE ${PHM_UT_TESTED_FILES})
    target_compile_definitions(ut-coverage INTERFACE __CTC__)
    if(UT_COVERAGE)
        # Add current target to target instrument list
        set_property(
            TARGET ut-coverage
            APPEND
            PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${PHM_UT_NAME}"
            )
    endif()

    set(PHM_UT_DEST tests/phm/unit)

    install(
        TARGETS ${PHM_UT_NAME}
        RUNTIME DESTINATION ${PHM_UT_DEST}
        COMPONENT package_test_ut
        )

    # Add the test as dependency to the build target
    add_dependencies(package_test_ut ${PHM_UT_NAME})
endfunction()

#
# SCT helper function. Generates and installs the executable for the SCT.
# - add an executable with arg "NAME"
# - add cpp files specified in arg "SRC_FILES"
# - include standard repository directories 'source/','include' and 'mocks'
# - include additional directories specified by arg "INCLUDES"
# - include additional directories with option BEFORE specified by arg "INCLUDES_BEFORE"
# - link additional libraries specified by arg "LINKS"
# - add a target dependencies specified by arg "DEPENDS"
# - install the binary target to 'share/demo/VRTE_SCT/SCT_NAME/'
function(phm_sct)
    cmake_parse_arguments(PHM_SCT
        ""
        "NAME"
        "SRC_FILES;INCLUDES;INCLUDES_BEFORE;LINKS;DEPENDS"
        ${ARGN}
        )

    add_executable(${PHM_SCT_NAME}
        ${PHM_SCT_SRC_FILES}
        )
    if("${PHM_SCT_DEPENDS}" STRGREATER "")
        add_dependencies(${PHM_SCT_NAME} ${PHM_SCT_DEPENDS})
    endif()

    target_include_directories(
        ${PHM_SCT_NAME}
        BEFORE
        PRIVATE
        ${PHM_SCT_INCLUDES_BEFORE}
        )

    target_include_directories(${PHM_SCT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests/framework/source
        ${PHM_SCT_INCLUDES}
        PUBLIC
        ${GTEST_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/tests/framework/source
        )

    target_link_libraries(${PHM_SCT_NAME}
        vrte::core-types
        ${PHM_SCT_LINKS}
        GTest::gtest_main
        GTest::gmock_main
        )

    # Set the executables deployment destination path
    # In case of manual ct exeuction.
    #set(PHM_SCT_DEST share/demo/test/VRTE_SCT/${PHM_SCT_NAME})
    # in case of automatic execution location
    set(PHM_SCT_DEST tests/phm/component)

    install(
        TARGETS ${PHM_SCT_NAME}
        RUNTIME DESTINATION ${PHM_SCT_DEST}
        COMPONENT package_test_ct
        )

    # Add the test as dependency to the build target
    add_dependencies(package_test_ct ${PHM_SCT_NAME})
endfunction()


#
# BT helper fuinction. Generates and installs the executable for the BT.
# - Add an executable with arg "NAME"
# - Add cpp files specified in arg "SRC_FILES"
# - Include directory _gen/VRTE_BT/manual_test/
# - Include additional directories specified by arg "INCLUDES"
# - Link additional libraries specified by arg "LINKS"
# - Linking to default library rb-phm is suppressed if arg "NO_DEFAULT_LINKS" (option) is set to TRUE
# - Install the binary target to 'dynamic/apps/swtests/PHM_SmokeTest/bin/'
function(phm_bt)
    cmake_parse_arguments(PHM_BT
        "NO_DEFAULT_LINKS"
        "NAME"
        "SRC_FILES;INCLUDES;LINKS;DEPENDS"
        ${ARGN}
        )

    add_executable(${PHM_BT_NAME}
        ${PHM_BT_SRC_FILES}
        )

    if("${PHM_BT_DEPENDS}" STRGREATER "")
        add_dependencies(${PHM_BT_NAME} ${PHM_BT_DEPENDS})
    endif()

    # Provide the path for header files relative to the root folder of cmake
    target_include_directories(${PHM_BT_NAME}
        PUBLIC
        ${phm_model_gen_dir}/VRTE_BT/manual_test/
        ${PHM_BT_INCLUDES}
        )

    if(NOT ${PHM_BT_NO_DEFAULT_LINKS})
        set(DEFAULT_LINKS rb-phm)
    endif()

    target_link_libraries(${PHM_BT_NAME}
        ${PHM_BT_LINKS}
        ${DEFAULT_LINKS}
        )

    set(PHM_BT_DEST dynamic/apps/swtests/PHM_SmokeTest/bin/)

    install(TARGETS ${PHM_BT_NAME}
        DESTINATION ${PHM_BT_DEST}
        COMPONENT package_test_bt
        )

    add_dependencies(package_test_bt ${PHM_BT_NAME})
endfunction()
