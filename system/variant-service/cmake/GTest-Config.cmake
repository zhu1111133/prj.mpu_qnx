message(STATUS "########################################################################")
message(STATUS "#          Find GTest    Config.cmake Start                           # ")
message(STATUS "########################################################################")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fno-access-control")

set(MOCK_PATH ${CMAKE_CURRENT_SOURCE_DIR}/mocks)
set(SRC_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../)
set(TOP_DIR ${GTEST_SWUP_LIB_DIRS})
set(GTEST ../../../../vrte/unitest/linux_x86/googletest_baremetal/)


function(run_gtest)
    cmake_parse_arguments(ARGS
            "VERBOSE"
            "TARGET;OUTDIR"
            ""
            ${ARGN}
    )

    set(verbose ${ARGS_VERBOSE})
    set(GTEST_MAIN_BIN ${ARGS_TARGET})
    set(outdir ${ARGS_OUTDIR})
    message(STATUS "CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
    #################################################################################
    #                  common parts for all cmake scripts to run gtest              #
    #            just copy as the ending of gtest's root CMakeLists.txt             #
    #################################################################################
    # SCM will run all testcase after all modules's gtest code compile finsish
    # and via to define RUN_GTEST_DISABLE to disable run gtest in each modules compile process.
    if(NOT DEFINED ENV{RUN_GTEST_DISABLE})
        add_custom_target(RUN_GTest_${GTEST_MAIN_BIN} ALL DEPENDS ${GTEST_MAIN_BIN})
        add_custom_command(TARGET RUN_GTest_${GTEST_MAIN_BIN}
                POST_BUILD
                COMMAND ${GTEST_MAIN_BIN} --gtest_output=xml:${outdir}/lcov/gtest/${GTEST_MAIN_BIN}.xml --gtest_color=yes || echo "Gtest Failed,but continue next step"
                COMMAND lcov -q -c -o ${GTEST_MAIN_BIN}_all.info -d .
                COMMAND lcov --extract ${GTEST_MAIN_BIN}_all.info '*/swupdate/*' -o ${GTEST_MAIN_BIN}_ext.info
                COMMAND lcov --remove ${GTEST_MAIN_BIN}_ext.info '*/gtest/*' '*/output/*' -o ${GTEST_MAIN_BIN}.info
                COMMAND genhtml -q ${GTEST_MAIN_BIN}.info -o ${outdir}/lcov/${GTEST_MAIN_BIN}
        )
    endif()

endfunction(run_gtest)

function(link_and_include_autosar target)

endfunction(link_and_include_autosar)


function(link_and_include_utility target)
    # set library search path
    message(STATUS "UTILITY_LIB_PATH: ${UTILITY_LIB_PATH}")
    target_link_libraries(${target} PUBLIC Utility_swupdate)
    add_dependencies(${target}  Utility_swupdate)

    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "zip" "doip" "cmdline" "hexparser" "net" "json" "type" )
    foreach (SUB_DIR ${SUB_DIR_LIST})
        message(STATUS "target_include_directories: target: ${target} -> ${TOP_DIR}/${SUB_DIR}")
        target_include_directories(${target} PUBLIC ${TOP_DIR}/${SUB_DIR})
    endforeach ()

endfunction()

function(build_utility installpath)
    add_library(Utility_swupdate STATIC)
    set(SUB_DIR_LIST "log" "utl" "debug" "app" "per" "com" "fsm" "arc" "zip" "doip" "cmdline" "hexparser" "net" "json" "type")

    foreach (SUB_DIR ${SUB_DIR_LIST})
        aux_source_directory(${TOP_DIR}/${SUB_DIR} LIB_SRC_LIST)
        target_include_directories(Utility_swupdate PRIVATE ${TOP_DIR}/${SUB_DIR})
    endforeach ()
    target_include_directories(Utility_swupdate PRIVATE ${TOP_DIR}/type)

    target_sources(Utility_swupdate PRIVATE ${LIB_SRC_LIST})
    set_target_properties(Utility_swupdate PROPERTIES POSITION_INDEPENDENT_CODE ON)
    set_target_properties(Utility_swupdate PROPERTIES ARCHIVE_OUTPUT_DIRECTORY ${installpath})
    link_and_include_poco(Utility_swupdate)

    # install(TARGETS Utility_swupdate ARCHIVE DESTINATION ${installpath})
endfunction()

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

    target_include_directories(${UT_NAME}
            PRIVATE
            ${GTEST}/gtest/googlemock/include/
            ${UT_INCLUDES}
    )

    target_link_libraries(${UT_NAME} gtest gtest_main pthread gmock gmock_main)


    install(TARGETS ${UT_NAME}
            RUNTIME DESTINATION ${UT_DIR}/SwUpdate/
    )

    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${UT_NAME}.csmes
            DESTINATION ${UT_DIR}/SwUpdate/
    )

endfunction()

if (LINUX_X86_64)
    SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
    SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")

else(LINUX_X86_64)
    get_filename_component(GTEST_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../vrte/prebuild/${TARGET_PLATFORMS_OS}/lib/cmake/GTest" ABSOLUTE) # get absoulte gtestpath

    message(STATUS GTEST=${GTEST})
    message(STATUS GTEST_PATH=${GTEST_PATH})
    if (EXISTS ${GTEST_PATH})
        #include GTest from QNX SDK
        list(APPEND CMAKE_MODULE_PATH ${GTEST_PATH}) # including gtest module path to cmake include module path
        list(APPEND CMAKE_FIND_ROOT_PATH ${GTEST_PATH}) # including gtest module path to cmakefind module path
        message(${CMAKE_MODULE_PATH})
        enable_testing()

        find_package(GTest 1.8 REQUIRED CONFIG)
        if(GTest_FOUND)
            message(STATUS "GTEST was found")
        else()
            message(FATAL_ERROR, "GTEST was not found!")
        endif()

    else()
        message(FATAL_ERROR "[Can't not find path] ${GTEST_PATH}")
    endif()

    SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
    SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")

endif()

message(STATUS "########################################################################")
message(STATUS "#          Find GTest    Config.cmake End                             # ")
message(STATUS "########################################################################")