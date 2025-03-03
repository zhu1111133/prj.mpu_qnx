#==============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
#/ @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#==============================================================================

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

add_custom_target(coverage
		COMMAND lcov -c -i -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} --no-external -o cov_before.info
		COMMAND ctest
		COMMAND lcov -c -d ${CMAKE_BINARY_DIR} -b ${CMAKE_SOURCE_DIR} --no-external -o cov_after.info
		COMMAND lcov -a cov_before.info -a cov_after.info -o cov.info
		COMMAND genhtml -o ${CMAKE_BINARY_DIR}/html cov.info
    )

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
			${HEADERS_CORE_PUBLIC}
			${HEADERS_CORE_INTERNAL}
        )

    add_test(${CORETYPES_UT_NAME} ${CORETYPES_UT_NAME} "--gtest_output=xml:${UT_RESULT_DIR}/${CORETYPES_UT_NAME}.xml")

    # Include standard repository directories 'src' and 'include'
    # and additional directories specified by INCLUDES
    target_include_directories(${CORETYPES_UT_NAME}
        PRIVATE
			${PROJECT_SOURCE_DIR}/src
			${PROJECT_SOURCE_DIR}/include
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/>
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src/ara/core>
			$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests>
			${CORETYPES_UT_INCLUDES}
        )

    target_compile_options(${CORETYPES_UT_NAME} PRIVATE -O -ggdb)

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

    install(TARGETS ${CORETYPES_UT_NAME}
			RUNTIME DESTINATION share/test/VRTE_UT/${PROJECT_NAME}
			COMPONENT UT
        )

    # Add the test as dependency to the build target
    add_dependencies(build_UT ${CORETYPES_UT_NAME})

endfunction()
