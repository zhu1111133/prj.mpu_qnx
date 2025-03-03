sd
##

The sd component includes functionalities related to the Service Discovery. It currently contains the following parts:

- Message protocol for client & server
- A "Runtime" for the client part


Service Discovery and the ProviderId
************************************

Pub/Sub & RPC entities are identified through ProviderIds. Each ProviderId represents a Unique Identifier of a Provider entity in the machine.
These ProviderIds are used in Service Discovery to make sure that Provider and User are negotiating about the same service.


Message Protocol
****************

The following messages are used to implement Service Discovery.

.. list-table:: Client Messages
   :header-rows: 1
   :width: 100%

   * - Name
     - Context
     - Contents
   * - RegisterProviderRequest
     - Request the server to register a Provider
     - | ProviderId, the provider's port and a segment size. 
       | A sample pool will be setup by the daemon in case the segment size is bigger than 0
   * - RegisterUserRequest
     - | Request the server to register a User. 
       | In case of ProviderId offer change, the requester will be notified with
       | ProviderOnlineNotification and ProviderOfflineNotification
     - | ProviderId, segment size and segment suffix.
       | A sample pool will be setup by the daemon in case the segment size is bigger than 0
   * - StopFindProviderNotification
     - | Notify the server to not send notifications anymore about the offering
       | change of the ProviderId to the requester of RegisterUserRequest
     - | ProviderId
   * - UnregisterProviderNotification
     - | Notify the server that a (previously registered) ProviderId
       | should be unregistered. A StopOffer will also be done if the 
       | Provider is still offering.
     - ProviderId
   * - StartOfferNotification
     - | Notify the server that a (previously registered) Provider is currently offering.
       | This will lead to a ProviderOnlineNotification to be sent to the interested
       | clients
     - ProviderId
   * - StopOfferNotification
     - | Notify the server that a (previously registered) Provider has stopped offering.
       | This will lead to a ProviderOfflineNotification to be sent to the interested
       | clients
     - ProviderId  
   * - SyncIndication
     - Request a synchronization with the server
     - No content
   * - ThreadPoolSizeNotification
     - Send the size of the client's threadpool to the Server.
     - threadPoolSize

.. list-table:: Server Messages
   :header-rows: 1

   * - Name
     - Context
     - Contents
   * - RegisterProviderReply
     - Answer to a previous RegisterProviderRequest
     - | ProviderId and a ReturnCode. The Provider has been registered if the ReturnCode
       | is kOk. See possible sd return codes <here> (add link with doxygen ReturnCode enum)
   * - RegisterUserReply
     - Answer to a previous RegisterUserRequest
     - | ProviderId and a ReturnCode. The Find request has been accepted if the ReturnCode
       | is kOk. See possible sd return codes <here> (add link with doxygen ReturnCode enum)
   * - ProviderOnlineNotification
     - Notify the interested clients that the Provider has started offering.
     - ProviderId, provider's port and provider's socket id.
   * - ProviderOfflineNotification
     - Notify the interested clients that the Provider has stopped offering.
     - ProviderId
   * - SocketOnlineNotification
     - Notify the client that it shall connect to a socket
     - | Socket Id and the connection mode (normal, crossover or loopback).
       | It contains also the nodeId and the UID of the process on the other side.
   * - SocketOfflineNotification
     - Notify the client that it shall disconnect from a socket
     - Socket Id
   * - SyncAcknowledge
     - Answer that a to a previous SyncIndication
     - No content
   * - ConnectionRefusedNotification
     - Notify the client that it's connection to another process was refused.
     - No content


Example
*******

The basic scenario of Service Discovery is the following: There is a Provider in one process, which offers a service. There is also a User in another process, which
wants to get the address information related to the Provider and connect to it. The SD server makes sure that the Provider & User can find each other, it sees their processes as separate SD client entities.

What happens, when the Provider starts up?

- it sends a RegisterProviderRequest to the server
- the server stores the Provider's information and replies with RegisterProviderReply to the Provider
- the Provider later sends a StartOfferNotification to the server, signaling that it is available
- from this point on, the server resolves incoming RegisterUserRequest with the information it got from the provider

What happens, when the User starts up?

- it sends a RegisterUserRequest to the server
- the server stores the User's information (for later notifications) and replies with RegisterUserReply to the User
- once the requested ProviderId is offered, the server will resolve the request and will notify the User with ProviderOnlineNotification


Communication Protocol
***********************

.. uml:: Sd_Client_Server_Protocol.puml


Runtime
***************

The SD Runtime is instantiated within each client process. It incorporates the following functionalities:

- provides the communication bridge to the SD server
- manages registration & unregistration of PIPC components
- handles all communication with regard to Service Discovery (online & offline notifications of Providers)
- handles all pimp sockets and their listener threads

If a PIPC component unregisters itself from the SD Runtime and gets destroyed, it is important that no messages in the listener threads
are currently processed or about to be processed, which still refer to the to-be-destroyed component.

To accomplish this, the SD Runtime offers a threadSync() method, which must be called after unregistering and before destroying the component.
The thread synchronization mechanism schedules a command in every listener thread, which represents a synchronization point.
The method only returns after all threads have passed the synchronization point, thus making sure that no message processing is done for the
to-be-destroyed component.

For convenience purposes, a wrapper is provided via the sd::App template class similar to the rte::App. This wrapper handles registration at
component construction and unregistration and a follow-up thread synchronization at destruction.

The Runtime also includes a mechanism to set up a synchronization point with the SD server via the sdSync() method.
The method sends a SyncIndication message to the server and blocks until the server's SyncAcknowledge message is received.
This mechanism can be utilized to make sure all previous messages have been processed by the server.
As this implicitly leads to a flush of the SD socket's rx channel, it can also be utilized to reduce backpressure on the SD socket.

.. uml:: Sd_Runtime_Classes.puml

.. uml:: Sd_Runtime_ProviderOnlineNotif.puml

.. uml:: Sd_Runtime_ProviderOfflineNotif.puml

.. uml:: Sd_Runtime_SocketConnectNotif.puml

.. uml:: Sd_Runtime_SocketOfflineNotif.puml


API (doxygen)
***************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1sd.html>`_.


TODOs
*****

**In general:**

- Think about how to structure the components SD Client, SD Server & Daemon better
- IAM PEP2 was not taken into consideration in the current protocol. Further discussions are needed.
