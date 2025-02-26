#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================


add_executable(aralogmock_example_UT
                aralogmock_example_UT.cpp)


target_include_directories(aralogmock_example_UT PRIVATE ${log-framework-if_INCLUDE_DIR})

target_link_libraries(aralogmock_example_UT
                    ${GTEST_LIBS}
                    mock_librb-aralog
                    )
                    
install (TARGETS aralogmock_example_UT DESTINATION tests/common/aralogmock_example_UT COMPONENT tests
     PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
