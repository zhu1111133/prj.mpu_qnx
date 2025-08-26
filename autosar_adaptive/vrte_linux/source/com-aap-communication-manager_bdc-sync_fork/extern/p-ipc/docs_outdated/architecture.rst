Architecture
=====================================================

Architectural decisions
-----------------------

The following architectural decisions shall be considered during the development of p-ipc. The architectural decisions shall be reflected during design, implementation and review of new features or change requests for p-ipc.

.. need:: p-ipc shall consist of a lean high-performance IPC core.
  :links: PIPC_REQ_0002, PIPC_REQ_0003
  :id: PIPC_ARC_0001
  :status: open
  :tags: driver;ASIL

  The IPC core shall only maintain cross-cutting communication features used by all stakeholders. The core shall be kept as lean as possible for the sake of reduced complexity, thus to achieve "reliability", "maintainability" and "performance efficiency" (ref ISO 25010).

.. need:: Convenience and dynamic functionalities shall be built on top of the IPC core functionality.
  :id: PIPC_ARC_0002
  :status: open
  :tags: driver;ASIL

  The main goal is to avoid bloat of the productive embedded code with generic features, that may only be used for certain but not for all use cases. 
  Complexity shall be shifted to tools and addons.

.. need:: SW components of p-ipc shall be kept small and of low complexity.
  :links: PIPC_REQ_0002, PIPC_REQ_0003
  :id: PIPC_ARC_0003
  :status: open
  :tags: driver;ASIL

  Contributes to "reliability" (availability, fault tolerance, recoverability) from ISO 25010.

.. need:: "Decomposition" for p-ipc elements as it is known from ISO 26262 shall not be performed for the IPC core functionality.
  :links: PIPC_REQ_0003, PIPC_REQ_0005
  :id: PIPC_ARC_0004
  :status: open
  :tags: driver;ASIL;performance

  Interferes with performance needs and adds unnecessary complexity to fulfill SaRA requirements.

Static view
------------

The idea is to make the architecture more clear by mapping the functionalities we have in mind into layers.

.. uml:: components.puml

See also the :doc:`prototype of the agreed interface<./prototype_agreed_interface>` 

MsgTransport
^^^^^^^^^^^^^^^^^^^^^^^^^

This is a transport protocol that sends data to remote ports. As this relies on copy, 
this can be used for transporting small messages.

SharedMemoryTransport
^^^^^^^^^^^^^^^^^^^^^^^^^

This is a transport protocol that sends shared data to remote ports (zero copy). As this relies on copy, 
this can be used for transporting big messages. It manges the lifetime of each 
zero-copy-message (ownership, borrow count, ...).

Publish Subscribe
^^^^^^^^^^^^^^^^^^^^^^^^^

This is part of the middleware.
``PublishSubscribeMsgBased`` directly makes use of the ``MsgTransport``
(for small messages) while the ``PublishSubscribeMemBased`` layer uses 
the ``SharedMemoryTransport``.











Sample Protocol Layer
^^^^^^^^^^^^^^^^^^^^^^

The Shmem Protocol Layer provides the zero-copy send/receive of messages and their lifetime.

.. need:: SamplePort
   :status: open
   :id: PIPC_ARC_LAYER_SAMPLEPORT

      This component provides:
      
      - the allocation of ``Sample`` of various sizes. Depending on the size, the Sample's 
        payload is self contained (for small size) or coming from the shared memory (for 
        big payload's size).
      - the restitution of received ``Sample`` to the Sender.
      - the management of each ``Sample``'s lifetime, ownership and borrowing. TODO: link to detailed explanation.

      This is built on top of the :need:`PIPC_ARC_LAYER_PORT`, which is used for notifying 
      the sending of a ``Sample``. The :need:`PIPC_ARC_LAYER_PORT` may also be used for some internal sync (e.g. Sample restitution).

Transport Layer
^^^^^^^^^^^^^^^^^^^^

The transport layer manages the :need:`PIPC_ARC_LAYER_PORT` provided by ``p-ipc``, 
which are used by the user (e.g. *My Middleware*, see also diagram above).

.. need:: Port
   :status: open
   :id: PIPC_ARC_LAYER_PORT

      - Ports are addressable. They can produce and consume Messages.
      - They can asynchronously send Messages to other Ports via :need:`PIPC_ARC_LAYER_NODE`.
      - Received Messages are queued inside of the receiver Ports. 

      This component is independent the *zero-copy msg management*.

Network Layer
^^^^^^^^^^^^^^^^^^^^

.. need:: Node
   :status: open
   :id: PIPC_ARC_LAYER_NODE
   :links: PIPC_ARC_0002

      - Each Node has a dedicated address
      - used to send/receive raw data
      - distributes raw data coming to the queue of the belonging :need:`PIPC_ARC_LAYER_PORT`
      - Abstracts the concrete os specific message passing mechanism.

Summary
^^^^^^^^^^^^^^^^^^^^

Here is an example with one Publisher and two Subscribers. How the different component could be deployed, including :need:`PIPC_ARC_LAYER_PORT` and :need:`PIPC_ARC_LAYER_NODE`

.. warning::
   This diagram is currently work in progress.

.. uml:: architecture-component-diagram.puml

Architecture ideas
------------------

The initial ideas how to solve the problem are:

* Use QNX message passing as fundamental control-line (protocol messages are represented as qnx messages)
* Use mmap or mmap_peer (QNX specific) to map shared memory into processes
* Payload data is sent only using mapped shared memory.

   * tbd: is there a break-even that separates performance benefits of QNX messages from shared memory for payload?

* Rely on user ids and group ids to get security right. (map a file in /dev/shm to which the process has only read access)

   * tbd: Alternative: mmap_peer can give rights to PIDs

* Subscribers only get read access to shared memory
* Publishers get read/write access only to the memory representing their publisher ports. TBD if it is feasible to revoke mapping to a payload buffer once it is sent.
* Protocol data is sent using QNX message passing. Protocol state is stored only in the Publisher port control.

