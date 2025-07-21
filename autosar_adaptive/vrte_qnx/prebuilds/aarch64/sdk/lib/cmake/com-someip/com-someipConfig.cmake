# template date 2019/02/28 13:50
#
# Connecting Applications to com-someip config
#
# Exported variables are:
# COM-SOMEIP_FOUND           True when com-someip was found
# COM-SOMEIP_INCLUDE_DIRS    Include directories of com-someip and its dependencies
# COM-SOMEIP_LIBRARY_DIRS    Library directories of com-someip and its dependencies
# COM-SOMEIP_LIBRARIES       All required libraries of com-someip and its dependencies
# COM-SOMEIP_VERSION         com-someip version
#
 
# set version of the offered libs
set(COM-SOMEIP_VERSION 0.1.0)
 
# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")
 
# build the current directory path
get_filename_component(COM-SOMEIP_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(COM-SOMEIP_INCLUDE_DIR  "${COM-SOMEIP_CONFIG_DIR}/../../../include/" ABSOLUTE)
# build lib directory path
get_filename_component(COM-SOMEIP_LIBRARY_DIRS "${COM-SOMEIP_CONFIG_DIR}/../../" ABSOLUTE)

# Provide DSL info
set(COM-SOMEIP_DSLS "${COM-SOMEIP_CONFIG_DIR}/../../../studioartifacts/dsls/SOMEIP.ecucfgdsl")

find_library(COM-SOMEIP_LIBRARY NAMES com-someip PATHS ${COM-SOMEIP_LIBRARY_DIRS})
find_library(COM-SOMEIP_SD_LIBRARY NAMES com-someip-sd PATHS ${COM-SOMEIP_LIBRARY_DIRS})

find_package(log-framework-if  REQUIRED)
IF(LOG_FRAMEWORK_IF_FOUND) 
    include_directories(${LOG_FRAMEWORK_IF_INCLUDE_DIRS})
    #Link with ${LOG_FRAMEWORK_IF_LIBRARIES}
ELSE(LOG_FRAMEWORK_IF_FOUND) 
    message(FATAL_ERROR "com-someip requires log-framework-if  but it was not found! Please provide it")
ENDIF(LOG_FRAMEWORK_IF_FOUND)

find_package(core-types REQUIRED)
IF(CORE_TYPES_FOUND) 
    include_directories(${CORE_TYPES_INCLUDE_DIRS})
    #Link with ${CORE_TYPES_LIBRARIES}
ELSE(CORE_TYPES_FOUND) 
    message(FATAL_ERROR "com-someip requires core-types but it was not found! Please provide it")
ENDIF(CORE_TYPES_FOUND)

find_package(tls REQUIRED)
IF(TLS_FOUND)
    include_directories(${TLS_INCLUDE_DIRS})
ELSE(TLS_FOUND)
    MESSAGE(FATAL_ERROR "lib-tls not found!")
ENDIF(TLS_FOUND)

# build list of all libraries, add socket library in case of QNX
set(COM-SOMEIP_LIBRARIES ${COM-SOMEIP_SD_LIBRARY} ${COM-SOMEIP_LIBRARY} ${TLS_LIBRARIES} $<$<PLATFORM_ID:QNX>:socket>)

# build path of all include directories
set(COM-SOMEIP_INCLUDE_DIRS ${COM-SOMEIP_INCLUDE_DIR} ${INCLUDE_DIRS})
 
# handle the QUIETLY and REQUIRED arguments and set COM-SOMEIP_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(COM-SOMEIP_LIBRARIES COM-SOMEIP_INCLUDE_DIR)
# set the COM-SOMEIP_INCLUDE_DIR COM-SOMEIP_LIBRARY variables as advanced
mark_as_advanced(COM-SOMEIP_INCLUDE_DIR COM-SOMEIP_LIBRARY)
