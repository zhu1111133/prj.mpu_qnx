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

# Create executable for generic application

setup_qt_application(
    TARGET sub_dir_integration_test
    SOURCES main.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
    TARGET root_app
    SOURCES generic_cwd_app.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
    TARGET root_app_absoluteCWDpath
    SOURCES generic_cwd_app.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
)

setup_qt_application(
    TARGET subfolder_1_app
    SOURCES generic_cwd_app.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    SUBFOLDER subfolder_1/
)

setup_qt_application(
    TARGET subsubfolder_2_app
    SOURCES generic_cwd_app.cpp
    LIBRARIES EXM::ARA_EXEC
    INCLUDES ${EM_APPL}/deliverables/inc/${AR_VERSION}/
    SUBFOLDER subfolder_1/subsubfolder_2/
)


# Link rt and pthread libraries if the build environment is NOT QNX
if (NOT ${TARGET} STREQUAL "QNX")
  target_link_libraries (sub_dir_integration_test rt pthread)
  target_link_libraries (root_app rt pthread)
  target_link_libraries (root_app_absoluteCWDpath rt pthread)
  target_link_libraries (subfolder_1_app rt pthread)
  target_link_libraries (subsubfolder_2_app rt pthread)
endif ()
