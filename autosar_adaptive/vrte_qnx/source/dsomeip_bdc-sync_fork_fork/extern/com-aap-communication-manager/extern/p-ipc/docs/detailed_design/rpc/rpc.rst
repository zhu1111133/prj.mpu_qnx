rpc
###

The rpc component provides the app layer and corresponding RpcServer and RpcClient classes to support RPC communication,
with and without zero-copy messaging. Think about RPC as calling a given method remotely, RpcClient being the caller and RpcServer the executor of the method.

The API provided by PIPC is designed to provide a trade-off between encapsulation of RPC implementation details and degrees of freedom
for implementing the dynamics of method handling. 
For example, RpcClient *does not* provide a ready-to-use API to call a function remotely. Instead it allows the user to treat sending requests and handling replies separately.
A request can be sent via an API call; for reply handling a callback needs to be registered, which the user can combine
with any desired dynamics for handling RPC requests. This way the user can implement what is needed based on the use case:
From simple synchronous, blocking RPC calls to more sophisticated async versions, e.g. by using futures.


Message Protocol
****************

RPC re-uses the Provider & User classes and the associated message protocol up to the session layer.
Messages passed via the control link are not enhanced on the app layer, requests and replies for Remote Procedure Calls
are exchanged via data link.

The following messages are used as payloads for the RPC datagrams:

.. list-table:: Rpc Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - RpcRequest
     - Send a request from RpcClient to RpcServer
     - Session Id, Request Id & Request Data
   * - RpcReply
     - Send a reply from RpcServer to RpcClient
     - Request Id & Reply Data

In case of zero-copy messaging, the request & reply data are exchanged via loanIds, which refer to corresponding samples in the client's SamplePool.

.. uml:: RpcMsg_Classes.puml


Classes
********

Overview of the main classes for RpcServers and RpcClients:

**RpcClient:**

*Self-contained messaging:*

RpcClient inherits from the User class, which defines all required functionality up to the session layer.
Additional functionality specific for the RPC app layer is not required. Calls can be initiated when the following prerequisites are met:

- the client has successfully connected to the server
- a *RequestReceivedCbk* has been registered

A request can be triggered by calling sendRequest with the input data of type TReq.
The middleware sends a request message of type RpcRequest<TReq> to the server.
The sendRequest method sets a RequestId as output variable, which needs to be remembered for mapping reply messages.

At a later point in time the client receives a reply from the server, which is forwarded to the RequestReceivedCbk.
The RequestReceivedCbk gets the method's output data of type Optional<TRep> together with the RequestId of the related request.
If the Optional is empty, this means the server did not have sufficient resources to consider the request and thus dropped it.


*Zero-copy messaging:*

The APIs for zero-copy messaging are extended in a similar way it's done for Pub/Sub.
The Creditor and SamplePool classes are part of the client side, as each client has a separate shmem segment.
The size of the SamplePool can be configured in the client constructor.
LoanRpcClientBase initializes the SamplePool at the same time it gets initialized with the server's endpoint information.
The segment name used for the SamplePool is defined by the naming convention <ProviderId>_<NodeId>_<ClientSrcPort>, in detail:

- ProviderId being the Id used to connect to the server
- NodeId being the Id of the process assigned by the Runtime
- ClientSrcPort being the port the client uses to receive incoming server messages

This way the segment name is always unique, even if multiple clients to the same server exist in one process.

Samples are allocated upon sending a request and the request data is copied into a sample.
The request with the sample data is sent to the server via a loan message of type RpcRequest<LoanId>.


.. uml:: RpcClient_Classes.puml



**RpcServer:**

*Self-contained messaging:*

RpcServer inherits from the Provider class, which defines all required functionality up to the session layer.
Additional functionality specific for the RPC app layer is not required. The server can start servicing requests when the following prerequisites are met:

- the layers up to the session layer are initialized properly
- an *Executor* has been registered

Incoming request messages of the clients are queued internally into the pendingRequests member variable upon reception, the queue elements are of type Optional<RpcRequest<TReq>>.
Optional is used to invalidate pending request(s) of a client, which has shut down before its request(s) could be processed. This way we don't have to do potential deletions from
the middle of the queue (just a simple approach, this can also be changed later).

The method processNextRequest() pops the next outstanding request, calls it with the registered executor and then sends the reply back to the client.
The user of RpcServer can optionally register a RequestReceivedCbk, which gets called everytime a pending request has been queued.


*Zero-copy messaging:*

In case zero-copy messaging is used, the RpcServer has to manage the additional shmem segments associated with the clients.
Since each client uses a different SamplePool for communication, the server has one Debitor object for each client.
The SampleStorage of the client is opened upon a successful connection request. Similar to the client, the server has all available at the time of the connection
request in order to construct the name of the segment name used for the client's SamplePool.

