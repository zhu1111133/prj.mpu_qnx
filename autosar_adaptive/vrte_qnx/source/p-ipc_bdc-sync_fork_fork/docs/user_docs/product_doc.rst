Product Documentation
#####################

.. warning::
  This documentation is **internal** and not meant for the customer!


Introduction
************

With `PIPC` we want to address the challenge of

- passing messages and
- sharing data

between processes in the same operating system.

`PIPC` addresses these challenges with a fast message passing mechanism for small information and additional means for sharing large data.

.. _Msg_Passing:

Passing Messages
****************

.. uml:: NToN_Msgs.puml

The diagram shows the basic setup for message passing between processes.

- So-called *PIMP sockets* are located in shared memory, one for each communication tuple.
- A transport layer in each process creates a bridge from sockets to endpoints by introducing ports and a dispatch mechanism based on those ports.
- Endpoint elements incorporate specific application protocols. Different protocols can run over the same transport in parallel.

This is quite similar to a standard network stack in that the transport (TCP/IP or UDP/IP) allows to run various application protocols (e.g. http, ftp) in parallel.

PIPC also ships with a couple of application protocols. The following communication patterns are supported:

- Publish/Subscribe (*aka* 1:n communication *aka* ARA Events), see :doc:`../detailed_design/pub_sub/pub_sub`
- Remote Procedure Calls (*aka* n:1 communication *aka* ARA Methods), see :doc:`../detailed_design/rpc/rpc`

There exist also a couple of other application protocols under the hood, for use cases like Service Discovery and Shared Memory Reservation.


**Sockets**:

For passing messages between processes, a custom socket implementation consisting of two lock-free queues and a signaling mechanism (e.g. Semaphore) is used.
Each socket is a 1-to-1 connections between 2 processes.

See :doc:`../detailed_design/pimp/pimp` for details.

Sharing Data
************

`PIPC` provides mechanisms for transmitting messages either directly or via zero-copy messaging.
The zero-copy mechanism is encapsulated in a separate 'loan-restitute' communication protocol, further info can be found in :doc:`../detailed_design/loan/loan`.

Sharing Data not only involves the loan-restitute protocol, but also requires using Shared Memory segments which are accessible by
both senders and receivers of the data to be shared. In practice we have two different kinds of segments:

- Each Pub/Sub Publisher has a segment for sharing Event data
- Each RPC Client has a segment for sharing Request data (and receiving the Response data in the same segment)

An overview of how a communication with the required Shared Memory segments looks like is shown in the next diagram.
It is exemplary for multiple processes communicating via Pub/Sub as well as RPC patterns. This diagram also shows UID-based access permission handling,
which will be taken up again when discussing Safety & Security considerations.

.. uml:: NToN_MsgsAndData.puml


Runtimes, Service Discovery & the Daemon
****************************************

PIPC can be deployed for different setups, for example in a static mode with a pre-defined environment or in a dynamic mode with the help of a Service Discovery protocol and a daemon.
The dynamic setup with the daemon is not shown in the above diagram for a better overview. Note that the daemon would simply be an additional process within the diagram, again with dedicated sockets
connecting it to each of the other processes.
Each connection between 2 processes use a listener thread. These threads can be preallocated at start-up in order to avoid dynamic memory allocation after kRunning is reported.
The allocation mode of listener threads can be controlled using environment variable ``PIPC_PREALLOCATE_THREADS``:

  - in case ``PIPC_PREALLOCATE_THREADS`` is set to ON, the listener threads will be started at the startup of the daemon and SD Runtime
  - in case ``PIPC_PREALLOCATE_THREADS`` is set to OFF, listener threads will be started at new connection requests
  - in case ``PIPC_PREALLOCATE_THREADS`` is not set, the default option will be used which is dynamic allocation

For more information about runtimes, take a look at :doc:`../detailed_design/rte/rte`.
For more information about the dynamic mode with Service Discovery, see the documentation in :doc:`../detailed_design/sd/sd` and :doc:`../detailed_design/daemon/daemon`.
