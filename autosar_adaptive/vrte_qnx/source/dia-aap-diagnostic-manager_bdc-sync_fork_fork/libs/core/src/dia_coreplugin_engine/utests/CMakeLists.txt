# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_engine_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_UTAuthenticationListener.cpp
   dia_UTCompositeValidatorPreChecks.cpp
   dia_UTConversation.cpp
   dia_UTConversationFSM.cpp
   dia_UTConversationManager.cpp
   dia_UTConversationManagerFSM.cpp
   dia_UTConversationSessionListener.cpp
   dia_UTCorePluginEngine.cpp
   dia_UTDiagSession.cpp
   dia_UTDummyValidatorAuthentication.cpp
   dia_UTEcuResetHandler.cpp
   dia_UTEngine.cpp
   dia_UTEngineBody.cpp
   dia_UTEngineBodyUDS.cpp
   dia_UTEngineClient.cpp
   dia_UTEngineConfigExporter.cpp
   dia_UTEngineConfiguration.cpp
   dia_UTEngineFlash.cpp
   dia_UTEngineFlashConfiguration.cpp
   dia_UTEngineFlashFSM.cpp
   dia_UTEngineInternalTesterFSM.cpp
   dia_UTEngineManager.cpp
   dia_UTEngineRunIn.cpp
   dia_UTEngineRunInConfiguration.cpp
   dia_UTEngineRunInFSM.cpp
   dia_UTEngineServerConfiguration.cpp
   dia_UTEngineUds.cpp
   dia_UTEngineUdsFSM.cpp
   dia_UTEventRespTx.cpp
   dia_UTIConversationListener.cpp
   dia_UTGetterDefaultSession.cpp
   dia_UTIValidatorAuthentication.cpp
   dia_UTLookupKey.cpp
   dia_UTMessageBuffer.cpp
   dia_UTMessageBufferUDS.cpp
   dia_UTMessageValidator.cpp
   dia_UTMultipleReadDataByIDHandler.cpp
   dia_UTMultipleReadFSM.cpp
   dia_UTNRCGenerator.cpp
   dia_UTServiceAccessInfo.cpp
   dia_UTServiceDispatcher.cpp
   dia_UTServiceHandler.cpp
   dia_UTServiceHandlerGenericIdentRead.cpp
   dia_UTServiceHandlerGenericIdentWrite.cpp
   dia_UTServiceHandlerGenericSessionControl.cpp
   dia_UTServiceHandlerGetActiveDiagnosticSession.cpp
   dia_UTServiceHandlerTesterPresent.cpp
   dia_UTServiceHandlerUDS.cpp
   dia_UTServiceHandlerWrapper.cpp
   dia_UTSession.cpp
   dia_UTSessionBodyUDS.cpp
   dia_UTSessionControlFSM.cpp
   dia_UTSessionController.cpp
   dia_UTSessionInfo.cpp
   dia_UTSessionTimingParameter.cpp
   dia_UTUdsWrapperClearDtcInformation.cpp
   dia_UTUdsWrapperDataByIdentifier.cpp
   dia_UTUdsWrapperReadDataByIdentifier.cpp
   dia_UTUdsWrapperReadDtcInformation.cpp
   dia_UTUdsWrapperRoutineControl.cpp
   dia_UTUdsWrapperWriteDataByIdentifier.cpp
   dia_UTValidator.cpp
   dia_UTValidatorAuthenticationClearDTC.cpp
   dia_UTValidatorAuthenticationDataIdentifiers.cpp
   dia_UTValidatorAuthenticationDataIdentifiersDynamicallyDefined.cpp
   dia_UTValidatorAuthenticationReadDataByIdentifier.cpp
   dia_UTValidatorAuthenticationReadDTC.cpp
   dia_UTValidatorAuthenticationRoutineControl.cpp
   dia_UTValidatorAuthenticationService.cpp
   dia_UTValidatorAuthenticationSubfunction.cpp
   dia_UTValidatorAuthenticationWriteDataByIdentifier.cpp
   dia_UTValidatorComposite.cpp
   dia_UTValidatorGeneralServerResponseBehaviour.cpp
   dia_UTValidatorGeneric.cpp
   dia_UTValidatorInternalMessage.cpp
   dia_UTValidatorInternalMessageUDS.cpp
   dia_UTValidatorMaxLength.cpp
   dia_UTValidatorMinLength.cpp
   dia_UTValidatorPermissionCheckManufacturer.cpp
   dia_UTValidatorPermissionCheckSupplier.cpp
   dia_UTValidatorProtocolUDS.cpp
   dia_UTValidatorSecurityAccessAllowedSID.cpp
   dia_UTValidatorSecurityAccessAllowedSubfunc.cpp
   dia_UTValidatorServiceSupported.cpp
   dia_UTValidatorServiceSupportedInActiveSession.cpp
   dia_UTValidatorSpecificSIDCheck.cpp
   dia_UTValidatorSubfunctionSupported.cpp
   dia_UTValidatorSubFunctionSupportedInActiveSession.cpp
   dia_UTValidatorTotalLength.cpp
   dia_UTVersionInfo_engine.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "engine"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginEngines"
   ENTRY_OBJECT_CLASS_NAME "CorePluginEngines"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_engine
      dia_coreplugin_engine_UT_mocks
      dia_coreplugin_security
      dia_coreplugin_security_UT_mocks
      dia_coreplugin_props_UT_mocks
      dia_coreplugin_udd_UT_mocks
      dia_ukernel_UT_mocks
)
