# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

# initializing QT
init_qt_2_0()

# defining output directory for installed files
set(QT_INSTALL_DIR tests/VRTE_QT/mp/${THIS_TEST_NAME})

# setup mp QT
setup_qt_application_2_0(
    TARGET qt_iprocdatabasecl
    SUBFOLDER ${QT_INSTALL_DIR}
    SOURCES T_iprocdatabasecl_mp.cpp
    LIBRARIES EXM::PSC
    INCLUDES ${CMAKE_SOURCE_DIR}/deliverables/src/process_state_client/inc
)