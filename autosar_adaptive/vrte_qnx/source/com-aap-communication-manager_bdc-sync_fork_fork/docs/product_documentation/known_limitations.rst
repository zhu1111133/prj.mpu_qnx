#################
Known Limitations
#################

*************
Known Defects
*************

The behavior is incorrect when an E2E counter error occurs in Method E2E
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID:** 70411
* **Status:** Active
* **Intended Function:** When WrongSequence or Repeat occurred in E2E Method, CM shall not inform an error to the user and shall not update the E2E state machine according to "without any further processing" in SWS_CM_10465.
* **Error Description:** When WrongSequence or Repeat occurred in E2E Method, CM informs an error to the user but does not update the E2E state machine.
* **Affected Versions:** Since COM 4.0.0
* **Impact on System:** The E2E state does not match the expected one from the E2E error informed to the user.
* **Workaround:** none
* **Fix planned for:** PI_2024-IV


**************************
Incomplete Functionalities
**************************

Functionalities and APIs that are partially implemented, or dependencies that 
are not yet fulfilled that limit the usage of a feature.

General Restrictions/Issues
===========================


Possible Stackoverflow if stack usage exceeds the configured thread limit
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Due to customer configuration it is possible to exhaust the available stack, especially on QNX with a default stack size of 256kBytes. The corresponding stack overflow might lead to a crash.
* **Problem Context:** Dependent on the user configuration, it corresponds to the resulting call stack if and when a stack overflow might occur.
* **Impact:** The process(es) might crash.
* **Possible Workarounds:** The System configuration for each thread shall consider enough stack size to avoid a stack overflow.
* **Fix planned for:** not planned


ARA::COM API usage restrictions
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** ARA::COM API usage restrictions
* **Problem Context:** Using the ARA::COM API in the context of generating proxys and skeletons in an adaptive application.
* **Impact:** 
   * If the application is not started by EXM, ara::Runtime::GetInstance() method must be called once in the application before instantiating either Skleton or Proxy to initialize runtime.
   * The following APIs are not supported.

      * Create()
      * GetHandle()

* **Possible Workarounds:** The ara::Runtime::GetInstance() method must be called once in the application before instantiating either Skeleton or Proxy, this is only valid when the application is not started by EXM.
* **Fix planned for:** not planned


Local failures restrictions for API
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Correct local error handling is not implemented (e.g. network errors) and only a subset of local errors is considered.
* **Problem Context:** Local errors that can occur during packet sends (Event send or Method request/reply).
* **Impact:** There is no special handling in case unsupported local failures occur.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Service Discovery
=================

FindServiceHandler called with an empty ServiceHandleContainer when calling StartFindService for the first time in case of SOMEIP communication
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** If a someip service is offered for a long enough time, and a StartFindService call is made with a service handler, then for the first time the handler will be called with an empty ServiceHandleContainer.
* **Problem Context:** First call of proxy::StartFindService(handler, instanceId) after the someip service was offered for some time.
* **Impact:** No major impact if the empty container is handled correctly. The handler will be called once again with the correct offered services once the subscription to someip is complete.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


FindService returns error when finding too many available instances
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** FindService returns kNetworkBindingFailure when finding more than 256 available instances.
* **Problem Context:** FindService returns error when finding too many available instances.
* **Impact:** A proxy cannot be created.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


StartFindService does not call the handler when finding too many available instances
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** StartFindService with AnyInstance does not call the FindServiceHandler when finding more than 256 available instances.
* **Problem Context:** StartFindService does not call the handler when finding too many available instances.
* **Impact:** A proxy cannot be created.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


PIPC Migration
==============

Larger datatype transport is impossible without annotation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** If a method, event or field needs more than 10 KB in data-size it results in an error message at runtime.
* **Problem Context:** Larger datatype transport is impossible without annotation and results in an error message at runtime.
* **Impact:** Only 10 KB will be available.
* **Possible Workarounds:** It has to be annotated in the hadl.
* **Fix planned for:** not planned


Events
======

