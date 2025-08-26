# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_engine_UT_mocks VERSION 0.1.0)

set (
   SOURCE_H
   dia_MockConversation.h
   dia_MockConversationManagerFSM.h
   dia_MockConversationManager.h
   dia_MockCorePluginEngines.h

   dia_MockEngineBody.h
   dia_MockEngineClientConfiguration.h
   dia_MockEngineConfiguration.h
   dia_MockEngine.h
   dia_MockEngineManager.h
   dia_MockEngineServerConfiguration.h
   dia_MockEngineServer.h
   dia_MockEngineUdsFSM.h
   dia_MockEngineUds.h
   dia_MockInitialize_engine.h
   dia_MockMessageBuffer.h
   dia_MockMessageBufferUDS.h
   dia_MockMessageBufferUDSWithMockedPosNegResp.h
   dia_MockMultipleReadFSM.h
   dia_MockNRCGenerator.h
   dia_MockServiceAccessInfo.h
   dia_MockServiceDispatcher.h
   dia_MockServiceHandler.h
   dia_MockSessionController.h
   dia_MockSessionInfo.h
   dia_MockSession.h
   dia_MockSetupEngine.h
   dia_Mock_udd_Driver.h
   dia_MockValidator.h
   generics/dia_UTSetupEngine.h
   interfaces/dia_IMockAuthenticationListener.h
   interfaces/dia_IMockConversationListener.h
   interfaces/dia_IMockIValidatorAuthentication.h
   interfaces/dia_IMockPermissionCheckManufacturer.h
   interfaces/dia_IMockPermissionCheckManufacturerListener.h
   interfaces/dia_IMockPermissionCheckSupplier.h
   interfaces/dia_IMockPermissionCheckSupplierListener.h
   interfaces/dia_IMockSessionListener.h
   interfaces/dia_IMockValidationResultListener.h
   matchers/ByteStreamDataEq.h
   matchers/SessionEventIdEq.h
)

set (
   SOURCE_CPP
   dia_MockEngineBody.cpp
   dia_MockEngineConfiguration.cpp
   dia_MockEngineManager.cpp
   dia_MockEngineServerConfiguration.cpp
   dia_MockEngineServer.cpp
   dia_MockEngineUds.cpp
   dia_MockInitialize_engine.cpp
   dia_MockNRCGenerator.cpp
   dia_MockSessionController.cpp
   dia_MockSession.cpp
   dia_MockSetupEngine.cpp
   generics/dia_UTSetupEngine.cpp
)

add_library (${PROJECT_NAME} EXCLUDE_FROM_ALL ${SOURCE_CPP})
target_include_directories (${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries (
   ${PROJECT_NAME}
   PUBLIC
      GTest::gmock
   PRIVATE
      dia_ukernel
      dia_coreplugin_engine
      dia_coreplugin_udd
      dia_coreplugin_security
      dia_ukernel_UT_mocks
      dia_coreplugin_props_UT_mocks
)
