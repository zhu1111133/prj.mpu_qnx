###
sd
###

.. sw_comp:: sd
    :id: SC_COM_SD
    :status: accepted
 
    Provision of the ARA:COM SD API and redirection to a configured binding.

    Detailed Design: :doc:`../../detailed_design/sd/detailed_design`

****************
Design Decisions
****************

.. des_dec:: Handling variable size data
    :id: DD_SD_VARIABLE_SIZE_DATA
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to manage variable size data. 

    **Decision:**

    The variable size data needs to be considered in the definition of the Service Discovery Message Protocol.
    
    **Rationale:**
    
    Due to the possibility to request (and report) one to many InstanceIds in Service Discovery, request and reply data can be of variable size.
    This is also represented in the COM API by using data types like InstanceIdentifierContainer.

    Packets sent via PIPC's PIMP sockets have a limited size of xx Byte depending on the PIPC configuration. Since there is no transport layer protocol available to send messages
    which span over multiple packets, the variable size data needs to be considered in the definition of the Service Discovery Message Protocol.
    For this reason any message which could be of variable size contains the first InstanceId and a counter for remaining InstanceIds,
    followup messages each contain up to ca. [max_msg_payload_size]/[sizeof(InstanceId + MinorVersion + minimumMinorVersionFlag)] InstanceIds
    and keep getting sent until all InstanceIds are transmitted.
    The minimumMinorVersionFlag is contained only in the Client Messages. When versionDrivenFindBehavior is set to minimumMinorVersion, minimumMinorVersionFlag is set to true.

.. des_dec:: Concurrency considerations
    :id: DD_SD_CONCURRENCY
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to manage concurrency in communciation regarding Service Discovery.

    **Decision:**

    Multi-part messages need to be protected by a mutex.
    
    **Rationale:**
    
    On the User side the data needs to be split during the send process and merged again during the receive process.
    Since Service Discovery is not considered to be a performance-critical functionality, the goal is to keep the implementation as simple as possible:

    - The receiver part shall not have to worry about managing multiple requests or replies at the same time
    
        - If a request or reply consists of multiple messages, the messages shall not intertwine with ones from another request or reply
        - This means sending any ARA SD multi-part messages needs to be protected by a mutex

    - The first message of a request contains only one InstanceIdentifier, followup messages contain the remaining InstanceIdentifiers

    Since all communication regarding Service Discovery is done under a mutex, replies to requests used in the context of synchronuous calls do not
    require any information to refer to the previous request. The reply can simply be mapped by reading the next message(s) from the socket,
    blocking the receiver until the complete message is succesfully received.

    The handling of multi-part request messages in the Server follows an exception to this rule:

    It must not block on the reception of such messages, as an untrusted App could lead the Server into a deadlock.
    Therefore the Server contains a list of pending requests, so it can immediately unblock after receiving a part of a message
    and be ready for another Client.

.. des_dec:: Race conditions
    :id: DD_SD_RACE_CONDITIONS
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to manage race conditions for received replies.

    **Decision:**

    Use of a separate buffer for received replies, which does not get overriden when receiving notifications. 
    
    **Rationale:**
    
    Due to the asynchronous nature of the StartFindService-related behavior, it could happen that a Runtime user acquires the mutex, sends a request
    and is then confronted with a reply to one or more availability updates from previous StartFindService requests.

    The Runtime logic accounts for this possibility by using a separate buffer for received replies, which does not get overriden when receiving
    notifications. During a synchronuous IPC call to the server, all reply data is copied to the stack before releasing the mutex used for the request-reply
    transaction.

    More information can be found in the doxygen of the Client class.

.. des_dec:: Implementation of user-defined data types
    :id: DD_SD_USER_DEFINED_DATA_TYPES
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to implement user-defined data types.

    **Decision:**

    Use FindServiceHandle.
    
    **Rationale:**
    
    FindServiceHandle:
    This handle is needed to refer to a previous StartFindServiceRequest and as input to a StopFindServiceRequest.
    It contains an id which is assigned by the Server and needs to be remembered by the Client.
    In order to use only one FindServiceDispatcher in the Runtime to handle all service availability updates, the FindServiceHandle contains
    both the id of the server and the binding deployment it responds to.

.. des_dec:: Integration of the ARA SD extensions
    :id: DD_SD_EXTENSIONS_INTEGRATION
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to integrate SD Servers. 

    **Decision:**

    Integrate SD Servers into processes handling similar tasks.
    
    **Rationale:**
    
    We need one SD Server per deployment type which is supported in ARA COM. It makes sense (architecture- and resource-wise) to integrate these SD Servers into
    processes handling similar tasks, which are already in use by the COM Middleware, instead of introducing additional processes:
    
    - For IPC deployments the ARA SD extension can be added to the pipc_daemon, resulting in an **ara_on_pipc_daemon**. The ara_on_pipc_daemon handles ARA SD for IPC deployment & PIPC SD
    - For Some/Ip deployments the ARA SD extension can be added to the someip_gateway. The someip_gateway handles ARA SD for Some/Ip deployment and manage the Proxy & Skeleton Delegates

.. des_dec:: Memory allocation for new services and instances in SD Server
    :id: DD_SD_HEAP_FREE_SERVER_DATABASE
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to handle the registration of new services and instances to the SD Database in a heap-free manner?

    **Decision:**

    Use fixed size data structures which are initialized during construction.
    
    **Rationale:**
    
    Because we shouldn't allocate additional memory during kRunning, we store the new coming services / instances in preallocated registries which can add and erase entries with no heap usage. 
    This comes with a drawback that we limit the maximum number of services which we can store.

.. des_dec:: Memory allocation for pending requests in SD Server
    :id: DD_SD_HEAP_FREE_PENDING_REQUESTS
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    In case no immediate reply is possible for findService or startFindService requests, for example the client requires the information about more than 1 instance, 
    the server should buffer the request and wait for all the instances. How to handle this buffering in a heap-free manner?

    **Decision:**

    Use a fixed size data structure which is initialized during construction which keeps the coming requests.
    
    **Rationale:**
    
    Because we shouldn't allocate additional memory during kRunning, we store the pending requetss in a preallocated registry which can add and erase entries with no heap usage. 
    This comes with a drawback that we limit the maximum number of parallel requests which can be made.

.. des_dec:: Memory allocation for startFindService requests in SD Server
    :id: DD_SD_HEAP_FREE_STARTFINDSERVICE_REQUESTS
    :status: accepted
    :relates_to: SC_COM_SD
    
    **Question:**

    How to handle the startFindService requests in a heap-free manner?

    **Decision:**

    Use a fixed size data structure which is initialized during construction which keeps the coming requests.
    
    **Rationale:**
    
    Because we shouldn't allocate additional memory during kRunning, we store the startFindService requetss in a preallocated registry which can add and erase entries with no heap usage. 
    This comes with a drawback that we limit the maximum number of parallel startFindService requests which can be made.

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_COM_SD" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_COM_SD" in tests
   :style: table
   :columns: id;status
