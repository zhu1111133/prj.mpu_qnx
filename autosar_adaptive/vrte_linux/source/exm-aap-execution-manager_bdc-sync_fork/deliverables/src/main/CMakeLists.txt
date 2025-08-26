#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#Setting compiler flags for current AR version, Logger type and Config type
#setting cmakw flags withour error as main depends on ara core where there is a warning treated as error
set (CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS_NO_WERROR} -DEXM_AR_VERSION_${AR_VERSION}=1 -DLOGGER_TYPE_${LOGGER_TYPE}=1 -DCONFIG_TYPE_${CONFIG_TYPE}=1")

# Print flag values
message (STATUS "EM_CMAKE_CXX_FLAGS_NO_WERROR: ${EM_CMAKE_CXX_FLAGS_NO_WERROR}")
message (STATUS "AR_VERSION: ${AR_VERSION}")
message (STATUS "LOGGER_TYPE: ${LOGGER_TYPE}")
message (STATUS "CONFIG_TYPE: ${CONFIG_TYPE}")

add_executable( rb-exmd
                    src/main.cpp
                    src/Trace.cpp)

target_include_directories(rb-exmd PUBLIC ./inc/)
target_include_directories(rb-exmd PRIVATE ${EM_APPL}/deliverables/src/main/inc
                                           ${core-types_INCLUDE_DIRS})

target_link_libraries( rb-exmd
                        EXM::EM
                        EXM::LEGACY_CONFIG
                        ${core-types_LIBRARIES})

if (${LOGGER_TYPE} STREQUAL "ARALOG")
    target_link_libraries( rb-exmd EXM::LOG_ARALOG)
elseif (${LOGGER_TYPE} STREQUAL "PRINTF")
    target_link_libraries( rb-exmd EXM::LOG_PRINTF)
elseif (${LOGGER_TYPE} STREQUAL "SLOGGER")
    target_link_libraries( rb-exmd EXM::LOG_SLOG)
elseif (${LOGGER_TYPE} STREQUAL "LOG_STD_OUT_STREAM")
    target_link_libraries( rb-exmd EXM::LOG_STD_OUT_STREAM)
else()
    message (FATAL_ERROR "error: logger '${LOGGER_TYPE}' not supported")
endif()


install (TARGETS rb-exmd DESTINATION exm-aap-execution-manager/bin COMPONENT rb-exmd PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE )
