..
  @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Known Limitations
=================

Known Defects
-------------

Incomplete Functionalities
--------------------------

Functionalities and APIs that are partially implemented, or dependencies that are not yet fulfilled that limit the usage of a feature.

General Limitations
~~~~~~~~~~~~~~~~~~~

Limitation to one SoftwareCluster
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **ID**: Feature 947: [DIA] Multiple Software Cluster support
* **Status:** known
* **Detailed Description:** The diagnostic management can only load the configuration of one SoftwareCluster (:need:`SWS_DM_00420` not fulfilled).
* **Problem Context:** If multiple SoftwareClusters are configured, the configuration of the first one will be loaded.
* **Impact:** It is not possible to use diagnostics in more than one SoftwareCluster.
* **Possible Workarounds:** Integrate all software that need to interact with diagnostics in one SoftwareCluster.
* **Fix planned for:** not yet scheduled

Limitations in the Interfaces
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Diagnostic Conversation
^^^^^^^^^^^^^^^^^^^^^^^

ara:diag::Conversation::ResetToDefaultSession() not supported

- ID 926 [DIA][Diagnostic Service Management][Session Layer] Allow reset to default session by application (in case system conditions violates)
- Status: known
- Detailed Description: the interface function ara:diag::Conversation::ResetToDefaultSession() is not provided to application
- Problem Context: application is not allowed to reset an active diagnostic session to DefaultSession
- Impact: no serious impact seen, as an application typically not need to reset the diagnostic session
- Possible Workarounds: no
- Fix planned for: not yet scheduled

DTCInformation Interface
^^^^^^^^^^^^^^^^^^^^^^^^

Snapshot data not provided to application

- ID 11820 [DIA][DiagnosticEventManagement] SnapshotData: extension of diag:DTCInformation interface / SnapshotData change notification core
- Status: known
- Detailed Description: the DTCInformation interface provides Snapshot record information
- Problem Context: Due to current limitation, the Snapshot data information (SetSnapshotRecordUpdatedNotifier()) is not provided to application
- Impact: no serious impact seen, as an application typically not uses snapshot data
- Possible Workarounds: no
- Fix planned for: not yet scheduled

NumberOfStoredEntries not provided to application

- ID 930 [DIA][DiagnosticEventManagement] Event Memory: Provision of NumberOfStoredEntries to application
- Status: known
- Detailed Description: the DTCInformation interface provides the number of event memory entries (DTCs) (GetNumberOfStoredEntries(), SetNumberOfStoredEntriesNotifier()), which are currently stored in the event memory
- Problem Context: Due to the current limitation, the number of stored DTCs is not provided to application
- Impact: no serious impact seen, as an application typically not uses the information on stored DTCs
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Control DTCSetting re-enabling not possible for application

- ID 927 [DIA] Control DTC Setting: re-enable trigger by application
- Status: known
- Detailed Description: the DTCInformation interface provides notification about ControlDTCStatus changes and allows the application to re-enable the ControlDTC
- Problem Context: Due to the current limitation, the functions EnableControlDtc(), SetControlDtcStatusNotifier() and GetControlDTCStatus() are not provided
- Impact: no serious impact seen, as an application typically not controls the DTC setting
- Possible Workarounds: no
- Fix planned for: not yet scheduled

DTCInformation clear not returning kBusy for all usecases

- ID 12271 [DIA] Multiple clients: support parallel ClearDTC operation on different diagnostic event memories
- Status: known
- Detailed Description: kBusy is currently provided only when the application itself tries to clear the same event memory while a previous from application requested clear is in progress.
- Problem Context: the clear of different event memories is served sequentially and not in parallel. Therefore the server is currently queuing the requests instead of indicating if the request can be indeed accepted or not.
- Impact: the clear request is actually handled by the DM after the other pending requests complete, instead of being rejected with kBusy error.
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Typed Interface (Routine control and Data Identifier)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 35467 [DIA] Mind endiannes conversion and gaps for the typed interfaces (DataIdentifier / Routine)
- Status: known
- Detailed Description: UDS messages are processed with network endianess all over. Endianess information for values configured in DEXT are not taken into account.
  Serialization / De-serialization of parameters are done in the order given by the HADL file. Offset information for values configured in DEXT are not taken into account.
- Problem Context:  data properties like computation method / byte order (little-/big-endian conversion) are not considered
- Impact: computation / byte order conversation needs to be done within the application
- Possible Workarounds: no
- Fix planned for: Release 25-06

Monitor Interface
^^^^^^^^^^^^^^^^^

- ID 1000 [DIA][DiagnosticEventManagement] Diagnostic Event Debouncing: Timer based debouncing
- Status: known
- Detailed Description: time based debouncing is not supported
- Problem Context: debouncing is limited to monitor counter based debouncing or internal debouncing which has to be done by the application
- Impact: application needs to use monitor counter based debouncing or to do the debouncing by itself
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Event Interface
^^^^^^^^^^^^^^^
- ID 73478 [DIA] Finalization of safety memory allocation for GetFaultDetectionCounter / GetDebouncingStatus
- Status: known
- Detailed Description: GetFaultDetectionCounter and GetDebouncingStatus APIs are not available in safety-critical context.
- Problem Context: functionality of ara::core promise in safety-critical context is not yet available.
- Impact: application cannot use GetFaultDetectionCounter / GetDebouncingStatus in safety-critical context.
- Possible Workarounds: no
- Fix planned for: Release 24-10

Limitations in UDS Services
~~~~~~~~~~~~~~~~~~~~~~~~~~~

ReadDTCInformation
^^^^^^^^^^^^^^^^^^

DTC format limited to iso14229_1

- ID 934 [DIA][21-11] Event memory: DTC format other than iso14229_1
- Status: known
- Detailed Description: The DTCFormatIdentifier, which defines the format of a DTC, is by default set to ISO_14229-1_DTCFormat (0x01)
- Problem Context: the DTC formats of iso11992_4 and saeJ2012_da are not supported
- Impact: no serious impact seen, as iso14229_1 is the typically used DTC format
- Possible Workarounds: no
- Fix planned for: not yet scheduled

EcuReset
^^^^^^^^

No support of subfunctions enable/disableRapidPowerShutDown

- ID 12860 [DIA][UDS Services] 0x11 EcuReset: support of subfunctions enable/disableRapidPowerShutDown
- Status: known
- Detailed Description: so far only the reset types Hard, Soft and KeyOffOn are functional
- Problem Context: the subfunctions enable/disableRapidPowerShutDown are not supported
- Impact: UDS service EcuReset cannot be used for the subfunctions enable/disableRapidPowerShutDown
- Possible Workarounds: no
- Fix planned for: not yet scheduled

No support of manufacturer or system supplier specific subfunctions

- ID 12858 [DIA][UDS Services] 0x11 EcuReset: support of custom specific subfunction
- Status: known
- Detailed Description: so far only the reset types Hard, Soft and KeyOffOn are functional
- Problem Context: manufacturer or system supplier specific subfunctions are not supported
- Impact: UDS service EcuReset cannot be used for subfunctions from the range 0x40 - 0x5F or 0x60 - 0x7E
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Positive response after reset not provided

- ID 929 [DIA][UDS Services] 0x11 EcuReset: positive response after reset
- Status: known
- Detailed Description: Positive response is sent only before the reset (and not after the reset)
- Problem Context:
- Impact: no serious impact seen
- Possible Workarounds: no
- Fix planned for: not yet scheduled

SecurityAccess
^^^^^^^^^^^^^^

Shared blocking timer

- ID 917 [DIA][UDS Services] 0x27 Security access: Shared timer
- Status: known
- Detailed Description: in case a shared timer is used for all security levels, all requests for every DiagnosticSecurityLevel
  change with access type requestSeed are responded with NRC 0x37 (requiredTimeDelayNotExpired) while the timer is running.
- Problem Context: a different timer instance and value is used for each security level.
- Impact: no shared timer is currently used, therefore a security level will not be locked when the blocking timer starts for
  other security level.
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Authentication
^^^^^^^^^^^^^^

Limitations in SWS_DM_01223 - Diagnostic service role verification related to dynamically defined DIDs

- ID 920 [DIA] [UDS Services] 0x2C DynamicallyDefineDataIdentifier: basics
- Status: known
- Detailed Description: Authentication checks for dynamically defined DIDs are not done as service 0x2C is not supported.
- Problem Context: Authentication checks are not supported for dynamically defined DIDs.
- Impact: none as the service 0x2C is not supported.
- Possible Workarounds: none
- Fix planned for: not yet scheduled

Support of Dynamic Access List for authentication

- ID 23857 [DIA][UDS Services] 0x29 Authentication: Dynamic access list (extended aspects)
- Status: known
- Detailed Description: The APIs for adding wildcards (Any()), adding end patterns (EndsWith()), specifying a byte range within a pattern and appending an existing dynamic access list (Append()) are not supported.
- Problem Context: Wildcards, end patterns, and byte ranges cannot be used for pattern matching. Also, an existing dynamic access list of a client can only be overwritten, not appended.
- Impact: The user can use only fixed patterns, without wildcards or byte ranges. An existing dynamic access list of a client can only be overwritten and new patterns cannot be appended.
- Possible Workarounds: None
- Fix planned for: not yet scheduled

RequestFileTransfer
^^^^^^^^^^^^^^^^^^^

Provision of DiagnosticRequestFileTransferInterface according to AR R22-11

- ID 988 [DIA] [UDS Services] 0x38: RequestFileTransfer for the download services (as of AR R22-11)
- Status: known
- Detailed Description: RequestFileTransfer service is not using the DiagnosticRequestFileTransferInterface as specified in AR R22-11.
- Impact: Diagnostic Application developers have to use DiagnosticGenericUdsInterface instead.
- Possible Workarounds: Provided provision to use DiagnosticGenericUdsInterface.
- Fix planned for: not yet scheduled

ResponseOnEvent
^^^^^^^^^^^^^^^

onDTCStatusChange and onComparisonOfValues subfunctions are not supported yet

- ID: 24250 [DIA][UDS Services] 0x86 ResponseOnEvent (not yet supported subfunctions) + Event Scheduler (ComparisonOnValues / DTC)
- Status: known
- Detailed Description: so far only the startResponseOnEvent, stopResponseOnEvent, clearResponseOnEvent and onChangeOfDataIdentifier are supported.
- Problem Context: the onDTCStatusChange and onComparisonOfValues subfunctions are not supported yet
- Impact: UDS service ResponseOnEvent cannot be used for the onDTCStatusChange and onComparisonOfValues subfunctions
- Possible Workarounds: Implement the onDTCStatusChange and onComparisonOfValues subfunctions as described by the ISO 14229-1:2020
- Fix planned for: not yet scheduled

Multiple Clients (parallel tester communication)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

ResponseOnEvent in multiple client scenarios

- ID 55057 [DIA] Multiple clients scenario for ROE
- Status: known
- Detailed Description: ResponseOnEvent is not covered in multiple client scenarios
- Problem Context: ResponseOnEvent can only be started by one Diagnostic Client
- Impact: ResponseOnEvent cannot be used with multiple clients
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Clear DTC operation

- ID 12271 [DIA] Multiple clients: support parallel ClearDTC operation on different diagnostic event memories
- Status: known
- Detailed Description: multiple clients (e.g. onboard diagnostic client and external test equipment) cannot clear different event memories in parallel
- Problem Context: the clear of different event memories can only be served sequentially and not in parallel.
- Impact: diagnostic vehicle topology, which demands parallel clear of different event memories for different diagnostic clients, is not supported
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Condition checks
^^^^^^^^^^^^^^^^

- ID 998 [DIA][Diagnostic Service Management][Session Layer] Request Validation / Verification: simplified environmental conditions
- Status: known
- Detailed Description: Environmental condition checks (e.g. condition that the vehicle is stopped) are not supported yet
- Problem Context:  diagnostic functionality is executed without check of the vehicle state
- Impact:  diagnostic functionality shall only be executed if the vehicle is in a certain state.
- Possible Workarounds: manufacturer or supplier service validation checks can be used alternatively
- Fix planned for: Release 25-06

Limitations of Transport Layer
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

IP version
^^^^^^^^^^

- ID 915 [DIA][DoIP Transport Layer] IPv6
- Status: known
- Detailed Description: only IPv4 is followed
- Problem Context: IPv6 is not supported
- Impact: some projects may require IPv6
- Possible Workarounds: no
- Fix planned for: not yet scheduled

PowerMode / GID
^^^^^^^^^^^^^^^

- ID 958 [DIA] DoIP: collection of GID
  957 [DIA] DoIP: collection of PowerMode
