#####################
PIPC SWS Requirements
#####################


.. warning::
  Work In Progress, DRAFT state!
  This document contains prework for requirements which are intended to create traceability towards Safety- and Security-related needs.


************
Introduction
************

PIPC can be seen from two perspectives:

- as a middleware providing Publish/Subscribe and RPC communication with Service Discovery
- as a general purpose library with building blocks for IPC use cases

In this first Draft we concentrate on the middleware aspect of PIPC. It is an open point for discussion
whether PIPC as general purpose library should be a separate document and the middleware document should refer to it.
This approach would be reasonable, as a library needs to specify an API and for the middleware we concentrate on a specification of the behavior.


**Intention of this document:**

The requirements in this document shall serve as a *behavioral* specification in order to establish traceability to required functionalities.
For example:

- The Daemon shall inform Processes about the termination of other processes it was communicating with
- The session handling shall provide points in time for Setup and Teardown actions between PIPC components


The requirements **shall not** mandate implementation details, which are not required to specify the middleware's behavior.
For example:

- In case of a termination the Daemon shall send a message with proc socket id 123 over port 456
- The session handling shall define a uint8 session id for purpose xyz
- A Provider App shall have a x-Byte ProviderId composed of y members



************************
Objectives for PIPC
************************

PIPC is designed as a communication middleware for systems with high demand for Performance, Safety and Security use cases.
It supports the communication patterns Publish-Subscribe as well as RPC, with Service Discovery support of these communication patterns.

Performance
  PIPC should be "as fast as possible", reducing the no. of context switches and using IPC via shared memory where possible.
Safety
  Processes are isolated from each other as much as possible in a static as well as dynamic context. Data sharing and access rights are reduced to the absolute necessary minimum in order to
  prevent fault propagation throughout processes, while resources are partitioned according to the processes' needs and priorities.
Security
  TODO: Detail out aspects Privacy, Authenticity & Availability.

Communication within PIPC is handled asynchronously wherever possible.
Using asynchronous communication fulfills the demand for high performance and facilitates processes of different safety levels to communicate with each other without interfering with each other.
By not having to wait for the receiver until a sent message is received, the timing behavior of the sender application is not affected.


************************
Functional Specification
************************

PIPC is designed as communication middleware for systems with high demand for Performance, Safety and Security use cases.


Initial Decisions
=================

The following initial decisions describe the foundation of how communication is realized within PIPC.
The term "communication partners" introduced in this chapter refers to any kind of arbitrary entities, which communicate with each other by exchanging messages. 


.. sw_req:: Communication partners must use session-based communication
   :id: PIPC_REQ_00001
   :status: new/changed
   
   Session-based communication must consist of establishing and terminating sessions. This enables stateful communication, meaning:

    - *Setup* steps are defined and are needed to be processed only once.
      A possible use case is RAII, checking and reserving resources as well as checking access permissions.
    - *Teardown* steps are defined and are needed to be processed only once.
      Possible use cases are freeing previously reserved resources.


.. sw_req:: The identity of a message's sender shall always be deducible
   :id: PIPC_REQ_00002
   :status: new/changed
   
   The identity of a sender of a message must be deducible. 
   
   .. note:: The identity of a sender is determined on process granularity.


.. sw_req:: PIPC shall provide a process, which facilitates the registration and the service discovery between processes.
   :id: PIPC_REQ_00003
   :status: new/changed
   
   PIPC shall provide a process, which facilitates the registration and the service discovery between processes.


.. sw_req:: PIPC shall provide a process, which facilitates the deregistration and the shutdown of communication connections between processes.
   :id: PIPC_REQ_00004
   :status: new/changed
   
   PIPC shall provide a process, which facilitates the deregistration and the shutdown of communication connections between processes.


.. sw_req:: Processes to enable PIPC functionality shall daemonize.
   :id: PIPC_REQ_00005
   :status: new/changed
   
   A process centrally responsible to provide PIPC functionality shall daemonize.


.. sw_req:: Communication partners shall use only communication mechanisms that provide 1-to-1 communication.
   :id: PIPC_REQ_00006
   :status: new/changed
   
   Clear separation of communication channels between communication partners for freedom from interference as well as Privacy concerns.


Socket communication
====================

