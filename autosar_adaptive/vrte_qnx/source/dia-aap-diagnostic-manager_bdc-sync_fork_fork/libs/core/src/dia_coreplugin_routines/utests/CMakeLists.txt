# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
cmake_minimum_required (VERSION 3.11)
project (dia_coreplugin_routines_UT VERSION 0.1.0)

add_subdirectory (mocks)

set (
   SOURCE_CPP
   dia_CorePluginRoutines_UT.cpp
   dia_IRoutineControlListener_UT.cpp
   dia_RoutineCtrlTimer_UT.cpp
   dia_UTVersionInfo_routines.cpp
   dia_UTRoutine.cpp
   dia_UTRoutineCtrlManager.cpp
   dia_UTRoutineCtrlManagerFSM.cpp
   dia_UTRoutineCtrlTimerRepo.cpp
   dia_UTServiceHandlerGenericRoutineCtrl.cpp
   dia_UTRoutineCtrlGenericCalculateConfigFingerprint.cpp
   dia_Test_main.cpp
)

dia_declare_plugin_test_target (
   NAMESPACE "routines"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginRoutines"
   ENTRY_OBJECT_CLASS_NAME "CorePluginRoutines"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_ukernel_UT_mocks
      dia_coreplugin_engine
      dia_coreplugin_security
      dia_coreplugin_engine_UT_mocks
      dia_coreplugin_routines
      dia_coreplugin_routines_UT_mocks
      dia_coreplugin_props_UT_mocks
)
