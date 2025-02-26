..
   (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

Application Usage
~~~~~~~~~~~~~~~~~

This section covers how to create diagnostic applications and integrate it to xAAP Diagnostic Management.

.. _diag:data_access:

Data Access
^^^^^^^^^^^

Diagnostic Management supports data access through handlers defined in
the Adaptive Application that are called in response to UDS ReadDataByIdentifier (SID 0x22)
and WriteDataByIdentifier (SID 0x2E) requests.

Access to the Data Identifier is provided by an application through an
instance of the GenericDataIdentifier or Typed DataIdentifier class. The created object is associated with the
relevant port prototype during construction through an InstanceSpecifier passed to the
constructor. The port prototype must be categorized by an ara::diag DiagnosticDataIdentifierGenericInterface or DiagnosticDataIdentifierInterface interface.

The GenericDataIdentifier class contains pure-virtual methods Read and Write that must be implemented to
provide the required data access. Thus, the application creates a
derived class using the GenericDataIdentifier class as the base-class and then provides the
implementation for Read and Write in the derived class.

.. code-block::

   class MyDID : public ara::diag::GenericDataIdentifier

The instance of the derived class is the handler for the data identifier
and is invoked by Diagnostic Management in response to requests.

A mapping DiagnosticDataPortMapping must be created to map the
port prototype categorized by the DiagnosticDataIdentifierGenericInterface or DiagnosticDataIdentifierInterface (see
Table :ref:`tbl:dext_elements_ar2111`).,

A worked example of how to configure and integrate is included
in :ref:`sect:diag_adaptiveeditor_integration` and :ref:`sect:diag_app_handler`.

.. _sect:diag_monitor:

Monitoring
^^^^^^^^^^

Diagnostic Management supports the reporting of Diagnostic events by an
Adaptive Application. An application reporting an event in this way is a
*monitoring* application. The monitoring application identifies specific
faults (e.g. faulty sensor, short-circuit, ) and reports the fault using an event.
A Diagnostic event are system-wide unique and thus the monitoring for an event can
only be performed by a single application.

For an application (SWC) we need to configure the required ports for each interface in HADL.

.. code-block::

   require <monitor_port_name> for DiagnosticMonitorInterface

The HADL file could look like this

.. code-block::

   package RB.VRTE {
	component DiagEventTestApp {
		require detectSensorFailure for DiagnosticMonitorInterface
	}
    interface<DiagnosticMonitorInterface> DiagnosticMonitorInterface {}
   }


An Adaptive Application gains access to an event to be used for monitoring
through a port prototype categorized by a **DiagnosticMonitorInterface** that has a **Diagnostic
Mapping**.

A monitoring Adaptive Application is generally independent from
Diagnostic Management and responsible for reporting the event state to
Diagnostic Management. However, it is possible for Diagnostic Management
to use the initMonitor call-back established when the monitor class is constructed to
control the monitoring Adaptive Application, for example, to pause
monitoring.

.. code-block::

   // Define callback (invoked by Diagnostic Mgmt)
   auto cbk = [&](ara::diag::InitMonitorReason ima ) ...

   // Define port prototype (for diagnostic event)
   ara::core::InstanceSpecifier specifier( "RbDiagEventsTestApp/RootSwComponentPrototype_DiagEventsTestApp/Monitor_112233" );

   // define the callback to the function to get the fault detection counter, where MonitorApp::myGetFdc function is implemented by the app
   auto cbk1 = std::bind( &MonitorApp::myGetFdc, this );

   // Create instance of monitor for event reporting of type ara::diag::Monitor
   m_Obj_Monitor_ptr=std::make_shared<ara::diag::Monitor>(specifier, cbk, cbk1);

A Diagnostic event is reported by the monitoring application using the ReportMonitorAction API.
This takes a single MonitorAction parameter that is the event status to be reported.

.. code-block::

   m_Obj_Monitor_ptr->ReportMonitorAction(MonitorAction::kFailed);

.. note::
   Before using the ReportMonitorAction the following sequence is necessary (in case of not cyclically reporting):

   1. OperationCycle restart (ara::diag::OperationCycle::RestartOperationCycle())
   2. Diagnostic Management calls ara::diag::Monitor::initMonitor() with ara::diag::InitMonitorReason set to kRestart
   3. Application can now use ara::diag::Monitor::ReportMonitorAction API

A monitoring application that performs its own debouncing of events
reports **qualified** status (kPassed or kFailed ) as the event is only reported after
the application’s own debouncing threshold has been reached. In
contrast, a monitoring application that uses Diagnostic Management
internal debouncing reports **unqualified** status (kPrepassed or kPrefailed ) as these
reports might just be one-off failures that do not persist. An
unqualified status report can become qualified when the Diagnostic
Management debouncing threshold is exceeded. Diagnostic Management
supports two forms of debouncing:

.. code-block::

   Time based : An unqualified report starts a Diagnostic Management timer and the
   result becomes qualified when the timer expires. Subsequent
   contradictory unqualified reports made before the time expires simply
   reset the Diagnostic Management timer.

   Counter based : Diagnostic Management counts unqualified reports which will become
   qualified after a certain threshold number of identical reports.
   Subsequent contradictory unqualified reports received before the
   threshold is reached reset the counter.

Diagnostic Management debouncing is enabled through a **DiagnosticEventToDebounceAlgorithmMapping** element that
references the Diagnostic Event and the required debounce algorithm
properties. If no such mapping exists for an Event then Diagnostic
Management does not apply any debounce algorithm. It is an error for a
monitoring application to pass an unqualified status, kPrepassed or kPrefailed, when no
debounce algorithm is defined for an Event or in case monitor-internal debouncing is configured.

.. note::

   Time based debouncing is not supported in this release.

.. _sect:diag_enable_conditions:

Enable Conditions
^^^^^^^^^^^^^^^^^

Diagnostic Management supports the use of **enable conditions** in situations where the processing of an event is not desired.

Adaptive applications can use the Condition C++ API to indicate that the DM shall ignore a certain call of ara::diag::Monitor::ReportMonitorAction
in required situations. The enable conditions are handled inside the monitoring application, each of these applications might have mapped a
different list of conditions called EnableConditions group.
The event processing is ignored by the monitoring application based on the state of its entire group of Enable Conditions.
That is, a reported event is processed only when all enable conditions within the group are fulfilled.

Enable Conditions are controlled via the function ara::diag::Condition::SetCondition.
The current corresponding status, either ``kConditionFalse`` or ``kConditionTrue`` can be retrieved via ara::diag::Condition::GetCondition.

An Adaptive Application that wants to use the DiagnosticConditionInterface diagnostic interface needs to configure the required ports
for each interface in HADL and a DiagnosticEnableConditionPortMapping in DEXT editor (see how to configure in the VRTE Adaptive Studio documentation,
chapter *4.3.5. DiagnosticEnableConditionPortMappingPage*).

The HADL file could look like this:

.. code-block::

   package RB.VRTE {
      interface<DiagnosticConditionInterface> DiagnosticConditionInterface

      component DiagEventTestApp {
         require lowVoltage_condition for DiagnosticConditionInterface
      }
   }

.. _sect:diag_operation_cycles:

Operation Cycles
^^^^^^^^^^^^^^^^

Diagnostic Management supports **operation cycles** according to ISO
14229-1:2013[1]. An operation cycle defines event monitoring cycle.
An ECU can have multiple operation cycles; typical
cycles include ignition on/off, power up/down,etc.

An Adaptive application can trigger the restart of an operation cycle using ara::diag::OperationCycle::RestartOperationCycle API.
A Diagnostic event is reported (and hence DTC storage occur) without getting ignored due to linked operation cycle, as operation cycles are always active.

An Adaptive Application that wants to use the DiagnosticOperationCycle diagnostic interface needs to configure the required ports for each interface in HADL and a DiagnosticOperationCyclePortMapping.

The HADL file could look like this

.. code-block::

   package RB.VRTE {
	   interface<DiagnosticOperationCycleInterface> DiagnosticOperationCycleInterface

	   component DiagEventTestApp {
		   require operationCycle for DiagnosticOperationCycleInterface
	   }
   }

DiagnosticOperationCyclePortMapping can be configured by DEXT Editor.
How to configure, see `VRTE Adaptive Studio 4.3.4. DiagnosticOperationCyclePortMappingPage <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-dext-operation.html>`_ .

.. _sect:diag_dtc_information:

DTC Information
^^^^^^^^^^^^^^^

Diagnostic Management provides an interface to perform DTC operations.
Adaptive Applications can be notified about DTC status change and get current DTC status using the DTCInformation C++ API.

.. note::
   The application can also use the function ara::diag::DTCInformation::clear() to clear all DTCs (DTCGroup = GroupOfAllDTCs) from the fault memory.

An Adaptive Application that wants to use the DiagnosticDTCInformation diagnostic interface needs to configure the required ports for each interface in HADL and a DiagnosticMemoryDestinationPortMapping.

The HADL file could look like this

.. code-block::

   package RB.VRTE {
	   interface<DiagnosticDTCInformationInterface> DiagnosticDTCInformationInterface

	   component DiagEventTestApp {
		   require DTCInformation_Primary for DiagnosticDTCInformationInterface
	   }
   }

DiagnosticMemoryDestinationPortMapping can be configured by DEXT Editor.
How to configure, see `VRTE Adaptive Studio 4.3.3. DiagnosticMemoryDestinationPortMappingPage <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-dext-memory.html>`_ .

Aging
^^^^^

Aging means that a DTC is cleared from the event memory after a certain amount of operation cycles with passed tests had been observed.
Diagnostic Management supports Aging for DTCs if a DiagnosticAging configuration exists for that DTC.

Below table shows the attributes which are configured in DEXT for aging handling

.. table:: parameters for aging handling

  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | Parameter                                 | Possible values                | Description                                                                                                      |
  +===========================================+================================+==================================================================================================================+
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingRequiresTestedCycle                  | true, false                    | In case of true, the aging cycle must have been tested to change the counter                                     |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingCycle                                | e.g. POWER, DEM_IGNITION       | Only if the parameterized cycle fits to the current cycle, the aging counter is changed and aging is performed   |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | AgingThreshold                            | e.g. 3                         | This means that after 3 passed operation cycles, an event memory entry is cleared                                |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+
  | StatusBitHandlingTestFailedSinceLastClear | statusBitNormal,               | The :code:`TestFailedSinceLastClear` status bit will only be set to false,                                       |
  |                                           |                                |                                                                                                                  |
  |                                           | statusBitAgingAndDisplacement  | if :code:`statusBitAgingAndDisplacement` is set. The confirmed bit will always be set to false.                  |
  |                                           |                                |                                                                                                                  |
  +-------------------------------------------+--------------------------------+------------------------------------------------------------------------------------------------------------------+

An aging counter is implemented for each event memory entry. This counter is only processed when the referred
:code:`AgingCycle` is qualified as passed or non-failed dependent on the configured parameter :code:`AgingRequiresTestedCycle`:

* If AgingRequiresTestedCycle is true: the aging counter is only changed if the aging cycle has been tested

* If AgingRequiresTestedCycle is false: the aging counter is changed for every aging cycle

If the aging counter reaches :code:`AgingThreshold`, then the snapshot data and extended data of that DTC
is deleted from the event memory and some DTC status bits are cleared:

* Bit 'confirmedDTC': cleared from 1 to 0

* Bit 'testFailedSinceLastClear': cleared from 1 to 0 if :code:`StatusBitHandlingTestFailedSinceLastClear` is set as :code:`statusBitAgingAndDisplacement`; otherwise, kept unchanged

Data Transfer
^^^^^^^^^^^^^

UDS services ``RequestUpload`` (SID 0x35) and ``RequestDownload`` (SID 0x34)
provides data transfer capabilities between diagnostic client and
server.

.. note::
   Upload/download Support currently out of scope
   UDS data transfer services are supported using a
   ``GenericUDSService`` diagnostic interface. The current
   implementation does not support ``DiagnosticUploadInterface`` or
   ``DiagnosticDownloadInterface``. The diagnostic interfaces are
   documented here for completion.

.. note::
   DiagnosticManager delegates service specific request validations to the client application for these services.
   Any other request validations other than the ones under [ISO 14229-1:2020] 8.7 (Server response implementation rules) are
   to be performed by the client application.

The diagnostic application is considered to be the data source and
therefore UploadService initiates a data transfer from the application to the
diagnostic client. The DownloadService operates in the other direction and initiates a
transfer from diagnostic client to the application.

.. figure:: images/ara_diag_upload.png
   :alt: Diagnostic Upload
   :name: ara_diag_upload

Diagnostic Upload

(Figure :ref:`ara_diag_upload <ara_diag_upload>`) illustrates an
Adaptive Application interacting with the Diagnostics library for data
transfer. Access to the data transfer is provided to the application
through an instance of either the UploadService or DownloadService class. The created object is the
upload handler for the upload/download and must be associated with the
relevant port prototype during construction through the InstanceSpecifier passed to the
constructor. The port prototype must be categorized by either an ara::diag DiagnosticUploadInterface
or DiagnosticDownloadInterface interface.

.. code-block::

   class UploadApp : public ara::diag::UploadService

The UploadService and DownloadService classes cannot be instantiated directly as they contain
pure-virtual methods, to request a data transfer or to pass transferred
data. The sub-class must provide an implementation of these methods
before it can be instantiated.

.. _sect:diag_routine_control:

Routine Control
^^^^^^^^^^^^^^^

The UDS Service RoutineControl (SID 0x31) enables a diagnostic client requests to Start and Stop a routine
in the server(s) and then to requests the routine results. Typical usage
of UDS Service RoutineControl comprise relatively complex control sequences such as
initiating self-test functions, clearing or erasing non-volatile memory,
overriding normal diagnostic server functionality,etc.

The service supports sub-functions that correspond to the methods Start, Stop and RequestResults
methods in the ``DiagnosticGenericRoutine`` or ``DiagnosticRoutineInterface`` diagnostic interface. These
methods are addressed to a particular pre-defined routine in the
diagnostic server and therefore take as a parameter a **Routine
Identifier** (RID) taken from the UDS request message.

The GenericRoutine class contains pure-virtual methods that must be implemented to
provide the required routine control. Thus, in a similar manner to the
use of GenericDataIdentifier class above the application creates a derived class using the
GenericRoutine class as the base-class and then provides the implementation for the
pure virtual methods in the derived class.

.. code-block::

   class MyRoutine : public ara::diag::GenericRoutine

A ``DiagnosticGenericUdsPortMapping`` mapping must be created to connect the
Diagnostic Port Prototype categorized by the ``DiagnosticGenericRoutine`` interface (see
Table :ref:`tbl:dext_elements_ar2111`).

.. _sect:diag_service_validation:

Handling of DiagnosticSessionChange
===================================
In case of diagnostic session change, asynchronous routines (means subfunction "stop" is configured) which
are currently active will be stopped automatically if one of the following conditions is fulfilled:

* Transition to default session (independent from which session)

* Transition to non-default session (independent from which session) AND (If the routine is not supported in the non-default session OR security access permission is configured)

.. note::
   The stop function is called with all IN parameters set to 0x00.

.. note::
   In these cases of session transitions no UDS responses are sent to the tester.



Service Validation (Manufacturer and Supplier Permission Checks and Confirmation)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Diagnostic Management provides ServiceValidation C++ API for checking manufacturer and supplier permission.

The diag::ServiceValidation::Validate function will be called according to ISO 14229-1:2013[1] Figure 5 General server response behavior.
If the check fails, the request immediately is rejected with a NRC returned by the implemented method or is discarded without further response if diag::ServiceValidation::Validate returns kNoProcessingNoResponse.

The diag::ServiceValidation::Confirmation function will be called when a diagnostic request has been finished.

To enable Manufacturer and/or Supplier permission checks, the provide ports for each interface in HADL and a DiagnosticServiceValidationMapping should be configured.

The HADL file could look like this

.. code-block::

   package RB.VRTE {
	   interface<DiagnosticServiceValidationInterface> DiagnosticServiceValidationInterface

	   component ServiceValidationAppl {
		   provide validation for DiagnosticServiceValidationInterface
	   }
   }

DiagnosticServiceValidationMapping can be configured by DEXT Editor.
How to configure, see `VRTE Adaptive Studio 4.3.9. DiagnosticServiceValidationMappingPage <../../../../VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-dext-servicevalidation.html>`_ .

The ServiceValidation class provides the virtual methods.
The class that derives from it has to provide implementation for those methods accordingly as shown below. If it is not provided, the default implementation which always returns positive response is used.

.. code-block::

   class MyServiceValidation : public ara::diag::ServiceValidation

For the validation process a user defined timeout value can be configured in our ``json`` file. In the example below we set the timeout value to 1000ms, see entry ``MaxTimeValidationAndConfirmation``.

.. code-block:: json

   "Engine": {
      "Thread": {
        "Priority": 20,
        "Scheduler": 2
      },
      "MaxTimeValidationAndConfirmation": 1000,
      "MaxTimeWaitConfAndQuit": 600
    }


Data Element Interface
^^^^^^^^^^^^^^^^^^^^^^

The GenericDataElement class is used to obtain a typed data element interface. This typed data element interface can be used
for two use cases, to read data identifier on a data element level and for the collection of extended data values.

The GenericDataElement class provides the pure virtual methods.
The class that derives from it has to provide implementation for those pure virtual methods accordingly as shown below.

.. code-block::

   class MyDataElement : public bosch::vrte::dia::GenericDataElement

In order to read the DataIdentifier on data element level, the ``DiagnosticDataPortMapping`` with the reference to ``diagnosticDataElement`` is required.
The ``DiagnosticDataElementInterface`` is a typed data element interface for single data element. It is used to access the content of an element of given DID.
The same will be configured via adaptive studio. ( see Table :ref:`tbl:dext_elements_ar2111` )

EcuReset
^^^^^^^^

The EcuReset service (SID 0x11) is used by the diagnostic client to reset the diagnostic server based on the reset type.
The service supports Hard, Soft and KeyOffOn reset using the ``DiagnosticEcuResetInterface``.

.. note::
   No support of EnableRapidPowerShutdown and DisableRapidPowerShutdown provided.
   Response after reset is not supported.
   After sending the positive response to the reset request and untill the reset executed successfully, no incoming requests are accepted.

Using the interface the ecureset request is processed with two step approach.
With the reception of EcuReset request,
RequestReset will be triggered and if the adaptive application accepts the request then a positive response will be sent before the reset.
The ExecuteReset will be triggered as soon as the confirmation for the positive response is obtained.

The EcuResetRequest class provides pure virtual methods. The application therefore must derive from this class and provide the implementation
of these pure virtual functions accordingly.

.. code-block::

   class MyEcuReset : public ara::diag::EcuResetRequest

In Adaptive Studio, one has to configure the SWC with Port Prototype categorized by DiagnosticEcuResetInterface if using the ``DiagnosticEcuResetInterface`` interface.
And in this case ``DiagnosticServiceGenericMapping`` shall be used to establish the connection between the application software component and the diagnostic manager.
( see Table :ref:`tbl:dext_elements_ar2111`)

Communication Control
^^^^^^^^^^^^^^^^^^^^^

UDS service ``CommunicationControl`` (SID 0x28) provides the capability to switch on/off the transmission and/or the
reception of certain messages of (a) server(s) (e.g. application communication messages).

.. note::
   UDS CommunicationControl service is supported using a ``GenericUDSService`` diagnostic interface.

.. note::
   The DiagnosticManager delegates service specific request validation to the client application for ``CommunicationControl`` (SID 0x28);
   Any other request validations other than the ones under [ISO 14229-1:2020] 8.7 (Server response implementation rules) are
   to be performed by the client application.

.. _sect:generation_of_typed_interfaces:

Generation of typed interfaces
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

For the generation of the C++ files for the supported typed interfaces (data identifier, routine or data element) the user can either generate it via the Adaptive Studio GUI, the vrte_fs CLI or use the provided CMake function (recommended).
The CMake function add_vrte_diagapi_library() is available in the VrteDiaTypedApi component of the dia-diagnostic-manager CMake package.
To include it in your CMake project, find the dia-diagnostic-manager CMake package including the VrteDiaTypedApi component:

.. code-block:: cmake

   find_package(dia-diagnostic-manager CONFIG REQUIRED COMPONENTS VrteDiaTypedApi)

Each call of the function add_vrte_diagapi_library() adds a target for typed interfaces to your project.
The target already defines the necessary dependencies and when the target is built, it will generate the code.

The function signature:

.. code-block:: cmake

   add_vrte_diagapi_library(<target_name> [VERBOSE]
      TYPED_IFS <typed_interface_name>...
      ARXMLS <arxml_file>...
      [GEN_SRC <gen-src_dir>]
   )

:target_name: The library target name which has to be linked to the application using CMake command target_link_libraries().
:TYPED_IFS: A list of typed interfaces which should be added to the generated library. Format for a single typed interface name: <namespace>/<lowercase_typed_interface_name>.
:ARXMLS: A list of arxml files which contain the typed interface descriptions.
:VERBOSE: Prints additional status messages (for debugging the build process).
:GEN_SRC: Directory where the generated source code shall be stored. If a relative path is given it will be interpreted relative to `CMAKE_CURRENT_BINARY_DIR`. Defaults to `CMAKE_CURRENT_BINARY_DIR`, if not specified.

Example:

.. code-block:: cmake

   add_vrte_diagapi_library(mysensor-app_diagapi
      TYPED_IFS
         bosch/vrte/dia/test/dataidentifier_mysensor
      ARXMLS
         arxml/mysensor-app.arxml
   )
   target_link_libraries(mysensor-app PRIVATE mysensor-app_diagapi)

.. note::
   If the wrong parameter for TYPED_IFS is given then the compilation error will be a mismatch between the name of the generated file and the interface name.
.. note::
   If the wrong arxml name is given the then build error `no rule to make target: <path to wrong arxml file>` will be generated.
.. note::
   If the library is not linked to the application then the application source files which include the generated headers will not find them at compilation time.

.. _sect:asilb_readiness_lib:

ASIL-B readiness for ara::diag lib
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In the context of ISO26262-1:2018, the concept "freedom from interference" means preventing failures in one system component from causing failures in another, thereby ensuring safety.
Violations occur when a non-safety critical component (QM rated) interferes with a safety-critical component (ASIL rated), for example by overwriting important data or consuming too much runtime.
To maintain safety, only the following APIs of the ara::diag lib are safe to be used by an application running in a safety-critical context:

.. code-block:: c++

   class Event
   {
   public:
      ara::core::Result<std::uint32_t> GetDTCNumber( DTCFormatType dtcFormat ) const;
      ara::core::Result<void> SetEventStatusChangedNotifier( std::function<void (EventStatusByte)> notifier ) const;
   }

.. note::
   In the context of event status, a safety-relevant application can utilize the notifier SetEventStatusChangedNotifier() to receive updates whenever the status changes. This part of the code is completely safe.
   However, it's important that the application calls the SetEventStatusChangedNotifier function during startup, before entering the safe execution phase.
   This is because SetEventStatusChangedNotifier sets up a state that allocates memory, and this setup needs to be completed before the application enters its safe execution phase.

.. code-block:: c++

   class Monitor
   {
   public:
      void ReportMonitorAction( MonitorAction action ) const;
   }

Configuration of ara::com connection thread pool size for safety relevant applications
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

In safety-relevant applications the allocation of ara::com threads should happen at start-up (before reporting kRunning to Execution Management).
The size of the thread pool for ara::com is configured as SDG "connectionThreadpoolSize" in the process definition.

A safety-relevant application using ara::diag interfaces should allocate:

  * 1 thread for communication with diagnostic manager
  * 1 thread for every application process which provides the EnableConditions for the events reported by the safety-relevant application.
  * 1 thread for every application process which requires event status information of the events reported by the safety-relevant application.
  * 1 thread for every application process that reports event information from which the safety-relevant application consumes the event status information

If an application process is used for multiple of these use cases then it only needs to be counted once.

.. note::
   If the safety-relevant application requires the event status information of the events reported by itself, 1 thread should still be allocated.
   Similarly, if the safety-relevant application provides the EnableConditions for the events reported by itself, 1 thread should still be allocated.

.. _sect:vin_handling:

VIN handling
^^^^^^^^^^^^

VIN (Vehicle Identification Number) is a 17-byte length ASCII string.
It is sent by diagnostic server to DoIP clients through vehicle announcement or vehicle identification messages according to ISO 13400-2.
VIN can be configured for DiagnosticManager to retrieve from DID in DEXT or to get value from SDG DoIpInstantiation.vin.

If there's one DID with ``DiagnosticDataIdentifier.representsVin`` set to TRUE in DEXT configuration, DM shall retrieve the VIN by reading the data from this DID and maintain it as dynamic VIN.

If there's a 17-byte "VIN" element configured in SDG DoIpInstantiation.vin, DM shall get this value as static VIN.

.. note::
   Dynamic VIN has higher priority against static VIN, i.e. DM shall use dynamic VIN in case they are both configured from DID in DEXT and in SDG DoIpInstantiation.vin.
   On the other hand, if VIN is configured neither from DID in DEXT nor in SDG DoIpInstantiation.vin, then the default value with 17-byte "0"s will be used as VIN for DM.