transport
#########

The transport layer within PIPC creates a bridge from nodes to "endpoints" within nodes by introducing ports and a dispatch mechanism based on those ports.
Messages can be addressed to these "endpoints" by sending to a socket and a port. For setting up reception, endpoints can register a callback at the MsgDispatcher to get a port assigned to them.
The callback will be invoked once a message with the assigned port no. is received.


Classes
********

Overview of the main classes involved in the transport layer:

.. uml:: Transport_Classes.puml


Sequence Diagrams
*****************

| The following sequence diagram shows an overview of how messages are transmitted:
| A user passes a buffer with a message to the middleware's transport layer, which takes redirects it to the specified socket and appends the port information to it.

.. uml:: Simple_Message_Sequence.puml


| A more detailed sequence shows how the transport classes are involved in message transmission:
| The redirection towards a {socket, port} pair is done by the Endpoint at the sender side, while the receiver's Listener receives the message and redirects it to the MsgDispatcher.
  Eventually the MsgDispatcher determines the callback function and invokes it.

.. uml:: Detailed_Message_Sequence.puml
