..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


rb_diag_eventmanagement
=======================

.. sw_comp:: rb_diag_eventmanagement
   :id: SC_rb_diag_eventmanagement
   :status: accepted

   Description
   """""""""""

   This component provides the :cpp:any:`ara::diag` interfaces for event management to the application and handles the communication to the rb-dm for these.

   .. uml:: interfaces_rb_diag_eventmanagement.plantuml

   Provided Interfaces
   """""""""""""""""""

   - :linkdoxygen:`ara::diag::Monitor <classara_1_1diag_1_1Monitor.html>`
   - :linkdoxygen:`ara::diag::Event <classara_1_1diag_1_1Event.html>`
   - :linkdoxygen:`ara::diag::Condition <classara_1_1diag_1_1Condition.html>`
   - :linkdoxygen:`ara::diag::OperationCycle <classara_1_1diag_1_1OperationCycle.html>`
   - :linkdoxygen:`ara::diag::DTCInformation <classara_1_1diag_1_1DTCInformation.html>`
   - :linkdoxygen:`ara::diag::DiagErrorDomain <classara_1_1diag_1_1DiagErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagOfferErrorDomain <classara_1_1diag_1_1DiagOfferErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagReportingErrorDomain <classara_1_1diag_1_1DiagReportingErrorDomain.html>`

   Required Interfaces
   """""""""""""""""""

   - EXT: ara::core::String
   - EXT: ara::core::StringView
   - EXT: ara::core::Result
   - EXT: ara::core::Future
   - EXT: ara::core::Promise
   - EXT: ara::core::InstanceSpecifier
   - EXT: ara::com::InstanceIdentifier
   - EXT: bosch::vrte::exm::ExecutionClientExt
   - bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::CRbDiagMonitor (generated code used for IPC via ara::com)
   - bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::CRbDiagEvent (generated code used for IPC via ara::com)
   - bosch::vrte::dia::rb_diag_eventmanagement::ara_com::condition::CRbDiagCondition (generated code used for IPC via ara::com)
   - bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::CRbDiagOperationCycle (generated code used for IPC via ara::com)
   - bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::CRbDiagDTCInformation (generated code used for IPC via ara::com)
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_common::Logger <classbosch_1_1vrte_1_1dia_1_1rb__diag__common_1_1Logger.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_common::FlatCfgFactory <classbosch_1_1vrte_1_1dia_1_1rb__diag__common_1_1FlatCfgFactory.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory <classbosch_1_1vrte_1_1dia_1_1rb__diag__common_1_1ara__com_1_1CAraComProxyFactory.html>`

   Detailed Design
   """""""""""""""

   - :linkdoxygen:`ara::diag::Monitor <classara_1_1diag_1_1Monitor.html>`
   - :linkdoxygen:`ara::diag::Event <classara_1_1diag_1_1Event.html>`
   - :linkdoxygen:`ara::diag::Condition <classara_1_1diag_1_1Condition.html>`
   - :linkdoxygen:`ara::diag::OperationCycle <classara_1_1diag_1_1OperationCycle.html>`
   - :linkdoxygen:`ara::diag::DTCInformation <classara_1_1diag_1_1DTCInformation.html>`
   - :linkdoxygen:`ara::diag::DiagErrorDomain <classara_1_1diag_1_1DiagErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagOfferErrorDomain <classara_1_1diag_1_1DiagOfferErrorDomain.html>`
   - :linkdoxygen:`ara::diag::DiagReportingErrorDomain <classara_1_1diag_1_1DiagReportingErrorDomain.html>`
   - :linkdoxygen:`ara::diag::Condition::Impl <classara_1_1diag_1_1Condition_1_1Impl.html>`
   - :linkdoxygen:`ara::diag::internal::EventImpl <classara_1_1diag_1_1internal_1_1EventImpl.html>`
   - :linkdoxygen:`ara::diag::internal::OperationCycleImpl <classara_1_1diag_1_1internal_1_1OperationCycleImpl.html>`
   - :linkdoxygen:`ara::diag::internal::DTCInformationImpl <classara_1_1diag_1_1internal_1_1DTCInformationImpl.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::CMonitor <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1CMonitor.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::CMonitorInternalDebouncing <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1CMonitorInternalDebouncing.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::CMonitorCounterBasedDebouncing <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1CMonitorCounterBasedDebouncing.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeleton <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1IRbDiagMonitorSkeleton.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1IRbDiagMonitorSkeletonCallback.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::CEnableConditionsProxyManager <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1CEnableConditionsProxyManager.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagMonitorSkeleton <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1ara__com_1_1CAraComRbDiagMonitorSkeleton.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagConditionSkeleton <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1ara__com_1_1CAraComRbDiagConditionSkeleton.html>`
   - :linkdoxygen:`bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComRbDiagEnableConditionsProxy <classbosch_1_1vrte_1_1dia_1_1rb__diag__eventmanagement_1_1ara__com_1_1CAraComRbDiagEnableConditionsProxy.html>`

   Dynamic Behavior
   """"""""""""""""

   See :ref:`Detailed design section <sect:rb_diag_eventmanagement_detailed_design>` for a high level overview.

Design Decisions
----------------

.. des_dec:: CMonitor shall act as AUTOSAR independent API
   :id: DD_rb_diag_eventmanagement_01
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement

   In order to make the library reusable in non-AUTOSAR environments, the CMonitor class is designed to be independent from the AUTOSAR APIs.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: CMonitor implementations shall be chained
   :id: DD_rb_diag_eventmanagement_02
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement

   CMonitor provides an interface class that can be composed. So if we add subclasses that support debouncing they shall use the CMonitorInternalDebouncing to make the actual reporting to the daemon.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: IRbDiagMonitorSkeleton decouples IPC mechanism
   :id: DD_rb_diag_eventmanagement_03
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement

   The IRbDiagMonitorSkeleton interface (and its sibling IRbDiagMonitorSkeletonCallback) is used to decouple the CMonitorInternalDebouncing from the actually used IPC mechanism.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: CRbDiagEvent ara::com interface shall be used between instances of the diag application library
   :id: DD_rb_diag_eventmanagement_04
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement

   The CRbDiagEvent ara::com interface is supposed to be used directly between instances of the diag application library (rb-dm does not need to be involved).
   So the diag application library instance either interacts with itself (same process), if the event is provided by the same application/process.
   Or the interaction is with the application library instance of a different application/process providing the event.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: CRbDiagCondition ara::com interface shall be used between instances of the diag application library
   :id: DD_rb_diag_eventmanagement_05
   :status: accepted
   :relates_to: SC_rb_diag_eventmanagement

   The CRbDiagCondition ara::com interface is supposed to be used directly between instances of the diag application library (DM daemon is not involved).
   So the diag application library instance either interacts with itself (same process), if the condition is provided and consumed by the same application/process.
   Or the interaction is with the application library instance of a different application/process, one providing the condition and the other one consuming it.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. _sect:rb_diag_eventmanagement_detailed_design:

ara::diag::Monitor Detailed Design
----------------------------------

.. toctree::
   :maxdepth: 1

   MonitorStatic
   MonitorDynamic


ara::diag::Event Detailed Design
----------------------------------

.. toctree::
   :maxdepth: 1

   EventStatic
   EventDynamic


ara::diag::OperationCycle Detailed Design
-----------------------------------------

.. toctree::
   :maxdepth: 1

   OperationCycleStatic
   OperationCycleDynamic


ara::diag::DTCInformation Detailed Design
------------------------------------------

.. toctree::
   :maxdepth: 1

   DTCInformationStatic
   DTCInformationDynamic


ara::diag::Condition Detailed Design
------------------------------------

.. toctree::
   :maxdepth: 1

   ConditionStatic
   ConditionDynamic