P-IPC Gateway Interaction
*************************


Goal
====

For the initial deployment of pipc together with dsomeip, we want to be:

- performant
- simplified
- "future-ready"

However, dsomeip should be touched as little as possible, we just want to use the existing APIs.

Ideally, we can remove the ecucfg files for the "ipc"-pointing part of the gateway.

Gateway Design
==============

The proposed design is basically a simplified version of the existing iceoryx gateway.
In addition, it reduces configuration effort by eliminating the need to provide the service topology (which service has which events, with all IDs) to the IPC facing part of the gateway as configuration.

Component view
^^^^^^^^^^^^^^^

.. uml:: comp_gw_skeleton.puml

.. uml:: comp_gw_proxy.puml


Service discovery and configuration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Sequence diagrams are worked out for event handling, not for methods.
Method handling should work in a similar fashion, however.

Service Skeleton Creation and Offer Service
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Service Skeleton creation is process local (+pipc daemon), only on OfferService will the proxies in the gateway be created.

- A skeleton reads in config first, identifies if IPC or SOME/IP (or something else).
- With that config, it creates individual service components.
- These components contain a pipc publisher or RPC server, which directly registers.

.. uml:: seq_gw_event_provider_creation.puml

For the OfferService part, two options exist and a design decision is required (TODO factor in det_desc once decided).

- Option 1 is to handle the offer in the service components individually, so each one sends out its info to the gateway.
- Option 2 is to collect all component information and send it out in a batch.

.. uml:: seq_gw_event_provider_offerService.puml

Option 1 Pros:

- Less complex logic required in (generated?) ServiceSkeleton and SD gateway.
- If RPC supports it, overhead of individual messages (context switches) can be minimized.
- Fixed message size, which may fit in the default queue

Option 2 Pros:

- Little amount of context switches, gateway can create elements in one batch
- No additional offerService message required

Find Service
~~~~~~~~~~~~~~

The find service part depends on a design decisions for the AUTOSAR service discovery (TODO factor in det_desc once decided).

- Option 1 is to have a central registry, to which we forward the SOME/IP network information.
- Option 2 is to have a service registry per technology, i.e. one in the IPC daemon and one in the gateway.

Assuming we already know on which technology to search before doing a FindService() calls,
it is reasonable to split the service registries.

If we have a strong demand for a ``FindService(ALL)`` call,
a central registry is preferable and we would forward the network services to the central registry.

.. uml:: seq_gw_find_service.puml

Remark: There's a tendency towards option 2.

Option 1 Pros:

- Also allows searching for ALL instances of all technologies
- Only requires planned or existing features of SD daemon.
- Disadvantage of polling the dsomeip can be resolved with a better access to dsomeip SD later.

Option 1 Cons:

- Mechanism required to update central registry, particular hard for TTL expiration.

Option 2 Pros:

- Better interoperability with dsomeip via handler registration, no polling
- Easy support of local SOME/IP shortcut
- Configuration of ALL not possible in Manifest anyway. If required, can be added with additional effort in runtime.
- Code reuse of pipc Service Discovery and protocol should be possible


Subscriber creation
~~~~~~~~~~~~~~~~~~~

For subscriber creation, there's an analogous decision required as for the provider creation.

- Option 1 : Do individual ``requestServiceComponent`` calls to the gateway to initiate proxy creation.
- Option 2 : Do a combined ``requestService`` call before local service component creation.

A sequence for each option is shown in the following diagrams. Pros and cons are essentially the same.

.. uml:: seq_gw_event_subscriber_creation.puml

In any case, we need to check if the delegate already exists.
In that case, no action is required.


Skeleton Delegate creation
~~~~~~~~~~~~~~~~~~~~~~~~~~

The Skeleton Delegates are created on the machine that requires a service. The Skeleton Delegate is composed of EventPublisherDelegates, MethodServerDelegates, MethodServerFireAndForgetDelegates.

- EventPublisherDelegates are used to receive notifications from the network, and to forward them to the required services.
- MethodServerDelegates are used to receive requests from the required services, and to forward them to the network. They will also forward the reply from the network to the required services.
- MethodServerFireAndForgetDelegates are used to receive requests with no response from the required services, and to forward them to the network.

