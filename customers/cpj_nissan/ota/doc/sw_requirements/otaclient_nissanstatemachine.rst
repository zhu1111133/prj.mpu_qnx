.. _ota_otaclient_nissanstatemachine:

NissanStateMachine Software Requirements
=========================================

The following chapter describes all requirements for `NissanStateMachine`.

.. req-sw:: Functionality of NissanStateMachine - vehicle condition monitoring
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_NISSANSTATEMACHINE_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: System testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall provide cyclic vehicle condition monitoring during the FOTA update process.

   A dedicated monitor thread checks vehicle condition (speed, state) every 1 second via
   ``FunctionManager`` and MCU query. The result is cached in an atomic variable
   (``m_vehicleConditionMet``) so that the event handler thread can read it without deadlock.

   **Monitored States and Behaviour**

   The monitor thread is active in the following states:

      - ``kVehicleConditionCheckInProgress``: If condition met, fires ``kVehicleConditionMet`` to transition to ``kReadyForActivation``.
      - ``kReadyForActivation``: If condition degrades, fires ``kVehicleConditionNotMet`` to transition back to ``kVehicleConditionCheckInProgress``.
      - ``kSwitchInProgress``, ``kRebootInProgress``, ``kComponentVersionCheckInProgress``: If condition fails, fires ``kVehicleConditionNotMet`` to transition to ``kUpdateErrorDetected`` (irreversible error).

   **Thread Safety**

      - ``m_monitorGeneration`` (atomic counter): Incremented each time a new monitor thread is spawned.
        Old threads check this before clearing ``m_vehicleMonitorRunning`` to avoid killing newer threads.
      - ``m_vehicleConditionMet`` (atomic bool): Updated by monitor thread, read by event handler guards
        via ``checkVehicleConditionCached()``. This prevents deadlock because the event handler thread
        does not need to send a synchronous request.

   **Component Overview**

   .. code-block:: text

      @startuml FOTA_VehicleConditionMonitor_Overview
      !pragma layout smetana
      top to bottom direction
      left to right direction

      title Vehicle Condition Monitor - Component Overview

      package Exe_OTAClient #AAFFAA {
          class NissanStateMachine #Yellow {
              -m_vehicleMonitorRunning : bool
              -m_monitorGeneration : atomic<int>
              -m_vehicleConditionMet : atomic<bool>
              +startVehicleConditionMonitor()
              -vehicleConditionMonitorThread()
              -checkVehicleCondition() : bool
              -checkVehicleConditionCached() : bool
          }

          class FunctionManager {
              +conditionCheck()
          }

          class VehicleReq {
              +queryMcuVehicleData()
          }

          class DiagProvider #Yellow {
              +diagkNissanGetStateCallback()
          }

          NissanStateMachine -->  FunctionManager : DiagGetVehicleStatusReq
          FunctionManager -->  VehicleReq : query MCU
          NissanStateMachine -->  DiagProvider : GetNissanStateRes
      }

      note bottom of NissanStateMachine
        Two threads access vehicle condition:
        1. Monitor thread: checkVehicleCondition() sync blocking
        2. Event handler: checkVehicleConditionCached() non-blocking
        This avoids deadlock on the event loop.
      end note

      @enduml

   Use local PlantUML to view the diagram.
   ``system/ota_app/doc/FOTA_VehicleConditionMonitor_Diagram.puml``

   **Implementation References**

      - ``NissanStateMachine::startVehicleConditionMonitor()`` in ``NissanStateManager/src/nissanstatemanager.cpp``
      - ``NissanStateMachine::vehicleConditionMonitorThread()`` in ``NissanStateManager/src/nissanstatemanager.cpp``
      - ``NissanStateMachine::checkVehicleCondition()`` in ``NissanStateManager/src/nissanstatemanager.cpp``
      - ``NissanStateMachine::checkVehicleConditionCached()`` in ``NissanStateManager/src/nissanstatemanager.cpp``

