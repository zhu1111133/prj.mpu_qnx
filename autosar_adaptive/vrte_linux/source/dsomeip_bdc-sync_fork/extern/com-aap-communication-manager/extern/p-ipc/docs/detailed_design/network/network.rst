network
#######

Each process in PIPC is called a node, and nodes can communicate with each other by using PIMP Sockets.
The system of all nodes is called a PIPC network. A node can be uniquely identified with a NodeId, which is a uint16.

The provided Listener class sets up a thread to listen on incoming messages from a socket and forward them to a receiver, which
processes them. Additionally it supports scheduling a command, which gets executed once in the context on the listener thread,
and then continues to listen to incoming messages.

.. uml:: Listener_States.puml


API (doxygen)
**************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1network.html>`_.
