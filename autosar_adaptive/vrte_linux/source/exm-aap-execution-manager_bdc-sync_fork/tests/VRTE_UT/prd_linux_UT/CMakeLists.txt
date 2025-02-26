#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2021 by DENSO Corporation. All rights reserved.
#
# This file is property of DENSO Corporation. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_executable (gtest_prd_linux_unit
                main.cpp
                ProcessDriverLinux_UT.cpp
               )

target_link_libraries(gtest_prd_linux_unit
    EXM::PRD_BASE
    EXM::PRD
    ${GTEST_LIBS}
    EXM::TEST_COMMON
    EXM::TEST_FCT_REPLACEMENT
    test_support)

target_include_directories(gtest_prd_linux_unit PUBLIC ${EM_APPL}/deliverables/src/prd_linux/inc)

if (NOT ${TARGET} STREQUAL "QNX")
    target_link_libraries (gtest_prd_linux_unit rt pthread)
endif ()

install (TARGETS gtest_prd_linux_unit DESTINATION tests/VRTE_UT/prd_linux_unit COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
