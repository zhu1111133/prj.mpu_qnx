# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================
init_qt()

# Create executable for application AppA
setup_qt_application(
    TARGET appA
    SOURCES AppA.cpp
    LIBRARIES EXM::UTILS
)

# Create executable for application AppB
setup_qt_application(
    TARGET appB
    SOURCES AppB.cpp
    LIBRARIES EXM::UTILS
)

# Create executable for application AppC
setup_qt_application(
    TARGET appC
    SOURCES AppC.cpp
    LIBRARIES EXM::UTILS
)

# Create executable for application AppD
setup_qt_application(
    TARGET appD
    SOURCES AppD.cpp
    LIBRARIES EXM::UTILS EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application AppE
setup_qt_application(
    TARGET appE
    SOURCES AppE.cpp
    LIBRARIES EXM::UTILS
)

# Create executable for application AppF
setup_qt_application(
    TARGET appF
    SOURCES AppF.cpp
    LIBRARIES EXM::ARA_EXEC EXM::UTILS
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

# Create executable for application StateManager
setup_qt_application(
    TARGET StateManager
    SOURCES main.cpp StateManager.cpp
    LIBRARIES EXM::ARA_EXEC EXM::LOG EXM::STATE_CLIENT EXM::UTILS ${GTEST_LIBS}
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)