.. uml:: seq_gw_skeleton_delegate_create.puml


Proxy Delegate creation
~~~~~~~~~~~~~~~~~~~~~~~

The Proxy Delegates are created on the machine that offers a service. The Proxy Delegate is composed of EventSubscriberDelegates, MethodClientDelegates and MethodClientFireAndForgetDelegates.

- EventSubscriberDelegates are used to forward the notifications on the network.
- MethodClientDelegates are used to receive requests from the network, which will be forwarded to the service for execution, and to send replies back on the network.
- MethodClientFireAndForgetDelegates are used to receive requests with no response, which will be forwarded to the service for execution.

.. uml:: seq_gw_proxy_delegate_create.puml


Sending and receiving events
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Sending events
~~~~~~~~~~~~~~~

.. uml:: seq_gw_event_sending.puml


Receiving events
~~~~~~~~~~~~~~~~~

.. uml:: seq_gw_event_reception.puml

Method Request
^^^^^^^^^^^^^^

Method Request on client side
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: seq_gw_method_request_client_side.puml

Method Request on server side
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: seq_gw_method_request_server_side.puml

Method Fire and Forget
^^^^^^^^^^^^^^^^^^^^^^

Method Fire and Forget on client side
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: seq_gw_method_ff_client_side.puml

Method Fire and Forget on server side
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. uml:: seq_gw_method_ff_server_side.puml

Design Decision: Multiplicity of reception points in Gateway
-------------------------------------------------------------


.. des_dec:: Multiplicity of reception points in Gateway
    :id: DD_SOMEIP_GW_RECEPTION_POINTS
    :status: accepted
    :relates_to: SC_COM_SIPGW_GATEWAY

    The SOME/IP gateway needs to map events, methods and SD messages between the "inside" world (IPC) and the "outside" world (SOME/IP).


    **Option A: Single reception and send point for method calls and events**

    Due to the capability and content of dsomeip, it is possible to route all **incoming** events via a single reception port.
    These messages are directly forwarded to the dsomeip lib, which is configured to handle the call and takes care of forwarding.

    This is similar to what's done in all pre r22-06 versions with method calls, having a single reception point, which forwards those with "SOME/IP" designation to the dsomeip lib.

    The reception port would need to handle a multitude of different message sizes, first reading out the SOME/IP header (or similar), and then the rest of data determined by the size in the header.
    The underlying pipc transport would then be the RPC mechanism with the SOME/IP gateway as RPC server.

    So, while this works out for the internal-to-external side of the gateway, it will not work efficiently and secure for events published on the network and distributed internally:

    - With only a single sender, one would still need to maintain the lists for local subscribers per event. This is exactly what a publisher per event is doing.
    - With a single sender with shared memory, confidentiality can not be ensured.

    Thus, we would need individual elements anyway.


    Pro:

    - Works well with dsomeip configuration.
    - No configuration required for single reception point.
    - No "storage" required for individual reception points.

    Cons:

    - Only works for IPC-to-NW events. For methods and NW-to-IPC events, individual forwarding elements are required anyway.
    - Only works because dsomeip can handle it.
    - The reception point port needs to handle multiple message sizes efficiently.
    - Implicit multi-binding (e.g. local subscription to a SOME/IP event) won't work anymore.



    **Option B: Individual reception points for each internal-to-external 'object'**

    We can create a counterpart for each individual service component offered on the network.
    That's similar to what was done with iceoryx.

    Pro:

    - Works for all elements (events / methods) in all directions the same.
    - Does fit well for minimal additional overhead, because we can use the dsomeip callback registration.
    - May be more "future" proof, because we can map the forwarding to a more efficient, less configuration someip lib as well.

    Cons:

    - Storage for each element needs to be allocated at startup


    **Decision**

    We will head for option B as this will bring clearer responsibilities.
    Moreover, future extensibility and flexibility are key points for the decision.


Open points
^^^^^^^^^^^

- currently, in case of event and method, all the dsomeip calls are made on the PIPC Pimp thread. Investigation is needed to see if we can move the dsomeip calls from the PIPC Pimp thread.
