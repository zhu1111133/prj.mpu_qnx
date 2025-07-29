# template date 2023/07/06 09:05
#
# Connecting Applications to ara-phm-recovery-notification library config
#
# Exported variables are:
# ARA_PHM_RECOVERY_NOTIFICATION_FOUND               True when ara-phm-recovery-notification was found
# ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS        Include directories of ara-phm-recovery-notification and its dependencies
# ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS   Include directories of gmocks for saf-aap-platform-health-management-lib and its dependencies
# ARA_PHM_RECOVERY_NOTIFICATION_LIBRARY_DIRS        Library directories of ara-phm-recovery-notification and its dependencies
# ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES           All required libraries of ara-phm-recovery-notification and its dependencies
# ARA_PHM_RECOVERY_NOTIFICATION_MOCK_LIBRARIES      All required libraries of ara-phm-recovery-notification and its dependencies for mocks

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(ARA_PHM_RECOVERY_NOTIFICATION_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIR  "${ARA_PHM_RECOVERY_NOTIFICATION_CONFIG_DIR}/../../../include" ABSOLUTE)
# build mock include directory path
get_filename_component(ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIR "${ARA_PHM_RECOVERY_NOTIFICATION_CONFIG_DIR}/../../../share/include/mocks" ABSOLUTE)
# build lib directory path
get_filename_component(ARA_PHM_RECOVERY_NOTIFICATION_LIBRARY_DIRS "${ARA_PHM_RECOVERY_NOTIFICATION_CONFIG_DIR}/../../" ABSOLUTE)

# find the librb-phm-recovery-notification.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(ARA_PHM_RECOVERY_NOTIFICATION_LIBRARY NAMES rb-phm-recovery-notification PATHS ${ARA_PHM_RECOVERY_NOTIFICATION_LIBRARY_DIRS})

#to solve second order dependencies
find_package(com-communication-manager CONFIG REQUIRED)
find_package(exm-stateclient-lib CONFIG REQUIRED)
find_package(exm-executionclient-lib CONFIG REQUIRED)

# build list of all libraries
set(ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES 
    ${ARA_PHM_RECOVERY_NOTIFICATION_LIBRARY}
    ${com-communication-manager_LIBRARIES} 
    ${EXM_STATECLIENT_LIB_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${CORE_TYPES_LIBRARIES})

# build path of all include directories
set(ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS 
    ${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIR}
    "${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIR}/ara/phm"
    ${com-communication-manager_INCLUDE_DIRS} 
    ${EXM_STATECLIENT_LIB_INCLUDE_DIRS})

# build path of all required libraries for mocks
set(ARA_PHM_RECOVERY_NOTIFICATION_MOCK_LIBRARIES ${CORE_TYPES_LIBRARIES} ${EXM_STATECLIENT_LIB_LIBRARIES} ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES})

# build path of all required mock include directories
set(ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS 
    ${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS} 
    ${ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIR}
    "${ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIR}/ara/phm")

# handle the QUIETLY and REQUIRED arguments and set ARA_PHM_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ARA_PHM_RECOVERY_NOTIFICATION DEFAULT_MSG ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIR)
# set the ARA_PHM_INCLUDE_DIR ARA_PHM_LIBRARY variables as advanced
mark_as_advanced(ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIR ARA_PHM_RECOVERY_NOTIFICATION_LIBRARY)
