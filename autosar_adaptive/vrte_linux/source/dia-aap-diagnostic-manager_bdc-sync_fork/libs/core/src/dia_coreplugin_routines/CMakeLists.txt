# \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
project (dia_coreplugin_routines VERSION 0.1.0)

set (
   SOURCE_H
   VersionInfo_Libdia_coreplugin_routines.h
   dia_CorePluginRoutines.h
   dia_IRoutineControl.h
   dia_IRoutineControlListener.h
   dia_Routine.h
   dia_RoutineCtrl.h
   dia_RoutineCtrlManager.h
   dia_RoutineCtrlManagerFSM.h
   # ../dia_RoutineCtrlManagerFSM.fsm
   dia_RoutineCtrlTimer.h
   dia_RoutineCtrlTimerClient.h
   dia_RoutineLong.h
   dia_routines.h
   dia_RoutineSimple.h
   dia_RoutineCtrlGenericCalculateConfigFingerprint.h
   dia_RoutineCtrlExecuteShellCommand.h
   dia_RoutineCtrlExecuteSystemCommand.h
   dia_ServiceHandlerGenericRoutineCtrl.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_routines.cpp
   dia_CorePluginRoutines.cpp
   dia_Routine.cpp
   dia_RoutineCtrlManager.cpp
   dia_RoutineCtrlManagerFSM.cpp
   dia_RoutineCtrlTimer.cpp
   dia_RoutineLong.cpp
   dia_RoutineCtrlGenericCalculateConfigFingerprint.cpp
   dia_RoutineCtrlExecuteShellCommand.cpp
   dia_RoutineCtrlExecuteSystemCommand.cpp
   dia_ServiceHandlerGenericRoutineCtrl.cpp
)

#generate_fsm_code (
#   FSM_FILES
#   dia_RoutineCtrlManagerFSM.fsm
#   TOOL_ARGUMENTS
#   --protected_interface
#   --use_factory_method
#)

dia_declare_plugin_target (
   NAMESPACE "routines" 
   ENTRY_CLASS_FILE_NAME "dia_CorePluginRoutines" 
   ENTRY_OBJECT_CLASS_NAME "CorePluginRoutines"
   DEPENDENCIES ""
)

target_link_libraries (
   ${PROJECT_NAME} PRIVATE dia_coreplugin_security dia_coreplugin_engine dia_coreplugin_props
)

if (BUILD_TESTING)
   add_subdirectory (utests)
endif ()
