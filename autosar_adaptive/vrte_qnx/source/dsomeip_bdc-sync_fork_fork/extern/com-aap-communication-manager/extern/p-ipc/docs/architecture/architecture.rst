Architecture
############


Component Overview
******************

PIPC's architecture consists of layered components, the following diagram shows an overview of the most important components.
For each component you can find more documentation if you follow the link of the component name in this document.

.. figure:: ArchOverview.drawio.svg
   :scale: 120%
   :align: center

   Architecture components


.. list-table::
   :header-rows: 1

   * - Component
     - Description
   * - Foundation
     - Various components used throughout PIPC
   * - Protocol
     - Protocol stack framework
   * - Network
     - Messaging between Processes
   * - Transport
     - Messaging between Endpoints within Processes
   * - Session
     - Session management between endpoints & IAM
   * - Rte
     - Interplay of Apps & Runtimes
   * - Pub/Sub
     - Publish-Subscribe implementation
   * - Field
     - Field implementation
   * - RPC
     - Remote Procedure Call implementation
   * - Service Discovery
     - Offering & Finding Services
   * - Proc Reg
     - Process registration with secure UID retrieval through OS mechanisms (UDS on Linux, QNX_MP on QNX)
   * - Daemon
     - Server process which takes care of Process registration, ShMem, SD & IAM handling
   * - IAM
     - Performs SD & component registration checks.


For a detailed overview of all components within PIPC and their dependencies to each other, refer to the following diagram and the architecture elements.

.. uml:: Components.puml


.. sw_comp:: daemon
    :id: SC_PIPC_DAEMON
    :status: accepted
    :includes: SC_PIPC_PROC_REG
    
    Main code of the PIPC daemon.
    
    The daemon takes care of the following tasks:

        - Service Discovery
        - Setting up sockets between Processes
        - Setting up shared memory segments and managing access rights to them

    Detailed Design: :doc:`../detailed_design/daemon/daemon`.

.. sw_comp:: e2e
    :id: SC_PIPC_E2E
    :status: accepted
    
    Contains wrapper types that can be used to protect data with an inverse payload.

    .. uml:: ./Component-Diagrams/e2e.puml

.. sw_comp:: field
    :id: SC_PIPC_FIELD
    :status: accepted
    
    The field component extends pub_sub with field semantics (specifically publish-on-subscribe for new subscribers).

.. sw_comp:: linux
    :id: SC_PIPC_LINUX
    :status: accepted
    
    Component that contains linux-specific implementations.

    Detailed Design: :doc:`../detailed_design/daemon/daemon` (TODO: Is this ok?).

.. sw_comp:: loan
    :id: SC_PIPC_LOAN
    :status: accepted
    
    The loan component features a 'loan-restitute' communication protocol to support zero-copy messaging.

    Detailed Design: :doc:`../detailed_design/loan/loan`.

.. sw_comp:: network
    :id: SC_PIPC_NETWORK
    :status: accepted
    
    The network component provides functionality for the network layer of the PIPC protocol stack.
    This includes for example the definition of nodes and an extension of PIMP sockets to include the node id the socket is connected to.

.. sw_comp:: pimp
    :id: SC_PIPC_PIMP
    :status: accepted
    
    Provides a high-performance asynchronous IPC socket implementation, which is designed to support Mixed Criticality communication scenarios.

    .. uml:: ./Component-Diagrams/pimp.puml

.. sw_comp:: proc_reg
    :id: SC_PIPC_PROC_REG
    :status: accepted
    :includes: SC_PIPC_LINUX, SC_PIPC_QNX
    
    Component that is used in the service discovery context for process registration.

    Detailed Design: :doc:`../detailed_design/daemon/daemon` (TODO: Separate proc_reg component also in docs?).

.. sw_comp:: protocol
    :id: SC_PIPC_PROTOCOL
    :status: accepted
    
    Defines the protocol to be used in communication, and contains different layer classes and endpoint implementations.

    Detailed Design: :doc:`../detailed_design/protocol/protocol`.

