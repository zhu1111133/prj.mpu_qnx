#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


find_package(CORE_TYPES NAMES core-types CONFIG REQUIRED)
if(CORE_TYPES_FOUND)
    add_library(core-types IMPORTED INTERFACE)
    target_link_libraries(core-types INTERFACE ${CORE_TYPES_LIBRARIES})
else()
    message(FATAL_ERROR "core-types was not found!")
endif()

# stm-generic
#
# We create an 'stm-generic' library that combines the static library and its include directories.
find_package(STM_GENERIC NAMES stm-generic CONFIG
    REQUIRED stm-generic)
if(NOT STM_GENERIC_FOUND)
    message(FATAL_ERROR "External library \"stm-generic\" not found")
endif()

# stm-project-if
#
# We create an 'stm-project-if' package contains the ARXML files for interface configuration.
find_package(stm-project-if CONFIG REQUIRED)
if(stm-project-if_FOUND)
   message(STATUS "stm-project-if_FOUND")
   message(STATUS "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}")
else()
  message(FATAL "stm-project-if not found")
 endif()



# com-communication-manager
#
# We create a 'com-communication-manager' package that combines all needed libraries in the com-communication-manager package.
find_package(com-communication-manager CONFIG REQUIRED)
if(com-communication-manager_FOUND)
    add_library(com-communication-manager IMPORTED INTERFACE)
    target_include_directories(com-communication-manager INTERFACE "${com-communication-manager_INCLUDE_DIRS}")
    target_link_libraries(com-communication-manager INTERFACE ${com-communication-manager_LIBRARIES})
    target_link_directories(com-communication-manager INTERFACE "${com-communication-manager_LIBRARY_DIRS}")
else()
    message(FATAL_ERROR "External library \"com-communication-manager\" not found")
endif()

# exm-aap-execution-manager
find_package(EXM_EXECUTIONCLIENT_LIB NAMES exm-executionclient-lib CONFIG REQUIRED)
if(!EXM_EXECUTIONCLIENT_LIB_FOUND)
    message(FATAL_ERROR "External library \"exm-executionclient-lib\" not found")
endif()
find_package(EXM_AAP_EXECUTION_MANAGER_COMMON_STATECLIENT_LIB NAMES exm-stateclient-lib CONFIG REQUIRED)
if(!EXM_AAP_EXECUTION_MANAGER_COMMON_STATECLIENT_LIB_FOUND)
    message(FATAL_ERROR "External library \"exm-stateclient-lib\" not found")
endif()

# This imported interface contains both exec-client and state-client libs
add_library(execution-manager IMPORTED INTERFACE)
target_include_directories(execution-manager INTERFACE ${EXM_STATECLIENT_LIB_INCLUDE_DIRS}
                                                       ${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS})
target_link_libraries(execution-manager INTERFACE ${EXM_STATECLIENT_LIB_LIBRARIES}
                                                  ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})

# per-lib
find_package(STR_AAP_ARA_PER NAMES per-lib CONFIG REQUIRED)
if(STR_AAP_ARA_PER_FOUND)
    add_library(araper IMPORTED INTERFACE)
    target_include_directories(araper INTERFACE ${PER_LIB_INCLUDE_DIRS})
    target_link_libraries(araper INTERFACE ${PER_LIB_LIBRARIES})
else()
    message(FATAL_ERROR "per-lib not found")
endif()

# flatcfg-lib
find_package(flatcfg-lib REQUIRED)
if (flatcfg-lib_FOUND)
    add_library(flatcfg IMPORTED INTERFACE)
    target_include_directories(flatcfg INTERFACE "${flatcfg-lib_MOCK_INCLUDE_DIRS}")
    message(STATUS "\"flatcfg-lib\" is available and can be used.")
else()
    message(FATAL_ERROR "External library \"flatcfg-lib\" not found")
endif()

# Flatbuffers library
find_package(Flatbuffers REQUIRED)
if (Flatbuffers_FOUND)
    message(STATUS "\"Flatbuffers\" is available and can be used.")
else()
    message(FATAL_ERROR "External library \"Flatbuffers\" not found")
endif()

#saf-aap-platform-health-management
find_package(ARA_PHM NAMES ara-phm CONFIG REQUIRED)
if(ARA_PHM_FOUND)
    add_library(phm IMPORTED INTERFACE)
    target_include_directories(phm INTERFACE "${ARA_PHM_INCLUDE_DIRS}")
    target_link_libraries(phm INTERFACE "${ARA_PHM_LIBRARIES}")
else()
    message(FATAL_ERROR "ara-phm library not found")
endif()

# dia-diagnostic-manager::rb-diag
if( DEFINED PINTEAM_LINUX )
    ## DIAG module still not working on DENSO Linux infrastructure. TEMPORARY not using it
else()
    find_package(dia-diagnostic-manager CONFIG REQUIRED)
endif()

# log-framework-if
find_package(LOG_FRAMEWORK_IF NAMES log-framework-if CONFIG REQUIRED)
if(LOG_FRAMEWORK_IF_FOUND)
    add_library(log-framework-if IMPORTED INTERFACE)
    target_include_directories(log-framework-if INTERFACE "${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")
    target_link_libraries(log-framework-if INTERFACE ${LOG_FRAMEWORK_IF_LIBRARIES})
    target_link_directories(log-framework-if INTERFACE "${LOG_FRAMEWORK_IF_LIBRARY_DIRS}")
else()
    message(FATAL_ERROR "External library \"log-framework-if \" not found")
endif()

# ara-phm-recovery-notification
find_package(ARA_PHM_RECOVERY_NOTIFICATION NAMES ara-phm-recovery-notification CONFIG REQUIRED)
if(ARA_PHM_RECOVERY_NOTIFICATION_FOUND)
    add_library(ara-phm-recovery-notification IMPORTED INTERFACE)
    target_include_directories(ara-phm-recovery-notification INTERFACE "${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS}")
    target_link_libraries(ara-phm-recovery-notification INTERFACE "${ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES}")
else()
    message(FATAL_ERROR "ara-phm-recovery-notification library not found")
endif()
