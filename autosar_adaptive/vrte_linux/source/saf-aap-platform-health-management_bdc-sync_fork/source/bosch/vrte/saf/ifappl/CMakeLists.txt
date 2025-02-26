# =============================================================================
# C O P Y R I G H T
# -----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# =============================================================================

if(   BUILD_PACKAGE_DAEMON   
   OR BUILD_PACKAGE_LIB
   OR BUILD_PACKAGE_TEST_BT
   OR BUILD_PACKAGE_TEST_CT)

    add_library(ifappl_common OBJECT
        IfAppl_RingBufferHelper.cpp
        IfAppl_SupervisedEntityIf.cpp
        IfAppl_SupervisedEntityIfAppl.cpp
    )

    target_include_directories(ifappl_common
        PUBLIC
            ${PROJECT_SOURCE_DIR}/source
            ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
    )

endif()


if(   BUILD_PACKAGE_DAEMON 
   OR BUILD_PACKAGE_TEST_BT
   OR BUILD_PACKAGE_TEST_CT)

    add_library(ifappl_daemon OBJECT
        IfAppl_CheckpointObserver.cpp
        IfAppl_SupervisedEntityIfDaemon.cpp
    )

    target_include_directories(ifappl_daemon
        PUBLIC
            ${PROJECT_SOURCE_DIR}/source
            ${PROJECT_SOURCE_DIR}/include/${ARA_HEADER}
    )

endif()
