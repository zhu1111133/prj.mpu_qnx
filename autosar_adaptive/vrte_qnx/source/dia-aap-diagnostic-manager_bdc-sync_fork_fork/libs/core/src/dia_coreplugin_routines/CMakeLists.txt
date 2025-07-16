# \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
# \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
   dia_RoutineCtrlTimer.h
   dia_RoutineCtrlTimerRepo.h
   dia_RoutineCtrlTimerClient.h
   dia_RoutineLong.h
   dia_routines.h
   dia_RoutineSimple.h
   dia_RoutineCtrlGenericCalculateConfigFingerprint.h
   dia_ServiceHandlerGenericRoutineCtrl.h
)

set (
   SOURCE_CPP
   VersionInfo_Libdia_coreplugin_routines.cpp
   dia_CorePluginRoutines.cpp
   dia_Routine.cpp
   dia_RoutineCtrlManager.cpp
   dia_RoutineCtrlTimer.cpp
   dia_RoutineCtrlTimerRepo.cpp
   dia_RoutineLong.cpp
   dia_RoutineCtrlGenericCalculateConfigFingerprint.cpp
   dia_ServiceHandlerGenericRoutineCtrl.cpp
)

set (
   SOURCE_FSM
   dia_RoutineCtrlManagerFSM.fsm "--trace_callbacks --optimize-coverage"
)

dia_declare_plugin_target (
   NAMESPACE "routines"
   ENTRY_CLASS_FILE_NAME "dia_CorePluginRoutines"
   ENTRY_OBJECT_CLASS_NAME "CorePluginRoutines"
   WARNING_AS_ERROR
)

target_link_libraries (
   ${PROJECT_NAME}
   PRIVATE
      dia_coreplugin_security
      dia_coreplugin_engine
      dia_coreplugin_props
)

add_subdirectory (utests)