.. sw_comp:: psx
    :id: SC_PIPC_PSX
    :status: accepted
    
    Includes wrappers for posix functions and OOP abstractions for posix functionalities like ACLs.

    .. uml:: ./Component-Diagrams/psx.puml
      
    Detailed Design: :doc:`../detailed_design/psx/psx`.

.. sw_comp:: pub_sub
    :id: SC_PIPC_PUB_SUB
    :status: accepted
    
    The pub_sub component provides Publisher and Subscriber classes to support Pub/Sub communication, with and without zero-copy messaging.
    
    Publish/Subscribe as in ara::com events or the observer pattern consists of a publisher and several subscribers.
    The subscribers subscribe to the publisher.
    The publisher can send data to all its subscribers via a single send data call.
    The subscribers get notified of a publisher data send and can consume the data from the publisher. 
    
    Detailed Design: :doc:`../detailed_design/pub_sub/pub_sub`.

.. sw_comp:: qnx
    :id: SC_PIPC_QNX
    :status: accepted
    
    Component that contains qnx-specific implementations.

.. sw_comp:: queue
    :id: SC_PIPC_QUEUE
    :status: accepted
    
    Contains lock-free queue implementations.
    
.. sw_comp:: rpc
    :id: SC_PIPC_RPC
    :status: accepted
    
    The rpc component provides classes to support Remote Procedure Call communication, with and without zero-copy messaging.

    Detailed Design: :doc:`../detailed_design/rpc/rpc`.

.. sw_comp:: rte
    :id: SC_PIPC_RTE
    :status: accepted
    
    The "Rte" component serves as the "glue" between Apps and Runtimes, to support different dynamic behaviors depending on the desired use cases.

    Detailed Design: :doc:`../detailed_design/rte/rte`.

.. sw_comp:: sd
    :id: SC_PIPC_SD
    :status: accepted
    
    The sd component includes functionalities related to the Service Discovery. It contains the following parts:

        - Message protocol for client & server
        - A "Runtime" for the client part

    Detailed Design: :doc:`../detailed_design/sd/sd`.
    
.. sw_comp:: session
    :id: SC_PIPC_SESSION
    :status: accepted
    
    It provides implementations for the session layers of Service Providers & Users, as well as related Endpoints which aggregate all layers from network to session used by PIPC Services.

    Detailed Design: :doc:`../detailed_design/session/session`.
    
.. sw_comp:: shmem
    :id: SC_PIPC_SHMEM
    :status: accepted
    
    Wrapper classes and OOP abstractions for managing posix shmem.

    .. uml:: ./Component-Diagrams/shmem.puml

.. sw_comp:: transport
    :id: SC_PIPC_TRANSPORT
    :status: accepted
    
    The transport layer within PIPC creates a bridge from sockets to applications by introducing ports and a dispatch mechanism based on those ports.

    Detailed Design: :doc:`../detailed_design/transport/transport`.
    
.. sw_comp:: utils
    :id: SC_PIPC_UTILS
    :status: accepted
    
    The utils component contains implementation for common used classes, and also provides typedef's for std types.

    .. uml:: ./Component-Diagrams/utils.puml


Network Topology
****************

We have mentioned that each socket represents a 1-to-1 connection between 2 processes. The next diagram shows the motivation behind this:

Drawing a diagram with more processes reveals the network topology PIPC implements with this approach, which is a *Crossbar Network*.
Such networks provide the highest degree of fault tolerance and enable us to fulfill Freedom From Interference requirements.
Every edge in the diagram represents a single socket, thus breaking a socket only interferes with the communication relationship between
the two processes it connects. Since only the two processes being connected by the socket have access to it, they are the only entities which
could actually break it. All other sockets remain unaffected.

.. figure:: NetworkTopology.drawio.svg
   :scale: 100 %
   :align: center

   Socket interconnect between 4 processes

Imagine zooming in to see how the inner structure of two proceses communicating with each other looks like.
We show 3 exemplary endpoints within each process logically being connected to another one.

