# template date 2023/07/06 09:05
#
# Connecting Applications to saf-aap-platform-health-management-lib config
#
# Exported variables are:
# ARA_PHM_FOUND             True when saf-aap-platform-health-management-lib was found
# ARA_PHM_INCLUDE_DIRS      Include directories of saf-aap-platform-health-management-lib and its dependencies
# ARA_PHM_MOCK_INCLUDE_DIRS Include directories of gmocks for saf-aap-platform-health-management-lib and its dependencies
# ARA_PHM_LIBRARY_DIRS      Library directories of saf-aap-platform-health-management-lib and its dependencies
# ARA_PHM_LIBRARIES         All required libraries of saf-aap-platform-health-management-lib and its dependencies
# ARA_PHM_MOCK_LIBRARIES    All required libraries of saf-aap-platform-health-management-lib and its dependencies for mocks

# ARA_PHM_DSL_INSTALL_DIR   The location where the PHM.ecucfgdsl file can be found
# ARA_PHM_FTL_INSTALL_DIR   The location where the ftl files for PHM can be found

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(ARA_PHM_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(ARA_PHM_INCLUDE_DIR  "${ARA_PHM_CONFIG_DIR}/../../../include" ABSOLUTE)
# build mock include directory path
get_filename_component(ARA_PHM_MOCK_INCLUDE_DIR "${ARA_PHM_CONFIG_DIR}/../../../share/include/mocks" ABSOLUTE)
# build lib directory path
get_filename_component(ARA_PHM_LIBRARY_DIRS "${ARA_PHM_CONFIG_DIR}/../../" ABSOLUTE)
# build studioartifacts directory path for dsls
get_filename_component(ARA_PHM_DSL_DIRS "${ARA_PHM_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)
# build studioartifacts directory path for ftls
get_filename_component(ARA_PHM_FTL_DIRS "${ARA_PHM_CONFIG_DIR}/../../../studioartifacts/ftls" ABSOLUTE)

# find the PHM.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(ARA_PHM_LIBRARY NAMES rb-phm PATHS ${ARA_PHM_LIBRARY_DIRS})
# find further libraries (optional)
# find_library(ARA_PHM_2_LIBRARY NAMES ARA_PHM2 PATHS ${ARA_PHM_LIBRARY_DIRS})
# find_library(ARA_PHM_3_LIBRARY NAMES ARA_PHM3 PATHS ${ARA_PHM_LIBRARY_DIRS})

#to solve second order dependencies
find_package(log-framework-if CONFIG REQUIRED)
find_package(log-dlt-lib CONFIG REQUIRED)
find_package(flatcfg-lib REQUIRED)
find_package(core-types REQUIRED)

# build list of all libraries
set(ARA_PHM_LIBRARIES ${ARA_PHM_LIBRARY}
    ${LOG_FRAMEWORK_IF_LIBRARIES} ${LOG_DLT_LIB_LIBRARIES} ${flatcfg-lib_LIBRARIES} ${CORE_TYPES_LIBRARIES})

# build path of all include directories
set(ARA_PHM_INCLUDE_DIRS ${ARA_PHM_INCLUDE_DIR}
    ${LOG_FRAMEWORK_IF_INCLUDE_DIRS} ${LOG_DLT_LIB_INCLUDE_DIRS} ${flatcfg-lib_INCLUDE_DIRS}
    ${CORE_TYPES_INCLUDE_DIRS})

list(APPEND ARA_PHM_INCLUDE_DIRS "${ARA_PHM_INCLUDE_DIR}/ara/phm")

# build path of all required libraries for mocks
set(ARA_PHM_MOCK_LIBRARIES ${CORE_TYPES_LIBRARIES})

# build path of all required mock include directories
set(ARA_PHM_MOCK_INCLUDE_DIRS ${ARA_PHM_INCLUDE_DIR} ${ARA_PHM_MOCK_INCLUDE_DIR} "${ARA_PHM_MOCK_INCLUDE_DIR}/ara/phm")

# Directory where DSL files are installed into the conan package
set(ARA_PHM_DSL_INSTALL_DIR "${ARA_PHM_DSL_DIRS}")

# Directory where ftl files are installed into the conan package
set(ARA_PHM_FTL_INSTALL_DIR "${ARA_PHM_FTL_DIRS}")

# set DSL and FTL file paths
set(ara-phm_DSLS 
    "${ARA_PHM_DSL_DIRS}/PHM.ecucfgdsl"
    "${ARA_PHM_DSL_DIRS}/PHMCORE.ecucfgdsl"
)

set(ara-phm_FTL_DIR "${ARA_PHM_FTL_DIRS}")

# handle the QUIETLY and REQUIRED arguments and set ARA_PHM_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ARA_PHM DEFAULT_MSG ARA_PHM_LIBRARIES ARA_PHM_INCLUDE_DIR)
# set the ARA_PHM_INCLUDE_DIR ARA_PHM_LIBRARY variables as advanced
mark_as_advanced(ARA_PHM_INCLUDE_DIR ARA_PHM_LIBRARY ARA_PHM_ECUCFG_PLUGIN_LIBRARY)