- Status: known
- Detailed Description: PowerMode and GID data are not collected from application. Static values are used instead.
- Problem Context: project is not able to change the pre-configured values of PowerMode and GID
- Impact: some projects may require PowerMode / GID collected from application
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Gateway operation
^^^^^^^^^^^^^^^^^

- ID 31379 [DIA] DoIP is providing Gateway operation
- Status: known
- Detailed Description: Various applications (x-by-wire, infotainment) require high band-width and real-time networks (like FlexRay, MOST), which cannot be adapted to provide the direct interface to a vehicle. This requires gateways to route and convert messages between the in-vehicle networks and the vehicle interface to client DoIP entity
- Problem Context: DoIP gateway operation as specified in ISO 13400-2 is not given
- Impact: some projects may require Gateway operation
- Possible Workarounds: no
- Fix planned for: not yet scheduled

TLS (Transport Layer Security)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 31378 [DIA] DoIP is using secured communication (TLS 1.2))
- Status: known
- Detailed Description: TLS allows to establish an authenticated and encrypted communication channel between the client DoIP entity and the server DoIP entity
- Problem Context: TLS communication as specified in ISO 13400-2:2019 is not given
- Impact: only unsecure communication is possible
- Possible Workarounds: no
- Fix planned for: Release 25-01

Limitations of Event Management
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Debouncing
^^^^^^^^^^

Timer-based debouncing

- ID 1000 [DIA][DiagnosticEventManagement] Diagnostic Event Debouncing: Timer based debouncing
- Status: known
- Detailed Description: time based debouncing is not supported
- Problem Context: debouncing is limited to monitor counter based debouncing or internal debouncing which has to be done by the application
- Impact: application needs to use monitor counter based debouncing or to do the debouncing by itself
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Enable condition influence on debouncing behavior
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 995 [DIA][DiagnosticEventManagement] Diagnostic Event Debouncing: reset or freeze of debounce counter
- Status: known
- Detailed Description: If an enable condition is not fulfilled for an event, the debounce counter is either reset or freezed depending on the configuration of DiagnosticDebounceAlgorithmProps.debounceBehavior for the time the enable conditions are not fulfilled.
- Problem Context: EnableCondition dependency needs to be implemented.
- Impact: Enable condition state changes do not reset or freeze the debouncing counter.
- Possible Workarounds: no
- Fix planned for: Release 24-10

ControlDTCSetting influence on debouncing behavior
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 995 [DIA][DiagnosticEventManagement] Diagnostic Event Debouncing: reset or freeze of debounce counter
- Status: known
- Detailed Description: If ControlDTCSetting is set to disabled, the debounce counter is either reset or freezed depending on the configuration of DiagnosticDebounceAlgorithmProps.debounceBehavior for the time the ControlDTCSetting is set to disabled.
- Problem Context: ControlDTCSetting dependency needs to be implemented.
- Impact: Disable of ControlDTCSetting do not reset or freeze the debouncing counter.
- Possible Workarounds: no
- Fix planned for: Release 24-10

Resetting of debouncing counter
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 995 [DIA][DiagnosticEventManagement] Diagnostic Event Debouncing: reset or freeze of debounce counter
- Status: known
- Detailed Description: Application or a diagnostic client can reset debounce counter via ReportMonitorAction.
- Problem Context: Debounce counter reset via ReportMonitorAction needs to be implemented.
- Impact: Debounce counter cannot be reset via ReportMonitorAction.
- Possible Workarounds: no
- Fix planned for: Release 24-10

Clear Condition
^^^^^^^^^^^^^^^

- ID 925 [DIA][DiagnosticEventManagement] Event Memory: Clear conditions
- Status: known
- Detailed Description: In certain situations it is desirable to avoid that a DTC (ant its snapshot data, extended data) is cleared from the event memory.
  An application can control with mean of DiagnosticClearConditions the clearing of DTCs.
- Problem Context: The functionality of clear condition is not provided yet
- Impact: UDS service ClearDiagnosticInformation will always clear the event memory independent of a condition
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Indicator
^^^^^^^^^

- ID 990 [DIA][DiagnosticEventManagement] DTC processing: Indicators (including User controlled Warning Indicator Request)
- Status: known
- Detailed Description: An indicator lamp (e.g. warning indicator lamp MIL) can be set to the status like off, on or blinking.
  A diagnostic event can be mapped to an indicator lamp.
