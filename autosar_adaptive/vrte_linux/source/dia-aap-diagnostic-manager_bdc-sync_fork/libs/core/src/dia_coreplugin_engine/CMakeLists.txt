# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_engine VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_engine.h
   dia_CorePluginEngines.h
   dia_Conversation.h
   dia_ConversationFSM.h
   dia_ConversationManager.h
   dia_ConversationManagerFSM.h
   dia_ConversationSessionListener.h
   dia_IConversationListener.h
   dia_defsUds.h
   dia_DummyValidatorAuthentication.h
   dia_EcuResetHandler.h
   dia_Engine.h
   dia_EngineBody.h
   dia_EngineBodyUDS.h
   dia_EngineClientConfiguration.h
   dia_EngineClient.h
   dia_EngineConfiguration.h
   dia_EngineConfigExporter.h
   dia_EngineDefs.h
   dia_EngineFeatureToggle.h
   dia_EngineManager.h
   dia_EngineServerConfiguration.h
   dia_EngineServer.h
   dia_EngineUds.h
   dia_EngineUdsFSM.h
   dia_EventReqRx.h
   dia_IAuthentication.h
   dia_IAuthenticationListener.h
   dia_IPermissionCheckManufacturer.h
   dia_IPermissionCheckManufacturerListener.h
   dia_IPermissionCheckSupplier.h
   dia_IPermissionCheckSupplierListener.h
   dia_ISessionListener.h
   dia_IResponsePendingNRC.h
   dia_IValidatorAuthentication.h
   dia_IValidationResultListener.h
   dia_LookupKey.h
   dia_MessageBuffer.h
   dia_MessageBufferUDS.h
   dia_MessageBufferUDSWrapper.h
   dia_MultipleReadFSM.h
   dia_MultipleReadDataByIDHandler.h
   dia_NRCGenerator.h
   dia_SelfMsg.h
   dia_SelfTimer.h
   dia_ServiceAccessInfo.h
   dia_ServiceDispatcher.h
   dia_ServiceHandler.h
   dia_ServiceHandlerGenericIdentRead.h
   dia_ServiceHandlerUDS.h
   dia_ServiceHandlerUDSWithSPR.h
   dia_ServiceHandlerWrapper.h
   dia_SessionTimingParameter.h
   dia_SessionControlFSM.h
   dia_SessionController.h
   dia_Session.h
   dia_SubProcess.h
   dia_UdsMessageWrapper.h
   dia_DiagSession.h
   dia_Validator.h
   dia_ValidatorComposite.h
   dia_ValidatorFactory.h
   dia_ValidatorGeneric.h
   dia_ValidatorPermissionCheckManufacturer.h
   dia_ValidatorPermissionCheckSupplier.h
   dia_ServiceHandlerGenericIdentWrite.h
   dia_ServiceHandlerGenericSessionControl.h
   dia_ServiceHandlerGetActiveDiagnosticSession.h
   dia_ServiceHandlerTesterPresent.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_engine.cpp
   dia_CorePluginEngines.cpp
   dia_Conversation.cpp
   dia_ConversationFSM.cpp
   dia_ConversationManager.cpp
   dia_ConversationManagerFSM.cpp
   dia_ConversationSessionListener.cpp
   dia_EngineBody.cpp
   dia_EngineBodyUDS.cpp
   dia_EngineClientConfiguration.cpp
   dia_EngineClient.cpp
   dia_EngineConfiguration.cpp
   dia_EngineConfigExporter.cpp
   dia_EcuResetHandler.cpp
   dia_Engine.cpp
   dia_EngineManager.cpp
   dia_EngineServerConfiguration.cpp
   dia_EngineServer.cpp
   dia_EngineUds.cpp
   dia_EngineUdsFSM.cpp
   dia_LookupKey.cpp
   dia_MessageBuffer.cpp
   dia_MessageBufferUDS.cpp
   dia_MessageBufferUDSWrapper.cpp
   dia_MultipleReadFSM.cpp
   dia_MultipleReadDataByIDHandler.cpp
   dia_NRCGenerator.cpp
   dia_ServiceAccessInfo.cpp
   dia_ServiceDispatcher.cpp
   dia_ServiceHandler.cpp
   dia_ServiceHandlerGenericIdentRead.cpp
   dia_ServiceHandlerUDS.cpp
   dia_ServiceHandlerUDSWithSPR.cpp
   dia_SessionTimingParameter.cpp
   dia_SessionControlFSM.cpp
   dia_SessionController.cpp
   dia_Session.cpp
   dia_SubProcess.cpp
   dia_UdsMessageWrapper.cpp
   dia_DiagSession.cpp
   dia_Validator.cpp
   dia_ValidatorComposite.cpp
   dia_ValidatorFactory.cpp
   dia_ValidatorGeneric.cpp
   dia_ValidatorPermissionCheckManufacturer.cpp
   dia_ValidatorPermissionCheckSupplier.cpp
   dia_ServiceHandlerGenericIdentWrite.cpp
   dia_ServiceHandlerGenericSessionControl.cpp
   dia_ServiceHandlerGetActiveDiagnosticSession.cpp
   dia_ServiceHandlerTesterPresent.cpp
)

#generate_fsm_code (
#   FSM_FILES
#   dia_ConversationFSM.fsm
#   dia_ConversationManagerFSM.fsm
#   dia_EngineUdsFSM.fsm
#   dia_SessionControlFSM.fsm
#   TOOL_ARGUMENTS
#   --protected_interface
#   --use_factory_method
#   --trace_callbacks
#)
#
#generate_fsm_code (
#   FSM_FILES
#   dia_MultipleReadFSM.fsm
#   TOOL_ARGUMENTS
#   --protected_interface
#   --use_factory_method
#)

dia_declare_plugin_target (
   NAMESPACE "engine"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginEngines"
   ENTRY_OBJECT_CLASS_NAME "CorePluginEngines"
   DEPENDENCIES "dia_coreplugin_props"
)

target_link_libraries (${PROJECT_NAME} PUBLIC dia_coreplugin_props dia_coreplugin_udd)

# TODO: Somebody should look into this nasty cyclic dependency between dia_coreplugin_engine and
# dia_coreplugin_security and then fix this!
target_include_directories (
   ${PROJECT_NAME} PRIVATE "${PROJECT_SOURCE_DIR}/../dia_coreplugin_security/"
)
target_include_directories (
   ${PROJECT_NAME} PRIVATE "${PROJECT_BINARY_DIR}/../dia_coreplugin_security/"
)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
