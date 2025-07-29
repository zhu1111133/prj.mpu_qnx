..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrteplugin_rbdiag_eventmanagement
=====================================

.. sw_comp:: dia_vrteplugin_rbdiag_eventmanagement
   :id: SC_dia_vrteplugin_rbdiag_eventmanagement
   :status: accepted


   The component dia_vrteplugin_rbdiag_eventmanagement supoorts following functions.

   *  Monitor
   *  Event
   *  OperationCycle
   *  DTCInformation


   About Monitor and Event
   ^^^^^^^^^^^^^^^^^^^^^^^

   The component dia_vrteplugin_rbdiag_eventmanagement manages all monitors existing in the different applications.
   In the applications the eventmanagement component of the rb-diag lib is used to create monitors.

   The dia_vrteplugin_rbdiag_eventmanagement component of rb-dm can access all monitors via the ara::com CRbDiagMonitor
   interface of the rb-diag lib. At start up dia_vrteplugin_rbdiag_eventmanagement fetches configuration information about monitors
   and events and uses the ara::com CRbDiagMonitor service to collect and manage all monitors as CRbDiagMonitorWrapper proxy objects.

   To not miss any monitor, the dia_vrteplugin_rbdiag_eventmanagement needs to register to the ara::com CRbDiagMonitor service in a way,
   that monitors of late starting application are also collected.
   For each monitor an event call-back is registered for the ERbDiagMonitorAction events (failed and passed).

   The dia_vrteplugin_rbdiag_eventmanagement also registers to the core, to get notified about changes
   in the DEM event memory (IDemEventMemoryListener). Thus the two notifications onEventMemoryClear and onSetControlDTC
   can be handled properly.


   About OperationCycle
   ^^^^^^^^^^^^^^^^^^^^

   The component dia_vrteplugin_rbdiag_eventmanagement manages all OperationCycles existing in the different applications.
   In the applications the eventmanagement component of the rb-diag lib is used to create OperationCycles.

   The dia_vrteplugin_rbdiag_eventmanagement component of rb-dm provides all OperationCycles via the ara::com CRbDiagOperationCycle interface.
   At start up dia_vrteplugin_rbdiag_eventmanagement fetches configuration information about OperationCycles and offers each of them as a service instance.

   The dia_vrteplugin_rbdiag_eventmanagement also registers to the core, to get notified about changes state of OperationCycle (IDemOperationCycleListener).
   Thus the three notifications onOperationCycleStart, onOperationCycleEnd and onOperationStateChange can be handled properly.


   About DTCInformation
   ^^^^^^^^^^^^^^^^^^^^

   The component dia_vrteplugin_rbdiag_eventmanagement manages all DTCInformations existing in the different applications.
   In the applications the eventmanagement component of the rb-diag lib is used to create DTCInformations.

   The dia_vrteplugin_rbdiag_eventmanagement component of rb-dm provides all DTCInformations via the ara::com CRbDiagDTCInformation interface.
   At start up dia_vrteplugin_rbdiag_eventmanagement fetches configuration information about DTCInformations and offers each of them as a service instance.

   The dia_vrteplugin_rbdiag_eventmanagement also registers to the core, to get notified about changes status of DTC (IDemEventStatusListener).
   Thus the notification onSendChangedEventRecords can be handled properly.


   .. uml:: interfaces_dia_vrteplugin_rbdiag_eventmanagement.plantuml


Design Decisions
----------------

.. des_dec:: CRbDiagMonitorWrapper encapsulates IPC mechanism
   :id: DD_dia_vrteplugin_rbdiag_eventmanagement_01
   :status: accepted
   :relates_to: SC_dia_vrteplugin_rbdiag_eventmanagement

   CRbDiagMonitorWrapper encapsulates IPC mechanism and uses the CRbDiagMonitor ara::com interface to interact with all monitors of the applicaions.
   CRbDiagOperationCycleSkeleton encapsulates IPC mechanism and uses the CRbDiagOperationCycle ara::com interface to interact with application for OperationCycle restart.
   CRbDiagDTCInformationSkeleton encapsulates IPC mechanism and uses the CRbDiagDTCInformation ara::com interface to interact with application for DTC status.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.


Detailed Design dia_vrteplugin_rbdiag_eventmanagement
-----------------------------------------------------

.. toctree::
   :maxdepth: 1

   dia_vrteplugin_rbdiag_eventmanagement_static
   dia_vrteplugin_rbdiag_eventmanagement_dynamic
