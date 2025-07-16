sd
##

The sd component includes functionalities to enable Discovery of AUTOSAR services. It currently contains the following parts:

- Message protocol for Client & Server
- A Client & a GatewayClient class
- A Runtime class
- A Server class

The Runtime class incorporates a Client for IPC deployment and a GatewayClient for SOME/IP deployment.
It resolves a Service Discovery transmission to a message to be sent via a Client with the help of the service's configuration.


Service Discovery ARA vs. PIPC
******************************

While in PIPC the Service Discovery works on the granularity of single entities, *AUTOSAR's* Service Discovery
is based on Services being offered. Each service in AUTOSAR can consist of 0..n PIPC entities.

We use the term ServiceDeploymentId to identify such an AUTOSAR service.
It consists of the ARA Service Id and Instance Id (additionally Major & Minor Version for SOME/IP deployments) and can be seen as subsets of the ProviderIds defined in binding_pipc:
The Component Id is not required, as the ServiceDeployment represents the group of all PIPC entities which the Service is composed of.
Also the context is not required, since it is defined by the deployment context of the ServiceDeployment.

For example:

- If a IPC deployment is used for the Service, the ARA SD Runtime will send the request to the SD Server handling IPC deployments (= the ara_on_pipc_daemon)
- If a Some/Ip deployment is used, the ARA SD Runtime will send the request to the SD Server handling Some/Ip deployments (= the someip_gateway)


Required features
*****************

Service Discovery in AUTOSAR can be used in two ways:
Either via a direct call (FindService) or via a subscription mechanism with notifications about availability changes (StartFindService).
Additionally the request for availability of a Service can be done in 3 different flavors:

- Ask for exactly one Instance (InstanceId != 0xFFFFFFFF)

- Ask for a defined set of Instances (list of InstanceIds != 0xFFFFFFFF)
  
  - in the User API this is represented by using an Instance*Specifier* as input to (Start-)FindService

- Ask for all available Instances (InstanceId == 0xFFFFFFFF)


It needs to be ensured that those 3 different types of requests can be properly handled in the Message Protocol as well as the Service Discovery logic
at the SD Server & Client parts.


Design Decisions
****************

TODO: Use proper sphinx-needs element.

**Handling variable size data:**

Due to the possibility to request (and report) one to many InstanceIds in Service Discovery, request and reply data can be of variable size.
This is also represented in the COM API by using data types like InstanceIdentifierContainer.

Packets sent via PIPC's PIMP sockets have a limited size of xx Byte depending on the PIPC configuration. Since there is no transport layer protocol available to send messages
which span over multiple packets, the variable size data needs to be considered in the definition of the Service Discovery Message Protocol.
For this reason any message which could be of variable size contains the first InstanceId and a counter for remaining InstanceIds,
followup messages each contain up to ca. [max_msg_payload_size]/[sizeof(InstanceId + MinorVersion + minimumMinorVersionFlag)] InstanceIds
and keep getting sent until all InstanceIds are transmitted.
The minimumMinorVersionFlag is contained only in the Client Messages. When versionDrivenFindBehavior is set to minimumMinorVersion, minimumMinorVersionFlag is set to true.


**Concurrency considerations:**

On the User side the data needs to be split during the send process and merged again during the receive process.
Since Service Discovery is not considered to be a performance-critical functionality, the goal is to keep the implementation as simple as possible:

- The receiver part shall not have to worry about managing multiple requests or replies at the same time
  
  - If a request or reply consists of multiple messages, the messages shall not intertwine with ones from another request or reply
  
  - This means sending any ARA SD multi-part messages needs to be protected by a mutex

- The first message of a request contains only one InstanceIdentifier, followup messages contain the remaining InstanceIdentifiers

Since all communication regarding Service Discovery is done under a mutex, replies to requests used in the context of synchronuous calls do not
require any information to refer to the previous request. The reply can simply be mapped by reading the next message(s) from the socket,
blocking the receiver until the complete message is succesfully received.