In the diagram you see how a such a *logical* link is actually realized *physically*.
You can see a dispatcher being connected to each end of one of the 2 socket's channels within the processes. The dispatcher is part of the transport layer and
forwards the messages sent to the socket to the Endpoints, depending on the port they are addressed to. You can follow how each message originated by one of the
endpoints reaches the other one by following the communication paths and respective dstPort and srcPort.

.. list-table:: Communication between endpoints within processes

    * - .. figure:: Socket_Port_Endpoint_logical.drawio.svg
      - .. figure:: Socket_Port_Endpoint_physical.drawio.svg


Protocol Stack
**************

PIPC makes up a protocol stack consisting of the layers network, transport, session & app.
Each layer adds a certain functionality to the connection between the two ends, the following diagram shows
the key links between each layer. 

.. figure:: Layers.drawio.svg
   :scale: 100%
   :align: center

   Layer example with a PubSub app layer

In order to learn more about PIPC's protocol stack, check out :doc:`../detailed_design/protocol/protocol`.


Safety & Security Considerations
********************************

In total there are 3 different kinds of shmem segments involved in PIPC:

- Sockets for IPC communication
- Segments for Pub/Sub, one per Publisher
- Segments for RPC, one per client

Once can see that each process in the diagram is given a distinct UID (they could also be the same UID, though) and UID-based access restrictions exist for each Shared Memory segment.
These UID-based access restrictions as well as the chosen granularity of the Shared Memory segments play a crucial role to meet safety & security goals.

PIPC takes care that the following requirements are fulfilled:

- Only the UID(s) of the 2 processes *really* using the socket have access permission to it
- Only the UID(s) of the processes *really* requiring access to the specific Shared Memory segments get access permissions
- All access permissions are restricted to the necessary minimum

For sharing data in Publish/Subscribe patterns, each publisher holds its own shmem segment for its samples,
to which only the publisher has R/W access. All subscribers have R-only access to it.

For sharing data in RPC communications, each RPC client has its own shmem segment for sending requests to the RPC server and receiving responses from it.
Thus this shmem segment is R/W for both the client and the server.

Access rights to shmem segments are managed using **Posix ACLs**, so they can be granted on UID granularity.


Security
========

All Shared Memory segments are created by the daemon and initiated through Service Discovery. Processes are not able to create the segments considered for PIPC on their own, as the folder with the PIPC related segments is read-only for them.
As every communication must be initiated through the daemon, it serves as a supervising instance and no process can access any PIPC related data without the daemon granting access first.

More detailed information about the daemon and Service Discovery can be found in :doc:`../detailed_design/daemon/daemon` and :doc:`../detailed_design/sd/sd`.

The daemon provides several possibilities to allow or prohibit a certain request from a process, for example during the following procedures:

- General access to PIPC:
  Proc A requests to register at the daemon,
  the daemon checks whether Proc A is allowed to use the PIPC facilities
- Offer/Find granularity:
  Proc A sends find request for a service xyz,
  the daemon checks whether Proc A is allowed to get this service
- Process granularity:
  Proc A sends find request for a service xyz offered by Proc B,
  the daemon checks whether Proc A is allowed to communicate with Proc B


**Mapping to IAM-related SWS_CMs in ARA:**

ARA-related requirements are based on ARA services as well as events and methods within those services.
This means we don't require checks within process granularity and only the offer/find granularity from above is relevant for IAM on ARA.

Overview of IAM-related SWS_CM and how we can fulfill the requirements:

[SWS_CM_90001]{Draft} Restrictions on executing methods
  The requirement specifies that the grant enforcement shall be considered after calling a method.
  This implies that every method request would need to be checked, which leads to performance penalties for each method call.
  In PIPC we have an infrastructure in place, which allows us to check for grant rights during service discovery.
  This enables the daemon to cover grant enforcements only once initially, after the find call of the RPC Client, leading to optimum performance
  and improved security due to the daemon handling the enforcement.
[SWS_CM_90002]{Draft} Restrictions on sending events
  Similar reasoning as for SWS_CM_90001, the daemon can check grant enforcement during the register request of the publisher.
