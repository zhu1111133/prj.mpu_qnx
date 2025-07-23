# template date 2019/02/28 13:50
#
# Connecting Applications to log-framework-if CMake config
#
# Exported variables are:
# LOG_FRAMEWORK_IF_FOUND                    True, since ara-log config was found
# LOG_FRAMEWORK_IF_INCLUDE_DIRS             Include directories of ara-log and its dependencies
# LOG_FRAMEWORK_IF_LIBRARY_DIRS             Library directories of ara-log and its dependencies
# LOG_FRAMEWORK_IF_LIBRARIES                All required libraries of ara-log and its dependencies
# LOG_FRAMEWORK_IF_MOCK_INCLUDE_DIRS        All required mocks of ara-log
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_FRAMEWORK_IF_EXPORTS OR LOG_FRAMEWORK_IF_LINKER_EXPORTS                          !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs

set(log-framework-if_VERSION ar-21-11)

find_package(log-framework-core REQUIRED)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(log-framework-if_CONFIG_DIR           "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(log-framework-if_INCLUDE_DIR          "${log-framework-if_CONFIG_DIR}/../../../include/" ABSOLUTE)
# build lib directory path
get_filename_component(log-framework-if_LIBRARY_DIRS         "${log-framework-if_CONFIG_DIR}/../../" ABSOLUTE)
# build share/include/mocks directory path
get_filename_component(log-framework-if_MOCK_INCLUDE_DIRS    "${log-framework-if_CONFIG_DIR}/../../../share/include/mocks" ABSOLUTE)

# find the libara-logging.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)

find_library(log-framework-if_LIBRARY NAMES rb-aralog-if PATHS ${log-framework-if_LIBRARY_DIRS})

# build list of all libraries
set(log-framework-if_LIBRARIES
    ${log-framework-if_LIBRARY}
    ${log-framework-core_LIBRARIES}
    )

# build path of all include directories
set(log-framework-if_INCLUDE_DIRS
    ${log-framework-if_INCLUDE_DIR}
    ${log-framework-core_INCLUDE_DIRS}
    )

# handle the QUIETLY and REQUIRED arguments and set log-framework-if_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-framework-if DEFAULT_MSG log-framework-if_LIBRARIES log-framework-if_INCLUDE_DIR)

# support of old style exported variables
set(LOG_FRAMEWORK_IF_FOUND  ${log-framework-if_FOUND})
set(LOG_FRAMEWORK_IF_CONFIG_DIR   ${log-framework-if_CONFIG_DIR})
set(LOG_FRAMEWORK_IF_INCLUDE_DIR ${log-framework-if_INCLUDE_DIR})
set(LOG_FRAMEWORK_IF_INCLUDE_DIRS ${log-framework-if_INCLUDE_DIRS})
set(LOG_FRAMEWORK_IF_LIBRARY_DIRS ${log-framework-if_LIBRARY_DIRS})
set(LOG_FRAMEWORK_IF_LIBRARIES ${log-framework-if_LIBRARIES})
set(LOG_FRAMEWORK_IF_MOCK_INCLUDE_DIRS ${log-framework-if_MOCK_INCLUDE_DIRS})
set(LOG_FRAMEWORK_IF_VERSION ${log-framework-if_VERSION})

# set the LOG_FRAMEWORK_IF_INCLUDE_DIR LOG_FRAMEWORK_IF_LIBRARY variables as advanced
mark_as_advanced(LOG_FRAMEWORK_IF_INCLUDE_DIR LOG_FRAMEWORK_IF_LIBRARY)
