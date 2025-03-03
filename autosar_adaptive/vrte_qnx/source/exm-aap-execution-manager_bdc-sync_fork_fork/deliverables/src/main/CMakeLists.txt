

#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# Setting compiler flags for current AR version, Logger type and Config type
# setting cmakw flags withour error as main depends on ara core where there is a warning treated as error
set(CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS_NO_WERROR} -DEXM_AR_VERSION_${AR_VERSION}=1 -DLOGGER_TYPE_${LOGGER_TYPE}=1 -DCONFIG_TYPE_${CONFIG_TYPE}=1")

# Print flag values
message(STATUS "EM_CMAKE_CXX_FLAGS_NO_WERROR: ${EM_CMAKE_CXX_FLAGS_NO_WERROR}")
message(STATUS "AR_VERSION: ${AR_VERSION}")
message(STATUS "LOGGER_TYPE: ${LOGGER_TYPE}")
message(STATUS "CONFIG_TYPE: ${CONFIG_TYPE}")

add_executable(rb-exmd
    ${EM_APPL}/deliverables/src/main/src/main.cpp
    ${EM_APPL}/deliverables/src/main/src/Trace.cpp)

target_include_directories(rb-exmd BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/main/src/
    ${core-types_INCLUDE_DIRS}
    ${EM_APPL}/deliverables/src/execution_manager_full/inc
    ${EM_APPL}/deliverables/src/function_group_manager/inc
    ${EM_APPL}/deliverables/src/app_worker/inc
    ${EM_APPL}/deliverables/src/function_group_controller/inc
    ${EM_APPL}/deliverables/src/ldr/inc
    ${EM_APPL}/deliverables/src/log/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/machine_state_manager/inc
    ${EM_APPL}/deliverables/inc/
    ${EM_APPL}/deliverables/src/rep/inc
    ${EM_APPL}/deliverables/src/ara_exec_state_client/inc
    ${EM_APPL}/deliverables/src/process_state_client/inc
    ${EM_APPL}/deliverables/src/process_state_notifier/inc
    ${EM_APPL}/deliverables/src/ses_reporter/inc
)

if("${TARGET}" STREQUAL "QNX")
    target_include_directories(rb-exmd BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_qnx/inc
    )
else()
    target_include_directories(rb-exmd BEFORE PRIVATE
        ${EM_APPL}/deliverables/src/prd_linux/inc
    )
endif()

target_link_libraries(rb-exmd
    EXM::UTILS
    EXM::EM
    EXM::LEGACY_CONFIG
    ${core-types_LIBRARIES}
    vrte::pipc_sa
)

if(${LOGGER_TYPE} STREQUAL "ARALOG")
    target_link_libraries(rb-exmd EXM::LOG_ARALOG)
elseif(${LOGGER_TYPE} STREQUAL "PRINTF")
    target_link_libraries(rb-exmd EXM::LOG_PRINTF)
elseif(${LOGGER_TYPE} STREQUAL "SLOGGER")
    target_link_libraries(rb-exmd EXM::LOG_SLOG)
elseif(${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    target_link_libraries(rb-exmd EXM::LOG_STD_OUT_STREAM)
else()
    message(FATAL_ERROR "error: logger '${LOGGER_TYPE}' not supported")
endif()

install(TARGETS rb-exmd DESTINATION exm-aap-execution-manager/bin COMPONENT rb-exmd PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