[SWS_CM_90003]{Draft} Restrictions on receiving events
  Similar reasoning as for SWS_CM_90001, the daemon can check grant enforcement during the find request of the subscriber.
[SWS_CM_90005]{Draft} Restrictions on offering services
  This requirement is closer to how we want to achieve grant enforcement in general.
  The term 'service instance' refers to ARA service instances and not PIPC service components,
  but the planned mapping from ARA service instances to PIPC service components should easily lead to the fulfillment of the requirement.
[SWS_CM_90006]{Draft} Restrictions on using services
  Same reasoning as for SWS_CM_90005.

Generally speaking, PIPC allows us to check for grant enforcement initially during the creation of the Pub/Sub and RPC classes,
which sets up the connection. The classes then store the result of the IAM request internally.


Policy Enforcement Points
-------------------------

In order to fulfill all ARA requirements for IAM, we require 2 Policy Enforcement Points:

**PEP 1: In the Daemon for Offer/Find requests**

We use IAM hooks for the RegisterProviderIdRequest & FindProviderIdRequest messages, as seen in below diagrams.

.. list-table:: PEP for Offer & Find

    * - .. uml:: ../detailed_design/daemon/Daemon_Iam_PubSub.puml
      - .. uml:: ../detailed_design/daemon/Daemon_Iam_Rpc.puml

PEP1 is able to cover the following ARA requirements:

- SWS_CM_90001: The FindProviderIdRequest of the RpcClient (= ARA Method) can be denied, making subsequent method calls return an immediate error
- SWS_CM_90002: The RegisterProviderIdRequest of the Publisher (= ARA Event) can be denied, making subsequent send calls return an immediate error (or drop them)
- SWS_CM_90003: The FindProviderIdRequest of the Subscriber (= ARA Event) can be denied, making subsequent subscription requests return an immediate error (or drop them)

SWS_CM_90005 & SWS_CM_90006 are not shown yet, as a Service Discovery protocol based on ARA Service Instances might be part of an ARA-specific extension
on top of PIPC. Note that one ARA Offer/Find request can be mapped to multiple PIPC Register/Find requests, so we can apply the same principle and do IAM checks after the request messages.


**PEP2: In the processes for initiating a connection to a ProviderId provider**

Note that two processes have only the possibility to communicate with each other via PIMP sockets. These are created on-demand, 
if PEP1 has passed for at least one ProviderId beforehand. The PEP2 is required as an additional security measure for the following situation:

- Processes A & B are connected to each other through a PIMP socket
- A ProviderId user in process A wants to connect to a ProviderId provider in process B, but it is not allowed to do so
- The ProviderId user somehow guesses the correct ProviderId provider's ports and tries to connect to it directly, bypassing the daemon

The secure connection protocol in the below diagram enables the ProviderId provider in process B to to inquire process A's UID,
so it can allow or deny the connection request. The UID of process A can be shared by the daemon with an additional field in a ConnectSocketNotification message.

.. uml:: ../detailed_design/session/SecureConnections.puml



Safety
======

The communication structures span over multiple processes, which might belong to different ASIL levels.
Special care needs to be taken for the socket handling and how untrusted processes could interfere with trusted processes in the Pub/Sub and RPC communication scenarios.

**Static View:**

To cover FFI requirements for passing messages, each process pair gets a dedicated socket, for which only the two related processes have R/W access permissions.
For shmem files involved in zero copy messaging, the access rights are always restricted to a minimum as described in the previous paragraphs.
The shmem files for all sockets are pre-allocated by the daemon and limited by an upper bound, while the shmem files for Publishers and RPC Clients are created by the daemon on-demand,
e.g. during the offer and find requests sent by the procs. 

If a safety-critical application requires such shmem files to be preallocated on startup,
a preallocation could also be handled by an additional configuration and processed during daemon startup.
If required in the future, such a configuration would be subject to further investigation (does the ARA manifest provide sufficient input?).


**Dynamic View:**