- Problem Context: Indicator (warning indicator) is not supported
- Impact: some projects may require control of indicators
- Possible Workarounds: no
- Fix planned for: not yet scheduled

DTC format
^^^^^^^^^^

- ID 934 [DIA][21-11] Event memory: DTC format other than iso14229_1
- Status: known
- Detailed Description: The DTCFormatIdentifier, which defines the format of a DTC, is by default set to ISO_14229-1_DTCFormat (0x01). The value from DiagnosticMemoryDestinationPrimary.
  typeOfDtcSupported is therefore not used.
- Problem Context: the DTC formats of iso11992_4 and saeJ2012_da are not supported
- Impact: no serious impact seen, as iso14229_1 is the typically used DTC format
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Clear Diagnostic Information
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 931 [DIA] 0x14 Clear diagnostic information: allow to clear single DTCs or GroupOfDTCs
- Status: known
- Detailed Description: Only GroupOfDTC = GroupOfAllDTCs (0xFFFFFF) is supported by both, ClearDiagnosticInformation service and DTCInformation interface.
- Problem Context: a diagnostic client is not able to request a clear of single DTCs or GroupOfDTCs
- Impact: a diagnostic client is limited to only a complete clear of all DTCs
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Event memory storage trigger
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 943 [DIA] Event memory: triggering of DTC storage
- Status: known
- Detailed Description: the trigger for event memory entry storage (e.g. in primary memory or user-defined memory) is configurable
- Problem Context: currently the DTC is stored, when the status of a EventRecord changes, without checking a defined trigger
- Impact: the event memory entry storage is not following the configuration
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Snapshot Data / ExtendedData
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 19534 [DIA] ExtendedData / SnapShotData: support FDC Threshold Trigger
- Status: known
- Detailed Description: support also FDC Threshold trigger as trigger for the collection of SnapShotData and ExtendedData
- Problem Context: The trigger configuration is limited to the valus TestFailed, Confirmed and TestFailedThisOperationCycle. TestFailed and Confirmed is supported for ExtendedData and SnapShotData. TestFailedThisOperationCycle supported only for SnapShotData.
- Impact: some projects may require FDC Threshold trigger for the collection of SnapShotData / ExtendedData
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Event combination
^^^^^^^^^^^^^^^^^

- ID 14795 [DIA][DiagnosticEventManagement] Event combination: combination on storage
- Status: known
- Detailed Description: Event combination allows to map multiple events to one DTC
- Problem Context: Event combination (e.g. one DTC represents multiple Events) is not possible. One Event is assigned to one DTC
- Impact: it is not possible to combine multiple events into one DTC
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Event Memory Overflow / Event Memory Entry Displacement
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID 7988 [DIA] [DiagnosticEventManagement] Event memory displacement
- Status: known
- Detailed Description: Displacement is applied in case the event memory has already reached the maximum allowed number of stored entries and a further new event memory entry shall be stored.
- Problem Context: Event displacement is not supported.
- Impact: It is expected, that enough Event Memory is given, so that Event Memory Overflow / Event Memory Entry Displacement is not relevant
- Possible Workarounds: no
- Fix planned for: not yet scheduled

Permanent Limitations
---------------------

Permanent Limitations are constraints from architecture, operating systems, deviations from Adaptive AUTOSAR standard and functionalities that are not planned for implementation.

General Limitations
~~~~~~~~~~~~~~~~~~~

Limitation to one Core
^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: The rb-dm daemon can't handle multi-core scenarios.
  Therefore only one of the cores, which are assigned to DIA in the ExecutionManifest, is used.
  On Linux the CPU of DIA main thread is taken. Whereas on QNX the first CPU from the set of allowed CPUs is taken.
  The core affinity is set for the selected CPU.
- Problem Context: rb-dm operation in a multi-core scenario
- Impact: users of rb-dm cannot run the rb-dm on multiple cores
- Possible Workarounds: no workaround possible

Limitation to provide an already fulfilled promise
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The Diagnostic Application should always return an already fulfilled promise in all the ara::diag APIs.
For instance:

* ``ara::diag::Generic::UDSService::HandleMessage``,
* ``ara::diag::GenericDataIdentifier::Read``,
* ``ara::diag::GenericDataIdentifier::Write``, etc.

