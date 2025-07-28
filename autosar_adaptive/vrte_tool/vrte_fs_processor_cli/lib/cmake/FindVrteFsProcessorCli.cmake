#####################################################################################################
##                                                                                                 ##
##              :::::::::::                                                                        ##
##           :::           :::                                                                     ##
##        :::                 :::                                                                  ##
##      :::   :::         :::   :::                                                                ##
##     ::   :: ::         :: ::   ::                                                               ##
##    ::   ::  ::         ::  ::   ::                                                              ##
##   ::   ::   :::::::::::::   ::   ::                     Robert Bosch GmbH                       ##
##   ::   ::   ::         ::   ::   ::                                                             ##
##   ::   ::   ::         ::   ::   ::                                                             ##
##   ::   ::   :::::::::::::   ::   ::              Author     : CAP-SST/ESM2 Development Team     ##
##    ::   ::  ::         ::  ::   ::               Department : CAP-SST/ESM2                      ##
##     ::   :: ::         :: ::   ::                Version    : 1.0                               ##
##      ::    :::         :::    ::                 Date       : 02.2019                           ##
##        :::                 :::                                                                  ##
##           :::           :::                                                                     ##
##              :::::::::::                                                                        ##
##                                                                                                 ##
##                                                                                                 ##
##                         (c) 2018-19 Robert Bosch GmbH. All rights reserved.                     ##
## The reproduction, distribution and utilization of this document as well as the communication    ##
## of its contents to others without explicit authorization is prohibited. Offenders will be held  ##
## liable for the payment of damages. All rights reserved in the event of the grant of a patent,   ##
## utility model or design.                                                                        ##
#####################################################################################################
#                                                                                                   #
# Find package for the proxy-skeleton generator vrte_fs_processor_cli                               #
#                                                                                                   #
# -------------------------------------------------------------------------                         #
#                                                                                                   #
# This module finds the vrte_fs_processor_cli executable and sets the                               #
# following varaibles:                                                                              #
#                                                                                                   #
#   VrteFsProcessorCli_FOUND        - TRUE if vrte_fs_processor_cli found                           #
#   VRTE_FS_PROCESSOR_CLI_EXE       - Path to the vrte_fs_processor_cli exe                         #
#                                                                                                   #
# -------------------------------------------------------------------------                         #
#                                                                                                   #
# Manually specify path setting VRTE_FS_PROCESSOR_CLI_HOME_DIR                                      #
#                                                                                                   #
#####################################################################################################


# -------------------------------------------------------------------------------
# Includes
# -------------------------------------------------------------------------------

include(FindPackageHandleStandardArgs)


# -------------------------------------------------------------------------------
# Find vrte_fs_processor_cli executable
# -------------------------------------------------------------------------------

# Try first if vrte_fs_processor_cli now provides its own configuration module.
# If so: use that and return.
find_package(VrteFsProcessorCli QUIET NO_MODULE)
if(VrteFsProcessorCli_FOUND)
    return()
endif()

# Check vrte_fs_processor_cli path is set
if(NOT DEFINED ENV{VRTEB_FS_PROCESSOR_CLI_HOME})
    message(WARNING "'VRTEB_FS_PROCESSOR_CLI_HOME' environmental variable not set or unavailable.\n")
endif()

# Check vrte_fs_processor_cli exe name is set
if(DEFINED ENV{VRTE_FS_EXE_NAME})
    set(exe_name $ENV{VRTE_FS_EXE_NAME})
else()
    set(exe_name "vrte_fs")
endif()

# Overwrite default path
set(I_VRTE_FS_PROCESSOR_CLI_HOME_DIR $ENV{VRTEB_FS_PROCESSOR_CLI_HOME})
if(VRTE_FS_PROCESSOR_CLI_HOME_DIR)
    set(I_VRTE_FS_PROCESSOR_CLI_HOME_DIR ${VRTE_FS_PROCESSOR_CLI_HOME_DIR})
endif()


find_program(
    VRTE_FS_PROCESSOR_CLI_EXE
    NAMES ${exe_name}
    PATHS ${I_VRTE_FS_PROCESSOR_CLI_HOME_DIR} ${I_VRTE_FS_PROCESSOR_CLI_HOME_DIR}/bin
    DOC "Path to vrte_fs_processor_cli command script"
    NO_DEFAULT_PATH
)

# For backward compatibility
set(VRTE_FS_PROCESSOR_CLI_EXECUTABLE "${VRTE_FS_PROCESSOR_CLI_EXE}")
mark_as_advanced(VRTE_FS_PROCESSOR_CLI_EXECUTABLE)

find_package_handle_standard_args(
    VrteFsProcessorCli # Package name should be same as find module name
    REQUIRED_VARS
        VRTE_FS_PROCESSOR_CLI_EXE
)

mark_as_advanced(VRTE_FS_PROCESSOR_CLI_EXE)