The handling of multi-part request messages in the Server follows an exception to this rule:

It must not block on the reception of such messages, as an untrusted App could lead the Server into a deadlock.
Therefore the Server contains a list of pending requests, so it can immediately unblock after receiving a part of a message
and be ready for another Client.


**Race conditions:**

Due to the asynchronous nature of the StartFindService-related behavior, it could happen that a Runtime user acquires the mutex, sends a request
and is then confronted with a reply to one or more availability updates from previous StartFindService requests.

The Runtime logic accounts for this possibility by using a separate buffer for received replies, which does not get overriden when receiving
notifications. During a synchronuous IPC call to the server, all reply data is copied to the stack before releasing the mutex used for the request-reply
transaction.

More information can be found in the doxygen of the Client class.


**Implementation of user-defined data types:**

FindServiceHandle:
This handle is needed to refer to a previous StartFindServiceRequest and as input to a StopFindServiceRequest.
It contains an id which is assigned by the Server ands needs to be remembered by the Client.
In order to use only one FindServiceDispatcher in the Runtime to handle all service availability updates, the FindServiceHandle contains
both the id of the server and the binding deployment it responds to.


**Integration of the ARA SD extensions:**

We need one SD Server per deployment type which is supported in ARA COM. It makes sense (architecture- and resource-wise) to integrate these SD Servers into
processes handling similar tasks, which are already in use by the COM Middleware, instead of introducing additional processes:

- For IPC deployments the ARA SD extension can be added to the pipc_daemon, resulting in an **ara_on_pipc_daemon**.
  The ara_on_pipc_daemon handles ARA SD for IPC deployment & PIPC SD
- For Some/Ip deployments the ARA SD extension can be added to the someip_gateway.
  The someip_gateway handles ARA SD for Some/Ip deployment and manage the Proxy & Skeleton Delegates


Message Protocol
****************

The following messages are implemented for Service Discovery.

.. list-table:: Client Messages
   :header-rows: 1
   :width: 100%

   * - Name
     - Context
     - Contents
   * - RegisterServiceRequest
     - Request the Server to register a Service (for later offering)
     - ServiceId, MajorVersion, InstanceId & MinorVersion
   * - UnregisterServiceNotification
     - Notify the Server that a Service has been removed 
     - ServiceId, MajorVersion, InstanceId & MinorVersion
   * - StartOfferServiceNotification
     - Notify the Server that a (previously registered) Service is now available
     - ServiceId, MajorVersion, InstanceId & MinorVersion
   * - StopOfferServiceNotification
     - Notify the Server that a (previously registered) Service is not available anymore
     - ServiceId, MajorVersion, InstanceId & MinorVersion
   * - FindServiceRequest
     - Request the Server to report a list of available instances of a given Service
     - | ServiceId, MajorVersion, first InstanceId, first MinorVersion, 
       | first minimumMinorVersionFlag & remaining no. of requested InstanceIds
   * - StartFindServiceRequest
     - | Request the Server to report a list of available instances of a given Service
       | and keep sending updates if availability changes
     - | ServiceId, MajorVersion, first InstanceId, first MinorVersion, 
       | first minimumMinorVersionFlag & remaining no. of requested InstanceIds
   * - StopFindServiceNotification
     - Notify the Server that it can stop sending updates from a previous StartFindServiceRequest
     - The FindServiceHandle of the related StartFindServiceRequest
   * - VersionedInstanceIdList
     - A followup message to FindServiceRequest or StartFindServiceRequest, if more than 1 InstanceId is requested
     - Up to 3 InstanceIds, MinorVersions & minimumMinorVersionFlags
   * - SyncIndication
     - Request a synchronization with the server
     - No content


