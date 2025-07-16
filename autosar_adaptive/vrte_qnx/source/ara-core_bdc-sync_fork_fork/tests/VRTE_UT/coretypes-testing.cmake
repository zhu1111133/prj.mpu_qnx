#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# Locate GTest and GMOCK
find_package(GTest REQUIRED)
find_library(GMOCK gmock)
if(GMOCK)
    message(STATUS "GMOCK was found")
else()
    message(FATAL_ERROR, "GMOCK was not found!")
endif()

# Locate Threads
find_package(Threads REQUIRED)

# setup interface library
add_library(coretypes_test_if INTERFACE)

get_filename_component(GMOCK_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)

target_include_directories(coretypes_test_if SYSTEM
    INTERFACE
        ${GTEST_INCLUDE_DIRS}
    )

target_link_libraries(coretypes_test_if
    INTERFACE
        GTest::gtest_main
        GTest::gmock_main
    )

# export coretypes::Testing
add_library(coretypes::Testing ALIAS coretypes_test_if)

# interface library which holds the ctc targets as properties
add_library(ctc-coverage INTERFACE)

if(_ARA_CORE_UT_COVERAGE_ANNOTATION)
    add_compile_definitions(__CODE_COVERAGE_ANNOTATION__)
endif()

# Unit test function helper
function(coretypes_ut)
    cmake_parse_arguments(CORETYPES_UT
        ""
        "NAME"
        "SRC;INCLUDES"
        ${ARGN}
        )

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${CORETYPES_UT_NAME}
		    ${CORETYPES_UT_SRC}
        )

    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    target_include_directories(${CORETYPES_UT_NAME}
        PRIVATE
			${PROJECT_SOURCE_DIR}/src
			${PROJECT_SOURCE_DIR}/include
            ${PROJECT_SOURCE_DIR}/tests/common
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/>
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/core>
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests>
			${CORETYPES_UT_INCLUDES}
        )

    target_compile_options(${CORETYPES_UT_NAME} PRIVATE -ggdb)
    
    Add_Sanitizer_Options(${CORETYPES_UT_NAME})

    # Link coretypes::Tesing automatically
    target_link_libraries(${CORETYPES_UT_NAME}
        PRIVATE
            coretypes::Testing
        )

    # set CTC_TARGETS list and propagate
    set_property(TARGET ctc-coverage
            APPEND
            PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${CORETYPES_UT_NAME}"
        )

    if(ARA_TEST_CTC_COVERAGE)
        coverage_instrument_targets(
            VERBOSE
            TARGETS ${CORETYPES_UT_NAME}
        )
    endif()

    # gcov/lcov support for Native Linux
    if(_ARA_CORE_GCOV_INSTRUMENT)
        set_target_properties(${CORETYPES_UT_NAME}
            PROPERTIES
            LINK_FLAGS "-ftest-coverage -fprofile-arcs -fprofile-dir=./"
        )
        target_compile_options(${CORETYPES_UT_NAME} PUBLIC "-ftest-coverage" "-fprofile-arcs" "-fprofile-dir=tmp")
    endif()
   
    # ctest support for Native Linux
    add_test(${CORETYPES_UT_NAME} ${CORETYPES_UT_NAME} "--gtest_output=xml:${UT_RESULT_DIR}/${CORETYPES_UT_NAME}.xml")

    install(TARGETS ${CORETYPES_UT_NAME}
			RUNTIME DESTINATION share/test/VRTE_UT/${package_name}
			COMPONENT UT
        )

    # Add the test as dependency to the build target
    add_dependencies(build_UT ${CORETYPES_UT_NAME})

endfunction()