There are mechanisms for failure detection implemented in the sockets, in case one of the two processes goes rogue and renders the socket unusable.
If a failure has been detected and the socket is not usable any longer, it is reported by the socket API through its return value.

There is more details available on preliminary analyses of these safety mechanisms, for which we require feedback:

- :doc:`../detailed_design/pimp/pimp_queue`
- :doc:`../detailed_design/pimp/pimp_notifier`

In order to support FFI with regard to runtime, each socket is handled in a separate listener thread. 


Detection and Resolution of a Communication Partner Stop/Crash
--------------------------------------------------------------

The daemon registers for the disconnect pulse of the operating system which will be triggered if a process goes out of scope e.g. it crashed or was stopped.
The daemon then takes care of the following:

- The daemon removes the process from the list of registered processes
- The daemon notifies all other processes which had a socket to the crashed/stopped process
- The daemon cleans its internal data structures and frees the resources used by the crashed/stopped process

Because the daemon supervises its registered processes, it is able to notify all affected communication partners.


Handling of Slow or Unresponsive Communication Partners
-------------------------------------------------------

There are two scenarios which are considered by the Slow-Event-Receiver-Mechanism of PIPC:

- A process is slow to receive events
- A process is in a state as such it does not restitute the received data

The Goal is that no receiver (subscriber) is able to interfere other subscribers and the provider. The provider should not be blocked by a slow subscriber.
Therefore each subscriber requests during the connection establishment the number of samples it wants to handle, it is the `maxSampleCount` passed as parameter of the Subscribe function.
This `maxSampleCount` is processed by the provider and either acknowledged or acknowledged with a lower value. There is no mechanism to deny the subscription based on a `maxSampleCount` which can not be handled by the Provider.
Therewith the provider knows the amount of samples which can be send to a subscriber until the shared memory is full. 
If the shared memory of a Subscriber is full, the provider will not send any more samples to the subscriber until the subscriber restituted at least one of the received samples.
Thus, the provider can not be blocked by a slow subscriber and the slow subscriber can not interfere other subscribers.

The illustration below shows an example how the queues of subscribers are filled with samples.

.. figure:: SlowEventReceiverMechanism.drawio.svg
   :scale: 100%
   :align: center

   Slow Event Receiver Mechanism Illustration

The picture shows two important aspects of the Slow-Event-Receiver-Mechanism:

- Slow subscribers might detect that samples are missed (Example is Subscriber 3).
- The Queue Size increases or decreases the probability that the Slow-Event-Receiver-Mechanism is triggered.

The Slow-Event-Receiver-Mechanism is a feature of the Pub/Sub component and is described in detail in :doc:`../detailed_design/pub_sub/pub_sub`.


Package
*******

.. package:: pipc
    :id: BP_PIPC
    :status: accepted
    :safety_level: ASIL-B
    :includes: SB_EXE_PIPC_DAEMON, SB_LIB_PIPC, SB_LIB_PIPC_DAEMON

