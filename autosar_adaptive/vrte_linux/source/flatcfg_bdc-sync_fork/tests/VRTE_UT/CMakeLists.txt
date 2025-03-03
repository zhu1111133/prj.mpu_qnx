# @copyright 2021 Robert Bosch GmbH. All rights reserved.


set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage -fprofile-dir=.")

if(${ENABLE_COVERAGE})
    message(STATUS "Coverage generation is enabled.")
    find_package(CtcHotaLibrary)
else()
    message(STATUS "Coverage generation is disabled (ENABLE_COVERAGE: ${ENABLE_COVERAGE}).")
endif()

include_directories(mocks)

add_subdirectory(flatcfg_error_UT)
add_subdirectory(flatcfg_UT)
add_subdirectory(MemoryResource_UT)
add_subdirectory(ConcurrentUniqueResource_UT)
add_subdirectory(DefaultDeleteNothrow_UT)
add_subdirectory(MakeSharedNothrow_UT)
add_subdirectory(PolymorphicDanglingFallbackAllocator_UT)

if(${ENABLE_COVERAGE})
    get_target_property(UT_TARGETS ut-coverage INTERFACE_INCLUDE_DIRECTORIES)
    message (STATUS "UT_TARGETS: ${UT_TARGETS}")
    if(NOT UT_TARGETS)
        message(FATAL "UT_TARGETS is empty")
    endif()

    # Instrument the executable to get codecoverage details.
    include(vrteb_instrument_ctc)
    vrteb_instrument_ctc(
        TARGETS ${UT_TARGETS}
        SYM "_allInOne"
    )
endif()

if(TARGET flatcfg)
        # Get the source-files of all binaries we create
        get_target_property(USED_SRC flatcfg SOURCES)

        # Coverage check: Are all used files also covered?
        data_vrte_ut_check_all_files_tested(
            USED_SOURCES
                ${USED_SRC}
            ABORT
        )
else()
    message(STATUS "Checking if there are UT for all files was skipped as target flatcfg is not available")
endif()

# !WORKAROUND!
# ctchota library is currently not fetched as a prebuild conan package (which should be the case).
# The library is required to collect code coverage information while running the unit tests.
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/libctchota.so DESTINATION share/test/VRTE_UT/lib OPTIONAL)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/../../_build/ALL.sym DESTINATION share/test/VRTE_UT/coverage OPTIONAL)
