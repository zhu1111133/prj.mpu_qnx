# Set install folder for unit test
set(INSTALL_FOLDER_BASE "share/tests/UTs")

# CTC links against all targets added later, causes a problem if find_package is called in the upper CMakeLists
if(COM_ENABLE_COVERAGE_CTC)
    find_package(CtcHotaLibrary)

    # If the target is there, remove ALL.sym when cleaning to remove symbol conflicts
    if(TARGET ctchota)
        set_property(
            TARGET ctchota
            APPEND
            PROPERTY ADDITIONAL_CLEAN_FILES ${CMAKE_BINARY_DIR}/ALL.sym
        )
    endif()

    # function to do CodeCoverage for the test
    function(UNIT_TEST_CODE_COVERAGE EXE_NAME_ARG)
        # Add a test to the project to be run by ``ctest(1)``.
        add_test(${EXE_NAME_ARG} COMMAND ${EXE_NAME_ARG})

        # Instrument the executable to get codecoverage details.
        include(vrteb_instrument_ctc)
        vrteb_instrument_ctc(
            TARGETS ${EXE_NAME_ARG}
            SYM "_allInOne"

            # VERBOSE deactivated because it floats our logs in the pipeline
            # Apparently it's required to report a license error, though..
            # VERBOSE True
        )
    endfunction()
endif()

# Add a custom target for all UTs
set(CURRENT_TEST_TYPE UTs)
add_custom_target(${CURRENT_TEST_TYPE})

# Enable next line to disable compiler optimizations, helpful for UT debugging
# add_compile_options(-O0)
add_subdirectory("ara_com_UT")
add_subdirectory("Binding_UT")
add_subdirectory("BindingPipc_UT")
add_subdirectory("config_UT")
add_subdirectory("FlatCfgReader_UT")
add_subdirectory("E2E_UT")
add_subdirectory("Mocks_UT")
add_subdirectory("ObjectStorage_UT")
add_subdirectory("S2SLib_UT")
add_subdirectory("sd_UT")
add_subdirectory("Serializer_UT")
add_subdirectory("ServiceDeployment_UT")
add_subdirectory("someip_gateway_UT")
# TODO: Do we need to test sth. here?
# add_subdirectory("SomeIpLogger_UT")
add_subdirectory("Utils_UT")

# !WORKAROUND!
# ctchota library is currently not fetched as a prebuild conan package (which should be the case).
# The library is required to collect code coverage information while running the unit tests.
# Ideally it shall be available for all variants but this is not the case.
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ../../_build/tests/UTs/libctchota.so DESTINATION share/tests/UTs/lib COMPONENT COM_TEST_UT OPTIONAL)
install(FILES ../../_build/ALL.sym DESTINATION share/tests/UTs/coverage COMPONENT COM_TEST_UT OPTIONAL)