Subscribe(size_t maxSampleCount) has a hard coded size and maxSampleCount limitation
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: FEATURE-43091
* **Status:** known
* **Detailed Description:** COM maintains an additional sample storage for each interface event component (Event and Field Notifier). The object storage has a hard coded size of 10 samples.
* **Problem Context:** To avoid, that based on the Users request, the sample storage has to dynamically allocate memory, the sample storage is statically allocated with a size of 10 samples. The User is not allowed to request a maxSampleCount greater than this limit of 10 samples.
* **Impact:** 
   The User can not request a maxSampleCount greater than 10 samples.
   COM always allocates memory for 10 samples, even if the User requests less than 10 samples.
   If you exceed the hard coded maxSampleCount of 10, an ara::core::Result with an ara::com::Errc::kMaxSampleCountNotRealizable error is returned.
   Important: This limitation just applies to the internally maintained object storage and the upper sample count limit of the shared memory allocation, not to the allocation of less than 10 samples in shared memory. The size of the shared memory is the configured size of one sample multiplied by the maxSampleCount (see :ref:`COM_SIZE_OF_EVENTS_AND_METHODS`).
* **Possible Workarounds:** /
* **Fix planned for:** not planned


First Events might be lost if sent right after OfferService
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Due to implementation concurrency, calling Event.Send() immediately after OfferService() may cause the event data to not reach the gateway. This is because, even thou the OfferService() has returned an ara::core::Result, it may not be actually fully connected to the gateway. This issue is relevant if there are already subscribers on the network, as they might not receive the data.
* **Problem Context:** Immediately calling Event.Send() after OfferService() might lead to data-loss.
* **Impact:**  Might lead to data-loss.
* **Possible Workarounds:** Wait an amount of time after OfferService(). The time to wait is system dependent.
* **Fix planned for:** not planned


Methods
=======

Currently it is not supported to generate user defined error domains out of hadl
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 71582
* **Status:** known
* **Detailed Description:** Currently it is not supported to generate user defined error domains out of hadl.
* **Problem Context:** Same as limitation.
* **Impact:** Same as limitation.
* **Possible Workarounds:** The user has to implement the application error domains acc. to the ARA CORE specification in a separate .hpp header file for each error domain.
* **Fix planned for:** not planned

ara::com method call (via then()) should not contain calls to com-interfaces
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** ara::com method call (via then()) should not contain calls to com-interfaces.
* **Problem Context:** The callback registered to a future returned by an ara::com method call (via then()) should not contain calls to com-interfaces and should also be lightweight
* **Impact:** Other com-mechanisms within the same process might be delayed or even a deadlock might occur.
* **Possible Workarounds:** /
* **Fix planned for:** PI2024-I

Classic Autosar some/ip application errors are currently not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 58984
* **Status:** known
* **Detailed Description:** Return code is not processed according to SWS_CM_EXT_10358 (Classic Autosar style).
* **Problem Context:** If the return code is greater than 0x1F, the value obtained by subtracting 0x1F from the return code must be treated as an error code.
* **Impact:** The implementation will interpret Classic Autosar some/ip application errors not as error and will try to deserialize the error code as regular data.
* **Possible Workarounds:** /
* **Fix planned for:** PI_2024-IV

Memory Resource for Promises/Futures on Method Call
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 64991
* **Status:** known
* **Detailed Description:** Heap allocation from Future/Promise is happening on Method Calls.
* **Problem Context:** PIPC method call context should be heap-free.
* **Impact:**
   - Heap is used on method call.
* **Possible Workarounds:** none
* **Fix planned for:** PI_2024-IV


Fields
======


Provide RegisterGetHandler() to an application even if Field Getter is disabled
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Provide RegisterGetHandler() to an application even if Field Getter is disabled.
* **Problem Context:** A field may be offered without the provision of an initial value.
* **Impact:** It will return an error that there is no getter, for more information check SWS_CM_EXT_00115.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

