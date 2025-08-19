#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
setup_component_test_base()

target_sources(gtest_${THIS_TEST_NAME}
                PRIVATE
                T_MAIN.cpp)

target_link_libraries(gtest_${THIS_TEST_NAME}
    ${GTEST_LIBS}
    EXM::UTILS
    EXM::LEGACY_CONFIG
    EXM::TEST_COMMON
    test_support)

add_custom_target(gtest_${THIS_TEST_NAME}_AUX)
add_dependencies(gtest_${THIS_TEST_NAME} gtest_${THIS_TEST_NAME}_AUX)

add_executable ( exm_main
                 exm_main_support.cpp
                 ${EM_APPL}/deliverables/src/main/src/Trace.cpp
                 ${EM_APPL}/deliverables/src/main/src/main.cpp )

target_link_libraries(exm_main
    EXM::EM
    EXM::LEGACY_CONFIG
    EXM::UTILS
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    test_support
    ${core-types_LIBRARIES})
    

if (${LOGGER_TYPE} STREQUAL "ARALOG")
    target_link_libraries( exm_main EXM::LOG_ARALOG)
elseif (${LOGGER_TYPE} STREQUAL "PRINTF")
    target_link_libraries( exm_main EXM::LOG_PRINTF)
elseif (${LOGGER_TYPE} STREQUAL "SLOGGER")
    target_link_libraries( exm_main EXM::LOG_SLOG)
elseif (${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    target_link_libraries( exm_main EXM::LOG_STD_OUT_STREAM)
else()
    message (FATAL_ERROR "error: logger '${LOGGER_TYPE}' not supported")
endif()

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS gtest_${THIS_TEST_NAME} DESTINATION tests/CT/main COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
install (TARGETS exm_main DESTINATION tests/CT/main COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
#end 

install (TARGETS exm_main DESTINATION tests/CT/main COMPONENT VRTE_CT
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE EXCLUDE_FROM_ALL)     


add_library (ExMConfig_main SHARED
                ExMConfig.cpp
                ErrorHook.cpp
            )

add_library (EXM::LEGACY_CONFIG ALIAS exm_main ExMConfig_main)

set_target_properties(ExMConfig_main PROPERTIES OUTPUT_NAME "ExMConfig")

target_include_directories(ExMConfig_main PUBLIC
        ${EM_APPL}/deliverables/src/exm_config_empty/src/
        ${EM_APPL}/deliverables/src/rep/inc
        ${EM_APPL}/deliverables/src/ldr/inc
        ${EM_APPL}/deliverables/src/utils/inc
        ${EM_APPL}/deliverables/src/log/inc
        ${EM_APPL}/deliverables/src/execution_manager_full/inc
        ${EM_APPL}/deliverables/src/function_group_manager/inc
        ${EM_APPL}/deliverables/src/function_group_accessor/inc
        ${EM_APPL}/deliverables/src/execution_manager_base/inc
        ${EM_APPL}/deliverables/src/prd_qnx/inc
        ${EM_APPL}/deliverables/src/prd_base/inc
        ${EM_APPL}/deliverables/src/app_launcher/inc
        ${EM_APPL}/deliverables/src/fds/inc
        ${EM_APPL}/deliverables/src/manifest_front_end/inc
        ${EM_APPL}/deliverables/src/app_worker/inc
        ${EM_APPL}/deliverables/src/function_group_controller/inc
        ${EM_APPL}/deliverables/src/function_group_channel/inc
        ${EM_APPL}/deliverables/src/shutdown_manager/inc
        ${EM_APPL}/deliverables/inc
        ${core-types_INCLUDE_DIRS})

add_dependencies(gtest_${THIS_TEST_NAME}_AUX ExMConfig_main exm_main)

if (${BUILD_CT} MATCHES "TRUE")
install (TARGETS ExMConfig_main 
        DESTINATION tests/CT/main 
        COMPONENT VRTE_CT
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE 
        EXCLUDE_FROM_ALL)

#The following command will no longer be used after the intoduction of conan recipe for building CT
install (TARGETS ExMConfig_main 
        DESTINATION tests/CT/main 
        COMPONENT tests 
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)        

endif()