Limitations in the Interfaces
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Diagnostic Conversation
^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: Any Process that uses the ara::diag::Conversation API needs to be mapped by at least one of the following DiagnosticPortMappings contained in the DiagnosticContributionSet:

   - DiagnosticDataPortMapping
   - DiagnosticServiceGenericMapping
   - DiagnosticServiceValidationMapping
   - DiagnosticAuthenticationPortMapping
   - DiagnosticSecurityLevelPortMapping

- Problem Context: The necessary configuration for the Process to use the ara::diag::Conversation API will only be generated if the process is using any features relating to diagnostic communication services.
- Impact: No significant impact is anticipated, because it is assumed that only processes which use other diagnostic communication functionality will use the ara::diag::Conversation API.
- Possible Workarounds: Add a dummy PPortPrototype for the DiagnosticDataIdentifierGenericInterface to the application that needs to use the ara::diag::Conversation API. Then create a dummy DataIdentifier in DEXT and map it to the dummy port.

Event Interface
^^^^^^^^^^^^^^^

- Detailed Description: the interface to provide the DTC number (GetDTCNumber()) currently supports only ISO 14229-1 format. Any other format will then result on returning kInvalidArgument error value
- Problem Context: DTCFormatType like kDTCFormatOBD or kDTCFormatJ1939 are not supported
- Impact: now serious impact seen, as OBD and J1939 should be not relevant
- Possible Workarounds: no

MetaData information in all Interfaces
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: The keys kSecurityTimerElapsed and kSuppPosResponse are not supported for the context of DiagnosticCommunication.
- Problem Context: The keys kSecurityTimerElapsed and kSuppPosResponse are not supported due removal from AUTOSAR R24-11.
- Impact: No significant impact is anticipated, as the meta information regarding kSecurityTimerElapsed and kSuppPosResponse is deemed irrelevant for any application.
- Possible Workarounds: no

Limitations in UDS Services
~~~~~~~~~~~~~~~~~~~~~~~~~~~

TesterPresent
^^^^^^^^^^^^^

- Detailed Description: Typical usecase, which is supported, is the concurrent TesterPresent ("keep alive logic"), which is functional addressed and having the suppressPosRspMsgIndicationBit set to TRUE.
- Problem Context:  As this TesterPresent is only bypassed, it is excluded from the manufacturer / supplier checks.
- Impact: no serious impact seen, as the typical usecase of TesterPresent is the keep alive logic
- Possible Workarounds: no

Gap after variable sized data Element is not allowed
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: Currently in the DEXT, defined DataElements must not have any extra bytes configured after variable size data element (reflected using DiagnosticDataIdentifier.didSize).
- Problem Context: Gaps after variable sized data element will need extra padding depending on size of the response transmitted by the application.
- Impact: no serious impact seen
- Possible Workarounds: no

Handling of Gaps for GenericDataIdentifier
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: Currently for the case of GenericDataIdentifier, if there are gaps inbetween data elements or after data elements then that need to be filled by the application.
- Problem Context: For the case of GenericDataIdentifier, rb-dm does not have information of offset and length for individual data elements. Hence padding shall be taken care by the application.
- Impact: no serious impact seen
- Possible Workarounds: no

Gaps for TypedDataIdentifier are not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: Currently for the case of TypedDataIdentifier, gaps inbetween data elements or after data elements are not supported.
- Problem Context: For the case of TypedDataIdentifier, rb-dm does not have information of offset and length for individual data elements. Hence padding shall be taken care by the application. For the case of TypedDataIdentifier, with existing structures, there is no any provision such that application can pad these gaps and hence with existing implementation it is not supported.
- Impact: no serious impact seen
- Possible Workarounds: FTL files need to be updated such that elements for the configured gaps will be created in respective generated files using which application can pad the gaps.

SecurityAccess
^^^^^^^^^^^^^^

securityAccessDataRecord for subfunction requestSeed

- Detailed Description: securityAccessDataRecord of request is not supported
- Problem Context: ISO 14229-1 specifies an optional securityAccessDataRecord for the SecurityAccess subfunction requestSeed
- Impact: no serious impact seen, as the subfunction requestSeed is typically without securityAccessDataRecord
- Possible Workarounds: no

.. _authentication_known_limitations:

Authentication
^^^^^^^^^^^^^^

