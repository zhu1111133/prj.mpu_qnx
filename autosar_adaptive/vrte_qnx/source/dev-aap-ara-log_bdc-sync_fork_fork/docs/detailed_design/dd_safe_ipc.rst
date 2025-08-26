Safe IPC Detailed Design
========================

Logging Framework Overview
--------------------------

.. uml::

    "ara::log" - "DLT library" : Link >
    "ara::log" .. "DLT daemon" : Logging >
    "DLT library" - "DLT daemon" : Logging >
    "DLT daemon" - "DLT library" : Injection >
    "DLT daemon" - "DLT client" : Logging >
    "DLT client" - "DLT daemon" : Control/Injection >

Existing IPC between libdlt and DLT Daemon
------------------------------------------

Current COVESA DLT supports following four types of IPCs to communicate
from DLT library to DLT Daemon.

FIFO
  Establishes two named pipes:
  - Log Message FIFO: Created by DLT Daemon and used by all DLT applications to send log messages to DLT Daemon
  - Application Control FIFO: Created by each DLT application to be used by DLT Daemon to send control messages to a specific application

.. uml::

    "DLT library" "logging" - "DLT Daemon" : "/tmp/dlt" >
    "DLT Daemon" "control" - "DLT library" : "/tmp/dlt<pid>" >

Unix Socket
  Bi-directional unix socket based communication channel (Default used in VRTE)

.. uml::

    "DLT library" - "DLT Daemon" : "/tmp/dlt"

Shared Memory (+ FIFO/Unix socket)
  Only works together with either FIFO or Unix socket for current implementation.
  That is because DLT Daemon needs to wait for events from both DLT library
  and DLT client at the same time. DLT Daemon is one thread application,
  and uses poll() to wait for the events. FIFO/Unix socket is used to
  notify DLT Daemon for the event. When it's received, DLT daemon will
  read data from Shared Memory.
  Shared Memory is used only for log messages; other messages e.g.
  register app, unregister app, client message, etc. works only with
  FIFO or Unix socket.

VSock
  To send log messages to DLT daemon on Host machine from DLT library on
  Virtual machine, without having passive DLT daemon on Virtual machine.

Communication between DLT client and DLT daemon
-----------------------------------------------

TCP
  Default connection between DLT client and daemon. All connections are
  allowed as default; if user want to limit connection, `BindAddress`
  needs to be set accordinly in dlt.conf.

UDP
  User need to enable cmake option `WITH_UDP_CONNECTION` and add
  `UDPConnectionSetup` option in dlt.conf in order to use UDP connection
  (defaults to OFF). Only for logging

Serial
  To use serial connection, `RS232DeviceName` and `RS232Baudrate` need to
  be set accordingly.

Unix socket
  This is only available for `dlt-control` which is a DLT command line
  tool when using on the same ECU. User can give `-u` option in order
  to use unix socket. Socket path can be defined in dlt.conf with option
  `ControlSocketPath`.
  Example of get log info: `dlt-control -j -u`


DLT Daemon IPC handling
-----------------------

Initialization
^^^^^^^^^^^^^^

`dlt_daemon_local_init_p1()`
  Create Application Control FIFO directory (`dlt_daemon_create_pipes_dir()`)

`dlt_daemon_prepare_event_handling()`
  Initiate polling file descriptors structure

`dlt_daemon_local_connection_init()`
  [lib] Unix socket
    Create and open socket to receive incoming connections from user application (`dlt_daemon_unix_socket_open()`)
  [lib] FIFO
    Open FIFO to receive messages from user application (`dlt_daemon_init_fifo()`)
  [lib] VSock
    Create and open VSock socket (`dlt_daemon_init_vsock()`)
  [client] TCP socket
    Create and open socket to receive incoming connections from client (`dlt_daemon_socket_open()`)
  [client - control command] Unix socket
    Create and open unix socket to receive incoming connections from control application (`dlt_daemon_unix_socket_open()`)
  [client] Serial
    Create and open serial connection from/to client (`dlt_daemon_init_serial()`)

`dlt_daemon_local_init_p2()`
  [lib] Shared memory
    Initialize shared memory server (`dlt_shm_init_server()`)

Runtime
^^^^^^^

