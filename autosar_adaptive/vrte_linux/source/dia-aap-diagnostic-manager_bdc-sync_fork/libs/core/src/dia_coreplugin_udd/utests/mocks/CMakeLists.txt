# \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_udd_UT_mocks VERSION 0.1.0)

set (
   SOURCE_H
   dia_MockInitialize_udd.h
   dia_MockCommChannel.h
   dia_MockCommData.h
   dia_MockICommChannelListener.h
   dia_MockUddDriverFacade.h
   dia_MockUddDriverFacadeRealMock.h
)

set (
   SOURCE_CPP
   dia_MockInitialize_udd.cpp
   dia_MockUddDriverFacade.cpp
)

add_library (${PROJECT_NAME} STATIC ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME} 
   GTest::gmock 
   dia_ukernel 
   dia_coreplugin_udd
)
