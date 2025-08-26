================
Design-Decisions
================

.. note:: 

    **Open questions:**

    - security/safety concept: harmonize the identity (e.g. choose uid/gid)
    - if the sender crashes, who what happens with the data? Who freezes it?
    - How to implement the restitution

    Also a few implementation details from Bastian:

    .. code::
    
        Small collection of general challenges.

        - Storage of receivers in node
        - Message Protocol design
        - Fundamental: Common com mechanism for n:1 , 1:n , 1:1:1 case? or different mechanisms.
        
            - Background: Efficient Server-Client relationship (n:1) and event relation ship (1:n) with different OS mechanisms..?
            - Most efficient signal line. All in QNX_MP? Or MP and pulses?
            - QNX handling of sessions. Christian implemented the ad-hoc storage of sessions (during send). When to close/override?
        
        - Generic (Os-agnostic) interface between ports and nodes. -> Not necessary..
        - Abstraction of upper API. Do we want to hide OS? Can we? This means, e.g. a generic format for node addresses.


User interface
------------------

Shall the produced/sent Messages be typed or not?

    .. need:: Message typing
        :status: open
        :id: PIPC_DECISION_MESSAGE_TYPING

            .. warning::
                TODO! Really required? Same strategy for Node, Port and SamplePort?

            The aim of p-ipc is mainly to be a transport mechanism.
            For example: the transported payload shall not be serialized, so the transported data shall be completely mem-copyable.
            As the data is mem-copyable we also expect it not to be destructed. Destruction is actually only required for RAII, 
            which is not what we would like to achieve in this communication layer.
            
            That's why we choose to have messages an untyped payload.

Shall the API be OS Agnostic?

    .. need:: OS agnostic user API
        :status: open
        :id: PIPC_DECISION_OS_AGNOSTIC
    
            An OS specific API may be hard to handle for user needing an OS variance. This may require many switches in the code base of the user.
            It is better have an OS agnostic user API.

            This could be achieved:
            
            (A) by using polymorphism (probably more elegant, but hard to achieve without dyn mem allocation) or
            (B) by guarantying the user code to compile on any platform (probably more optimized for performance, but less elegant). 
                Making use of partial template specialization makes great sense!
            (C) by ... ???

            **Decision (TODO)**: keep the code of ``Port`` and ``SamplePort`` Os agnostic. ``Node`` / ``ShmManager`` 
            would wrap the Os complexity.

The p-ipc (especially the message passing rx side of a ``Node``) will need to be carried by at least one thread.
Does the user need to provide them threads? Or do we want the p-ipc implementation to provide them?

    .. need:: Threading of p-ipc
        :status: open
        :id: PIPC_DECISION_THREADING

            **Thread provided by p-ipc implementation**:
                
            - Pros: easier to integrate for the user.
            - Cons: hard to control the scheduling (e.g. safety, real time behavior of threads, ...).

            **Thread provided by user code**:
                
            - Pros: scheduling can be flexibly controlled; p-ipc code smaller, easier to verify.
            - Cons: lot of user code required.

            **Decision (TODO)**: the flexibility has a high value, as the scheduling needs to be adapted for 
            many different projects specific requirement (e.g.: response time, safety, Autosar, ...).
            That's why we choose to go for a non-threaded implementation. For convenience, the use 
            may choose to implement a threaded wrapper around p-ipc.

            For ensuring performance the user may choose to implement a proactor pattern on consumer side:
            
            - a dedicated thread blocks on the arriving data to the Node (which manages the concrete OS 
              message passing). The data is then routed to the correct port's rx queue.

            - one or multiple thread are waiting for multiple consumer ports to get their data. This could 
              be achieved with a blocking ``select(port_list)`` call.