.. sw_req:: FIFO buffering of socket messages
   :id: SWS_PIPC_01000
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_PIPC_PIMP
   :securityrelevant: False

   Messages received from a PIMP socket shall adhere to the same order in which they are sent.

   .. note:: Only usage of FIFO buffers is checked, the guarantee that FIFO semantics are followed under all circumstances is not verified.

   .. verify:: PIMP sockets use FIFO buffering for received messages.
      :id: VC_SWS_PIPC_01000
      
      Multiple messages are sent to a socket and received in the same order they are sent.


Process Registration
====================

Process Registration within PIPC covers the need of a Process to register itself at some Daemon as a prerequisite of being able to participate in the PIPC network.
Registration of the Process enables the reservation of resources required to consider it within the PIPC network.

The proc_reg component within PIPC implements a client/server architecture to handle process registration.
The server part can be used within a Daemon and the client within a Process. The client's lifetime is tightly coupled to the lifetime of the process creating it.


.. sw_req:: Registration at the Proc Reg Server
   :id: SWS_PIPC_00100
   :status: new/changed
   :relates_to: PIPC_REQ_00001
   :satisfied_by: SC_PIPC_PROC_REG
   
   A Proc Reg client shall request for registration at the server at startup.
   The request can be used to check for availability of resources and shall provide the following information to the server:
   
   - A UUID string (which the server can refer to in case of client re-registration)
   - The uid of the process (to relate it to access permission configurations)
   - The pid of the process (to make sure one Process can only register itself once)
   - The size of the connection thread pool of the process

   .. verify:: A client can register itself at the server.
      :id: VC_SWS_PIPC_00100
      
      A client sends a request to register itself at the server. 
      The server receives the request with UUID, uid, pid and threadpool-size and acknowledges it.
      The client receives the acknowledge.


.. sw_req:: Denial of registration requests at the Proc Reg Server
   :id: SWS_PIPC_00101
   :status: new/changed
   :relates_to: PIPC_REQ_00001
   :satisfied_by: SC_PIPC_SESSION
   
   The Proc Reg server shall deny clients' requests for registration in the following situations:

   - The pid is already registered

   - The UUID string is already registered

   - The UUID string has been registered before and the uid does not match the uid of the previous registration

   - Unavailability of resources to register the client
   

   .. verify:: Registration requests are denied by the Proc Reg Server
      :id: VC_SWS_PIPC_00101
      
      For the conditions described above, a Proc Reg Server denies the client's registration request.

.. sw_req:: Unregistration at the Proc Reg Server
   :id: SWS_PIPC_00102
   :status: new/changed
   :relates_to: PIPC_REQ_00001
   :satisfied_by: SC_PIPC_PROC_REG
   
   An unregistration at the server shall be handled implicitly by a shutdown of the Process owning the client object.

   The server shall be able to detect the shutdown; it does not matter if the Process has been shut down voluntarily (e.g. exit) or not (e.g. segfault).

   .. verify:: A client is automatically unregistered at the server.
      :id: VC_SWS_PIPC_00102
      
      A server detects a shutdown of a previously registered client for the following situations:

      - The client's Process shuts down gracefully
      
      - The client's Process crashes

Runtime Environment
===================

The Runtime Environment of PIPC defines a couple of high-level concepts, which are required to understand
the following sections. It introduces the following terms:

- Provider App: An entity providing an arbitrary service
- User App: An entity using an arbitrary service of a Provider App
- Runtime: An entity used to realize communication between Provider & User provides

The Runtime provides a generic interface, which enables any desired kind of implementation to realize the communication environment.
PIPC provides a Runtime realization, which supports a dynamic environment with Service Discovery and a Daemon.


Session Handling
================

Providers and Users communicate with each other by establishing and terminating sessions.

The prerequisites for establishing a session are:

A communication link exists between Provider and User Process and it is online.
  Communication needs a medium, which enables the transmission of messages. The communication link represents this medium.
  It can be a socket, a message queue, even a semaphore - whatever is suitable as medium.
  This link is online, when the 2 Processes linked to it are online.
The Provider is online.
  The Provider is online when it offers a session. Thus a Provider could already exist, but not offering a session yet. This would mean that the Provider is currently not available (= offline).
  From the User's perspective, there is no difference between a Provider not existing or not offering, it simply is offline.

In order to establish a session, a User requests a session initiation at the Provider.
The session request also includes the Provider's ProviderId, which uniquely identifies the Provider in the system and makes sure,
that both Provider & User talk about the same kind of service.


