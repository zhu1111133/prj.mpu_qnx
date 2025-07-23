Design
========

Design Challenges
------------------

Small collection of general challenges.

- Storage of ports in node
- Message Protocol design
- Fundamental: Common com mechanism for n:1 , 1:n , 1:1:1 case? or different mechanisms.

  - Background: Efficient Server-Client relationship (n:1) and event relation ship (1:n) with different OS mechanisms..?
  - Most efficient signal line. All in QNX_MP? Or MP and pulses?
  - QNX handling of sessions. Christian implemented the ad-hoc storage of sessions (during send). When to close/override?

- Generic (Os-agnostic) interface between ports and nodes. -> Not necessary..
- Abstaction of upper API. Do we want to hide OS? Can we? This means, e.g. a generic format for node addresses.

- Reception handling 

.. warning::
    **This is work in progress!** Not aligned with current architectural work.

.. uml:: port-class-diagram.puml

Data Chunk
-----------------

Piece of data that can be sent via a Port.
Chunks are part of a shared memory, so they have an offset relative to the shm start.
They also have a state, see also: https://inside-docupedia.bosch.com/confluence/pages/viewpage.action?pageId=1624762954

Data Chunks are self contained, so that they don't need to be serialized by IPC.

ChunkAllocator
-----------------

Manages a shared memory (creation, unlink, ...) and allocates Chunks.
It may allocate chunks for multiple ports.

Port
-----------------

A Port can send and receive chunks of data to other Ports. 

Before sending data, the user of the Port needs to allocate a Chunk of data, then fill it.
Receiver of the data are not known by the Port itself.
Instead they are passed in the ``send()`` method.

Port are connected to exactly one ChunkAllocator.

Receiving a chunk is done via the ``Channel``.

Each port manage the allocated chunks that are sent via ``ChunkRef``.
They contain a reference counter, with the number of sent instances of the chunk (1:n use-case).

.. warning::

    The restitution may not be safe if the receiver is QM, because the message may be broken/malformed.

.. warning::

    This doesn't support the 1:1:1:... use case.
    ``receive()`` would need to additionally return the AllocChannelId.

*TODO*: Message format

Channel
-----------------

A channel implements the concrete - Os specific - low level IPC mechanism.
The "look-and-feel" shall be completely asynchronous:

- ``send(channelId, RawData)`` sends the data without blocking
- ``receive() -> handle`` receives data and returns a handle. This handle contains a reference to the target Port, 
  including its receive-queue. It also returns the data Chunk and the SenderId, so the the receiver Port can:

  - restitute the Chunk to the sender port
  - Answer to the sender Port in case of a request-response pattern

.. note::
    
    The ``receive()`` method is blocking until a message arrives on the channel via ``send()``. 
    This is not compliant to the QNX MP / UDS which are have a synchronous send-receive-reply pattern.

    This can be solved by having a dedicated thread in the concrete ``CHANNEL_T`` implementation that 
    would wake a condition variable. This will be a key for a later support of rx multiplexing.

Multiple Ports can reference to one Channel.
So this is possible to combine all Ports from one Process with one single Channel.
This implies that the Channel needs to rout/distribute the incoming data to the belonging receiver Port.

*TODO*: RawData transport, including routing to the receiving port

RxQueue
-----------------

Contains all the received Chunks that were still not consumed by a ``Port::received()`` call.
``Port::received()`` will block if the RxQueue is empty.

Dynamic view
-----------------

.. uml:: port_one_to_n_sequence.puml
