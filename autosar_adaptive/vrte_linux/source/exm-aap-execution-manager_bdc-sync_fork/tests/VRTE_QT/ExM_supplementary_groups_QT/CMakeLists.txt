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

##############################################################################
##############################################################################
# Create executable for SUPL_GROUP_UID_GID
setup_qt_application(
    TARGET SUPPL_GROUP_EXEC
    SOURCES main.cpp T_SUPPL_GROUP_UID_GID_ALICE.cpp
                    T_SUPPL_GROUP_UID_GID_EVE.cpp
                    T_SUPPL_GROUP_UID_GID_BOB.cpp
                    T_SUPPL_GROUP_UID_GID_TED.cpp
                    T_SUPPL_GROUP_UID_GID.cpp
                    T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID.cpp
                    T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID.cpp
                    T_SUPPL_GROUP_NO_UID_GID.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Link libraries for SUPL_GROUP_UID_GID
target_include_directories(SUPPL_GROUP_EXEC PRIVATE exm_config/src/)