Support of Address range in DiagnosticExternalAuthenticationIdentification

- Detailed Description: Currently sourceAddressMask in DiagnosticExternalAuthenticationIdentification should be configured as 0xFFFF (65535).
- Problem Context: It is not possible to specify address ranges in an DiagnosticExternalAuthenticationIdentification instance
- Impact: no serious impact seen
- Possible Workarounds: Create multiple instances of DiagnosticExternalAuthenticationIdentification for each tester (diagnostic client) address.

Diagnostic client authentication limited to the use of service 0x29 (authentication)

- Detailed Description: Authentication of a diagnostic client and handling the authentication state thereafter is possible only with service $29.
- Problem Context: Setting of authentication state of a diagnostic client without configuring the UDS service Authentication ($29) in DEXT is not possible.
- Impact: no serious impact seen
- Possible Workarounds: Configure authentication service in DEXT to handle tester (diagnostic client) authentication.

Diagnostic Manager supports authentication service subfunctions applicable only for authentication via PKI certificate exchange.

- Detailed Description: Authentication service subfunctions and APIs are not provided for authentication with authentication challenge-response (ACR) (as specified by ISO 14229:2020)
- Problem Context: Authentication is only possible with PKI certificate exchange (APCE).
- Impact: no serious impact seen
- Possible Workarounds: Use PKI certificate exchange instead of authentication with challenge-response.

Diagnostic Manager does not support secure diagnostic communication with Diffie-Hellmann key exchange.

- Detailed Description: Diagnostic Manager does not support secure diagnostic communication with Diffie-Hellmann key exchange. Usage of session key for further
  secure communication is not supported.
- Problem Context: Using session key for secure diagnostic communication is not possible.
- Impact: no serious impact seen
- Possible Workarounds: none

ControlDTCSetting
^^^^^^^^^^^^^^^^^

- Detailed Description: DTCSettingControlOptionRecord of request is not supported
- Problem Context: ISO 14229-1 specifies an optional DTCSettingControlOptionRecord for the service ControlDTCSetting
- Impact: UDS request ControlDTCSetting has to be without DTCSettingControlOptionRecord
- Possible Workarounds: no

ResponseOnEvent
^^^^^^^^^^^^^^^

infiniteTimeToResponse and powerWindowTime are supported for the eventWindowTime request parameter

- Detailed Description: According to AUTOSAR AP R21-11 - 4.1 Known Limitations section, the only supported values for
  *eventWindowTime* are infiniteTimeToResponse and powerWindowTime
- Problem Context: ISO 14229-1:2020 specifies several possible values (see ISO-14229-1:2020 table B.2 page 401)
  for the event window time but the AUTOSAR SWS limits it to only two values
- Impact: Tester is allowed to use only infiniteTimeToResponse or powerWindowTime
- Possible Workarounds: no

Final response message not provided

- Detailed Description: Final response for when eventWindowTime=powerWindow(0x06) is not provided
- Problem Context: ISO 14229-1:2020 specifies that a "final" response must be sent to the tester when a finite window time is used
- Impact: Tester will not receive the final response for when eventWindowTime=powerWindow(0x06)
- Possible Workarounds: no

Only :term:`SID` ReadDataByIdentifier accepted

- Detailed Description: For the :term:`STRT` the only accepted :term:`UDS` :term:`SID` is ReadDataByIdentifier(0x22)
- Problem Context: ISO 14229-1:2020 allows any :term:`UDS` to be used for the :term:`STRT`
- Impact: Tester is not allowed to use any other :term:`UDS` for the :term:`STRT` than ReadDataByIdentifier(0x22)
- Possible Workarounds: no

Send NRC 0x12 (Sub-Function not supported) for errors related to storeEvent bit

- Detailed Description: According to ISO 14229-1:2020 (table 148, page 142) NRC 0x31 shall be returned if the storeEvent bit is set and a SubFunction different to startResponseOnEvent was requested;
- Problem Context: As agreed with stakeholders, for the above listed case a NRC 0x12 (SFNS) shall be returned instead of ISO defined NRC 0x31 (ROOR). This change shall also be reported to ISO as change request.
- Impact: All errorprone requests with storeEvent bit set will return NRC 0x12.
- Possible workaround: No

Multiple Clients (parallel tester communication)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Only differentiation of the clients based on the Source Address supported