Loop until dlt-daemon terminates. It will wait on event with poll() in
`dlt_daemon_handle_event()`. Verifies if it is from connected file
descripter and handle based on set type (tcp, serial, app message, etc.)

User application message
  Read data from socket/file descripter and copy into receiver buffer.
  DLT daemon will check if it's complete message received, otherwise it
  will continue to read until complete message is received. Based on
  message type set in user header, it will `process_user_func` (log,
  register app, unregister app, etc.). If it is a log message to be sent
  to DLT client, it will take care to write into socket depending on
  available connection (TCP, UDP, Serial).
  If the message type is log and configured to use Shared Memory, user
  header sent via socket will be ignored and pull log message from
  Shared Memory instead.

Client message (TCP)
  Similar to user application message, read data from socket until complete
  message is received. Then daemon checks if the received message is
  acceptable control message or not, then handle based on requested message.
  If the message needs to be notified to libdlt (e.g. set log level),
  the message is crafted accordingly and data is written into the socket.
  In case of FIFO, this data will be written to application control FIFO.
  At the end, dlt-daemon crafts response message depending on the result
  And send the message back to requested client.

Control message (Unix socket)
  Same as client message (TCP)

Cleanup
^^^^^^^

`dlt_daemon_local_cleanup()`
  Removes and unlinks all connected IPCs (`dlt_daemon_remove_connection()`)

Proposal 1: Message queue introduction to DLT daemon
----------------------------------------------------

As seen in `Logging Framework Overview`_, DLT daemon needs to wait on event
from both DLT library and DLT client. Current DLT daemon is single thread,
and waits on its event on poll() call. In order to introduce message queue
to DLT daemon, design change is needed.

Message queue is asynchronous communications protocol. One process writes
to the queue, and another reads the data in the order it was written until
an end-of-data condition occurs. When the queue is created, the message
size and queue length are set.

Pros:

- **Complete message can be receieved**: The queue guarantees that each
  operation will either processes an entire message successfully or fail
  without altering the queue. The writer can never fail after writing only
  a partial message, and the reader will either retrieve a complete
  message or nothing at all.
- **Thread-safe**
- **Messages are held in the queue regardless of the outcome**: Data will
  remain in the queue as long as queue is not unlinked.
- **Reader can be unavailable** Sender will not take care about anyone
  is receiving or not. Receiver also can extract the data at any time
  even the ones before establishing the connection.
- **Non-blocking**: If *O_NONBLOCK* flag is set, the queue will be non-
  blocking (default: `mq_send` would block if the queue was full and
  `mq_receive` would block if there was no message in the queue).

Cons:

- **Performance**: Access is slower than shared memory since each read/write
  operation is typically a single message.
- **One direction**: In order to communicate from/to DLT library, multiple
  message queue is needed.
- **Limitation of amount**: Number of message queues are limited. Linux
  defaults to 256 with range 0 to INT_MAX, whereas QNX defaults to 1024
  with range 0 to 32768.
- **Descripter**: On Linux, a message queue descriptor is actually a file
  descriptor, so it can be monitored using poll(). However other OSes does
  not support this.

Opt.1 Create new thread to handle control/injection message
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Introduce new thread *Injection thread* to handle all messages relates
to control/injection messages.

All handling in `dlt_daemon_handle_event()` is moved to Injection thread
to wait on control/injection messages on file descriptors. Also a few
messages sent from DLT library shall be handled too, like application/context
registeration, unregistreration, etc.
In main thread, `dlt_daemon_handle_event()` needs to be replaced to wait
for data in message queue.

Init:

.. uml::

    participant "DLT Daemon" order 30
    participant "Injection thread" order 40

    "DLT Daemon" -> "DLT Daemon" : Initialize (mq_open)
    "DLT Daemon" -> "Injection thread" : Spawn and open sockets for client/control

Runtime (Logging):

.. uml::

    box "Adaptive Application" #LightPink
        participant "DLT library" order 10
    end box
    box "DLT Daemon" #LightBlue
        participant "DLT Daemon" order 30
        participant "Injection thread" order 40
    end box
    box "DLT Client" #LightGreen
        participant "DLT Client" order 50
    end box

    "DLT library" ->> "Injection thread" : Register app/context
    "Injection thread" --> "Injection thread" : handle_event() (poll)
    "DLT Daemon" ->> "DLT Client" : Send log message