The registered ReceiveHandler may not be invoked in case the SetReceiveHandler() is called after Subscribe()
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** The registered ReceiveHandler may not be invoked in case the SetReceiveHandler() is called after Subscribe() (most likely in case of a maxSampleCount of 1)
* **Problem Context:** The registered ReceiveHandler may not be invoked in case the SetReceiveHandler() is called after Subscribe() because of notifications prior to the registration of the ReceiveHandler (including the initial notification upon Subscribe() ). 
* **Impact:** The sample cache may already be full and no more handler invocations are done.
* **Possible Workarounds:** Either a manual GetNewSamples() is necessary or the order of Subscribe() and SetReceiveHandler() needs to be changed.
* **Fix planned for:** not planned

Subscriber who calls the Set function
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Subscriber who calls the Set function will also receive a notification with the effective field value by the SetHandler function.
* **Problem Context:** Same as limitation.
* **Impact:** Same as limitation.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

First Updates might be lost if sent right after OfferService
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Due to implementation concurrency, calling Field.Update() immediately after OfferService() may cause the data to not reach the gateway. This is because, even thou the OfferService() has returned an ara::core::Result, it may not be actually fully connected to the gateway. This issue is relevant if there are already subscribers on the network, as they might not receive the data.
* **Problem Context:** Immediately calling Field.Update() after OfferService() might lead to data-loss.
* **Impact:**  Might lead to data-loss.
* **Possible Workarounds:** Wait an amount of time after OfferService(). The time to wait is system dependent.
* **Fix planned for:** not planned


Configuration
=============

Service instances (InstanceIDs) need to be part of the configuration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Service instances (InstanceIDs) need to be part of the configuration
* **Problem Context:** For each required service the used service instances (InstanceIDs) need to be part of the configuration and cannot be learned at runtime.
* **Impact:** If no instanceID can be obtained from configuration an instanceID of "0" is taken.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Skeletons cannot be created with InstanceSpecifier that contain multiple instance ids.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: Feature-19178
* **Status:** known
* **Detailed Description:** Skeletons cannot be created with InstanceSpecifier that contain multiple instance ids.
* **Problem Context:** Same as limitation.
* **Impact:** 
   - Explicit MultiBinding is not supported (i.e. an IPC and SOME/IP deployment of the same service). 
   - InstanceSpecifier cannot config multiple instance id if used for Skeleton creation.
   - InstanceSpecifier cannot config multi-binding of IPC and SOME/IP if used for Skeleton creation.
* **Possible Workarounds:** The InstanceSpecifier can be resolved before creating the Skeleton, and for each instance id resolved a Skeleton can be created.
* **Fix planned for:** not planned


No two ProvidedSomeipServiceInstances shall have the same serviceInstanceId, serviceInterfaceId and majorVersion value
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** No two ProvidedSomeipServiceInstances shall have the same serviceInstanceId, serviceInterfaceId and majorVersion value.
* **Problem Context:** constr_1723 from the AUTOSAR_TPS_ManifestSpecification is extended here: "No two ProvidedSomeipServiceInstances shall have the same serviceInstanceId, serviceInterfaceId and majorVersion value combination during runtime on the same ECU, no matter which VLAN they are mapped to. The same restriction holds for two RequiredSomeipServiceInstances."
* **Impact:** Same as limitation.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Bitfields are not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Bitfields are not supported.
* **Problem Context:** Same as limitation.
* **Impact:** Same as limitation.
* **Possible Workarounds:** 
* **Fix planned for:** not planned


The max number of sample slots for events is limited to 10 slots.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** The max number of sample slots for events configured using annotations in .hadl files are limited to 10. If a user requires for a subscriber more than 10 slots, it is automatically capped to 10 slots. 
* **Problem Context:** The limitation can occur on subsriber side only, because the subscriber is responsible for the allocation of the sample slots.
* **Impact:** Configuration is not followed during runtime.
* **Possible Workarounds:** no.
* **Fix planned for:** not planned

Serialization
=============

