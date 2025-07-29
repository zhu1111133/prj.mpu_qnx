#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

setup_qualification_test_base()

# Create executable for process_limits
setup_qt_application(
    TARGET process_limits
    SOURCES main.cpp T_ProcessLimits.cpp
    LIBRARIES ${GTEST_LIBS} EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)