.. uml::

    box "Adaptive Application" #LightPink
        participant "lib-aralog" order 10
    end box
    queue mqueue as Mqueue order 20
    box "DLT Daemon" #LightBlue
        participant "DLT Daemon" order 30
    end box
    box "DLT Client" #LightGreen
        participant "DLT Client" order 50
    end box

    "lib-aralog" ->> "Mqueue" : Send log message (mq_send)
    "Mqueue" ->> "DLT Daemon" : Receieve log message (mq_receive)
    "DLT Daemon" ->> "DLT Client" : Send log message

Runtime (Injection/Control) - TBD:

.. uml::

    box "DLT Client" #LightGreen
        participant "DLT Client" order 50
    end box
    box "DLT Daemon" #LightBlue
        participant "DLT Daemon" order 30
    end boX

    "DLT Client" ->> "DLT Daemon" : Send injection/control message

Cleanup:

.. uml::

    participant "DLT Daemon" order 30
    participant "Injection thread" order 40

    "DLT Daemon" -> "Injection thread" ++ : exit(), join()
    "Injection thread" --> "DLT Daemon" --
    "DLT Daemon" -> "DLT Daemon" : Cleanup (mq_close, mq_unlink)


Pros:

- Each thread has its own responsibility (main: logging, injection: control messages)

Cons:

- High effort, big change in design

Opt.2 Create new thread to read data from message queue
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Introduce new thread "Mqueue receiver thread* (or *libdlt-daemon*) to read data
from message queue. This thread is spawned in initialization phase of
DLT daemon. Received data from message queue is forwarded to the internal
socket and the main thread of DLT daemon can wait on its event from this
internal socket.

Init:

.. uml::

    participant "Mqueue receiver thread" as Mqueue_t order 40
    participant "DLT Daemon" order 30

    "DLT Daemon" -> "DLT Daemon" : Initialize
    "DLT Daemon" -> "Mqueue_t" : Spawn, open mqueue (mq_open), open internal socket

Runtime (Logging):

.. uml::

    box "Adaptive Application" #LightPink
        participant "DLT library" order 10
    end box
    box "DLT Daemon" #LightBlue
        participant "DLT Daemon" order 30
    end box
    box "DLT Client" #LightGreen
        participant "DLT Client" order 50
    end box

    "DLT library" ->> "DLT Daemon" : Register app/context
    "DLT Daemon" -> "DLT Daemon" : handle_event() (poll)
    "DLT Daemon" ->> "DLT Client" : Send log message

.. uml::

    box "Adaptive Application" #LightPink
        participant "lib-aralog" order 10
    end box
    queue mqueue as Mqueue order 20
    box "DLT Daemon" #LightBlue
        participant "DLT Daemon" order 30
        participant "Mqueue receiver thread" as Mqueue_t order 40
    end box
    box "DLT Client" #LightGreen
        participant "DLT Client" order 50
    end box

    "lib-aralog" ->> "Mqueue" : Send log message (mq_send)
    "Mqueue" ->> "Mqueue_t" : Read data (mq_receive)
    "Mqueue_t" -> "DLT Daemon" : Write data into internal socket
    "DLT Daemon" ->> "DLT Client" : Send log message

Runtime (Injection/Control) - TBD:

.. uml::

    box "DLT Client" #LightGreen
        participant "DLT Client" order 50
    end box
    box "DLT Daemon" #LightBlue
        participant "DLT Daemon" order 30
    end box

    "DLT Client" ->> "DLT Daemon" : Send injection/control message

Cleanup:

.. uml::

    participant "Mqueue receiver thread" as Mqueue_t order 40
    participant "DLT Daemon" order 30

    "DLT Daemon" -> "Mqueue_t" ++ : exit(), join()
    "Mqueue_t" --> "Mqueue_t" : Close and unlink mqueue (mq_close, mq_unlink)
    "Mqueue_t" --> "DLT Daemon" --
    "DLT Daemon" -> "DLT Daemon" : Cleanup

Pros:

- Socket is still available, no wide improvement to its design is required

Cons:

- Impact to performance might be observed