Properties not supported
^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Properties not supported
* **Problem Context:** Same as limitation.
* **Impact:**
   - Padding is not supported.
   - ScaleLinearAndTexttable serialization is not supported.
   - TLV (struct, method) is not supported. For more information check "3.20.3 Assignment of TLV properties" in TPS Manifest. 
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Serializer is currently not completely configurable
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Serializer is currently not completely configurable
* **Problem Context:** The serializer is currently not completely configurable even though these properties exist in the transformation props. The currently configurable parameters include: string, array, struct and union length fields, and size of union type selector field, byteorder. 
* **Impact:** The serialization settings have to be the same for all members of a service interface.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

Heap Memory Usage in TLV Serialization and Deserialization
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID:** 61754
* **Status:** known
* **Detailed Description:** The use of heap memory is used in deserialization to check which struct members were already received.
* **Problem Context:** The use of heap memory in deserialization poses a limitation.
* **Impact:** Should be used only for QM applications, unless it is handled by the system in safety system.
* **Possible Workarounds:** /
* **Fix planned for:** Planned for PI_2024-IV

Type definition
^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Definition of CustomCppImplementationDataType of Vector, Map and Array is not supported
* **Problem Context:** Same as limitation.
* **Impact:** In the categories VALUE and STRING users can only use the datatypes defined in the VRTE plattform datatypes.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

The case where sizeOfUnionLengthField equals to 0 is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** The attribute sizeOfUnionLengthField which describes the size of the length field (in Bytes) that will be put in front of the Union in a SOME/IP message must have a value greater than 0 to be considered present. 
* **Problem Context:** The standard does not specify what the behaviour for the case of sizeOfUnionLengthField == 0 is, thus this value is not supported.
* **Impact:** Same as limitation.
* **Possible Workarounds:** no.
* **Fix planned for:** not planned

Support of Zero-Copy
====================

Possibility to receive double amount of samples than configured
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** COM does not support Zero-Copy. That means, that COM maintains one additional SampleStorage before the Samples are copied into the shared memory segment utilizing Zero-Copy.
* **Problem Context:** COM copies from the COM internal SampleStorage into the shared memory segment and vice versa. By copying the sample from shared memory to the internal SampleStorage, the Sample lying in the Shared Memory is reset.
* **Impact:** 
   Lets say a User subscribes to an Event with a maximum Sample Count of 5. The User is than notified by a registered EventHandler callback. 
   1. The User calls then GetNewSamples() on the Event, that call copies the 4 Samples into the internal SampleStorage and cleans up the Shared Memory.
      The User receives 4 new SamplePtrs pointing on the Samples in the SampleStorage which he keeps holding in his Application Context, 
      he does not release the Samples after working on them. 
   2. Then, another set of 5 Samples is pushed into the Shared Memory and the EventHandler is again called. 
   3. Now the User releases the old Samples and upon call of GetNewSamples(), he might expect that just 1 Sample is going to be received, because the maximum Sample Count is set to 5. 
      But this is not the case. The 5 Samples from Shared Memory are copied into the SampleStorage and the User receives 5 new SamplePtrs pointing to the Samples in the SampleStorage.
   In summary, this example shows, that in fact it is possible to hold 10 Samples instead of just 5 Samples as intended by setting the maxSampleCount to 5.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


E2E
===

End-2-End Protection
^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Use of profiles.
* **Problem Context:** Same as limitation.
* **Impact:** 
   - Only the profiles 4,5,6,7,11 are supported for Events and Field Notifiers
   - Only the profile 4m is supported for Methods and Field Getters/Setters
* **Possible Workarounds:** /
* **Fix planned for:** not planned


E2E for method errors response except for application error not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** The data of method response does not contain the E2E header in case of error response except for application error.
* **Problem Context:** Same as limitation.
* **Impact:** Do not support E2E for method error response except for application error.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Signal-2-Service
================

Only events are supported
^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Only events are supported.
* **Problem Context:** Same as limitation.
* **Impact:** Same as limitation.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

