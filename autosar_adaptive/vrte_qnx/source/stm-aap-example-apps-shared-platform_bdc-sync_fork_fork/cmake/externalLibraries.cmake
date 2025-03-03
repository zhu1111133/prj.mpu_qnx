# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

find_package(stm-project-if CONFIG REQUIRED)
if(stm-project-if_FOUND)
    message(STATUS "stm-project-if_FOUND")
    message(STATUS "${STM_AAP_STATE_MANAGER_INTERFACES_CONFIG_DIR}")
else()
    message(FATAL "stm-project-if not found")
endif()

find_package(CORE_TYPES NAMES core-types CONFIG REQUIRED)
if(CORE_TYPES_FOUND)
    add_library(core-types IMPORTED INTERFACE)
    target_link_libraries(core-types INTERFACE ${CORE_TYPES_LIBRARIES})
else()
    message(FATAL_ERROR "core-types was not found!")
endif()

find_package(exm-executionclient-lib CONFIG REQUIRED)
if(exm-executionclient-lib_FOUND)
    message(STATUS "(exm-executionclient-lib_FOUND")
    add_library(exm-executionclient-lib IMPORTED INTERFACE)
    target_link_libraries(exm-executionclient-lib INTERFACE ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})
else()
    message(FATAL "exm-executionclient-lib not found")
endif()

# com-aap-communication-manager
#
# We create a 'com-aap-communication-manager' package that combines all needed
# libraries in the com-aap-communication-manager package.
find_package(com-communication-manager CONFIG REQUIRED)
if(com-communication-manager_FOUND)
    add_library(com-communication-manager IMPORTED INTERFACE)
    target_include_directories(com-communication-manager INTERFACE "${com-communication-manager_INCLUDE_DIRS}")
    target_link_libraries(com-communication-manager INTERFACE ${com-communication-manager_LIBRARIES})
    target_link_directories(com-communication-manager INTERFACE "${com-communication-manager_LIBRARY_DIRS}")
else()
    message(FATAL_ERROR "External library \"com-communication-manager\" not found")
endif()

# log-framework-if
find_package(LOG_FRAMEWORK_IF NAMES log-framework-if CONFIG REQUIRED)
if(LOG_FRAMEWORK_IF_FOUND)
    add_library(log-framework-if IMPORTED INTERFACE)
    target_include_directories(log-framework-if INTERFACE "${LOG_FRAMEWORK_IF_INCLUDE_DIRS}")
    target_link_libraries(log-framework-if INTERFACE "${LOG_FRAMEWORK_IF_LIBRARIES}")
    target_link_directories(log-framework-if INTERFACE "${LOG_FRAMEWORK_IF_LIBRARY_DIRS}")
    add_definitions(-DWITH_ARA_LOG)
else()
    message(FATAL_ERROR "External library \"log-framework-if \" not found")
endif()

# dia-diagnostic-manager
find_package(dia-diagnostic-manager CONFIG REQUIRED)