.. list-table:: Server Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - RegisterServiceReply
     - Answer to a previous RegisterProviderRequest
     - ComErrc
   * - FindServiceReply
     - Answer to a previous FindServiceRequest
     - | ComErrc, InstanceId, MinorVersion and 
       | the remaining no. of available InstanceIds
   * - StartFindServiceReply
     - Answer to a previous StartFindServiceRequest
     - ComErrc and the assigned FindServiceHandle
   * - FindServiceNotification
     - Notify a Client about Service availability changes
     - | InstanceId, MinorVersion, FindServiceHandle and 
       | the remaining no. of available InstanceIds
   * - VersionedInstanceIdList
     - A followup message to FindServiceReply or FindServiceNotification, if more than 1 InstanceId is reported
     - Up to 3 InstanceIds and MinorVersions
   * - SyncAcknowledge
     - Answer that a to a previous SyncIndication
     - No content


Edge cases for requests and replies:

- If requesting all available instances, InstanceId is set to 0xFFFFFFFF and remainingInstanceIds is set to 0
- If reporting no instances available, InstanceId is set to 0xFFFFFFFF and remainingInstanceIds is set to 0


Example
*******

The basic scenario of Service Discovery is the following: There is a Service Provider (= Skeleton) in one process, which offers a service. 
There is also a Service User (= Proxy) in another process, which wants to get the information whether the Service is available, so it can connect to it.

What happens, when the Skeleton starts up?

- it sends a RegisterServiceRequest to the Server
- the Server stores the Provider's information (ServiceDeploymentId of the Service & Socket of the Provider) and replies with RegisterServiceReply
- the Provider later sends a StartOfferServiceNotification to the Server, signaling that the registered Service Instance is available
- from this point on, the Server resolves incoming FindService- or StartFindServiceRequests with the information it got from the Provider

What happens, when the Proxy wants to start up?

- it sends a FindService- or StartFindServiceRequest to the Server
- the Server replies with a list of currently available (= offered) service deployments
- the User selects a ServiceHandle and creates the Proxy for it
- if the User sent a StartFindServiceRequest, the Server additionally stores the User's information for later notifications of offer state changes
- if a new Service Provider offers a Service or stops offering, the Server will send updates to the Service User about this


Detailed Design
***************

IRuntime
========

The ARA SD IRuntime interface serves as base for all implementations of Runtimes. It provides callbacks to register Skeletons & Proxies,
initiate (Start-)FindService requests etc.

.. uml:: Sd_IRuntime_Class.puml


Runtime, Clients & FindServiceDispatcher
========================================

The ARA SD Runtime offers callback functions to Skeletons & Proxies, which trigger a communication from the SD Clients lying in
the Runtime to some SD Server in another Process (e.g. ara_on_pipc_daemon or someip_gateway).

Apart from the handling of callback functions, the Runtime also contains a list of active FindServiceHandles and associated FindServiceHandlers,
which it needs to map FindServiceNotifications from the Server.

The Runtime also includes a mechanism to set up a synchronization point with the SD server via the sdSync() method.
The method sends a SyncIndication message to the server and blocks until the server's SyncAcknowledge message is received.
This mechanism can be utilized to make sure all previous messages have been processed by the server.
As this implicitly leads to a flush of the SD socket's rx channel, it can also be utilized to reduce backpressure on the SD socket.

.. uml:: Sd_Runtime_Classes.puml

Note that the dispatch handling of calls to FindServiceHandlers is done in the separate FindServiceDispatcher class.
The FindServiceHandlers are called asynchronously in a separate thread to make sure that no user code runs in the middleware's
thread handling incoming SD messages.

A single thread handles FindServiceHandler invocations in FIFO order. The thread is running event-based, this means activations are triggered as soon as
as FindServiceNotifications have been received by the Runtime.


Server
======

The ARA SD Server contains a list of available Service Deployments with related info such as their offer state and which apps are interested
in receiving availability updates.

The ARA SD Server is constructed by passing it the following items from the PIPC layer:

