set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -fno-access-control")

function(make_ut)
    cmake_parse_arguments(
        UT
        ""
        "NAME;INSTALL_DIR"
        "SRC;INCLUDES;LINKS;LIBRARIES"
        ${ARGN})

    # Add an executable with NAME using cpp files specified in SRC
    add_executable(${UT_NAME}
        ${UT_SRC})

    target_include_directories(${UT_NAME}
        PRIVATE
            ${UT_INCLUDES})

    target_link_directories(${UT_NAME}
        PRIVATE
            ${UT_LINKS})

    target_link_libraries(${UT_NAME}
        gtest
        gtest_main
        pthread
        gmock
        gmock_main
        rt
        dl
        -Wl,--whole-archive ${UT_LIBRARIES} -Wl,--no-whole-archive # used to export all testcase symbols
        )

    install(TARGETS ${UT_NAME}
        RUNTIME DESTINATION ${UT_INSTALL_DIR})
endfunction()

function(run_ut)
    cmake_parse_arguments(RUN
        ""
        "TARGET;OUTDIR"
        "EXTRACT_PATTERNS;REMOVE_PATTERNS"
        ${ARGN})

    set(outdir ${RUN_OUTDIR})
    message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")

    if(NOT DEFINED ENV{RUN_GTEST_DISABLE})
        if("$ENV{LCOV_VERSION}" VERSION_GREATER_EQUAL "2.0")
            set(LCOV_ARGUMENTS --branch-coverage --filter branch --ignore-errors mismatch -ignore-errors negative)
        else()
            set(LCOV_ARGUMENTS --rc lcov_branch_coverage=1)
        endif()

        add_custom_target(RUN_GTest_${RUN_TARGET} ALL DEPENDS ${RUN_TARGET})
        add_custom_command(TARGET RUN_GTest_${RUN_TARGET}
            POST_BUILD
            COMMAND ${RUN_TARGET} --gtest_output=xml:${outdir}/lcov/gtest/${RUN_TARGET}.xml --gtest_color=yes || echo "Gtest Failed,but continue next step"
            COMMAND lcov ${LCOV_ARGUMENTS} -q -c -o ${RUN_TARGET}_all.info -d .
            COMMAND lcov ${LCOV_ARGUMENTS} --extract ${RUN_TARGET}_all.info '${RUN_EXTRACT_PATTERNS}' -o ${RUN_TARGET}_ext.info > /dev/null
            COMMAND lcov ${LCOV_ARGUMENTS} --ignore-errors unused --remove ${RUN_TARGET}_ext.info '${RUN_REMOVE_PATTERNS}' -o ${RUN_TARGET}.info > /dev/null
            COMMAND lcov ${LCOV_ARGUMENTS} --summary ${RUN_TARGET}.info
            COMMAND genhtml -q ${RUN_TARGET}.info -o ${outdir}/lcov/${RUN_TARGET} ${LCOV_ARGUMENTS})
    endif()
endfunction()
