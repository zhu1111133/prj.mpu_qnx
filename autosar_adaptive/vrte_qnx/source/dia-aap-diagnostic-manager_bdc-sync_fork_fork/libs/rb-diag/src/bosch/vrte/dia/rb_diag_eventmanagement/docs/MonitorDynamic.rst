..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

ara::diag::Monitor Dynamic View
===============================

Initialization
--------------
.. uml:: SEQ_MonitorInternalDebouncing_Initialization.plantuml

.. uml:: SEQ_MonitorCounterBasedDebouncing_Initialization.plantuml

ReportMonitorAction
-------------------
.. uml:: SEQ_MonitorInternalDebouncing_ReportMonitorAction.plantuml
.. uml:: SEQ_MonitorCounterBasedDebouncing_ReportMonitorAction.plantuml

ClearDTC
--------
.. uml:: SEQ_MonitorInternalDebouncing_ClearDTC.plantuml

ControlDTCSetting
-----------------
.. uml:: SEQ_Monitor_EnableConditions_ControlDTCSetting.plantuml

GetFaultDetectionCounter
------------------------
.. uml:: SEQ_MonitorCounterBasedDebouncing_getFaultDetectionCounter.plantuml
.. uml:: SEQ_Monitor_getMonitorFaultDetectionCounter.plantuml

InitMonitor
-----------
.. uml:: SEQ_MonitorCounterBasedDebouncing_InitMonitor.plantuml