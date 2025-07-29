#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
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
