##########################################
Detailed Design for Binding_pipc (methods)
##########################################

MethodServer Notes
********************

**Comparison of ARA Methods to PIPC Server classes:**

In PIPC server classes with executors, the executor is designed to be called synchronously with the reply directly after the call has finished:
 
 - using Executor = utils::Command<void(utils::Placeholder&, TRep&, const TReq&)>

In ara::com the user provides an implementation for the executor and has the freedom to delay the returning of the result:

- virtual ara::core::Future<Method1Output> Method1(TArgs args...)

This leads to substantial differences between the way method execution works in PIPC and ARA:
In PIPC looking into the method's input arguments, calculating and then sending the reply all has to be done synchronously.
There is no possibility to look into the input arguments without sending a reply shortly afterwards.
This means the PIPC server implementations with executor can only be used for ARA F&F methods, while for normal methods we use the more open 
interface from the PIPC server base class with the possibility to defer setting of the method output.


Further notes going into implementation details:

**Non-serialized case:**

Steps of the sequence for non-serialized method server implementations:

- A method request arrives at the server
- The request gets put into the pendingRequests queue of the PIPC Object
- The PIPC LoanServer's requestReceivedCbk gets invoked. It pushes a command to call processNextRequest of the MethodServer
  class into the MethodQueue.

- when called, processNextRequest takes the pending request out of the pipc queue and calls the user-provided method on it

  - If the future of the method is ready, the processing is done and a reply is sent immediately
  
  - If the future is not yet ready, put it to a pending replies queue and register a then() function to handle the deferred reply

In order to support deferred method processing, the not-yet-ready future is put into a "pending replies" container until the future is set.
Since there could still be a client disconnect, we need to account for removing a pending reply from this container and protect access to it by a mutex.

The middleware registers a then() function which eventually sends the result away and removes the entry from the pending replies container.
This can happen in either context of the thread calling set_value or the thread registering the then() function.

We must keep track of how many active (in pending requests or pending replies container) and invalid (unproccesed method calls still available in the method queue of the skeleton even after proxy disconnection) method calls we have at each point in time. Their sum must be less than or equal to 64.
The tracking process is done by using two counters. This limits the number of method calls that the user can perfom.
This limitation is part of making the method-call context heap-free.
This applies to non Fire and Forget and Fire and Forget methods as well.

One edge case needs to be properly supported in order to implement this: The then() function fires immediately in the context of the registering thread.
This means we would remove the entry from the pending replies container while we access it, trying to lock a mutex we have already locked.
Consequently a recursive mutex is used to protected the pending replies container.

**Serialized case:**

List of rough steps to be done in order to implement serialized method processing:

- Same as non-serialized case, but deserialize the data into a tuple before calling the user function
  and serialize the output into the rpc sample instead of just copying it


**Method Queue:**

The method queue is designed to contain only invocations to the ARA methods, all data required to process methods is handled decentrally in the method objects.

In case a client disconnects from a method server, the PIPC layer takes care of removing pending requests from the disconnected client in the PIPC server class.
There could still be method invocations related to those disconnected clients present in the method queue, though.
So the ARA method server class needs to be prepared to be called with no actual request to be processed.

When a Method Server itself gets destroyed, it need to be assured that no pending requests are being invoked on that Method Server.
Since the Method Queue's as well as all Method Servers' lifetimes are bound to the same Skeleton, we can assure this never happens by 
stopping the Method Queue's threads in the destructor of the Skeleton.


**Design considerations for future improvements:**

*Simplification of method argument serialization & application:*

Currently the code for applying tuples to methods and doing the (de-)serialization is quite complex.
It involves the classes...

- ArgumentSerializerCarrier & ArgumentDeserializerCarrier: Linked lists of serializers or deserializers with unique pointers
- multiple callstackbuilders in the executor classes: A combination of tuple apply & deserialization for serialized use cases
- multiple callerclasses in the caller classes: A combination of tuple copy & serialization for serialized use cases

These classes can be simplified with a std::apply-like pattern for non-serialized cases and a combination of a new class (De-)SerializerRefPack
& std::apply-like pattern for serialized cases. Since the (de-)serializers do not have a state, we can instantiate static tuples of (de-)serializers
in the generated proxy cpps and pass (De-)SerializerRefPacks to the methods upon construction, which refer to the static tuples.
 
Prototypes of the new classes are already provided, the following steps need to be done in order to integrate them:

- change ISerializer & IDeserializer to be non-templated, change FTL code for serializers & deserializers accordingly
- change FTL code to generate \*RefPacks and pass them instead of the Argument(De-)SerializerCarriers


*Parallel processing of methods:*

A client disconnect could lead to an invalidation of the shmem mapping of a pipc endpoint inside of a pipc method server.
To protect against a segfault due to accessing an invalid memory address, access to the shmem data needs to be done under lock
of the pipc server's mutex. For this reason the pipc server's mutex is currently accessible via a public API.

This effectively leads to serialization of the method processing inside of one method server. This limitation needs to be resolved on the pipc
server by introducing a deferred invalidation of the shmem mapping. There we could implement a refCount for access to the shmem, which is initialized with 1.
Each time a request is taken from the pending replies queue the refCount is incremented, each time a reply is sent the refCount is decremented.
Upon client disconnect the refCount is also decremented and checked for zero. If it's zero it can be invalidated, if not it stays in a pending state.
Upon sending replies the refCount also needs to be checked. If it's zero, this means a pending invalidation can be processed.


*Shared memory implications:*

As opposed to Events, with Methods there is no way to let the middleware allocate storage for the request or reply.
This means that a zero-copy approach is not possible for handling methods. The MW needs to copy/move the value of the request & reply into
shared memory (or out of it). As a Method including serialization needs pre-processing of the data anyway, the drawbacks are mitigated when
using serialized methods. Also as the reply storage is handled indirectly through the Future and request storage is deserialized for the method call and
immediately discarded, there is no ObjectStorage required.

Provision of a concept for handling methods with less overhead for copying could be a future request for improvement at the AUTOSAR consortium.


Diagrams
********

Illustration of the classes involved in the MethodServer implementation for reference:

.. uml:: MethodServer_Classes.puml


MethodClient Notes
******************

**Buffering Method Calls:**

The current implementation of the proxy constructor initializes a method connection but does not wait until the connection is fully established.
At the same time user-code cannot query the current state of initialization and as a result has to assume that methods can be called directly
after proxy construction.
To prevent early method calls from failing, the method client implementation stores exactly one request, which will be sent once the connection was
established.
Once the connection was established, no more method calls are buffered to prevent unexpected side-effects, even if the connection is lost.
In case of a connection loss, an error result will be returned as specified by SWS_CM_EXT_10440.
