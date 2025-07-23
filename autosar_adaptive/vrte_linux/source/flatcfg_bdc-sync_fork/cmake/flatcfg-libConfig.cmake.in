# template date 2019/03/08 10:46am
#
# Connecting Applications to flatcfg config
#
# Exported variables are:
# flatcfg-lib_FOUND           True when flatcfg was found
# flatcfg-lib_INCLUDE_DIRS    Include directories of flatcfg and its dependencies
# flatcfg-lib_LIBRARY_DIRS    Library directories of flatcfg and its dependencies
# flatcfg-lib_LIBRARIES       All required libraries of flatcfg and its dependencies
# flatcfg-lib_VERSION         flatcfg version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET flatcfg-lib_EXPORTS OR flatcfg-lib_LINKER_EXPORTS                                  !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(flatcfg-lib_VERSION)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(flatcfg-lib_CONFIG_DIR        "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(flatcfg-lib_INCLUDE_DIR       "${flatcfg-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(flatcfg-lib_LIBRARY_DIRS      "${flatcfg-lib_CONFIG_DIR}/../../" ABSOLUTE)
# build share/include/mocks directory path
get_filename_component(flatcfg-lib_MOCK_INCLUDE_DIRS "${flatcfg-lib_CONFIG_DIR}/../../../share/include/mocks" ABSOLUTE)

find_library(flatcfg-lib_LIBRARY NAMES flatcfg PATHS ${flatcfg-lib_LIBRARY_DIRS})

# second order dependencies
find_package(core-types)
find_package(flatbuffers-lib)

# build list of all libraries
set(flatcfg-lib_LIBRARIES
    ${flatcfg-lib_LIBRARY}
    ${core-types_LIBRARIES}
    )

# build path of all include directories
set(flatcfg-lib_INCLUDE_DIRS
    ${flatcfg-lib_INCLUDE_DIR}
    ${core-types_INCLUDE_DIRS}
    ${FLATBUFFERS-LIB_INCLUDE_DIR}
    )

# handle the QUIETLY and REQUIRED arguments and set flatcfg-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(flatcfg-lib DEFAULT_MSG flatcfg-lib_INCLUDE_DIRS flatcfg-lib_LIBRARIES)
# set the flatcfg-lib_INCLUDE_DIR flatcfg-lib_LIBRARY variables as advanced
mark_as_advanced(flatcfg-lib_INCLUDE_DIRS flatcfg-lib_LIBRARIES flatcfg-lib_MOCK_INCLUDE_DIRS)