Incoming request messages contain loan Ids instead of the immediate request data.
The zero-copy server has a pendingRequests queue like before, but with queue elements of type Optional<RpcRequest<LoanId>>.

The method processNextRequest() takes care of the required conversion from a loan Id to a LoanedSamplePtr and transparently passes a reference to the
location of the request data to the executor.


.. uml:: RpcServer_Classes.puml


Sequence Diagrams
******************

The following diagram shows an example of performing a Remote Procedure Call with self-contained messaging.
It shows all involved RPC components and the required user interaction. Note that initialization steps for the session layer are left out,
detailed diagrams for this are available in :doc:`../session/session`.

.. uml:: Rpc_Sequence.puml


The next diagram shows how RPC is working together with zero-copy messaging. Using the allocate() API for sending requests is optional;
it supports also the same APIs as self-contained messaging, in which case there is no practical difference from the user perspective.

Note that the actual implementations are within the ...Base and ...Untyped classes, while the templated classes LoanClient & LoanServer
act as type-safe front-ends ready to be used. This technique is applied to prevent code duplication from the template parameters and
provide binding implementors the necessary freedom to implement RPC with dynamic size use cases (e.g. serialized data).

.. uml:: RpcZeroCopy_Sequence.puml

Invariants
**********

- PIPC_MAX_PENDING_RPC_REQUESTS (64) should define now the number of active method calls. This only applies to non fire and forget methods.

A counter (validRequestCnt) has been implemented to keep track of the calls stored in pendingRequests and the ones which are currently being processed. When the limit is reached, no more requests are allowed.

- PIPC_MAX_PENDING_RPC_REQUESTS (64) is the maximum number of entries for a method in the skeleton method queue.

A counter (invalidRequestCnt) has been implemented to track the invalid calls left in the method queue after the client has disconnected. When the limit is reached, no more requests are allowed.

