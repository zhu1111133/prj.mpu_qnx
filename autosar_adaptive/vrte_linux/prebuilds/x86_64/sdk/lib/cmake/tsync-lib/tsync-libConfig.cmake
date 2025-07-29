# Connecting Applications to ara-timesync-lib CMake config
#
# Exported variables are:
# TSYNC_LIB_FOUND            True when the ara-tsync library is found via CMake
# TSYNC_LIB_INCLUDE_DIRS     Include directories of the ara-tsync library and its dependencies
# TSYNC_LIB_LIBRARY_DIRS     Library directories of the ara-tsync library and its dependencies
# TSYNC_LIB_LIBRARIES        All required libraries of ara-tsync and its dependencies
# TSYNC_LIB_VERSION          The ara-tsync library version
# TSYNC_DSL_DIR              DSL directory of tsync daemon
# TSYNC_DSLS                 All DSL files of tsync daemon
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET TSYNC_EXPORTS OR TSYNC_LINKER_EXPORTS                                !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(tsync-lib_VERSION )

########################## dependencies ##########################
find_package(Threads REQUIRED)
find_package(core-types)
find_package(safe-json-parser-lib REQUIRED)
find_package(tsync-ptp-lib REQUIRED)


# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(tsync-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(tsync-lib_INCLUDE_DIR  "${tsync-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(tsync-lib_LIBRARY_DIRS "${tsync-lib_CONFIG_DIR}/../../" ABSOLUTE)
get_filename_component(tsync-lib_DSL_DIR "${tsync-lib_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)

# find the librb-tsync.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libstdc++.so is becoming stdc++)
find_library(tsync-lib_LIBRARY NAMES rb-tsync PATHS ${tsync-lib_LIBRARY_DIRS})

# build list of all libraries
set(tsync-lib_LIBRARIES
    ${core-types_LIBRARIES}
    ${SAFE_JSON_PARSER_LIB_LIBRARIES}
    ${TSYNC_PTP_LIB_LIBRARIES}
    )

# build path of all include directories
set(tsync-lib_INCLUDE_DIRS
    ${tsync-lib_INCLUDE_DIR}
    ${core-types_INCLUDE_DIRS}
    ${TSYNC_PTP_LIB_INCLUDE_DIRS}
    )

# handle the QUIETLY and REQUIRED arguments and set tsync-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(tsync-lib DEFAULT_MSG tsync-lib_LIBRARIES tsync-lib_INCLUDE_DIR)

# support of old style exported variables
set(TSYNC_LIB_FOUND  ${tsync-lib_FOUND})
set(TSYNC_LIB_CONFIG_DIR   ${tsync-lib_CONFIG_DIR})
set(TSYNC_LIB_INCLUDE_DIR ${tsync-lib_INCLUDE_DIR})
set(TSYNC_LIB_INCLUDE_DIRS ${tsync-lib_INCLUDE_DIRS})
set(TSYNC_LIB_LIBRARY_DIRS ${tsync-lib_LIBRARY_DIRS})
set(TSYNC_LIB_LIBRARIES ${tsync-lib_LIBRARIES})
set(TSYNC_LIB_VERSION ${tsync-lib_VERSION})

# DSL variables for vrte_fs
set(TSYNC_DSL_DIR ${tsync-lib_DSL_DIR})
set(TSYNC_MACHINE_DSL
    "${tsync-lib_DSL_DIR}/TSYNC_MACHINE.ecucfgdsl"
)

# set the TSYNC_LIB_INCLUDE_DIR TSYNC_LIB_LIBRARY variables as advanced
mark_as_advanced(TSYNC_LIB_INCLUDE_DIR TSYNC_LIB_LIBRARY)
