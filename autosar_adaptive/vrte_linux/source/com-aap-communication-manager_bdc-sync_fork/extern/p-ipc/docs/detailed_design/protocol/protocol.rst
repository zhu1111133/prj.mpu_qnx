protocol
########

PIPC is a communication middleware and therefore also incorporates a protocol stack. We distinguish between the following layers:

Network:
  This is where the sockets live. The first layer describes a network of nodes, each node representing a process.
  A node can be reached by transmitting a message to its socket.
Transport:
  An intermediate layer used to send something to a "sub-node within a node", also called endpoints, addressed by a port number.
  An endpoint can be reached by transmitting a message with its port number to the underlying socket.
Session:
  An intermediate layer, which adds IDs & session handling to endpoints.
  We use it to add UUIDs to identify services and provide means to establish sessions by a connection protocol.
  The Session layer in PIPC provides 2 asymmetric endpoint definitions, a ProviderEndpoint and a UserEndpoint.
  The Provider is the endpoint which can be connected to, it can manage sessions to multiple Users at once.
  The User is the endpoint requesting connections, it can only be connected to one Provider.
App:
  This is the last layer and incorporates dedicated functionality required solely for a custom endpoint.
  What's in here depends on the use case; a Subscriber incorporates a subscription client in this layer, while a
  Publisher incorporates a subscription server. The RPC components on the other hand stop at the session layer, as
  simply being connected is sufficient to send requests and replies.


Motivation
**********

The protocol stack within PIPC has been the result of intensive research into overcoming previous limitations.
This paragraph states the initial motivation for implementing a protocol stack within PIPC inspired by the OSI model,
as a reminder of why this approach has been chosen and what its benefits are.

We want to configure layers in a flexible manner so we can do the following things:

Assemble messages of the protocol the way it would be done in a real protocol stack
  This was previously a nasty hack in PIPC. A message of our 'stack' always contains a port no. and a SDU, nothing else.
  The dispatcher reads the port, cuts it away and passes the SDU to the next layer. Because it doesn't know what
  the SDU looks like and what alignment it requires, it needs to enforce 8 Byte alignment to be safe. This inserts a padding of 6 Byte
  between port no. and SDU. The problem of messages not following a protocol stack amplifies to the next layer,
  where we had just mashed up all vars like sessionId & payload in the next header, mixing up different layers.

Re-use common code for different components (e.g. session layer for both Pub/Sub and RPC)
  This goal is quite straight-forward. Both Pub/Sub and RPC need to manage connections, so we don't
  want to implement and test the same functionality twice.

Leave out or add layers to tailor the protocol stack to a custom use case
  We want to stay flexible and not force the service components to function only in a certain way.
  Some examples to better understand this goal:

  - A socket might be dedicated to be used only for one component. In this case we don't need the transport layer for multiplexing by port.
  - A User App might always know that it addresses the right Provider. In this case we don't require UUIDs in the session layer and
    could provide an implementation, which omits them.
  - A User App might always be connected to a certain Provider, because the Provider is always available and therefore the connection is fixed.
    In this case we don't need the session layer at all.
  - A component might be required to use additional plausibilization logic, for example a sequence number for subscription messages.
    In this case we could incorporate this in the pub/sub app layer, which adds a sequence no. to each message.
  - A User App might be required to be connected to multiple Providers, for example a Subscriber being subscribed to multiple Publishers at once (like in DDS).
    In this case we could extend the session layer on the User side to manage multiple sessions.


The Protocol API
****************

The protocol stack implementation in PIPC is inspired by the OSI model with inter-layer communication via Service Access Points, but it is a purely template-based
approach. This approach enables a layer-based architecture with zero-cost abstractions to provide optimal runtime & efficiency,
unlike traditional approaches with abstract classes and virtual interfaces between the layers.
The design pattern implemented in PIPC is as follows:
The *Endpoints* incorporate the layer stack as a tuple, each single layer being swappable via template parameter. The endpoints hold all layers' state information and provide the public API,
which is mainly a send function and a receive function.

