############################################################
#####       Function that automatically sets           ##### 
#####       includes and linking for the test          ##### 
############################################################


if(coverage)
find_package(CtcHotaLibrary)
endif()

function (UNIT_TEST_SETTINGS EXE_NAME_ARG)
    add_dependencies(ut ${EXE_NAME_ARG})
    # Do standard linking and includes
    SET_STD_INCLUDES_AND_LINKING(${EXE_NAME_ARG})

    if(coverage)
        # Instrument the executable to get codecoverage details.
        include(vrteb_instrument_ctc)
        vrteb_instrument_ctc(
            TARGETS ${EXE_NAME_ARG}
            SYM "_allInOne"
            VERBOSE True
            )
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
