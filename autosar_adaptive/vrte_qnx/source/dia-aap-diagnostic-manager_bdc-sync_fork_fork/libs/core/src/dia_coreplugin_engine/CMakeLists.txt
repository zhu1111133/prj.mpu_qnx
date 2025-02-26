# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
project (dia_coreplugin_engine VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_engine.h
   dia_CorePluginEngines.h
   dia_Conversation.h
   dia_ConversationManager.h
   dia_ConversationSessionListener.h
   dia_CorePluginEngines.h
   dia_defsUds.h
   dia_DiagSession.h
   dia_DummyValidatorAuthentication.h
   dia_EcuResetHandler.h
   dia_Engine.h
   dia_EngineBody.h
   dia_EngineBodyUDS.h
   dia_EngineClient.h
   dia_EngineClientConfiguration.h
   dia_EngineConfigExporter.h
   dia_EngineConfiguration.h
   dia_EngineDefs.h
   dia_EngineManager.h
   dia_EngineServerConfiguration.h
   dia_EngineServer.h
   dia_EngineUds.h
   dia_EventReqRx.h
   dia_EventRespTx.h
   dia_GetterDefaultSession.h
   dia_IAuthentication.h
   dia_IAuthenticationListener.h
   dia_IConversationListener.h
   dia_IPermissionCheckManufacturer.h
   dia_IPermissionCheckManufacturerListener.h
   dia_IPermissionCheckSupplier.h
   dia_IPermissionCheckSupplierListener.h
   dia_IResponsePendingNRC.h
   dia_ISessionListener.h
   dia_IValidationResultListener.h
   dia_IValidatorAuthentication.h
   dia_LookupKey.h
   dia_MessageBuffer.h
   dia_MessageBufferUDS.h
   dia_MessageBufferUDSWrapper.h
   dia_MultipleReadDataByIDHandler.h
   dia_MultipleReadFSM.h
   dia_NRCGenerator.h
   dia_SelfMsg.h
   dia_SelfTimer.h
   dia_ServiceAccessInfo.h
   dia_ServiceDispatcher.h
   dia_ServiceHandler.h
   dia_ServiceHandlerGenericIdentRead.h
   dia_ServiceHandlerGenericIdentWrite.h
   dia_ServiceHandlerGenericSessionControl.h
   dia_ServiceHandlerGetActiveDiagnosticSession.h
   dia_ServiceHandlerTesterPresent.h
   dia_ServiceHandlerUDS.h
   dia_ServiceHandlerUDSWithSPR.h
   dia_ServiceHandlerWrapper.h
   dia_SessionTimingParameter.h
   dia_SessionController.h
   dia_Session.h
   dia_UdsMessageWrapper.h
   dia_DiagSession.h
   dia_Validator.h
   dia_ValidatorComposite.h
   dia_ValidatorFactory.h
   dia_ValidatorGeneric.h
   dia_ValidatorPermissionCheckManufacturer.h
   dia_ValidatorPermissionCheckSupplier.h
   VersionInfo_Libdia_coreplugin_engine.h
)

set (
   SOURCE_H_PRIVATE
   dia_EngineFeatureToggle.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_engine.cpp
   dia_CorePluginEngines.cpp
   dia_Conversation.cpp
   dia_ConversationManager.cpp
   dia_ConversationSessionListener.cpp
   dia_CorePluginEngines.cpp
   dia_DiagSession.cpp
   dia_EcuResetHandler.cpp
   dia_Engine.cpp
   dia_EngineBody.cpp
   dia_EngineBodyUDS.cpp
   dia_EngineClient.cpp
   dia_EngineClientConfiguration.cpp
   dia_EngineConfigExporter.cpp
   dia_EngineConfiguration.cpp
   dia_EngineManager.cpp
   dia_EngineServer.cpp
   dia_EngineServerConfiguration.cpp
   dia_EngineUds.cpp
   dia_GetterDefaultSession.cpp
   dia_LookupKey.cpp
   dia_MessageBuffer.cpp
   dia_MessageBufferUDS.cpp
   dia_MessageBufferUDSWrapper.cpp
   dia_MultipleReadDataByIDHandler.cpp
   dia_NRCGenerator.cpp
   dia_ServiceAccessInfo.cpp
   dia_ServiceDispatcher.cpp
   dia_ServiceHandler.cpp
   dia_ServiceHandlerGenericIdentRead.cpp
   dia_ServiceHandlerGenericIdentWrite.cpp
   dia_ServiceHandlerGenericSessionControl.cpp
   dia_ServiceHandlerGetActiveDiagnosticSession.cpp
   dia_ServiceHandlerTesterPresent.cpp
   dia_ServiceHandlerUDS.cpp
   dia_ServiceHandlerUDSWithSPR.cpp
   dia_Session.cpp
   dia_SessionController.cpp
   dia_SessionInfo.cpp
   dia_SessionTimingParameter.cpp
   dia_UdsMessageWrapper.cpp
   dia_Validator.cpp
   dia_ValidatorComposite.cpp
   dia_ValidatorFactory.cpp
   dia_ValidatorGeneric.cpp
   dia_ValidatorPermissionCheckManufacturer.cpp
   dia_ValidatorPermissionCheckSupplier.cpp
   VersionInfo_Libdia_coreplugin_engine.cpp
)

set (
   SOURCE_FSM
   dia_ConversationFSM.fsm "--trace_callbacks --use-enum-classes --optimize-coverage"
   dia_ConversationManagerFSM.fsm "--trace_callbacks --optimize-coverage"
   dia_EngineUdsFSM.fsm "--trace_callbacks --optimize-coverage"
   dia_MultipleReadFSM.fsm "--trace_callbacks --optimize-coverage"
   dia_SessionControlFSM.fsm "--trace_callbacks --optimize-coverage"
)

dia_declare_plugin_target (
   NAMESPACE "engine"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginEngines"
   ENTRY_OBJECT_CLASS_NAME "CorePluginEngines"
   DEPENDENCIES "dia_coreplugin_props" "dia_coreplugin_security"
   WARNING_AS_ERROR
)

target_link_libraries (${PROJECT_NAME} PUBLIC dia_coreplugin_props dia_coreplugin_udd)

## Start
# TODO: Somebody should look into this nasty cyclic dependency between dia_coreplugin_engine and
# dia_coreplugin_security and then fix this!
add_dependencies (${PROJECT_NAME} dia_coreplugin_security_FSMFiles)
target_include_directories (
   ${PROJECT_NAME} PRIVATE "${PROJECT_SOURCE_DIR}/../dia_coreplugin_security/"
   ${PROJECT_NAME} PRIVATE "${PROJECT_SOURCE_DIR}/../dia_plugin_persistence/"
)
target_include_directories (
   ${PROJECT_NAME} PRIVATE "${PROJECT_BINARY_DIR}/../dia_coreplugin_security/"
   ${PROJECT_NAME} PRIVATE "${PROJECT_BINARY_DIR}/../dia_plugin_persistence/"
)
## End

add_subdirectory (utests)