.. sw_req:: Providers & Users communicate only through sessions
   :id: SWS_PIPC_00300
   :status: new/changed
   :relates_to: PIPC_REQ_00001
   :satisfied_by: SC_PIPC_SESSION
   
   Users shall initiate the communication with a Provider by requesting it to establish a session.


   .. verify:: Communication only works in case of an established session
      :id: VC_SWS_PIPC_00300
      
      A User requests a session initiation to start communication with a Provider.
      Communication attempts without a prior request for a session initiation are ignored by the Provider.


.. sw_req:: Denial of session requests
   :id: SWS_PIPC_00301
   :status: new/changed
   :relates_to: PIPC_REQ_00001
   :satisfied_by: SC_PIPC_SESSION
   
   Providers shall deny Users' session requests in the following situations:

   - The Provider is not offering a session   

   - Unavailability of resources to establish the session
   
   - The User's ProviderId does not match the Provider's ProviderId

   .. verify:: Session requests are denied by Providers
      :id: VC_SWS_PIPC_00301
      
      For the conditions described above, a Provider denies the User's session request.


.. sw_req:: Authenticity check of User messages
   :id: SWS_PIPC_00302
   :status: new/changed
   :relates_to: PIPC_REQ_00001, PIPC_REQ_00002
   :satisfied_by: SC_PIPC_SESSION
   
   Any user message related to a session shall be verified against the identity of the session requester.

   .. verify:: The identity of a session message's sender can be verified.
      :id: VC_SWS_PIPC_00302
      
      Upon establishing a session, the Provider stores information to verify the identity of the sender for checking subsequent messages.
      If the identity of a subsequent message is verified, the Provider processes the message. Else the message is discarded without further processing.


.. sw_req:: Authenticity check of Provider messages
   :id: SWS_PIPC_00303
   :status: new/changed
   :relates_to: PIPC_REQ_00001, PIPC_REQ_00002
   :satisfied_by: SC_PIPC_SESSION
   
   Any provider message related to a session shall be verified against the identity of the session provider.

   .. verify:: The identity of a session message's sender can be verified.
      :id: VC_SWS_PIPC_00303
      
      Upon establishing a session, the User stores information to verify the identity of the sender of subsequent messages.
      If the identity of a subsequent message is verified, the User processes the message. Else the message is discarded without further processing.


.. sw_req:: Termination of a session
   :id: SWS_PIPC_00304
   :status: new/changed
   :relates_to: PIPC_REQ_00001
   :satisfied_by: SC_PIPC_SESSION
   
   A session shall be terminated by the Provider under the following conditions:
   
   - The User has notified the Provider that it wants to terminate the session or
   - The Provider gets notified, that the communication link to the User has become offline

   A session shall be terminated by the User under the following conditions:

   - The User gets notified, that Provider has become offline or
   - The User gets notified, that the communication link to the Provider has become offline

   In case a session is terminated, all resources related to it shall be released.
   Note that how the release should be done is specified in additional requirements,
   based on the needs of the specific resources related to the session.

   .. verify:: Sessions are terminated once the Provider is notified.
      :id: VC_SWS_PIPC_00304
      
      A session is successfully established between a Provider and a User.
      In all cases described in the requirement, the session is terminated.


Service Discovery
=================

PIPC ships with a RTE implementation featuring Service Discovery based on ProviderIds. For the Service Discovery network to function,
the Daemon runs in the background and a Runtime within each Process communicates with it.

Service Discovery utilizes the Proc Reg specified earlier in this document. The Daemon incorporates the Server and the Runtime the Client.
This enables session-based communication between process and daemon, the session being the lifetime of the process.


.. sw_req:: Availability updates of Providers shall be sent to all interested Processes
   :id: SWS_PIPC_00401
   :status: new/changed
   :satisfied_by: SC_PIPC_SD, SC_PIPC_DAEMON
   
   Whenever a Provider in the Service Discovery Network becomes online or offline, this information shall be shared with all
   Processes that contain Users interested in the Provider.

   See below state diagram for information about when availability updates are to be sent.

   .. uml:: SWS_PIPC_00401/sd_provider_availability.puml

   .. verify:: Provider availability updates are shared to all Users within Processes.
      :id: VC_SWS_PIPC_00401
      
      One Process contains a Provider and another Process a User, both share the same ProviderId.
      For all state transitions mentioned in the block diagram, the User gets notified about the transition.


