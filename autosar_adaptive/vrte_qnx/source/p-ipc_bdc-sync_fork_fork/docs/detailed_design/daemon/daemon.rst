daemon
######

The daemon takes care of the following tasks:

- Service Discovery (for the protocol description see :doc:`../sd/sd`)
- Setting up sockets between Processes
- Setting up shared memory segments and managing access rights to them

| All of the daemon's activities are done on-demand to support flexible system configuration.
| For example:
| When a process starts, it registers itself at the daemon and gets assigned a PIMP socket for Daemon<->Process communication.
| When a Publisher requests to register its ProviderId, the Daemon checks the request and prepares a Shared Memory segment for it.
| When a Subscriber requests to find a Publisher via ProviderId, the Daemon checks the request and sets up a PIMP socket between the Publisher and Subscriber Process.
  It also grants the Subscriber's Process access to the Publisher's Shared Memory segment and so on.


Process Registration
********************

The first thing every process has to do upon startup is registering itself at the PIPC daemon.
This is currently implemented in a sub-component :doc:`../proc_reg/proc_reg`. It provides a protocol for clients (= processes) to register themselves at a server (= daemon).

The below diagram shows the Daemon's inner workings for handling a connection request.

.. uml:: Daemon_ProcessRegistration.puml

Upon successful registration, the Process gets assigned a PIMP socket for further communication with the daemon. 
The daemon stores the UID of the process together with the socket, so it can relate all messages received through this socket to the UID of the sending process.


Process Shutdown
****************

During process shutdown the connection to the PIPC daemon is closed either by the process itself or by the operating system in case of a crash.
The daemon detects this and triggers a cleanup of the associated resources according to the diagram depicted below.

.. uml:: Daemon_ProcessShutdown.puml

Depending on the running operating system different disconnect detection methods are used:
On a QNX system a disconnect pulse is sent over the channel to the daemon.
On Linux the daemon listens for ``EPOLLRDHUP`` and ``EPOLLPRI`` IO events on the opened UNIX socket, instead.


Connection Error Cases
**********************

Various errors might occur during the lifetime of the daemon:

#. A process crashes during registration on the daemon

    On a QNX system the process sends the registration request via channel message. Sending over channels is atomic - meaning that only complete messages
    can be received by the daemon. If the process crashes before the message was sent, the daemon doesn't receive any message, thus, does not even know
    about the new registration attempt. Otherwise, the daemon receives the full request message, processes it and then receives the disconnect pulse from
    the operating system. It then behaves in the same way as if the process crashed at a later time.

    On a Linux system the process might crash during the connection establishment or before sending the complete request message. In fact the process can
    choose to send the request message with multiple system calls. As a result the daemon might either not be able to accept the new client connection or
    receive an incomplete request message. In both cases the daemon ignores the connection request completely and continues to listen for other incoming
    connections.

#. Multiple processes try to register themselves with the same identifier

    The daemon checks whether another process is already using the same identifier.
    If this is the case and the found process is not marked as terminated, the registration is rejected with a kRegisterDeny reply.
    No additional resources were created. New registration requests can be sent to the server afterwards.

#. More processes try to register than the allowed maximum

    During registration of a new process, the daemon compares the number of registered processes with the allowed maximum.
    If the maximum is already reached, the registration is rejected with a kRegisterDeny reply.
    No additional resources were created. New registration requests can be sent to the server afterwards.

#. A process crashes after registering users and/or providers

    The operating system notifies the daemon with a disconnect pulse. Already registered users and providers of the process are marked as not registered and not offering.
    Additionally, all segments connected to the crashed process are released and connection partners are notified.
    The listener on the socket, however, keeps running in case of the expected reconnect. New registration requests can be sent to the server afterwards.

#. A process disconnects temporarily because of a connection issue

    Temporary disconnects are handled in the same way as process crashes.

#. A process tries to register more users/providers than the allowed maximum

    When a new user/provider registration request is received by the daemon, it compares the number of registered users/providers for this process
    against the allowed maximum.
    In case the allowed number is already reached, the registration is rejected with a kSdRegistryFull reply.
    The connection between process and daemon stays functional and no changes to the registered users and providers are made.


IAM (Outdated)
**************

IAM is planned to be handled by the daemon during Service Discovery, via process UIDs.
In order to cover IAM, the daemon requires a reliable way to identify the originator of any message it receives.
This is why the UID of a process is stored together with its socket to communicate with the daemon.

For granting or denying access to ProviderIds, hooks are planned to be provided during the reception of RegisterProviderId and FindProviderId messages.
This way ProviderId providers can be denied from offering a ProviderId (since registering a ProviderId is a prerequisite to offering it),
while ProviderId users can be denied from receiving the information required to connect to a ProviderId provider.

The below diagrams show the sequences for Pub/Sub and RPC use cases. The IAM checks are essentially the same, the main difference lies in
the way shared memory segments are created and access permissions to them are set.

.. list-table:: 

    * - .. uml:: Daemon_Iam_PubSub.puml
      - .. uml:: Daemon_Iam_Rpc.puml


Classes
*******

**Classes of the daemon:**

.. uml:: Daemon_Classes.puml


**Daemon Registries:**

The registries contain all information the daemon requires to fulfill its tasks. 
They can be thought of as a mini-embedded database with information about Processes, Shared Memory segments, access permissions, Pub/Sub & RPC entities etc.

.. uml:: Daemon_Registries.puml


Sequence Diagrams
*****************

The daemon acts as a server for the apps registered at Service Discovery Runtime.
Below can be seen the diagrams of the messages that can be communicated from the sd runtime to the daemon.

**Register Provider Request:**

.. uml:: Daemon_ReceiveRegisterProviderRequest.puml


**Register User Request:**

.. uml:: Daemon_ReceiveRegisterUserRequest.puml


**Stop Find Provider Notification:**

.. uml:: Daemon_ReceiveStopFindProviderNotification.puml


**Unregister Provider Notification:**

.. uml:: Daemon_ReceiveUnregisterProviderNotification.puml


**Start Offer Notification:**

.. uml:: Daemon_ReceiveStartOfferNotification.puml


**Stop Offer Notification:**

.. uml:: Daemon_ReceiveStopOfferNotification.puml


**Unregister User Notification:**

.. uml:: Daemon_ReceiveUnregisterUserNotification.puml


**Socket Offline Complete Notification:**

.. uml:: Daemon_ReceiveSocketOfflineCompleteNotification.puml


Below can be seen some helper diagrams used for message communication between Daemon and SD Runtime.

**Process Pending Registrations:**

After a new provider has been registered or after a user has been registered and the provider is already registered, a message is sent to the provider and/or user involved.

.. uml:: Daemon_ProcessPendingUser.puml


**Connect Processes:**

On the first pending user of a process, the user process connects to the provider process only in case the receive channel isn't dirty. 
If the channel is dirty, its context gets saved in a container and then on a SocketOfflineCompleteNotification the processes are connected.

.. uml:: Daemon_ConnectProcesses.puml


**Process Proc Disconnect:**

When a process disconnects, a message is sent to the processes that were connected to it.

.. uml:: Daemon_ProcessProcDisconnect.puml


**Send Provider Online Notifications:**

When a provider starts offering, a message is sent to all users that are registered and pending.

.. uml:: Daemon_SendProviderOnlineNotification.puml


**Send Provider Offline Notifications:**

When a provider stops offering, a message is sent to all users that are registered.

.. uml:: Daemon_SendProviderOfflineNotifications.puml

API (doxygen)
*************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1daemon.html>`_.
