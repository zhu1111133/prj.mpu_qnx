rte
###

The Runtime Environment "rte" component serves as the "glue" between "Apps" and "Runtimes", to support
different dynamic behaviors depending on the desired use cases.

An "App" adheres to the IApp interface; we distinguish between Provider Apps, which provide a certain service, and User Apps,
which consume it.
For both App types a base implementation incorporating a 'ProviderEndpoint' resp. 'UserEndpoint' is provided in this component,
which integrates the network, transport & session layers and can be extended with a custom app layer to cover additional functionality on top.
The Apps are instantiated with such an endpoint and a reference to a Runtime, which they inform about certain events
(e.g. a Provider starts offering) or request information from it (e.g. find the endpoint information of a Provider).
Each App must register itself at the runtime during initialization and unregister itself during deinitialization.

A "Runtime" adheres to the IRuntime interface and acts upon the notifications and requests it receives from the Apps.
The rte component provides a simple StandaloneRuntime, which does nothing on its own (besides telling providers, that they can
initialize immediately and are on their own).
Typical, more sophisticated variants of a Runtime would be an implementation for SD, which creates a communication bridge from the Apps residing
in a Process to an external Daemon Process, which spans a Service Discovery network over multiple Processes.

Additionally the rte introduces a building block called CustomProviderId, which enables the definition of custom formats for the session layer's ProviderIds.
This way separate contexts can implement independent layouts of the ProviderId format to satisfy different use case needs.
The default format used by the rte defines a layout composed of 8 Byte service id, 4 Byte instance id and 2 Byte component id.

.. uml:: Rte_Classes.puml
   :align: center


Thread Safety
*************

The endpoints and the layers within those endpoints do not provide any guarantees with respect to thread safety.
Most other units within PIPC are also not thread-safe, with the exception of some selected components like the SamplePool.

In practice the PIPC Apps need to function in a thread-safe manner for most use cases, because they can be concurrently accessed from several contexts:

- The user API of the Apps is called from within the user code, either single-threaded or in a multi-threaded fashion
- The Endpoints within the Apps can receive messages concurrently from multiple Sockets
- The Runtime itself can receive messages in a separate thread and in turn invoke the IApp API of the Apps (Service Discovery use case with a Daemon)

In order to enable thread-safety for the Apps, the Provider and User Classes contain a mutex member, which protects critical sections against concurrent access.
The mutex is locked everytime one of the above mentioned scenarios occur.

.. figure:: ThreadSafety.drawio.svg
   :scale: 100 %
   :align: center

   Locking principle within PIPC Apps


PIPC Apps In Aggregated Classes
*******************************

The PIPC Apps can be used as standalone components, in which case only the doRegistration and doUnregistration
functions need to be invoked on initialization and deinitialization. To reduce boilerplate they can be wrapped in a rte::App<T> template class,
which takes care of calling doRegistration at construction and doUnregistration at destruction time.

In case the PIPC App needs to be extended with more functionality and becomes an aggregate of a bigger class, the class owning the PIPC App
needs to take care of an appropriate initialization and deinitialization order. It also needs to take care that thread safety for the aggregated
class as a whole is ensured.

To give a concrete example for this, imagine the following situation:

An aggregated class named MethodClient wants to extend the RPC Client's method calls with asynchronous handling via promises
and bind the Client's sendRequest API to a more convenient call operator API returning futures.
A map within the MethodClient assigns the request ids of sent requests with the promises, that need to be set upon reception of the server's replies.
The MethodClient needs to take care of the following things:

- To prevent access to uninitialized members, the map needs to be initialized *before* the RPC Client is registered and deinitialized *after* the RPC Client is unregistered
- Any access to the map needs to be made thread-safe, as the call operator API as well as callbacks for method reply and disconnect handling will access it concurrently

The first requirement can be addressed by calling the PIPC App's doRegistration method after initialization steps (e.g. construct the map) are done and calling doUnregistration
after the deinitialization steps (e.g. invalidate promises of unanswered requests and destroy the map) are done.

.. uml:: Rte_Aggregate_InitDeinit.puml
   :align: center


To second requirement is ensured by using the App's mutex to also protect the Aggregate's members.
For scenarios where callback invocations are triggered by internal events such as disconnects, this mutex is already ensured to be locked by PIPC.
For scenarios where the Aggregate needs to lock the mutex (e.g. invoking the call operator),
all PIPC Apps provide their user API functions as a normal variant as well as a "NoLock" variant.
The NoLock variant does not lock the App's mutex and hands over responsibility of doing so to the API caller. The App's mutex is accessible via a getMutex() method.
This way the aggregated class can lock the App's mutex upon calling its own API and then call the NoLock variant of the App's API.
All NoLock variants can be invoked by calling the API with a "utils::NoLock{}" dispatch tag.

Additionally the NoLock variants can be used in the callbacks of the Apps, for example to receive a sample in a subscriber's event receive callback or
to process a RPC server's request immediately upon receiving it. In fact they have to be used instead of the normal APIs to not create deadlocks,
because the thread would lock the same mutex twice.

.. uml:: Rte_Aggregate_Locking.puml
   :align: center


API (doxygen)
=============

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1rte.html>`_.