- the Port used for SD
- the PIPC Runtime, which will be used to address the MsgDispatcher

.. uml:: Sd_Server_Classes.puml


**Skeleton sequence:**

An example for typical usage scenarios of a Skeleton is shown in the next sequence diagram:

The call to the Runtime's registerSkeleton() function in the constructor triggers a request to the Server to reserve the ServiceId, MajorVersion and InstanceId tuple
for the requesting process, making it the official Provider of the given Service instance.

Offering the service activates it to be considered for FindService requests. Any pending requests will be resolved at that time.

Deconstruction leads to the removal of the Service Deployment from the Server's registry.
In case the Service was offered before, an availability update will be sent to the active requesters.


.. uml:: Sd_Skeleton_Sequence.puml


**Proxy sequence:**

Below diagram shows typical usage Scenarios of a Proxy. The diagram includes a simple case of FindService, where
a single InstanceId is requested and can be immediately resolved (due to the Skeleton already available).

.. uml:: Sd_Proxy_Sequence.puml


*Limitations:*

AUTOSAR expects two potential errors during proxy creation: kErroneousFileHandle & kGrantEnforcementError.
Reporting an erroneous handle is currently not possible, as this would require a check whether the InstanceId in the
Handle has been configured in the manifest. For IPC deployments we do not have such a configuration yet.
Reporting a kGrantEnforcementError requires the SD Server to be able to perform a check, but IAM is not yet implemented.

Although the support for such error checks is not yet given, the Runtime offers a stubbed callback 'registerProxy' to support
Proxy-related initialization logic in the future.


**Start-/StopFindService sequence:**

As the Start- and StopFindService requests are more complex, the next diagram illustrates an example,
where a Proxy requests multiple InstanceIds. In contrast to the previous diagram, requesting the availability of
multiple InstanceIds requires the SD Client to send multiple messages to the Server. In the same way, if the availability
update contains more than one InstanceId, also the Server will have to send multiple messages back.

.. uml:: Sd_StartStopFindService_Sequence.puml


*Open Points:*

**Central vs. distributed registry:**

Pros of distributed registry:

- Less forwarding inside: Delegates can directly register themselves without IPC to the daemon
- Less forwarding outside: The GW can directly update the states instead of forwarding to the daemon
- The registry doesn't need to be synchronized with the daemon

-> If we ever want to make FindService calls for Some/Ip work upon the first invocation, this is crucial.
   Otherwise the complete registry (of the network!) would need to be duplicated


Cons: Mainly about implementation effort (no strict blockers)

- The GW is an unsafe App, for registration Apps need to block on the GW

-> we could say that this is happening only during initialization, nothing's going to crash later

- If the GW crashes, the whole Registry and state of FindServiceNotification handlers is lost

-> Recovery complexity: User Apps need to participate in Registry Recovery

- StartFindService complexity: Handling multiple bindings for a StartFindService call needs to be handled by the Runtime(s)


**Fault Recovery:**

- Crashing apps need to be handled (react to SocketOfflineNotification)


**Runtime & Server instantiation:**

The SD Components are designed to work with & in the ara_on_pipc_daemon, where the SD Socket to be used is already known and the Server lying in the daemon
is always available. This will not be the case for a SD Server running in the someip_gateway.

For this reason the SD Server & Runtime are extended to adhere to PIPC's IApp interface and use PIPC SD to find each other.
In this case the someip_gateway registers itself as Provider at the PIPC daemon. The daemon handles the setup of the PIMP sockets between gateway
and other apps and informs the interested apps once the gateway is available.

The ProviderId of the SD Server is specified in a context separate from IPC & SOME/IP in order to not collide with other components.

Content the ProviderId of the SD Server for Some/Ip deployments:

- ServiceId: 0x0000000000000001
- InstanceId: 0x00000000
- ComponentId: 0x0000
- TypeId: 0x00


API (doxygen)
=============


TODO
