# Set install folder for unit test
set(INSTALL_FOLDER_BASE "share/tests/VRTE_UT")

# CTC links against all targets added later, causes a problem if find_package is called in the upper CMakeLists
if(COM_ENABLE_COVERAGE_CTC)
    find_package(Coverage REQUIRED)

    # function to do CodeCoverage for the test
    function(UNIT_TEST_CODE_COVERAGE EXE_NAME_ARG)
        # Add a test to the project to be run by ``ctest(1)``.
        add_test(${EXE_NAME_ARG} COMMAND ${EXE_NAME_ARG})

        # Instrument the executable to get codecoverage details.
        coverage_instrument_targets(
            TARGETS ${EXE_NAME_ARG}
        )
    endfunction()
endif()

# Custom target "UTs" for building all Unit tests
set(CURRENT_TEST_TYPE UT)
add_custom_target(${CURRENT_TEST_TYPE}s)

# Enable next line to disable compiler optimizations, helpful for UT debugging
# add_compile_options(-O0)
add_subdirectory("ara_com_UT")
add_subdirectory("Binding_UT")
add_subdirectory("BindingPipc_UT")
add_subdirectory("config_UT")
add_subdirectory("daemon_UT")
add_subdirectory("FlatCfgReader_UT")
add_subdirectory("E2E_UT")
add_subdirectory("iam_UT")
add_subdirectory("ObjectStorage_UT")
add_subdirectory("S2SLib_UT")
add_subdirectory("sd_UT")
add_subdirectory("Serializer_UT")
add_subdirectory("ServiceDeployment_UT")
add_subdirectory("someip_gateway_UT")
add_subdirectory("SomeIpLogger_UT")
add_subdirectory("Utils_UT")

# !WORKAROUND!
# Install is required as from the build job only the _bin folder is forwarded to the unit test job.
# Alternatively the unit test could be build in the unit test job.
install(FILES ../../_build/ALL.sym DESTINATION share/tests/VRTE_UT/coverage COMPONENT COM_TEST_UT OPTIONAL)