Details to introduce message queue
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

cmake option
""""""""""""

- **DLT_IPC**: Introduce `MQUEUE`, limit usage to Linux and QNX (maybe do
  something like `if(HAVE_MQUEUE_H)` condition check like we do for
  network trace, especially considering usage of Android)
- **DLT_USER_IPC_PATH**: Specify e.g. `/dev/mqueue`

src/daemon/dlt_daemon_connection.c
""""""""""""""""""""""""""""""""""

- For Opt.1, two functions might need to be updated to initiate receiver (Maybe not needed):
  - **`dlt_connection_get_callback`**: Get the callback from a specific connection
  - **`dlt_connection_get_receiver`**: Get the receive structure associated to a connection

src/daemon/dlt-daemon.h
"""""""""""""""""""""""

- **`DltDaemonFlags`** struct: Add a new member for Name of message queue

src/daemon/dlt-daemon.c
"""""""""""""""""""""""

- **Init**: Add initialization function to open message queue, e.g.
  `dlt_daemon_init_mqueue`
- **`dlt_daemon_local_connection_init`**: Call implemented initialization
  function during initialization of DLT daemon. For Opt.2, mqueue receiver
  thread shall be spawned after this call.
- **`dlt_daemon_local_cleanup`**: Close message queue and unlink. For Opt.2,
  mqueue receiver thread shall be joined here.
- **`dlt_daemon_handle_event`**: Currently, it waits on `poll()` to receive
  event from various file descriptors, but in case of Opt.1, it needs to
  be reworked to receive message from connected message queue. It can receive
  by `mq_receive` call. It shall return immediately and set the error EAGAIN
  in case of empty buffer so that it shall not block DLT daemon operation.
  The function can remain as is in case of Opt.2, as mqueue receiver thread
  will be responsible for receiveing data from mqueue and will forward message
  via socket, means DLT daemon still can wait on `poll()` for its event.
- **Mqueue receiver thread**: This thread shall be spawned at initialization
  phase of DLT daemon. It opens mqueue with given mqueue name (DLT_USER_IPC_PATH)
  and gets mqueue descriptor. Then it will waits for new data to be received
  in the mqueue. When DLT daemon shutdown, the mqueue will be closed
  and unlinked, and this thread is joined to the main thread.
- **Control socket**: Socket from DLT daemon to library to send
  injection message, log level update, etc. With current implementation,
  socket is bidirectional so the file descriptor is set accordingly for
  UNIX socket. For FIFO the control pipe will be created on
  `dlt_daemon_application_add` when application is registered. What to
  do for mqueue? (Refer to Open point above)

Proposal 2: Existing FIFO
-------------------------

Another proposal is to use existing FIFO implementation. Note that both
FIFOs are opened with *O_NONBLOCK* in DLT library.
Here explains the detail of initialization/runtime/cleanup/error handling
of FIFO usage.
The similar strategy can be used for ara-log library as well.

DLT library - initialization
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

FIFO is initialized in DLT library from three different occasions:

1. **dlt_init()**: When DLT API is invoked from DLT application for the
first time, it will call `dlt_initialize_fifo_connection()` function to
create and open the Application control FIFO. The directory which the
pipe to be created is made here in case it doesn't exist (e.g.
`/tmp/dev-aap-dlt/data/dlt-sockets/dltpipes`). It also opens the Log
message FIFO. If DLT daemon is not running yet, the Log message FIFO cannot
be opened. In this case, *dlt_housekeeper* thread will handle FIFO
establishment.
2. **dlt_housekeeper thread**: In case pipe is not established to DLT Daemon,
it will open the Log message FIFO.
3. **At exit**: When DLT application terminates, the library will try to
first establish connection to DLT daemon in case it hasn't yet so that
remaining log messages in the library internal buffer can be sent to
DLT daemon.

In ara-log library, the Log message FIFO can be created when consumer thread
dequeues data from ring buffer and sends it to dlt-daemon by `sendMessage()`.
Once opened, it will first sends application and context(s) registration
message to dlt-daemon. The pipe is opened as Blocking for first PoC.

The application control is also created and opened at the same place
to receive messages from dlt-daemon. Once it's available, new thread
e.g. `Receiver thread` is responsible for waiting on its event.

DLT library - runtime
^^^^^^^^^^^^^^^^^^^^^
1. **DLT API called**: When DLT logging API (e.g. DLT_LOG) or `dlt_user_log_write_finish()`
is called from DLT application, `dlt_user_log_send_log()` to send log
message to DLT daemon. The detailed sequence and error case handling
are explained later.
2. **dlt_housekeeper thread**: If the Log message FIFO is not available
yet, no action will be performed. If available, it will call
`dlt_user_log_resend_buffer()` to send messages in the library internal buffer
if any data is remaining.
3. **At exit**: When DLT application terminates, the library will try to
open pipe to DLT daemon (as described previously) and invoke `dlt_user_log_resend_buffer()`
to send log messages in the buffer.

*dlt_user_log_send_log()*:

.. uml::

    participant "DLT library" as libdlt order 10
    participant "LOG Message FIFO for DLT Daemon" as dltd order 30

    opt Data available in internal buffer
        libdlt -> libdlt ++ : dlt_user_log_resend_buffer()
        libdlt -> dltd : Send log message
        opt Fail to send
        libdlt -> libdlt -- : Store data into internal buffer
        end
    end

*dlt_user_log_resend_buffer()*:

.. uml::

    participant "DLT library" as libdlt order 10
    participant "LOG Message FIFO for DLT Daemon" as dltd order 30

    loop log message available in internal buffer
        libdlt -> libdlt ++ : Copy one chunk of log message from the buffer to tmp buffer
        libdlt -> dltd : Send log message
        alt Fail
            dltd --> libdlt : Fail to send
        end
        libdlt -> libdlt -- : Remove log message from both internal buffer and tmp buffer
    end

In case of ara-log library, the log message is sent via corresponding LogSink;
for sending to dlt-daemon from `bosch::vrte::log::dlt::RemoteSink`. The
library will also try to open the Log message pipe on every message if
it is not opened yet. When the data fails to be sent to dlt-daemon, the
consumer thread will be blocked until it succeeds since the blocking pipe
is created.


DLT library - injection/control message
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The library uses Application control FIFO to receive messages from DLT daemon,
for example log level update, client connection state, injection message, etc.
*dlt_housekeeper* thread calls `dlt_user_log_check_user_message()` on
every loop, and waits for event from Application control FIFO on `poll()`
system call.

As mentioned above, `Receiver thread` is responsible to handle this. The
thread can wait on the Application control pipe with `poll()` until
message from dlt-daemon is available. As current use case in VRTE, we
shall consider DLT_USER_MESSAGE_LOG_LEVEL and DLT_USER_MESSAGE_LOG_STATE
to be received and handled here, other messages shall be ignored.

DLT library - cleanup and error handling
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

When DLT application exits, the library will close both Application control
FIFO and Log message FIFO. Also Application control FIFO will be unlinked.

The Application control FIFO is also unlinked if any error happened between
initialization phase (`dlt_initialize_fifo_connection()`), and later try
again either in *dlt_housekeeper* thread or another DLT function call.

Also when writing to pipe fails in `dlt_user_log_send_log()` and returns
`PIPE_ERROR`, means `writev()` returned either `EBADF` or `EPIPE`, the Log
message pipe is closed and the library will retry connection again.

In ara-log library, the pipe is closed on destructor of `bosch::vrte::log::dlt::RemoteSink`.

DLT daemon - initialization
^^^^^^^^^^^^^^^^^^^^^^^^^^^

As explained previously, DLT daemon will open the Log message pipe on startup
phase in `dlt_daemon_init_fifo()`.
DLT daemon owns the Log message FIFO, and it will first unlink the pipe
if already exists. It creates and open it so that DLT library can send data
to the pipe. In case of Linux, the size of pipe can be set from option
`DaemonFIFOSize` in dlt.conf. In case of QNX, the pipe size cannot be
configured per pipe, it has to be configured for whole system by pipe
resource manager.

The Application control pipe is opened when the application is registered.

DLT daemon - runtime (logging)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Refer to `DLT Daemon IPC handling`_ for details.

DLT daemon - cleanup and error handling
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

All connected file descriptors will be closed and the Log message pipe is
unlinked.

In initialization phase, is the Log message FIFO fails to be created or
opened, it will throw an error message accordingly and DLT daemon exits.
If Application control pipe fails to open, it will set default file descriptor
(-1) and continues.

Decision
--------

FIFO can be used as a first PoC.

- Low effort to introduce the IPC since it already exists
- Maximum amount of pipes depends on file descriptors. The limit would be more than that of message queue
- Common IPC for both ways (logging and injection/controlling)

Ara::log start-up options when DLT backend is missing
-----------------------------------------------------

- Solution 1: creating secondary buffer to store LogMessage while RemoteSink isn't connected yet. This will extend LogMessages storage for a while until backend presents. After that, this buffer needs to be dumbed into IPC FIFO.

- Solution 2: adding time-out for IPC FIFO connecting. That means ara::log only waits for few seconds to connect to IPC FIFO. In case backend isn't presented, connecting to IPC FIFO will be canceled.

- Solution 3: ara::log will keep waiting until dlt daemon (backend) is presented.

- Solution 4: sending LogMessage to ConsoleSink before enqueueing LogMessage into RingBuffer.

Pros & Cons Analysis
^^^^^^^^^^^^^^^^^^^^

Solution 1:
(+) LogMessages will be saved from being deleted, meanwhile waiting for connecting to IPC FIFO.
(-) when the secondary buffer is full, we comeback to the same previous problem.

Solution 2:
(-) loss LogMessages are unrecoverable, since LogMessage in RingBuffer will be overwritten.

Solution 3:
(+) in default log mode (console), no LogMessage is loss
(-) in kRemote log mode, LogMessages won't be printed at all, while waiting to connect to IPC FIFO.
(-) ecucfg configure needs to be set up for KRemote mode and the backend needs to be ready in required time. Otherwise ara::log will wait until IPC FIFO is presented

Solution 4:
(+) secondary buffer isn't required
(-) this is not safe, not free of interference, since we need to write to a file desciptor.
(-) change in architecture is required for Logmanager and OrderedSink

Current State
^^^^^^^^^^^^^
- There are two most used log modes in manufacturing: Offline trace and dlt trace will and console log mode is available only in development phase.
- In general, dlt deamon will be started as late as possible
- In some use cases, dlt daemon will have internal buffer to store log, while waiting for house keeper to open FIFO.

Decision
^^^^^^^^
Currently in binary tests, kRemote or kconsole are both commonly used. With
the kremote mode, while waiting for IPC FIFO, we miss some LogMessages. As
mentioned above, solution (1) and (4) can help us overcome that problem.
However, in solution (1) we can only do redirect LogMessage to secondary buffer
until it is full. When it is full, then we come back to solution (3).
Solution (4), we recognize it not safe and not free of interference, beside
we need to change architecture of OrderedSink.

As a result, we proceed with solution (3) and decide to set ecucfg back to
default log mode, when integration test fails. Following are diagrams for
current IPC connection handling and log message sending in general:

*IPC connection*:

.. uml:: diagrams/dd_internal_safe_ipc_connectIPC.puml

*send Log message with RemoteSink*:

.. uml:: diagrams/dd_internal_safe_ipc_sendMessage.puml

Application and context registration
------------------------------------

Registration
^^^^^^^^^^^^

.. uml:: diagrams/dd_internal_safe_ipc_register.puml

Deregistration
^^^^^^^^^^^^^^

.. uml:: diagrams/dd_internal_safe_ipc_unregister.puml

FIFO Error Domain
-----------------

The Result type defined in ara::core contains either a value or an error. It is
used to provide more understandable information when function calls fail (compared
to e.g. returning negative numbers upon failure).

For the various ways in which IPC can fail, a FIFO error domain was defined in ``fifo_error_codes.h``.
This error domain has the unique ID `0x4000000709F1F0ED` (LOGFIFOED). The possible errors are:

.. list-table:: FIFO error codes
  :widths: 33 67
  :header-rows: 1

  * - Error code
    - Meaning
  * - ``connect_ipc_failed``
    - Connection to the FIFO was unsuccessful.
  * - ``register_context_failed``
    - Registering a context in the backend failed.
  * - ``register_app_failed``
    - Registering the application in the backend failed.