Only fixed size arrays are supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** For arrays only fixed size arrays are supported
* **Problem Context:** Same as limitation.
* **Impact:** The AUTOSAR spec only allows arrays with data type uint_8.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

Properties not supported
^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Properties not supported
* **Problem Context:** Same as limitation.
* **Impact:** 
   - Variable-size arrays (vectors) are not supported.
   - Multiple instances cannot be set for the same service interface in Java in Configurator Tool.
   - Data filtering is not supported.
   - Invalid signal is not supported.
   - Update bit not supported.
   - Deadline monitoring is not supported.
   - Send mode is not supported.
   - IPdu Multiplexing is not supported.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

PDU contains more than one E2E Protected Signalgroup, Sample.GetE2EProfilCheckStatus() returns always the first Error
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** If a PDU contains more than one E2E Protected Signalgroup, Sample.GetE2EProfilCheckStatus() returns always the first Error.
* **Problem Context:** For example, if the first Signalgroup has the Error kRepeated and the second Signalgroup in the PDU kWrongSequence, that kRepeated is returned.
* **Impact:** Signals cannot be part of multiple PDUs. Each event must have only one PDU mapped
* **Possible Workarounds:** /
* **Fix planned for:** not planned

PDU contains more than one E2E Protected Signalgroup, Event.GetE2EStateMachineState will return always the last State
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** If a PDU contains more than one E2E Protected Signalgroup, Event.GetE2EStateMachineState will return always the last State.
* **Problem Context:** It could happen that multiple transitions happen during checks. For example: If two Signalgroups are checked and the Window Size is set to one, Transitions between State could occure but just the last State is returned.
* **Impact:** Signals cannot be part of multiple PDUs. Each event must have only one PDU mapped
* **Possible Workarounds:**/
* **Fix planned for:** not planned


Secure communication
====================

IPSec is not supported
^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** IPSec is not supported.
* **Problem Context:** When user trying to use IPSec.
* **Impact:** Can't communicate with IPSec.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

SessionHandling is configured as INACTIVE in ApSomeipTransformationProps
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** SessionHandling is configured as INACTIVE in ApSomeipTransformationProps
* **Problem Context:** If SessionHandling is configured as INACTIVE in ApSomeipTransformationProps, then the data length (to be transmited over SOME/IP) + SecOC Authenticator length should not be greater than SOME/IP-TP segment size - in case of UDP
* **Impact:** Same as limitation.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

Only one SecureComPropsForUdp or SecureComPropsForTcp is supported in SomeipServiceInstanceToMachineMapping 
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Only one SecureComPropsForUdp or SecureComPropsForTcp is supported in SomeipServiceInstanceToMachineMapping 
* **Problem Context:** Same as limitation.
* **Impact:** SecOcComPropsForMulticasts is not support in SomeipServiceInstanceToMachineMapping
* **Possible Workarounds:** /
* **Fix planned for:** not planned

AccessControl
=============

AccessControl
^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** AccessControl is not supported.
* **Problem Context:** When user trying to use AccessControl.
* **Impact:** Can't communicate with AccessControl.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


DDS
===

DDS
^^^
* **ID**: 54367, 54368
* **Status:** known
* **Detailed Description:** A DDS binding is not supported.
* **Problem Context:** Same as limitation.
* **Impact:** Can't provide DDS binding.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Raw Data Stream
===============

Raw Data Stream
^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Raw Data Streaming is not supported.
* **Problem Context:** Same as limitation.
* **Impact:** Can't access Raw Data Streaming.
* **Possible Workarounds:**/
* **Fix planned for:** not planned


Communication Group
===================

Communication Group
^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Communication Group is not supported.
* **Problem Context:** Same as limitation.
* **Impact:** Can't communicate with Communication Group.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Optional Execution Context Stream
=================================

Optional Execution Context Stream
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Optional Execution Context is not supported.
* **Problem Context:** Same as limitation.
* **Impact:** Can't access Optional Execution Context.
* **Possible Workarounds:** /
* **Fix planned for:** not planned


Marker Interface
================

