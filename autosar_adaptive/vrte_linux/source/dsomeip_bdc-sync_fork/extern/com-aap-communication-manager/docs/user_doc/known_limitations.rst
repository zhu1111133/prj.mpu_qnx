Known Limitations
===================

This section provides information on known limitations which describe non intuitive behavior which should be made transparent to the User for ARA::COM.

General Restrictions/Issues
^^^^^^^^^^^^^^^^^^^^^^^^^^^

- Buffer Sizes are mostly hard coded: e.g. number of cache entries in senders and receivers (events), method transport infrastructure and gateway buffering. In case of buffer overflow this may lead to message loss or deadlocks
- Due to not complete verification of implemented functionalities in all use cases, potential erroneous behavior, like incorrect sequence of messages, delay or loss of information, repetition, insertion, incorrect addressing or corruption of information might be observed during the start or operation of the system. Such cases will be detected and an E2E error message will be created. 
  System shall consider required actions from application side to handle those errors, like technical deactivation e.g. stop event subscribing when an error occurs.


ARA::COM API usage restrictions
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- If the application is not started by EXM, ara::Runtime::GetInstance() method must be called once in the application before instantiating either Skleton or Proxy to initialize runtime.
- The following APIs are not supported.

   - Create()
   - GetHandle()

- The errorcode other than the following APIs are not supported.

   - Allocate()
   - OfferService()
   - GetNewSamples()
   - ResolveInstanceIDs()

- Error check shown as following.

   - For any specific error returned by a Skeleton Method, the Proxy Method will set the promise to a generic code Errc::kNetworkBindingFailure.

- InstanceSpecifiers for a given Proxy or Skeleton can not be resolved successfully, if ResolveInstanceIDs(...) is called before the Skeleton's construction with an InstanceSpecifier or Proxy's (Start-)FindService call with an InstanceSpecifier.


PIPC Migration
^^^^^^^^^^^^^^^

Please also refer to our PIPC Migration notes

Brief summary:

- If a method, event or field needs more than 10 KB in data-size it has to be annotated in the hadl, otherwise only 10 KB will be available. Larger datatype transport is impossible without annotation and results in an error message at runtime.
- Instance names are no longer transferred between applications in case of IPC bindings, only the hash is transferred. Instance ID comparisons have to respect this.


Events
^^^^^^^^

- The handling of a subscription state across machines may be inconsistent (i.e. the subscription state of an event offered via SOME/IP may not be propagated correctly to the offering application)
  (fixed but not completely tested yet)
- The serialized event transfer only supports cache sizes up to 10 entries.
- Too slow/rare execution of the event receivers (with respect to the sending speed) might lead to data-loss, blocked dataflow to other receivers from the same sender or sender allocation failures.


Methods 
^^^^^^^^

- The return type of a method cannot be ara::core::future<void>.
- Application errors cannot be transmitted back to the caller. If an error is received on skeleton side, a generic error code is sent back to the caller.
- The callback registered to a future returned by an ara::com method call (via then()) should not contain calls to com-interfaces and should also be lightweight, otherwise other com-mechanisms within the same process might be delayed or even a deadlock might occur.


Fields
^^^^^^^^

- The field property is not guaranteed (i.e. a field may be offered without the provision of an initial value)
- Provide RegisterGetHandler() to an application even if Field Getter is disabled.
- Generated error when deleting the SOME/IP information of Field Notification.


Configuration
^^^^^^^^^^^^^

- For each required service the used service instances (InstanceIDs) need to be part of the configuration and cannot be learned at runtime. If no instanceID can be obtained from configuration an instanceID of "0" is taken.
- Same interface cannot be refered from multiple services.
- Explicit MultiBinding is not supported (i.e. an IPC and SOME/IP deployment of the same service). However, as the transport mechanism for ara::com always is PIPC (either between the two different applications or between the user application and the GW), intra-domain applications can also find and subscribe SOME/IP services.
- InstanceSpecifier cannot config multiple instance id.
- InstanceSpecifier cannot config multi-binding of IPC and SOME/IP.
- Bitfields are not supported.
- constr_1723 from the AUTOSAR_TPS_ManifestSpecification is extended here: "No two ProvidedSomeipServiceInstances shall have the same serviceInstanceId, serviceInterfaceId and majorVersion value combination during runtime on the same ECU, no matter which VLAN they are mapped to. The same restriction holds for two RequiredSomeipServiceInstances."


Serialization
^^^^^^^^^^^^^^

- Padding is not supported.
- ScaleLinearAndTexttable serialization is not supported.
- TLV (struct, method) is not supported.
- The serializer is currently not completely configurable even though these properties exist in the transformation props. The currently configurable parameters include: string, array, struct and union length fields, and size of union type selector field, byteorder
- The serialization settings have to be the same for all members of a service interface.


Type definition
^^^^^^^^^^^^^^^

- Definition of CustomCppImplementationDataType of Vector, Map and Array is not supported. In the categories VALUE and STRING users can only use the datatypes defined in the VRTE plattform datatypes.


End-2-End Protection
---------------------

- Only the profiles 4,5,6,7,11 are supported for Events and Field Notifiers
- Only the profile 4m is supported for Methods and Field Getters/Setters

Signal-2-Service
----------------

- Only events are supported.
- Each event must have only one PDU mapped
- Signals cannot be part of multiple PDUs
- For arrays only fixed size arrays are supported (Note: The AUTOSAR spec only allows arrays with data type uint_8).
- Variable-size arrays (vectors) are not supported.
- Multiple instances cannot be set for the same service interface in Java in Configurator Tool.
- Data filtering is not supported.
- Invalid signal is not supported.
- Update bit not supported.
- Deadline monitoring is not supported.
- Send mode is not supported.
- IPdu Multiplexing is not supported.
- E2EProfileCheckStatus: If a PDU contains more than one E2E Protected Signalgroup, Sample.GetE2EProfilCheckStatus() returns always the first Error. For example, if the first Signalgroup has the Error kRepeated and the second Signalgroup in the PDU kWrongSequence, that kRepeated is returned.
- GetE2EStateMachineState: If a PDU contains more than one E2E Protected Signalgroup, Event.GetE2EStateMachineState will return always the last State. It could happen that multiple transitions happen during checks. For example: If two Signalgroups are checked and the Window Size is set to one, Transitions between State could occure but just the last State is returned.

Secure communication
--------------------

- SOME/IP communication of TLS Ver1.2 is supported.
  Note: TLS and DTLS are not supported in Bosch environments.
- Cannot communicate after Reboot detection with TLS/DTLS.
  Note: TLS and DTLS are not supported in Bosch environments.
- IPSec is not supported.
- If SessionHandling is configured as INACTIVE in ApSomeipTransformationProps, then the data length (to be transmited over SOME/IP) + SecOC Authenticator length should not be greater than SOME/IP-TP segment size - in case of UDP
- Only one SecureComPropsForUdp or SecureComPropsForTcp is supported in SomeipServiceInstanceToMachineMapping 
- SecOcComPropsForMulticasts is not support in SomeipServiceInstanceToMachineMapping
- Due to limitation from security interface, all events with SecOC from a ServiceInstance shall be mapped to the same CryptoKeySlot (one CryptoKeySlot per ServiceInstance)

AccessControl
-------------

AccessControl is not supported

DDS
--------

A DDS binding is not provided

Raw Data Stream
-----------------

Raw Data Streaming is not available

Communication Group
-------------------

Communication Group is not supported.

Optional Execution Context Stream
---------------------------------

Optional Execution Context is not supported.

Marker Interface
----------------

Marker Interface is not supported.