Upon receiving a message, the endpoint passes it to the lowest layer to be processed. The layer can either consume the message or pass it to the next upper layer via the *protocol API*.
The protocol API provides static functions for the layers, which can forward the message or also certain events (e.g. inform a Publisher's app layer, that the session layer has received a disconnect for a certain User).

.. figure:: ProtocolApi.drawio.svg
   :align: center

   Overview of the Protocol API


Control Link & Data Link
************************

The described protocol stack can be thought of something like a "lightweight TCP stack". However, PIPC incorporates an additional, even more lightweight way to communicate:
Messages can be transmitted using either the full protocol stack (called a *control link*), or the desired endpoint can be directly reached via an immediate callback (called a *data link*).
Since an endpoint can be addressed via the same port in both ways, control link & data link can even be combined.
Eventually we provide a "TCP/UDP hybrid"-like communication stack, which enables both reliable & fast ways to communicate.


.. figure:: ControlVsDataLink.drawio.svg
   :align: center

   Control flow of control & data link


PTP & PTMP Endpoints
********************

We distinguish between two different types of endpoints, "Point To Point" (PTP) and "Point To Multi Point" (PTMP).
A PTP Endpoint is what a Service User would incorporate to manage a connection to the Service Provider, while the PTMP Endpoint is
what a Service Provider utilizes to manage connections to multiple Users.

.. figure:: PtpVsPtmp.drawio.svg
   :align: center

   Relationship PTP vs. PTMP endpoints


The implementation of a PTP Endpoint is rather straight-foward, as it follows a classical protocol stack with only one dimension (up & down).
The following diagram shows an exemplary endpoint incorporating layer-specific state information:

- The network layer includes the socket we expect messages from
- The transport layer includes the ports we receive from and we send to
- The session layer includes the current connection state
- The app layer includes the current subscription state

.. figure:: PtpEndpoint.drawio.svg
   :align: center

   Structure of a PTP endpoint


The PTMP Endpoint is a lot more complex than a PTP Endpoint, since it needs to manage multiple Users. It contains two levels: The PTMP level, consisting of a single PTMP Endpoint representing the Provider and its state(s).
To consider all possible user connections, the PTMP endpoint also includes an array of PTP Endpoints, with each PTP Endpoint having some User-specific
state information. As the users are distinguished by a SessionId assigned by the Provider, the session layer in the PTMP endpoint *demultiplexes* incoming messages toward the associated PTP Endpoint.
With everything put together, the PTMP endpoint can be summarized in the following way:

- Data related to the Provider is stored within the PTMP Endpoint
- Data related to the Users is stored within an array of PTP Endpoints
- Control flow for message reception is handled in the PTMP level, with the session layer taking care of demultiplexing to a PTP Endpoint

.. figure:: PtmpEndpoint.drawio.svg
   :align: center

   Structure of a PTMP endpoint


Messages
********

Messages feature a custom implementation to provide a zero-cost abstraction for sending & receiving them. 
You can think of the Message class as a struct with sliding type-safe pointers for their layer-respective headers and payload:

They have template parameters similar to the endpoints to be informed about all layers in them.
Messages can be casted to each layer, the type-safe header() and payload() methods take care that each layer receives the header and payload
information it is interested in. The Protocol API takes care of the casting for the layers' receive functions. The layers state what their respective headers and
receive payloads are via *using* directives *using Header = ..." and *using PayloadRx = ...*.

.. figure:: Message.drawio.svg
   :align: center

   Basic structure of a message

Note that the Messages themselves still contain a separate TPayload template parameter. This is because each layer usually deals with two types of payloads:
One TPayload they use to receive messages, and another one to send them.

Let's look at one more, representative example how assembled messages look like in memory:

Session-layer messages usually consist of a header containing the session ID and a payload with the message contents.
For a connection request, the total message consists of the transport header (src & dst port), the session header (session ID, which is marked INVALID to signal this message is for the session layer),
and a session payload. For a connection request there is an enum marking the message type as ConnectionRequest, as well as the ProviderId that shall identify the provider the request is sent to.

App-layer messages often only contain a payload and don't provide any header on their own.
For a subscription request, the total message consists of the transport header (src & dst port), the session header (sessoin ID), and an enum marking the message as SubscriptionRequest.

.. figure:: MessageExamples.drawio.svg
   :align: center

   Examples for concrete messages


Class Diagrams
**************

The classes provided by the protocol component can be seen in the next diagram.

.. uml:: ProtocolClasses.puml


API (doxygen)
=============

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1protocol.html>`_.