.. package:: pipc-sa
    :id: BP_PIPC_SA
    :status: accepted
    :safety_level: ASIL-B
    :requires:
    :includes: SB_LIB_PIPC_SA

    Description:
    """"""""""""

    PIPC-SA (Standalone) is a subset of PIPC classes, intended for usage within
    other Function Clusters to streamline and align IPC implementations. It is
    meant to be used inside xAAP only.

    .. needflow::
        :filter: ('BP_PIPC_SA' in id) or ('BP_PIPC_SA' in includes_back)
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    Dynamic Behavior:
    """""""""""""""""

    **TODO: Will be filled out in AZB-58002**


Binaries
********

Daemons
=======

.. sw_bin:: pipcd
    :id: SB_EXE_PIPC_DAEMON
    :status: accepted
    :bin_type: executable
    :safety_level: QM
    :includes: SC_PIPC_DAEMON, SB_LIB_PIPC
    
    Pipc service discovery daemon. For more info see :doc:`../detailed_design/daemon/daemon`

    
Libraries
=========
    
.. sw_bin:: pipc_lib
    :id: SB_LIB_PIPC
    :status: accepted
    :bin_type: dynamic_lib
    :safety_level: ASIL-B
    :includes: SC_PIPC_RTE, SC_PIPC_E2E, SC_PIPC_LOAN, SC_PIPC_PIMP, SC_PIPC_PROTOCOL, SC_PIPC_PUB_SUB, SC_PIPC_QUEUE, SC_PIPC_RPC, SC_PIPC_SD, SC_PIPC_SESSION, SC_PIPC_SHMEM, SC_PIPC_TRANSPORT, SC_PIPC_UTILS, SC_PIPC_PROC_REG, SC_PIPC_LINUX, SC_PIPC_QNX, SC_PIPC_FIELD, SC_PIPC_NETWORK, SC_PIPC_PSX
    
    Library that provides PIPC functionality.

    Linked to all processes using PIPC.
    Some functionality can only be achieved together with the daemon.

.. sw_bin:: pipc_daemon_lib
    :id: SB_LIB_PIPC_DAEMON
    :status: accepted
    :bin_type: header_only
    :safety_level: QM
    :includes: SC_PIPC_DAEMON, SB_LIB_PIPC

    Library that provides the daemon code.

    For the use case of extending the original PIPC-daemon its code is also provided as lib to build daemons with extended functionality which have all capabilities to serve as PIPC-daemon.

.. sw_bin:: pipc_sa_lib
    :id: SB_LIB_PIPC_SA
    :status: accepted
    :safety_level: ASIL-B
    :bin_type: header_only
    :configured_by:
    :includes: SC_PIPC_E2E, SC_PIPC_PIMP, SC_PIPC_PSX, SC_PIPC_SHMEM, SC_PIPC_UTILS, PUB_ACCESS_CONTROL_LIST, PUB_MAPPED_PTR, PUB_SOCKET

    Description:
    """"""""""""

    The PIPC-SA (Standalone) library contains a subset of the pipc_lib binary
    with necessary classes for IPC communication.

    Content of PIPC-SA:
    """""""""""""""""""

    **Note: The namespace of the interfaces below is changed for PIPC-SA to "pipc_sa". Likewise, header files are available in "pipc_sa" instead of "pipc".**

    .. needflow::
        :filter: ('SB_LIB_PIPC_SA' in id) or ('SB_LIB_PIPC_SA' in includes_back)
        :link_types: includes, realized_by
        :show_link_names:
        :scale: 40%

    Dynamic Behavior:
    """""""""""""""""

    **TODO: Will be filled out in AZB-58002**


.. TODO: Public Interfaces have not been discussed and agreed upon!
..
.. Public Interfaces
.. =================

.. .. pub_if:: pipc_interface
..     :id: PUB_PIPC_INTERFACE
..     :status: accepted
..     :realized_by: SC_PIPC_RTE, SC_PIPC_RPC
..     :includes: PUB_PIPC_PUB_SUB_INTERFACE
    
..     PIPC interfaces that will be used by Users.

.. .. pub_if:: pipc_pub_sub_interface
..     :id: PUB_PIPC_PUB_SUB_INTERFACE
..     :status: accepted
..     :realized_by: SC_PIPC_PUB_SUB

..     Publisher public interface (non zero copy)
..     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

..     .. code-block:: cpp

..       class pub_sub::Publisher {
..       public:
..           Publisher(session::ProviderId);
..           ReturnCode startOffer();
..           void send(T data);
..       }

..     `ReturnCode` type is defined here (TODO). `session::ProviderId` is defined here (TODO). And `T` can be any data type.

..     The publisher offers a piece of data of type T to its subscribers.
..     Subscription is possible once `startOffer()` was called by the publisher's user.