.. sw_req:: Establishment of communication links between Processes
   :id: SWS_PIPC_00402
   :status: new/changed
   :satisfied_by: SC_PIPC_SD, SC_PIPC_DAEMON
   
   Whenever two Processes need to communicate with each other due to a Provider-User relation, a communication link between those Processes
   shall be created automatically. Both Processes shall receive availability updates of the communication link, which represent the communication
   partners' running state.

   .. verify:: Communication links are established and availability updates sent.
      :id: VC_SWS_PIPC_00402
      
      One Process contains a Provider and another Process a User, both share the same ProviderId.
      Both Processes receive and process an availability update about a new communication link.
      The User can successfully establish a session with the Provider.
      When the Provider Process or the User Process shuts down, the session gets terminated.


Publish/Subscribe Communication
===============================

PIPC provides an implementation of the Publish/Subscribe communication pattern with the following characteristics:

- One Publisher can send to multiple Subscribers
- The desire to receive messages can be expressed by the Subscriber's subscription state
- Data can be transmitted directly in the message or indirectly via a zero-copy mechanism

With regard to the abstractions mentioned throughout this document,
a Publisher is an extension of a Provider and a Subscriber is an extension of a User.


.. sw_req:: FIFO buffering of received events
   :id: SWS_PIPC_00505
   :status: verified
   :safety_level: ASIL-B
   :satisfied_by: SC_PIPC_PUB_SUB
   :securityrelevant: False
   
   Events received from a Publisher shall be forwarded to the user in the same order they were received.

   .. note:: Only usage of FIFO buffers is checked, the guarantee that FIFO semantics are followed under all circumstances is not verified.

   .. verify:: Subscribers use FIFO buffering for received events.
      :id: VC_SWS_PIPC_00505
      
      A subscriber receives 3 events with integers 0, 1, 2. When the user takes the events out of the mailbox, they get delivered in the same order 0, 1, 2.


.. sw_req:: Handling of the subscription state
   :id: SWS_PIPC_00500
   :status: new/changed
   :satisfied_by: SC_PIPC_PUB_SUB
   
   A subscription state shall be contained within Publisher and Subscriber.
   The subscription state shall be handled according to below diagrams.

   .. uml:: SWS_PIPC_00500/publisher_subscription_state.puml

   .. uml:: SWS_PIPC_00500/subscriber_subscription_state.puml

   .. verify:: The subscription gets updated according to the diagrams.
      :id: VC_SWS_PIPC_00500
      
      A Publisher has a Subscriber. The subscription states in the Publisher and Subscriber get updated according to the diagram.


.. sw_req:: Publishing data to Subscribers
   :id: SWS_PIPC_00501
   :status: new/changed
   :satisfied_by: SC_PIPC_PUB_SUB
   
   When a Publisher publishes data, the data shall be transmitted to all Subscribers with subscription state Subscribed.

   .. verify:: Subscribed Subscribers are considered then publishing data.
      :id: VC_SWS_PIPC_00501
      
      A Publisher has two Subscribers S0 and S1. S0 is in state Subscribed and S1 is in state
      Unsubscribed. When the Publisher publishes data, only S0 receives it.


.. sw_req:: Discarding Publisher messages
   :id: SWS_PIPC_00502
   :status: new/changed
   :relates_to: PIPC_REQ_00002
   :satisfied_by: SC_PIPC_PUB_SUB
   
   A Subscriber shall discard Publisher messages under the following conditions:

   - The Publisher's identity is not verified or
   - The Subscriber is not subscribed to the event

   Note that a Publisher message can be received after the Subscriber has unsubscribed due to asynchronous messaging.

   .. verify:: Publisher messages are discarded.
      :id: VC_SWS_PIPC_00502
      
      Under all conditions described in the requirement, Publisher messages are discarded.


RPC Communication
=================

PIPC provides an implementation of the RPC communication pattern with the following characteristics:

- One Server can handle requests of multiple Clients
- Data can be transmitted directly in the message or indirectly via a zero-copy mechanism

With regard to the abstractions mentioned throughout this document,
a Server is an extension of a Provider and a Client is an extension of a User.


Glossary
========

.. glossary::

    App
      PIPC component, which is defined within the Runtime Environment. Apps can be Providers or Users.

    Communication link
      A component, that enables two Nodes to communicate with each other.

    Node
      A communication partner within a PIPC network. In PIPC there is a one-to-one relationship between Nodes and Processes.

    Provider
      A PIPC App, which is providing an arbitrary service to 1 to n Users.

    ProviderId
      Unique identifier for a Provider within a PIPC network.

    Runtime Environment
      The Runtime Environment is a high-level abstraction of the middleware. It defines Providers, Users and a Runtime, which relates Providers and Users by a generic interface.

    User
      A PIPC App, which is consuming an arbitrary service of a Provider.
