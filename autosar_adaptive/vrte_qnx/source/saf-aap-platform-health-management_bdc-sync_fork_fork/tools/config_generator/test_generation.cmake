# Generate test configurations with a variable number of supervised entities and checkpoints
# for a variable number of processes.
# The configuration for test_application processes as well as the PHM configuration is generated.
#
# Example Usage:
# test_generation(
#     ALIVE DEADLINE
#     SUPERVISED_ENTITIES 5
#     CHECKPOINTS 10
#     PROCESSES 50
#     ALIVE_MIN 1
#     ALIVE_MAX 10
#     ALIVE_REF_CYCLE 10
#     ALIVE_FAILED_CYCLE_TOLERANCE 5
#     DEADLINE_MIN 0
#     DEADLINE_MAX 10
#     LOG_LEVEL 3
#     SUPERVISION_BUFFER_SIZE 150
#     WDG_FILE /dev/watchdog
#     WDG_MAX 100
#     CYCLE_TIMES 20
#     CONFIG_NAME stress_testcase1
#     VERSION_MAJOR 1
#     VERSION_MINOR 0
# )
#
# The example generates configurations for 50 processes,
# each having 5 supervised entities of which each has 10 different checkpoints.
# For each checkpoint an alive supervision is configured and for every two adjacent checkpoints
# a deadline supervision is configured.
# The PHM Daemon is configured to run with a 20ms cycle time and service a watchdog at /dev/watchdog with
# a maximum timeout of 100ms.
# The buffer size (history buffer) for all supervisions is increased to 150 elements.
#
# The number for LOG_LEVEL is the ara::log::LogLevel:
#   0 kOff
#   1 kFatal
#   2 kError
#   3 kWarn
#   4 kInfo
#   5 kDebug
#   6 kVerbose
#
function(test_generation)
    set(options ALIVE DEADLINE LOGICAL RECOVERY)
    set(oneValueArgs SUPERVISED_ENTITIES 
                     CHECKPOINTS
                     PROCESSES
                     ALIVE_MIN ALIVE_MAX ALIVE_REF_CYCLE ALIVE_FAILED_CYCLE_TOLERANCE
                     DEADLINE_MIN DEADLINE_MAX
                     LOG_LEVEL
                     WDG_MAX
                     WDG_FILE
                     SUPERVISION_BUFFER_SIZE
                     CONFIG_NAME
                     VERSION_MAJOR
                     VERSION_MINOR
                     SKIP_PROC_FILES
                     SKIP_CORE_FILES)
    set(multiValueArgs CYCLE_TIMES)
    cmake_parse_arguments(TEST_GEN "${options}" "${oneValueArgs}"
                      "${multiValueArgs}" ${ARGN} )

    set(jsonOutputDir "${CMAKE_CURRENT_BINARY_DIR}/${TEST_GEN_CONFIG_NAME}/json")
    set(binaryOutputDir "${CMAKE_CURRENT_BINARY_DIR}/${TEST_GEN_CONFIG_NAME}/binary")
    set(configOutAppJsonTemplate "${jsonOutputDir}/phm__phmtestproc")
    set(configOutAppBinTemplate "${binaryOutputDir}/phm__phmtestproc")

    # Configuartion used by PHM
    set(configOutPhmJson "${jsonOutputDir}/phm__${TEST_GEN_CONFIG_NAME}_flatcfg.json")
    set(configOutPhmBin "${binaryOutputDir}/phm__${TEST_GEN_CONFIG_NAME}_flatcfg.bin")

    # Need to substract one because CMake loop includes the end element
    # Create configuration names for each instance of test_application process
    MATH(EXPR ProcessMaxIndex "${TEST_GEN_PROCESSES}-1")
    set(configOutAppFilesJson "")
    set(configOutAppFilesBin "")
    set(configOutAppFilesTarget "")
    if (ProcessMaxIndex GREATER_EQUAL 0)
        foreach(i RANGE 0 "${ProcessMaxIndex}" 1)
            list(APPEND configOutAppFilesJson "${configOutAppJsonTemplate}${i}_${TEST_GEN_CONFIG_NAME}_flatcfg.json")
            list(APPEND configOutAppFilesBin "${configOutAppBinTemplate}${i}_${TEST_GEN_CONFIG_NAME}_flatcfg.bin")
            list(APPEND configOutAppFilesTarget "test_application/etc/${TEST_GEN_CONFIG_NAME}/phmtestproc${i}/")
        endforeach()
    endif()

    # Determine which arguments for alive supervision to pass on to the configuration generator script
    set(aliveArgs "")
    if (${TEST_GEN_ALIVE})
        set(aliveArgs --alive --aliveReferenceCycle ${TEST_GEN_ALIVE_REF_CYCLE} --minAliveIndications ${TEST_GEN_ALIVE_MIN} --maxAliveIndications ${TEST_GEN_ALIVE_MAX} --aliveFailedCycleTolerance ${TEST_GEN_ALIVE_FAILED_CYCLE_TOLERANCE})
    endif()

    # Determine which arguments for deadline supervision to pass on to the configuration generator script
    set(deadlineArgs "")
    if (${TEST_GEN_DEADLINE})
        set(deadlineArgs --deadline --minDeadline ${TEST_GEN_DEADLINE_MIN} --maxDeadline ${TEST_GEN_DEADLINE_MAX})
    endif()

    # Determine which arguments for logical supervision to pass on to the configuration generator script
    set(logicalArgs "")
    if (${TEST_GEN_LOGICAL})
        set(logicalArgs --logical)
    endif()

    # Determine if argument for enable recovery action to be passed to the configuration generator script
    set(recoveryArgs "")
    if (${TEST_GEN_RECOVERY})
        set(recoveryArgs --recovery)
    endif()

    # Determine if any specific version should be used for flatcfg generation
    set(versionArgs "")
    if (DEFINED TEST_GEN_VERSION_MAJOR AND DEFINED TEST_GEN_VERSION_MINOR)
        set(versionArgs --version-major ${TEST_GEN_VERSION_MAJOR} --version-minor ${TEST_GEN_VERSION_MINOR})
    endif()

    message("Generating test configurations for ${TEST_GEN_CONFIG_NAME} with version ${TEST_GEN_VERSION_MAJOR}.${TEST_GEN_VERSION_MINOR} args ${versionArgs}")

    
    # Generate the json configurations for each instance of the test_application process
    # and for the PHM Daemon itself
    add_custom_command(
        OUTPUT ${configOutPhmJson}
        OUTPUT ${configOutAppFilesJson}
        COMMAND python3 ${PROJECT_SOURCE_DIR}/tools/config_generator/generate_test_configs.py -n ${TEST_GEN_CONFIG_NAME} -p ${TEST_GEN_PROCESSES} -s ${TEST_GEN_SUPERVISED_ENTITIES} -c ${TEST_GEN_CHECKPOINTS} ${deadlineArgs} ${aliveArgs} ${logicalArgs} ${recoveryArgs} ${versionArgs} -o ${jsonOutputDir}
        COMMENT "Generating json config files"
        VERBATIM
    )

    if(TEST_GEN_SKIP_PROC_FILES)
        message("Skipping generation of process flatcfg files!")
        set(configOutAppFilesJson "")
    endif()

    add_custom_target(configGeneration_${TEST_GEN_CONFIG_NAME} ALL
        DEPENDS ${configOutPhmJson} ${configOutAppFilesJson}
        COMMENT "Create json configs if required"
    )

    # Convert json configuration files to flatbuffer binary files
    include(vrteb_fs_cli)
    find_package(Flatbuffers REQUIRED)
    flatbuffers_generate_binary_files(
        TARGET flatbuffer_${TEST_GEN_CONFIG_NAME}_gen
        SCHEMA ${phm_model_gen_dir}/phm_model/flatc/phm_flatcfg.fbs
        JSON_FILES ${configOutPhmJson} ${configOutAppFilesJson}
        OUTPUT_DIR ${binaryOutputDir}
    )
    # The flatbuffers_generate_binary_files adds _generate suffix to the target name
    add_dependencies(flatbuffer_${TEST_GEN_CONFIG_NAME}_gen_generate phm_model_gen_flatcfg_header)
    add_dependencies(flatbuffer_${TEST_GEN_CONFIG_NAME}_gen_generate configGeneration_${TEST_GEN_CONFIG_NAME})

    # Install flatcfg files for different test_application processes
    if(NOT TEST_GEN_SKIP_PROC_FILES)
        if (ProcessMaxIndex GREATER_EQUAL 0)
            foreach(i RANGE 0 ${ProcessMaxIndex} 1)
                list(GET configOutAppFilesBin ${i} configPath)
                list(GET configOutAppFilesTarget ${i} targetPath)
                install(
                    FILES ${configPath}
                    DESTINATION ${targetPath}
                )
            endforeach()
        endif()
    endif()

    # Generate the machine configurations for the stress test configration
    include(phmcore_generation)
    if(NOT TEST_GEN_SKIP_CORE_FILES)
        if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
            phmcore_generation(
                CYCLE_TIMES ${TEST_GEN_CYCLE_TIMES}
                CONFIG_NAME ${TEST_GEN_CONFIG_NAME}
                SUPERVISION_BUFFER_SIZE ${TEST_GEN_SUPERVISION_BUFFER_SIZE}
            )
        else()
            phmcore_generation(
                WDG_MAX ${TEST_GEN_WDG_MAX}
                WDG_FILE ${TEST_GEN_WDG_FILE}
                CYCLE_TIMES ${TEST_GEN_CYCLE_TIMES}
                CONFIG_NAME ${TEST_GEN_CONFIG_NAME}
                SUPERVISION_BUFFER_SIZE ${TEST_GEN_SUPERVISION_BUFFER_SIZE}
            )
        endif()
    endif()

    # Generate logging configuration only if a LOG_LEVEL was provided
    if(TEST_GEN_LOG_LEVEL)
        add_dependencies(flatbuffer_${TEST_GEN_CONFIG_NAME}_gen_generate bt_framework_log_ecucfg_gen)

        # Copy original logging config json and change the log level
        set(log_config_input ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/log/log_process/flatc/phmtestframeworkbase/log_rb_phmd__PhmTestFrameworkBase_flatcfg.json)
        set(log_config_out ${jsonOutputDir}/log_rb_phmd__PhmTestFrameworkBase_flatcfg.json)

        # We need to delay copy of the logging configuration until it has been generated
        add_custom_command(
            OUTPUT ${log_config_out} POST_BUILD 
            COMMAND ${CMAKE_COMMAND} 
                    -Dlog_config_input=${log_config_input}
                    -Dlog_config_out=${log_config_out}
                    -DTEST_GEN_CONFIG_NAME=${TEST_GEN_CONFIG_NAME}
                    -DTEST_GEN_LOG_LEVEL=${TEST_GEN_LOG_LEVEL}
                    -DbinaryOutputDir=${binaryOutputDir}
                    -P ${PROJECT_SOURCE_DIR}/tools/config_generator/generate_logging_conf.cmake
                    COMMENT "Create logging configuration"
            DEPENDS bt_framework_log_swcl_flatcfg_json_gen_gen)

        add_custom_target(${TEST_GEN_CONFIG_NAME}_log_cfg_gen ALL 
            DEPENDS ${log_config_out})

        # Compile logging config
        include(vrteb_fs_cli)
        find_package(Flatbuffers REQUIRED)
        flatbuffers_generate_binary_files(
            TARGET flatbuffer_${TEST_GEN_CONFIG_NAME}_log_gen
            SCHEMA ${CMAKE_SOURCE_DIR}/_build/_gen/VRTE_BT/log/log_process/flatc/log_flatcfg.fbs
            JSON_FILES ${log_config_out}
            OUTPUT_DIR ${binaryOutputDir}
        )
        add_dependencies(flatbuffer_${TEST_GEN_CONFIG_NAME}_log_gen_generate ${TEST_GEN_CONFIG_NAME}_log_cfg_gen)

        add_custom_target(${TEST_GEN_CONFIG_NAME}_log_cfg_bin_gen ALL DEPENDS ${binaryOutputDir}/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin)
        add_dependencies(${TEST_GEN_CONFIG_NAME}_log_cfg_bin_gen ${TEST_GEN_CONFIG_NAME}_log_cfg_gen)

        # Install phmd configuration and machine configuration for each cycle time to a different folder
        foreach(cycle_time IN LISTS TEST_GEN_CYCLE_TIMES)
            # Install flatcfg files for phm daemon
            install(
                FILES ${configOutPhmBin} ${binaryOutputDir}/log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin
                DESTINATION saf-aap-platform-health-management/etc/ecu-cfg/${TEST_GEN_CONFIG_NAME}_${cycle_time}ms
            )
        endforeach()

    endif()

endfunction()
