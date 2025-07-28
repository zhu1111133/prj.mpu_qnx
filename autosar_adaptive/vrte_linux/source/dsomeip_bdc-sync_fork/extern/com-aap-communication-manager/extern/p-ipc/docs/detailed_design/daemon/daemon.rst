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

Upon successful registration, the Process gets assigned a PIMP socket for further communication with the daemon. 
The daemon stores the UID of the process together with the socket, so it can relate all messages received through this socket to the UID of the sending process.


IAM
***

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


classes
*******

The Detailed Design is still **Work In Progress** (methods are missing), the following diagrams show the current state.

**Classes of the daemon:**


.. uml:: Daemon_Classes.puml


**Daemon Registries:**

The registries contain all information the daemon requires to fulfill its tasks. 
They can be thought of as a mini-embedded database with information about Processes, Shared Memory segments, access permissions, Pub/Sub & RPC entities etc.

.. uml:: Daemon_Registries.puml


**Daemon handling Start Offer Notification:**

The bellow diagram shows the Daemon's inner workings for handling Start Offer Notification.

.. uml:: Daemon_ReceiveStartOfferNotification.puml


**Daemon handling Stop Offer Notification:**

The bellow diagram shows the Daemon's inner workings for handling Stop Offer Notification.

.. uml:: Daemon_ReceiveStopOfferNotification.puml


**Daemon handling Shut Down Notification:**

The bellow diagram shows the Daemon's inner workings for handling Shut Down Notification.

.. uml:: Daemon_ReceiveShutDownNotification.puml


***OUTDATED***


**Process Registration:**

Another diagram for process startup, which focuses on the daemon's inner workings for process registration:

.. uml:: Daemon_ProcessRegistration_Sequence.puml


**Process Unregister:**

The bellow diagrams show the Daemon's inner workings regarding Process Unregister.

.. uml:: Daemon_ProcessShutdown_Sequence.puml


.. uml:: Daemon_RemoveProcess_Sequence.puml


**Process Keep Alive:**

The bellow diagram shows the Daemon's inner workings regarding Process Keep Alive. If the Keep Alive messaging fails, then the process will be removed.

.. uml:: Daemon_KeepAlive_Sequence.puml


**Pub/Sub Startup with Service Discovery:**

Diagram with different phases required for Pub/Sub and Service Discovery:

- Initialization of the Publisher & Subscriber
- Service Discovery via offer & find messages
- Setting up a Socket between the 2 Processes
- Subscription procedure

.. uml:: PubSub_Startup_Sequence.puml


**Pub/Sub Startup with Zero-Copy & Service Discovery:**

Similar to the previous diagram, but extended with instantiation and configuration of access rights to the Publisher's Shared Memory segment.

.. uml:: PubSub_ZeroCopy_Startup_Sequence.puml


**Service Discovery ARA vs. PIPC:**

Shows how the Sevice Discovery of the ARA world maps to PIPC Service Discovery.

.. uml:: AraOnPipc_Sd_Sequence.puml


**ARA Find Service:**

The bellow diagram shows how ARA Find Service can be performed on top of PIPC.

.. uml:: Daemon_AraFindService_Sequence.puml


**ARA Start Find Service:**

The bellow diagram shows how ARA Start Find Service can be performed on top of PIPC.

.. uml:: Daemon_AraStartFindService_Sequence.puml


**ARA Stop Find Service:**

The bellow diagram shows how ARA Stop Find Service can be performed on top of PIPC.

.. uml:: Daemon_AraStopFindService_Sequence.puml


**ARA Offer Service:**

The bellow diagram shows how ARA Offer Service can be performed on top of PIPC.

.. uml:: Daemon_AraOfferService_Sequence.puml


**ARA Stop Offer Service:**

The bellow diagram shows how ARA Stop Offer Service can be performed on top of PIPC.

.. uml:: Daemon_AraStopOfferService_Sequence.puml


**ARA Process Pending Requests:**

The bellow diagram shows how ARA Pending request are handled. The handling of pending request should be done after a successful ARA Offer Service or a ARA Find Service.

.. uml:: Daemon_AraProcessPendingRequests_Sequence.puml


**ProviderId Register:**

Generalized diagram for registering ProviderId (Pub/Sub), which covers all cases and focuses on the Daemon's inner workings.


.. uml:: Daemon_RegisterProviderId_Sequence.puml


**ProviderId Unregister:**

The bellow diagram shows the Daemon's inner workings for ProviderId Unregister.

.. uml:: Daemon_UnregisterProviderId_Sequence.puml


**ProviderId Start Find:**

The bellow diagram shows the Daemon's inner workings for ProviderId Start Find.

.. uml:: Daemon_StartFindProviderId_Sequence.puml


**ProviderId Stop Find:**

The bellow diagram shows the Daemon's inner workings for ProviderId Stop Find.

.. uml:: Daemon_StopFindProviderId_Sequence.puml


**ProviderId Process Pending Requests:**

The bellow diagram shows how PIPC Pending request are handled. The handling of pending request should be done after a successful ProviderId Register or ProviderId Start Find.

.. uml:: Daemon_PipcProcessPendingRequests_Sequence.puml


API (doxygen)
**************

`Link to doxygen page <../../../doxygen/html/namespacepipc_1_1daemon.html>`_.
