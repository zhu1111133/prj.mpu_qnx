#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
#Build only on QNX, test is OS-specific.
if (${TARGET} STREQUAL "QNX")
    setup_qualification_test_base()

    setup_qt_application(
        TARGET exm_ability_spawn
        SOURCES T_exm_ability_spawn.cpp
        LIBRARIES secpol EXM::ARA_EXEC
    )

    setup_qt_application(
        TARGET exm_ability_exmsecpol_spawn
        SOURCES T_exm_ability_spawn.cpp
        LIBRARIES secpol EXM::ARA_EXEC
    )

    setup_qt_application(
        TARGET dummy_app
        SOURCES dummy_app.cpp
        LIBRARIES EXM::LOG secpol EXM::ARA_EXEC
    )

    setup_qt_application(
        TARGET exm_ability_no_spawn
        SOURCES T_exm_ability_spawn.cpp
        LIBRARIES secpol EXM::ARA_EXEC
    )

    setup_qt_application(
        TARGET shutdown_app
        SOURCES shutdown_app.cpp
        LIBRARIES EXM::ARA_EXEC
    )

endif()
