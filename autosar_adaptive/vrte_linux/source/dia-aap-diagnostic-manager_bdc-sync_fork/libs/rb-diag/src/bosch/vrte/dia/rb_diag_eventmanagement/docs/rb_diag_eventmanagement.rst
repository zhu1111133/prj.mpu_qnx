..
    Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
    ============== -- H1
    -------------- -- H2
    ~~~~~~~~~~~~~~ -- H3
    ^^^^^^^^^^^^^^ -- H4


rb_diag_eventmanagement
=======================

.. sw_comp:: rb_diag_eventmanagement
    :id: SC_rb_diag_eventmanagement
    :status: accepted

    This component provides the :cpp:any:`ara::diag` interfaces for event management to the application and handles the communication to the rb-dm for these

    .. uml:: interfaces_rb_diag_eventmanagement.plantuml

Design Decisions
----------------

.. des_dec:: CMonitor shall act as AUTOSAR independent API
    :id: DD_rb_diag_eventmanagement_01
    :status: accepted
    :relates_to: SC_rb_diag_eventmanagement

    In order to make the library reusable in non-AUTOSAR environments, the CMonitor class is designed to be independent from the AUTOSAR APIs.

.. des_dec:: CMonitor implementations shall be chained
    :id: DD_rb_diag_eventmanagement_02
    :status: accepted
    :relates_to: SC_rb_diag_eventmanagement

    CMonitor provides an interface class that can be composed. So if we add subclasses that support debouncing they shall use the CMonitorInternalDebouncing to make the actual reporting to the daemon.

.. des_dec:: IRbDiagMonitorSkeleton decouples IPC mechanism
    :id: DD_rb_diag_eventmanagement_03
    :status: accepted
    :relates_to: SC_rb_diag_eventmanagement

    The IRbDiagMonitorSkeleton interface (and its sibling IRbDiagMonitorSkeletonCallback) is used to decouple the CMonitorInternalDebouncing from the actually used IPC mechanism.

.. des_dec:: CRbDiagEvent ara::com interface shall be used between instances of the diag application library
    :id: DD_rb_diag_eventmanagement_04
    :status: accepted
    :relates_to: SC_rb_diag_eventmanagement

    The CRbDiagEvent ara::com interface is supposed to be used directly between instances of the diag application library (rb-dm does not need to be involved).
    So the diag application library instance either interacts with itself (same process), if the event is provided by the same application/process.
    Or the interaction is with the application library instance of a different application/process providing the event.

.. des_dec:: CRbDiagCondition ara::com interface shall be used between instances of the diag application library
    :id: DD_rb_diag_eventmanagement_05
    :status: accepted
    :relates_to: SC_rb_diag_eventmanagement

    The CRbDiagCondition ara::com interface is supposed to be used directly between instances of the diag application library (DM daemon is not involved).
    So the diag application library instance either interacts with itself (same process), if the condition is provided and consumed by the same application/process.
    Or the interaction is with the application library instance of a different application/process, one providing the condition and the other one consuming it.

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

CAraComProxyFactory Helper Template Class Detailed Design
---------------------------------------------------------

.. toctree::
    :maxdepth: 1

    CAraComProxyFactoryStatic
    CAraComProxyFactoryDynamic

ara::diag::Condition Detailed Design
------------------------------------

.. toctree::
    :maxdepth: 1

    ConditionStatic
    ConditionDynamic