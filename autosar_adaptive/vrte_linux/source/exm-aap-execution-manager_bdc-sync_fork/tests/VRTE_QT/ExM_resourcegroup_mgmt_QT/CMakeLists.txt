#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

init_qt()

# Create executable for test application - Process A
setup_qt_application(
    TARGET rgroup_mgmt_processA
    SOURCES rgroup_mgmt_processA.cpp
    LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
    TARGET rgroup_mgmt_processB
    SOURCES rgroup_mgmt_processB.cpp
    LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
                
setup_qt_application(
    TARGET rgroup_mgmt_processC
    SOURCES rgroup_mgmt_processC.cpp
    LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
                
setup_qt_application(
    TARGET rgroup_mgmt_processD
    SOURCES rgroup_mgmt_processD.cpp
    LIBRARIES EXM::ARA_EXEC ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)
