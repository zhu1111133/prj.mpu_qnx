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

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")

# Unit test function helper
function(make_ut)
    cmake_parse_arguments(UT
        ""
        "NAME;INSTALL_DIR"
        "SRC;INCLUDES"
        ${ARGN}
        )

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${UT_NAME}
        ${UT_SRC})

    target_include_directories(${UT_NAME} 
        PRIVATE
            ${UT_INCLUDES})

    target_link_libraries(${UT_NAME} gtest gtest_main pthread gmock gmock_main
        PRD::FDBUS rt PRD::LOG dl)

    install(TARGETS ${UT_NAME}
        RUNTIME DESTINATION ${UT_INSTALL_DIR})     
endfunction()


function(run_ut)
    cmake_parse_arguments(RUN
        "VERBOSE"
        "TARGET;OUTDIR"
        ""
        ${ARGN})

    set(verbose ${RUN_VERBOSE})
    set(outdir ${RUN_OUTDIR})
    message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
    #################################################################################
    #                  common parts for all cmake scripts to run gtest              #
    #            just copy as the ending of gtest's root CMakeLists.txt             #
    #################################################################################
    # SCM will run all testcase after all modules's gtest code compile finsish 
    # and via to define RUN_GTEST_DISABLE to disable run gtest in each modules compile process.
    if(NOT DEFINED ENV{RUN_GTEST_DISABLE})
        if("$ENV{LCOV_VERSION}" VERSION_GREATER_EQUAL "2.0")
            set(LCOV_ARGUMENTS --branch-coverage --filter branch)
        else()
            set(LCOV_ARGUMENTS --rc lcov_branch_coverage=1)
        endif()

        add_custom_target(RUN_GTest_${RUN_TARGET} ALL DEPENDS ${RUN_TARGET})
        add_custom_command(TARGET RUN_GTest_${RUN_TARGET}
            POST_BUILD
            COMMAND ${RUN_TARGET} --gtest_output=xml:${outdir}/lcov/gtest/${RUN_TARGET}.xml --gtest_color=yes || echo "Gtest Failed,but continue next step"
            COMMAND lcov ${LCOV_ARGUMENTS} -q -c -o ${RUN_TARGET}_all.info -d .
            COMMAND lcov ${LCOV_ARGUMENTS} --extract ${RUN_TARGET}_all.info '*/lmk/*' -o ${RUN_TARGET}_ext.info > /dev/null
            COMMAND lcov ${LCOV_ARGUMENTS} --ignore-errors unused --remove ${RUN_TARGET}_ext.info '*/prd_gtest/*' '*/output/*' -o ${RUN_TARGET}.info > /dev/null
            COMMAND lcov ${LCOV_ARGUMENTS} --summary ${RUN_TARGET}.info
            COMMAND genhtml -q ${RUN_TARGET}.info -o ${outdir}/lcov/${RUN_TARGET} ${LCOV_ARGUMENTS})
    endif()
endfunction()