API (doxygen)
*************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1rpc.html>`_.


Thoughts about RPC Handling (old info)
**************************************

**TODO: Check later what we want to keep of this reasoning**

We need a minimal set of requirements in order to handle RPC calls:

Each request must be mappable to its associated RPC client.
  If we don't have such a mapping mechanism, we would not be able to identify the client's endpoint for the later reply.
  We can either use the client's source port or the client's session Id. The session Id is preferred due to O(1)
  lookup of its endpoint, otherwise we have to search for the client in the endpoint list.
Received requests must be processed and replied to.
  Kind of obvious, the requirement should specify how exactly we want to treat requests, like allow only single requests
  or multiple etc.
Each reply must be mappable to its associated request.
  If we don't have such a mapping mechanism, we would only be able to support one pending request at a point in time.
  We can use sequence counters to create this kind of mapping. The request states a sequence counter, which the reply
  will have to repeat.

These requirements lead to substantial questions about the public API for RPC handling.
We need to find out how much of the RPC handling we want to handle inside of PIPC and how much we want to expose for now...


**Minimum implementation**:

Providing a minimum implementation in this case means providing a low-level API and not defining any specifics for the dynamics of RPC handling.

The user of RpcClient calls an API sendRequest(const TReq&, SeqCnt&) with the request data as input parameter and 
a sequence counter of the sent request as output parameter. It is the responsibility of the user to
remember the sequence counter for handling the reply at a later point in time. Handling replies is done by registering
a Function<void(const RpcReply<TRep>&)> RequestReceivedCbk. RpcReply<TRep> contains the reply data as well as the sequence counter
for matching the reply to a request. Session Id is not required at the client side, but we can include it for additional plausbilization
and to keep the same header structure for request and reply message.

The user of RpcServer registers a Function<void(const RpcRequest<TReq>&)> requestHandler, where RpcRequest contains
the request data, a sequence counter as well as a session Id. The session Id identifies the RpcClient, both sequence counter & session Id
need to be remembered by the user and stated when sending the reply.
When the reply is ready to be transmitted, the user of RpcServer calls the method sendReply(const TRep&, SeqCnt, SessionId).

*Benefits:*

Providing a minimal, low-level API leaves many choices to the user, so it gives the highest degrees of freedom.

*Limitations & Drawbacks:*

With great freedom comes great responsibility... RPC becomes practically unusable without additional implementations, this makes the RPC middleware incomplete.
The user is confronted with implementation details of PIPC like the session Id and sequence counter.
Some plausibility checks are also not handled in the PIPC middleware this way. Received messages can be checked for plausibility up to the session layer,
but app layer checks like the sequence counter (e.g. does the reply's seq cnt match a previous pending request?) are delegated to the user.

This also leads to some risky scenarios, for example:
Let the user of RpcServer buffer a request of a given RpcClient, which goes offline before the request is processed. The user does not get informed about this,
so it will process the request and invoke the sendReply method at a later point in time. Best case the RpcServer drops the reply due to an invalid session Id,
worst case the reply is sent & misaligned with an unrelated request from a different RpcClient at a later point in time (unlikely, though).

Those scenarios could be circumvented by providing disconnect notifications from the session layer toward the upper layer. Such a mechanism already
exists in the protocol stack, but that notification includes the PtpEndpoint that is invalidated. The notification would need to be adapted to a
simpler functionality, like being able to regster a callback, that has the to-be-invalidated session Id as input variable.

A general drawback of letting PIPC not handle RPC functionality completely is that we cannot give guarantees about what works and what not for RPC.
For example, PIPC cannot give full FFI guarantees, the responsibility of priorizing requests and even having sufficient queue sizes for pending requests
is delegated to the user.


**Maximum implementation**:

Providing a maximum implementation in this case means providing a high-level API and taking over all important implementation details of RPC within the PIPC middleware.
In principle this is closer to how Pub/Sub is implemented with respect to the ARA API.

The user of RpcClient invokes a call operator Future<TRep> operator()(TReq0, TReq1, TReq2, ...) on the object with the method's input parameters and receives a future with the result type.
Handling replies is done internally by PIPC, the user only needs to wait until the future becomes ready.

The user of RpcServer registers a Function<void(const TReq&, TRep&)>, which is called whenever a request is present.
If we want to support different processing modes such as polling, sequential & concurrent, we have to provide implementations for those
in the middleware. As this is a common requirement for handling RPC, it does make sense to let PIPC support this stuff out of the box.

*Benefits:*

Critical parts of RPC handling are managed inside of the middleware. The RPC implementation is also usable in standalone mode.

*Limitations & Drawbacks:*

The set of supported features has to be determined in PIPC, as the API is not as open as with a minimum implementation.
We couldn't support COM's method queues within PIPC for now. They are also defined per skeleton and hard to map to PIPC single methods.
PIPC would need some feature which enables sophisticated configuration of worker threads to certain tasks like method handling
(and best case is compatible with ARA's execution contexts), which requires more architecture work.

Using futures directly in the RpcClient API is also not favorable for use cases such as binding RPC to a transmission, that requires serialization
of the data. In this case we would need two futures: One for setting the serialized output data inside of the binding, another one for setting the actual, deserialized output data
for the user.


**Conclusion**:

Try to find a solution in-between a minimum & maximum implementation. Let's try to define some key points:

No exposure of PIPC details like session Id & sequence counter.
  Confronting the user with this is not a good interface cut.
No definition of RPC dynamics like processing modes in PIPC.
  We can't do this, as it requires more architectural work and general feasibility is not clear.


*Solution approach:*

- Base is a minimum implementation. Hacky solution, but RPC inside of PIPC stays clean and things like STL containers etc. remain in COM.
  This should also work quite similar to the current COM code:
  COM gets called with a request message, put the payload onto the heap (as its size is different for different methods) and push it into the method queue for later processing.
  Also push a pointer to the RpcServer together with a request, so we don't need a separate map with processing functions.
  RpcServer has a processRequest(const RpcRequest&) method to trigger processing.

  - Not sure if taking on the improvement below isn't already easier for implementation. Just start with a MpScQueue + mutex as MpMcQueue.

- Improvement: Provide a processNextRequest() method within RpcServer, buffer pending requests in a queue within RpcServer

  - Similar to Pub/Sub API: Incoming data is always buffered first, this already represents support for polling mode. We can additionally register a receiveHandler to
    enable event-based method handling and interface it with COM's method queue this way.

  - Removes the necessity of using heap storage for the payload in COM's method queue.
    The method queue only needs to store processRequest invocations.
    This will require a MPMC queue: Filling is possible from multiple clients, while the method queue within COM can lead to concurrent pops.

  - **This would already hide PIPC implementation details sufficiently at the server side.**

- Improvement: Replace sendRequest & registerRequestReceivedCbk with high-level calling API returning futures within RpcClient.

  - Moves the parts relevant for the middleware handling back into PIPC, like seq cnt plausibilization.

  - **This would already hide PIPC implementation details sufficiently at the client side.**
  
  - TODO API compatibility: std::future is not ara::core::future! Can we move a std::future into ara::core::future or provide some other means
    to solve this problem?


*Solution proposal:*

- Implement RpcServer with a MpMcQueue and a processNextRequest() method. MpMcQueue shall be implemented with MpScQueue + mutex and improved later.

  - TODO: For disconnect scenarios we still need list-like behavior with deletion of entries in the middle.
    Easy alternative (as lock-free lists look very complex): Use optional to invalidate pending requests.
  
- Implementation of RpcClient depends on how easily the API compatibility issue can be solved.


Integration with ARA::COM
*************************

The overall result should consider keeping support for existing method modes, namely the method queue & thread pool from COM.
At first glance it's not clear how much of the existing implementation can really be taken over, as the classes from COM look
highly intertwined with the old method transport binding (e.g. duplicate ipc & sip ids). 
Also for some reason the execute callback functions are detached from the binding classes and put into a map, not sure
if this is really a good idea and how much effort is required trying to fit PIPC design into the com code vs. rethinking the design 
and adapting the method queue accordingly (which needs to be adapted anyway).


**Binding RpcClient to ARA:**

We need to manage a list of ara::core::Futures with associated RequestIds in the binding class.
The list shall get a new item for every call to sendRequest.
The RequestReceivedCbk shall find the entry with matching RequestId and can then set the future with the received
output data accordingly.


**Binding RpcServer to ARA:**

We need to manage a queue of invocations of processNextRequest() methods. This queue can be on any level (Method, Skeleton, Process),
as long as we can register a RequestReceivedCbk, which is able to push an execution Command into the desired queue.

Client disconnect & shutdown can be handled internally by invalidating pending requests. The invocations still remain in the queue outside of
RpcServer, but the invalidation will only lead to the invalid entry being pushed out of the queue, without actual request processing.


Zero-Copy Challenges
********************

As the RPC concept includes one shared memory segment per server<->client pair, handling of the segments is more complicated.
We need to take care of a couple of points to enable proper segment mapping throughout the middleware.


*Naming of shmem segments:*

Names were unique for Pub/Sub when using the ProviderId, for RPC we need ProviderId + suffix.
The suffix needs to be determined by the daemon, as it is the only instance that is aware of all existing segments.

We can use the following naming convention to enable unique shmem segment names: <ProviderId>_<ProcSocketIdx>.
ProviderId is the ProviderId of the RpcServer, ProcSocketIdx is the index of the socket connecting the RpcClient to the RpcServer.


*Providing shmem segment info to the RpcServer.*

When an RpcClient requests to connect, the RpcServer needs to open the shmem segment upon connection. How does the RpcServer get to know the suffix part of the segment name?
We could state the RpcClient's suffix in the connection request somehow. That doesn't sound too clean at first, as the shared memory
segment is housed at the app layer, not the session layer. But a 'generic wildcar parameter' in a connection request, which is forwarded for processing to the app layer,
could have some nice features: We can use it for the shmem segment suffix in RPC and in Pub/Sub for a followup action like *immediate subscription on successful connection*.

The easiest solution for now would be to simply derive the suffix from the socket, though. If we follow the proposed naming convention, the RpcServer
can construct the shmem segment name from its ProviderId and the client's socket Id. No additional means required in the communication protocol.


*Multiple RpcClients within one process:*

This scenario needs special attention; either the daemon has to be able to assign multiple shmem segments or the clients have to share one shmem segment.

If the daemon has to assign multiple shmem segments, we need to be aware of when to ask for an additional segment. 
The daemon doesn't know it, so the runtime has to use something like an incrementing counter as an additional suffix and keep track when to increment and ask for a new segment
(a new RpcClient came up) and when not to (an existing shmem segment is reusable). Additionally the RpcClient then has to tell the RpcServer which suffix to take.

If clients have to share one shmem segment, the scenario becomes easier. The connection protocol doesn't require enhancements and the daemon doesn't need to map multiple shmem segments.
The runtime still needs to be aware that a shmem segment already exists and is in use, though. We can follow 2 solution approaches:

- Put the whole SamplePool into shared memory

  - The runtime would tell the first RpcClient to create the SamplePool and the next ones to only open it.
    Might require some re-thinking of the loan classes, but could be beneficial for some restart scenarios as sample info can be retained.

- Use a shared pointer for SamplePools within RpcClient, let the runtime dirigate whether to create a new or reference an existing one.
  
  - Not a good solution due to dynamic memory usage. This would be great if we alredy had a nice 'static heap' concept, though.
    
- The runtime owns the SamplePool, the RpcClients reference it.
    
  - Not a good solution due to memory preallocation for xxx SamplePools. But might be okay as first shot if the other things are too complicated.


**TODOs:**

- SD Protocol: We need to state the port when calling startFindProvider.
- Constructor parameter with size overrides for LoanRpcClientBase & LoanRpcServerBase classes