- Detailed Description: A differentiation of the clients is only based on the source address (SA).
  The technology/transport layer specific/dependent network endpoint source address is not considered for the differentiation.
- Problem Context: Multiple clients can only be differentiated by SA
- Impact: Two Diagnostic Clients with the same UDS SA but different/distinguishable network endpoints cannot be active in parallel.
- Possible Workarounds: no

Sequential processing of conversations

- Detailed Description: multiple clients (e.g. onboard diagnostic client and external test equipment) cannot process UDS requests fully in parallel
- Problem Context: UDS processing of requests are handled in parallel, queued and will be internally executed sequentially. From a tester point of view the processing is handled in parallel.
- Impact: Even though conversation is assigned, UDS processing itself will be delayed.
- Possible Workarounds: no

UDS request / response length (also DID size)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: COM P-IPC limits the data usage to 10 kByte for ara::com methods as per default configuration (not configurable at runtime). Therefore only a maximum of 10 kByte can be transfered between daemon and ara::diag library (for example DIDs or TransferData request).
- Problem Context: COM P-IPC limits the data usage to 10 kByte for ara::com methods as per default configuration and this value is not configurable at runtime.
- Impact: Re-building of daemon or ara::diag library is required, if the data size greater than 10 kByte is needed (e.g. for secure event operation of IdSM might require DIDs larger than 64kByte for the SnapShotData collection or BlockSize greater than 10 kByte for Up/Download services)
- Possible Workarounds: no

CommunicationControl
^^^^^^^^^^^^^^^^^^^^

- Detailed Description: As the CommunicationControl requests are not interpreted by the DM, but only forwarded to the application using the GenericUDSService interface, re-enabling of normal communication in case of session transition is in the responsibility of the application.
- Problem Context: Re-enabling of normal communication in case of session transition not done by DM.
- Impact: Re-enabling of normal communication in case of session transition is in the responsibility of the application.
- Possible Workarounds: no

Limitations of Transport Layer
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Authentication / confirmation handling
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: During routing activation there is no support on authentication / confirmation handling
- Problem Context: authentication / confirmation handling as specified in ISO 13400-2 is not functional
- Impact: some projects may require authentication / confirmation handling within the transport layer

Limitations of Event Management
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Event-related data shall only support fixed-size data elements without gaps
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **Detailed Description:** DiagnosticDataElements that are used in event-related data (ExtendedData or SnapshotData/FreezeFrames) shall have a fixed size and no gaps between DiagnosticDataElements.
* **Problem Context:** Affects configurations where DiagnosticParameters are aggregated by

  * a DiagnosticExtendedDataRecord or
  * a DiagnosticDataIdentifier which is referred by a DiagnosticDataIdentifierSet

  where

  * the DiagnosticParameter.dataElement.arraySizeSemantics is set to variableSize or
  * the DiagnosticParameter.bitOffset is greater than adding the size of the previous DiagnosticParameter to its bitOffset.

* **Impact:**

  * When retrieving the event-related data, the data will be returned without any gaps between the data elements and without any padding at the end.
  * The event-related data returned to the UDS client might be shorter than expected by the UDS client and therefore interpreted wrongly.
  * This configuration is also not supported as per the Diagnostic Event Manager specification of the Classic AUTOSAR platform.

* **Possible Workarounds:** Application-side padding:
  For each gap between DiagnosticParameters add additional DiagnosticParameters for which the application always returns the padding value.
  Add padding on the application side for variableSize DiagnosticDataElements where less data than maxNumberOfElements is returned.

StatusBitStorage of event memory
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Detailed Description: DiagnosticMemoryDestination.StatusBitStorageTestFailed is limited to the value true which means that TestFailed is always stored non-volatile.
  If the 'TestFailed' bit is stored non-volatile, "event active" equals to 'TestFailed = 1' and "event passive" equals to 'TestFailed = 0'.
  With AR R23-11, the value of DiagnosticMemoryDestination.statusBitStorageTestFailed gets limited to true.
- Problem Context: In case the TestFailed is stored non-volatile it means, that in the new power cycle the TestFailed status is taken from previous power cycle without confirmation by a test and failure reporting in the new power cycle.
- Impact: The storage strategy cannot be selected by a project in the same way for Classic and Adaptive.
- Possible Workarounds: no