What is the behavior API from user perspective?

    .. need:: user API behavior (Port/Node)
        :status: open
        :id: PIPC_DECISION_API_BEHAVIOR

            This sequence diagram shows how Producer and Consumer Ports/Nodes are interacting with each other.

            **Disclaimer**: the proposed method names/parameter are not finalized.

            .. uml:: api-behavior.puml

    .. need:: Node technology
        :status: open
        :id: PIPC_DECISION_NODE_TECHNOLOGY

            **Alternative A**: QNX MP
                
                pros:

                    - recommended by QNX

                cons:

                    - synchronous IPC (blocking send), even though it would be possible to build a pseudo async wrapper around it.
                    - may involve one or more copy of a relatively small amount of data

            **Alternative B**: asynchronous version of QNX MP

                Use QNX Pulse together with a shared memory to transport commands (e.g. queued in a lock free ring buffer).
                
                pros:

                    - purely async

                cons:

                    - more complex to implement (e.g. lock-free queue in shared memory)

            **Alternative C**: QNX async messaging
            
                pros:
                    
                    - This is actually exactly what wee need from a functional point of view, see also the list of 
                      use cases available here: http://www.qnx.com/developers/docs/6.5.0/index.jsp?topic=%2Fcom.qnx.doc.neutrino_technotes%2Fasync_messaging.html

                cons:
                
                    - deprecated :(

            **Alternative D**: UDS
            
                pros:
                
                    - supported by QNX&Linux

                cons:

                    - no ASIL-D certification
                    - QNX implementation based on TCP/IP stack: what is the performance?

            **Decision**: TODO - current prototyping based on QNX MP
            

Message restitution strategy
-----------------------------

    .. need:: Message restitution strategy
        :status: open
        :id: PIPC_DECISION_MESSAGE_RESTITUTION

            **Alternative A**: Using a ``Port``

                pros:

                    - probably easier to implement

                cons:

                    - depending on the Port's implementation: may involve synchronous IPC call
                    - increases the amount of context switches

            **Alternative B**: The "non violent" way
                
                pros:

                    - 
                
                cons:

                    - more complex to implement
                    - may consume a lot of memory, when the amount of communication partner scales

            **Decision**: 
                        
                                    
Split protocol and payload
--------------------------

Iceoryx uses the messaging framework to send payload and protocol in-band. This leads to the unwanted situation that all participants of one "topic" (publisher and subscribers to data of one port) to need write access to the same shared memory. This way, each participant could compromise the complete payload and control memory, breaking the complete communication.

splitting up the protocol and payload, therefore transporting protocol (transferring state) out-of-band resolves this issue at the cost of increased latency. (each protocol step takes 2 or 3 protocol messages that take individual latency while switching contexts several times to reach the receiver.

tbd: how much is this latency

However, the latency is individual for each port. There is no central daemon involved in the communication. The protocol is P2P between publisher and its subscribers.

**Aspects affected**: latency, performance, robustness, ASIL

Use QNX message passing
-----------------------
QNX message passing is the fastest safety-qualified way to transmit data in QNX. Therefore this mechanism was chosen. The mechanism is not available on Linux. A different mechanism must be found for Linux, OS, Windows. Unix Domain Sockets might be an option.

tbd: if priority inheritance that comes with QNX message passing is beneficial for our use-case.

**Aspects affected**: portability, performance, latency, ASIL

Use mmap and mmap_peer to map shared memory into processes
----------------------------------------------------------
Idea is takeover from Iceoryx. However, we want to use shared memory specific for each port. Not a single large memory block.

tbd: interview Markus Zetlmeisl & MOM / DADDy team for additional insights

**Aspects affected**: ASIL, performance, latency, throughput, robustness

Rely on user and group ids for security
---------------------------------------
User and group IDs are well-established mechanisms in any flavor of posix OS. If we implemented it on our own, we would likely fail.

**Aspects affected**: security, robustness

Use QNX processes
-----------------
Application processes are separated by QNX process separation. Illegal memory access is handled by the segfault mechanism

**Aspects affected**: ASIL

Access control using QNX users / groups or mmap_peer()
------------------------------------------------------
unhandled. Work necessary

**Aspects affected**: security
