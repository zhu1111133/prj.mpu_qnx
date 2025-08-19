# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
   dia_MockCommChannel.cpp
   dia_MockInitialize_udd.cpp
   dia_MockUddDriverFacade.cpp
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})

get_target_property(INC_MAIN_TARGET dia_coreplugin_udd INCLUDE_DIRECTORIES)
target_include_directories (
   ${PROJECT_NAME}
   PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}
      ${INC_MAIN_TARGET}
)

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_coreplugin_udd
      dia_ukernel
)
