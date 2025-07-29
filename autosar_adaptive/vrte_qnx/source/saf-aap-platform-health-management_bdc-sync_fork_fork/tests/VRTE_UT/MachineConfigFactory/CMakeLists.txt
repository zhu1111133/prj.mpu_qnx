# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

phm_ut(NAME MachineConfigFactory_UT
    SRC_FILE MachineConfigFactory_UT.cpp
    TESTED_FILES
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/factory/MachineConfigFactory.cpp
        # Supplementary files not worth mocking
        # Conversion of ms to ns
        ${PROJECT_SOURCE_DIR}/source/bosch/vrte/saf/timers/TimeConversion.cpp
    INCLUDES_BEFORE
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks_flatcfg
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks/log
    INCLUDES
        ${flatcfg-lib_MOCK_INCLUDE_DIRS}
)
