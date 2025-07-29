# \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_roe_UT)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_CorePluginRoe_UT.cpp
   dia_DefaultCollectionStrategyDID_UT.cpp
   dia_ResponseOnEventDIDScheduler_UT.cpp
   dia_ResponseOnEventManager_UT.cpp
   dia_ResponseOnEventScheduler_UT.cpp
   dia_ResponseOnEventSchedulerFSM_UT.cpp
   dia_ResponseOnEventTimer_UT.cpp
   dia_ResponseOnEventTypes_UT.cpp
   dia_ROEChangeOfDataIdentifierEvent_UT.cpp
   dia_ROECollectionStrategyDID_UT.cpp
   dia_ServiceHandlerResponseOnEvent_UT.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "roe"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginRoe"
   ENTRY_OBJECT_CLASS_NAME "CorePluginRoe"
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
   dia_coreplugin_roe
   dia_coreplugin_roe_UT_mocks
   dia_ukernel_UT_mocks
   dia_coreplugin_dem_base_UT_mocks
   dia_coreplugin_doip_UT_mocks
   dia_coreplugin_engine_UT_mocks
   dia_coreplugin_security_UT_mocks
   dia_coreplugin_udd_UT_mocks
)