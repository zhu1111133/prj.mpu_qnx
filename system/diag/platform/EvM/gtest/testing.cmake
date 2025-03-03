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

# set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -D_WAVE33_P_ -DUNIT_TEST")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++2a")

if(LOCAL_DIAG_UT)
# Locate GTest
    find_package(GTest  REQUIRED)
    find_library(GMOCK gmock)
    if(GTest_FOUND)
        message(STATUS "GTEST was found")
    else()
        message(FATAL_ERROR, "GTEST was not found!")
    endif()

    # find_package(GMock  REQUIRED)
    # if(GMock_FOUND)
    #     message(STATUS "GMock was found")
    # else()
    #     message(FATAL_ERROR, "GMock was not found!")
    # endif()

    # Locate Threads
    find_package(Threads REQUIRED)

    # setup interface library
    add_library(google_test_if INTERFACE)

    get_filename_component(GMOCK_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)

    target_include_directories(google_test_if SYSTEM
        INTERFACE
            ${GTEST_INCLUDE_DIRS}
            # ${GMOCK_INCLUDE_DIRS}
            /usr/src/googletest/googlemock/include
        )

    message(STATUS "${GMOCK_INCLUDE_DIRS}")

    target_link_libraries(google_test_if
        INTERFACE
            GTest::gtest_main
            # GTest::gmock_main
            /usr/lib/libgmock_main.a
            /usr/lib/libgmock.a
        )

    # export ut::Testing
    add_library(ut::Testing ALIAS google_test_if)
else()
    set(GTEST ../../../../vrte/unitest/linux_x86/googletest_baremetal/)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/gtest/* --cs-exclude-file-abs-wildcard=*/EvMTest/*")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/Common/*")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --cs-exclude-file-abs-wildcard=*/Executable/*")
endif()

set(MOCK_PATH ${CMAKE_CURRENT_SOURCE_DIR}/mocks)
set(SRC_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../)

# Unit test function helper
function(make_ut)
    cmake_parse_arguments(UT
        ""
        "NAME"
        "SRC;INCLUDES"
        ${ARGN}
        )

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${UT_NAME}
		    ${UT_SRC}
        )

    if(LOCAL_DIAG_UT)
        add_test(${UT_NAME} ${UT_NAME} "--gtest_output=xml:${UT_RESULT_DIR}/${UT_NAME}.xml")

        # Include standard repository directories 'src' and 'include'
        # and additional directories specified by INCLUDES
        target_include_directories(${UT_NAME}
        PRIVATE
            ${PROJECT_SOURCE_DIR}/src
            ${PROJECT_SOURCE_DIR}/include
            ${UT_INCLUDES}
        )

        # target_include_directories(${UT_NAME}
        #     BEFORE
        #     ${UT_INCLUDES}
        # )
        target_compile_options(${UT_NAME} PRIVATE -O -ggdb)

        target_link_libraries(${UT_NAME}
            PRIVATE
                ut::Testing
            )

        install(TARGETS ${UT_NAME}
                RUNTIME DESTINATION ${CMAKE_SOURCE_DIR}/UT/${UT_NAME}
                COMPONENT UT
            )
        # # Add the test as dependency to the build target
        # add_dependencies(build_UT ${UT_NAME})
    else()
        target_include_directories(${UT_NAME}
        PRIVATE
            ${GTEST}/gtest/googlemock/include/
            ${UT_INCLUDES}
        )

        target_link_libraries(${UT_NAME} gtest gtest_main pthread gmock gmock_main)

        install(TARGETS ${UT_NAME}
            RUNTIME DESTINATION ${UT_DIR}/EvM/
        )

        install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${UT_NAME}.csmes
            DESTINATION ${UT_DIR}/EvM/
        )
    endif()
endfunction()


function(run_ut)
    cmake_parse_arguments(RUN
            "VERBOSE"
            "TARGET;OUTDIR"
            ""
            ${ARGN}
            )

    set(verbose ${RUN_VERBOSE})
    set(outdir ${RUN_OUTDIR})
    message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
    #################################################################################
    #                  common parts for all cmake scripts to run gtest              #
    #            just copy as the ending of gtest's root CMakeLists.txt             #
    #################################################################################
    # SCM will run all testcase after all modules's gtest code compile finsish
    # and via to define RUN_GTEST_DISABLE to disable run gtest in each modules compile process.
    if(DEFINED ENV{RUN_GTEST_ENABLE})
        add_custom_target(RUN_GTest_${RUN_TARGET} ALL DEPENDS ${RUN_TARGET})
        add_custom_command(TARGET RUN_GTest_${RUN_TARGET}
                POST_BUILD
                COMMAND ${RUN_TARGET} --gtest_output=xml:${outdir}/lcov/gtest/${RUN_TARGET}.xml --gtest_color=yes || echo "Gtest Failed,but continue next step"
                COMMAND lcov -q -c -o ${RUN_TARGET}_all.info -d .
                COMMAND lcov --extract ${RUN_TARGET}_all.info '*/EvM/*' -o ${RUN_TARGET}_ext.info
                COMMAND lcov --remove ${RUN_TARGET}_ext.info '*/gtest/*' '*/output/*' -o ${RUN_TARGET}.info
                COMMAND genhtml -q ${RUN_TARGET}.info -o ${outdir}/lcov/${RUN_TARGET}
                )
    endif()

endfunction()