Marker Interface
^^^^^^^^^^^^^^^^
* **ID**:(No ID)
* **Status:** known
* **Detailed Description:** Marker Interface is not supported.
* **Problem Context:** Same as limitation.
* **Impact:** Can't use Marker Interface.
* **Possible Workarounds:** /
* **Fix planned for:** not planned

.. _PERMANENT_LIMITATIONS:

*********************
Permanent Limitations
*********************

Permanent Limitations are constraints from architecture, operating systems,
deviations from Adaptive AUTOSAR standard and functionalities
that are not planned for implementation.

PIPC Limitations
================

Class Invariants for Method Calls
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **Detailed Description:** The number of method calls that can be supported is limited.
* **Problem Context:** PIPC method call context is heap-free and can only hold a maximum of PIPC_MAX_PENDING_RPC_REQUESTS method calls.
* **Impact:**
   - Maximum number of invalid method calls (meaning the ones which are still present in the method queue even after the client has disconnected) and active method calls (meaning the ones in pending requests container or in pending replies) must not exceed PIPC_MAX_PENDING_RPC_REQUESTS, which is 64.
* **Possible Workarounds:** none

.. _ARAONPIPCD_BOUNDARIES:

AraOnPipcd daemon boundaries
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **Detailed Description:** The AraOnPipcd daemon has maximum limits set for the number of processes and connections supported.
* **Problem Context:** PIPC provides the general IPC communication middleware, thus the limits apply to all processes and communication connections.
* **Impact:**
   - Maximum number of processes managed by PIPC daemon is 255.
   - Maximum number of user processes connected to one process is 63.
   - Maximum number of paired connections between processes is 1024.
   - Maximum number of service components which can be managed by the daemon during runtime is 512. A service component can be an Event or a Method. A field is counted as the number of used components (notifier, getter, setter).
* **Possible Workarounds:** none


COM someip_domain_gateway daemon boundaries
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **Detailed Description:** The someip_domain_gateway daemon has maximum limits set for the number of processes and connections supported.
* **Problem Context:** The someip_domain_gateway deamon process underlies the same limits as any other process communicating via IPC. The reason are the central mechanisms enforced by the AraOnPipcd.
* **Impact:**
   - Maximum number of user processes connected to the someip_domain_gateway daemon process is 63.
* **Possible Workarounds:** none

COM/PIPC UserLib boundaries
^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **Detailed Description:** The COM User Library has maximum limits set for the number of processes, connections and object caches supported.
* **Problem Context:** The COM User Lib also includes PIPC limits. These limits affect the number of processes and connections supported by the COM User Lib.
* **Impact:**
   - Maximum number of concurrent method requests in the UserLibs method-server queue is 64.
   - Maximum number of concurrent method requests in the UserLibs method-client queue is 20.
   - Maximum number of concurrent event notifications in the UserLibs provider event queue is 20, subscriber event queue is 10.
   - Maximum number of valid sample pointers on the event receiver side is 10, on the event sender side only one sample can be assigned and not yet sent.
   - In the "always serialized" setting, the queue contains samples that have been sent but not yet deserialized and cannot yet be used by the user code (the space for the usable objects that are accessible via sample pointers is independent of the queue).
* **Possible Workarounds:** none


COM service_discovery boundaries
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* **Detailed Description:** The COM Service Discovery has maximum limits set for the number of services and instances registered at the same time.
* **Problem Context:** For a static memory allocation of registered services and instances fixed numbers for those 2 were chosen to be supported.
* **Impact:**
   - Maximum number of registered services is 512.
   - Maximum number of registered instances is 512.
* **Possible Workarounds:** none

* **Detailed Description:** The COM Service Discovery has maximum limits set for the number of pending and startFindService requests which can be made at the same time.
* **Problem Context:** For a static memory allocation of the requests, fixed numbers for those 2 were chosen to be supported.
* **Impact:**
   - Maximum number of pending requests is 512.
   - Maximum number of startFindService requests is 512.
* **Possible Workarounds:** none
