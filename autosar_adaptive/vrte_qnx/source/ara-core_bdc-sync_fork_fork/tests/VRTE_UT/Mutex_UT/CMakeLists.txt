#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================
    
coretypes_ut(NAME Mutex_UT
    SRC
    Mutex_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)
