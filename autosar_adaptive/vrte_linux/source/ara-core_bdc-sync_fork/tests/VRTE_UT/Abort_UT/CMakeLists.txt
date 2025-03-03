# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2019-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

coretypes_ut(NAME Abort_UT
    SRC
    Abort_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)   

coretypes_ut(NAME Abort_Ext_UT
    SRC
    Abort_Ext_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)   
