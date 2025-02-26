############################################################
#####       Function that automatically sets           ##### 
#####       includes and linking for the test          ##### 
############################################################


if(coverage)
    find_package(Coverage REQUIRED)
endif()

function (UNIT_TEST_SETTINGS EXE_NAME_ARG)
    add_dependencies(ut ${EXE_NAME_ARG})
    # Do standard linking and includes
    SET_STD_INCLUDES_AND_LINKING(${EXE_NAME_ARG})

    if(coverage)
        # Instrument the executable to get codecoverage details.
        include(${CONAN_LIB_DIRS_CTC}/cmake/coverage/coverage-config.cmake)
        coverage_instrument_targets(VERBOSE TARGETS ${EXE_NAME_ARG})
        # Add a test to the project to be run by ``ctest(1)``.
        add_test(${EXE_NAME_ARG} COMMAND ${EXE_NAME_ARG})
    endif()
endfunction()

# Set the "_UT" suffix for any executable
set(CMAKE_EXECUTABLE_SUFFIX "_UT") 
########################################################

if("${TEST_NAME}" STREQUAL "")
    ADD_ALL_SUBDIRS()
else()
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_NAME}")
        add_subdirectory(${TEST_NAME})
    endif()
endif()

install(FILES ../../_build/ALL.sym DESTINATION share/tests/VRTE_UT/coverage COMPONENT COM_TEST_UT OPTIONAL)