..     To restrict subscribers to have access to a publisher (TODO is that really so?),
..     the publisher listens only to its ´rte::Sicd` provider id which is passed to the publisher in its constructor.

..     The publisher sends the piece of data of type T via `send(T data)` to its subscribers.

..     .. uml:: sc_pub_sub_Publisher.puml

..     |

..     Publisher public interface (zero copy)
..     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

..     .. code-block:: cpp

..       class pub_sub::LoanPublisher {
..       public:
..           LoanPublisher(session::ProviderId);
..           loan::SamplePtr<T> allocate();
..           ReturnCode startOffer();
..           void send(T data);
..           void send(loan::SamplePtr<T>&& ptr);
..       }

..     `ReturnCode` type is defined here (TODO). `session::ProviderId` is defined here (TODO). And `T` can be any data type.

..     The publisher offers a piece of data of type T to its subscribers.
..     Subscription is possible once `startOffer()` was called by the publisher's user.

..     To restrict subscribers to have access to a publisher (TODO is that really so?),
..     the publisher listens only to its ´rte::Sicd` provider id which is passed to the publisher in its constructor.

..     The publisher sends the piece of data of type T via `send(T data)` to its subscribers in a zero copy manner
..     with reference counting at the subscriber end (see below).

..     The user can also call `loan::SamplePtr<T> allocate()` which returns a pointer `ptr` to which data can be written.
..     This is done via `*ptr = data`. By calling `send(SamplePtr<T>&& ptr)` the data is distributed in
..     a zero copy manner to its subscribers with reference counting at the subscriber end.
..     If all subscribers restituted their received pointers to the data, the data's memory is eventually freed by the publisher end.

..     .. uml:: sc_pub_sub_PublisherZeroCopy.puml

..     |

..     Subscriber public interface (non zero copy)
..     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

..     .. code-block:: cpp

..       class pub_sub::Subscriber {
..       public:
..           Subscriber(session::ProviderId);
..           void init(pimp:socket, PublisherCtrlPort);
..           void subscribe();
..           void unsubscribe();
..           void registerSubscriptionStateChangeCbk(void(SubscriberPublicState) subStateCbk);
..           void registerEventReceivedCbk(void() callbackMethod);
..           bool tryReceive(T& data);
..       }

..     The subscriber finds its publisher via the `init(pimp::socket, PublisherCtrlPort)` subscriber method and the publisher's `session::ProviderId`
..     passed to the constructor of the subscriber.

..     The `pimp::socket` provides a commmunication path to the publisher and PublisherCtrlPort is the control port on which
..     the publisher listens on the publisher side of the socket. Also the `session::ProviderId` is used on the publisher side.

..     The subscriber subscribes to the piece of data from the publisher via the subscriber method `subscribe()` and unsubscribes using `unsubscribe()`.

..     The subscriber provides a register callback function, via the subscriber method `registerSubscriptionStateChangeCbk(void(SubscriberPublicState) subStateCbk)`.
..     This callback function gets called by pipc when the state of the subscription of the subscriber to the publisher changes.
    
..     The subscriber provides a register callback function, via the subscriber 
..     method `registerEventReceivedCbk(void() callbackMethod)` where callbackMethod has the signature `void callbackMethod()`.
..     This callback function gets called by pipc always when data arrives from the publisher at the subscriber side.

..     The application code can be triggered via the callbackMethod registered at the subscriber to retrieve pieces of data that
..     have arrived from the publisher. To retrieve the data the application code calls `bool subscriber.tryReceive(T& data)` where T is 
..     any data type.

..     .. uml:: sc_pub_sub_Subscriber.puml

..     |

..     Subscriber public interface (zero copy)
..     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

..     The zero copy subscriber `pub_sub::LoanSubscriber` has the same public interface as `pub_sub::Subscriber` except for the method `tryReceive`.
..     The zero copy subscriber uses the signature `tryReceive(loan::LoanedSamplePtr<T> ptr)` instead of `tryReceive(T& data)`.

..     To consume the data of type T, the `LoanedSamplePtr` is dereferenced by `*ptr` or `ptr->someMember`.


Sequence Diagrams
*********************

.. toctree::
    :maxdepth: 1

    Sequence-Diagrams/sequence-diagrams.rst

    
Dependencies
************

N/A


Interfaces
**********

.. toctree::
    :maxdepth: 1

    interfaces.rst


Design Decisions
****************

.. toctree::
    :maxdepth: 1

    design_decisions.rst
