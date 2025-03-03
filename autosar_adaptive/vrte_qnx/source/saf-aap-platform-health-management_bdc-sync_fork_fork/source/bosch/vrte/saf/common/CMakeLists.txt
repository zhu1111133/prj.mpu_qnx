# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =============================================================================

add_library(common OBJECT
    PhmSignalHandler.cpp
)

target_include_directories(common 
    PUBLIC
        ${PROJECT_SOURCE_DIR}/source
)