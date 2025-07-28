#####################
Software Architecture
#####################

.. needflow:: Package overview
    :filter: is_need and (type == "package" or type == "sw_bin")
    :link_types: includes
    :show_link_names:
    :scale: 70%

**************
Build Packages
**************

.. package:: log-framework-core
   :id: BP_LOG-FRAMEWORK-CORE
   :status: accepted
   :includes: SB_LOG-FRAMEWORK-CORE

      ``log-framework-core`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_LOG-FRAMEWORK-CORE' in id) or ('BP_LOG-FRAMEWORK-CORE' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   Log and Trace Core Library package.

.. package:: log-framework-if
   :id: BP_LOG-FRAMEWORK-IF
   :status: accepted
   :includes: SB_LOG-FRAMEWORK-IF

      ``log-framework-if`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_LOG-FRAMEWORK-IF' in id) or ('BP_LOG-FRAMEWORK-IF' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   Log and Trace Interface Library package.

.. package:: log-dlt-lib
   :id: BP_LOG-DLT-LIB
   :status: accepted
   :includes: SB_LOG-DLT-LIB

      ``log-dlt-lib`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_LOG-DLT-LIB' in id) or ('BP_LOG-DLT-LIB' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   Log Dlt Library package.

.. package:: log-dlt-daemon
   :id: BP_LOG-DLT-DAEMON
   :status: accepted
   :includes: SB_LOG-DLT-DAEMON, SB_LOG-DLT-CONVERT, SB_LOG-DLT-RECEIVE

      ``log-dlt-daemon`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_LOG-DLT-DAEMON' in id) or ('BP_LOG-DLT-DAEMON' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   Log Dlt Daemon package.

.. package:: log-dlt-qnxsystem
   :id: BP_LOG-DLT-QNXSYSTEM
   :status: accepted
   :includes: SB_LOG-DLT-QNXSYSTEM

      ``log-dlt-qnxsystem`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_LOG-DLT-QNXSYSTEM' in id) or ('BP_LOG-DLT-QNXSYSTEM' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   Log Dlt Qnx System package.

********
Binaries
********

.. sw_bin:: librb-aralog-core.so
   :id: SB_LOG-FRAMEWORK-CORE
   :status: accepted
   :includes: SC_LOG_CORE, SC_LOG_ADAPTER_DLT
   :bin_type: shared_lib
   :safety_level: QM

   The Log and Trace Core library provides the core functionality of the logging framework. It needs to be linked in every process that uses logging.

.. sw_bin:: librb-aralog-if.so
   :id: SB_LOG-FRAMEWORK-IF
   :status: accepted
   :includes: SC_LOG_ADAPTER_R21-11, PUB_LOG_LOGGER_INTERFACE_R21-11, PUB_LOG_LOGGING_INTERFACE_R21-11, PUB_LOG_LOGSTREAM_INTERFACE_R21-11, PUB_LOG_SYNC_INTERFACE
   :bin_type: shared_lib
   :safety_level: QM

   The Log and Trace Interface library provides the logging framework APIs for Adaptive Applications that implement the AUTOSAR R21-11 standard.

.. sw_bin:: librb-dlt.so
   :id: SB_LOG-DLT-LIB
   :status: new
   :includes:
   :bin_type: shared_lib
   :safety_level: QM

   The DLT Library provides a convenient API to DLT Users (i.e. applications) to create DLT log messages and hand them over to the DLT Daemon. If the latter is not avilable, the library will cache the messages in a ring buffer so they don't get lost immediately.

.. sw_bin:: rb-dltd
   :id: SB_LOG-DLT-DAEMON
   :status: accepted
   :includes:
   :bin_type: executable
   :safety_level: QM

   The DLT Daemon is the DLT communication interface of an ECU. It collects and buffers log messages from one or more DLT users running on the ECU and provides them to DLT clients upon their request. The daemon also accepts control messages from the clients to adjust the daemon's or the aplications' behaviour.

.. sw_bin:: dlt-convert
   :id: SB_LOG-DLT-CONVERT
   :status: new
   :includes:
   :bin_type: executable
   :safety_level: QM

   Read DLT files, print DLT messages as ASCII and store the messages again. Use Ranges and Output file to cut DLT files. Use two files and Output file to join DLT files.

.. sw_bin:: dlt-receive
   :id: SB_LOG-DLT-RECEIVE
   :status: new
   :includes:
   :bin_type: executable
   :safety_level: QM

   Receive DLT messages from DLT daemon and print or store the messages.

.. sw_bin:: dlt-qnx-system
   :id: SB_LOG-DLT-QNXSYSTEM
   :status: accepted
   :includes:
   :bin_type: executable
   :safety_level: QM

   QNX specific logging features of dlt are managed by the dlt-qnx-system process. It currently contains the message forwarder from slogger2 to DLT. The application listens to the system logs on QNX (slogger2) and sends them to DLT. The prerequisite is that dlt-daemon is already started and running. dlt-qnx-system loads by default the configuration file /etc/dlt-qnx-system.conf. In order to catch all logs via slog2, the syslog needs to forward to slogger2 in syslog.conf. To change the log level, use application ID and context ID set in configuration file. DLT_INITIAL_LOG_LEVEL can be set on startup phase, or control message can be sent from DLT client (e.g. dlt-control, DLT Viewer) at runtime.



*******************
Software Components
*******************

**Overview**

.. uml:: overview.puml

.. sw_comp:: ara::log Logging Framework API Adapter R21-11
   :id: SC_LOG_ADAPTER_R21-11
   :status: accepted

   | Logging Framework API Adapter that provides the Logging Framework API according to AUTOSAR R21-11 specification.
   The adapter provides the interface classes

   - Logger (logger.h)
   - LogStream (log_stream.h)

   | and the non-member functions

   - CreateLogger (logger.h)
   - insert stream operator "<<"
     overloads for various types (log_stream.h)

   | Common data types are managed in common.h.

   .. uml:: sc-log-adapter-r21-11.puml

   **Detailed Design**:
                        :cpp:class:`ara::log::Logger`
                        :cpp:class:`ara::log::LogStream`
      *enumeration class*
                        :cpp:enum:`ara::log::LogLevel`
                        :cpp:enum:`ara::log::LogMode`
                        :cpp:enum:`ara::log::ClientState`
                        :cpp:enum:`ara::log::internal::LogReturnValue`
      *functions*
                        :cpp:func:`ara::log::RegisterConnectionStateHandler()`

.. sw_comp:: ara::log Logging Framework Core Logic
   :id: SC_LOG_CORE
   :status: accepted

   | The logging framework core is responsible for

   - logging framework lifecycle management (via ara::core::[De]Initialize)
   - log message buffering in case of unavailability of the logging backend
   - log message dispatching towards one or more of the available egress adapters
   - log context lifecycle management
   - log context-specific severity management
   - logging framework configurations

   .. uml:: logging-framework-core.puml

   **Detailed Design**:
       *Logging Framework (LogManager)*
                           :cpp:class:`bosch::vrte::log::ConsumerThread`
                           :cpp:class:`bosch::vrte::log::RingBuffer`
                           :cpp:class:`bosch::vrte::log::LogManager`
                           :cpp:class:`bosch::vrte::log::LogSemaphore`
                           :cpp:class:`bosch::vrte::log::LogMessage`
                           :cpp:struct:`bosch::vrte::log::LogMessageData`
                           :cpp:class:`bosch::vrte::log::ILogSink`
                           :cpp:class:`bosch::vrte::log::StreamSink`
                           :cpp:class:`bosch::vrte::log::RemoteSink`
       *Logging Context Management*
                           :cpp:class:`bosch::vrte::log::ILogger`
                           :cpp:class:`bosch::vrte::log::ILoggerImpl`
                           :cpp:class:`bosch::vrte::log::LoggerImpl`
                           :cpp:class:`bosch::vrte::log::ILoggerFactory`
                           :cpp:class:`bosch::vrte::log::LoggerFactoryDefault`
       *Log Message Management*
                           :cpp:class:`bosch::vrte::log::ILogStreamImpl`
                           :cpp:class:`bosch::vrte::log::LogStreamImpl`
       *Control Message Processing*
                           :cpp:class:`bosch::vrte::log::IMessageHandler`
                           :cpp:class:`bosch::vrte::log::IMessageDispatcher`.
                           :cpp:class:`bosch::vrte::log::ControlMessageDispatcher`.
                           :cpp:class:`bosch::vrte::log::ReceiverThread`
                           :cpp:class:`bosch::vrte::log::ITransport`
                           :cpp:class:`bosch::vrte::log::FifoTransport`
       *Core Component Mock Classes*
                           :cpp:class:`bosch::vrte::log::LogStreamImplMock`

.. sw_comp:: ara::log DLT Daemon Adapter
   :id: SC_LOG_ADAPTER_DLT
   :status: accepted

   | Adapter for the connection to the GENIVI DLT daemon.
   This forwarder acts as an egress adapter for the connection to the GENIVI DLT daemon. It is responsible for

   - connection management with DLT daemon
   - message serialization for transport connection
   - distribution of DLT injection messages to core

   .. uml:: sc-dlt-adapter.puml

   **Detailed Design**: :cpp:class:`bosch::vrte::log::dlt::Adapter`

*****************
Public Interfaces
*****************

.. pub_if:: LoggerInterfaceR21-11
   :id: PUB_LOG_LOGGER_INTERFACE_R21-11
   :status: accepted
   :realized_by: SC_LOG_ADAPTER_R21-11

   | Logger interface. This interface acts as an interaction point with one particular logging context.

   **Detailed Design**: :cpp:class:`ara::log::Logger`

.. pub_if:: LogStreamInterfaceR21-11
   :id: PUB_LOG_LOGSTREAM_INTERFACE_R21-11
   :status: accepted
   :realized_by: SC_LOG_ADAPTER_R21-11

   | LogStream interface. This interface acts as an interaction point for one particular logging message that exists within a logging context.

   **Detailed Design**: :cpp:class:`ara::log::LogStream`

.. pub_if:: LoggingInterfaceR21-11
   :id: PUB_LOG_LOGGING_INTERFACE_R21-11
   :status: accepted
   :realized_by: SC_LOG_ADAPTER_R21-11

   | Logging interface. This interface acts as an interaction point for the entire logging framework and all matters outside the scope of a particular logging context.

   **Detailed Design**: :cpp:class:`ara::log::Logger`

.. pub_if:: SyncInterface
   :id: PUB_LOG_SYNC_INTERFACE
   :status: accepted
   :realized_by: SC_LOG_CORE

   | Sync interface. This interface enables the flushing of all currently buffered console messages.

   **Detailed Design**: :cpp:func:`ara::log::Sync()`


************
Dependencies
************

.. uml::

   component "Log Framework" as LF
   interface "core-types" as CT
   interface "exm thread" as EXMT
   interface "flatcfg-lib" as FLATCFGL
   LF ..>  CT : uses
   LF ..>  FLATCFGL : uses
   LF ..> EXMT : uses

Dynamic Behavior
----------------


Initialization
^^^^^^^^^^^^^^

.. uml:: init.puml


Deinitialization
^^^^^^^^^^^^^^^^

.. uml:: de_init.puml


****************
Design Decisions
****************

.. des_dec:: Implementation of a hexagonal architecture
   :id: DD_LOG_HEXARCHITECTURE
   :status: accepted
   :relates_to: SC_LOG_CORE

   The hexagonal architecture - also known as ports and adapters - puts inputs and outputs on the edge of the design and places the main-logic in the center.
   The software components are loosely coupled and connected to other parts of the platform by the means of ports and adapters. This isolates the core
   logic, keeping the impact of frequent changes to the code base to a minimum.

.. des_dec:: Implementation of AR version specific adapters.
   :id: DD_LOG_ADAPTER
   :status: accepted
   :relates_to: SC_LOG_ADAPTER_R21-11

   This allows a smooth transition of the platform form R20-11 to R21-11 and sums up the version specific public API in one adapter.

.. des_dec:: Implementation of DLT adapter
   :id: DD_LOG_DLT
   :status: accepted
   :relates_to: SC_LOG_ADAPTER_DLT

   This allows a stepwise move of DLT functionality to ara log.

.. des_dec:: Console synchronous message delivery
   :id: DD_LOG_CONSOLE_SYNC
   :status: accepted
   :relates_to: SC_LOG_CORE

   A new API `ara::log::Sync()` is introduced to guarantee that all log messages up to this call will be printed to console when kConsole is set to log mode.
   When this API is called, the application will be blocked until flushing to console is completed by :cpp:class:`bosch::vrte::log::StreamSink`.
   Other threads are also blocked in case they call any logging API.
   Other Adaptive applications are not affected with this behavior.

   By `ara::log::Sync()`, `bosch::vrte::log::EnqueueSyncMessage()` function enqueues a new message data (Sync message) into the ring buffer.
   To represent a sync message using the same structure as a log message, new member `sync_` with boolean type is added to LogMessageData structure.
   It is set to true for sync messages and to false for log messages.
   Sync messages only matter `sync_` flag and :cpp:class:`Logger` object; other log message related members are set to NULL, zero, default value, etc. as they are not referred anyways.

   To block `bosch::vrte::log::EnqueueSyncMessage()` call until :cpp:class:`bosch::vrte::log::StreamSink` flushes all log messages to console, condition variable `syncCond` can be used.
   This is shared pointer object between :cpp:class:`LogManager` and :cpp:class:`ConsumerThread` to wake up main thread once log messages are flushed.
   Flushing to console is taken care by a function `syncMessage()` introduced in :cpp:class:`LogSink`.
   Since `ara::log::Sync()` is aimed for console logging, nothing will be done in :cpp:class:`DLTSink` and returns immediately.
   :cpp:class:`StreamSink` invokes `std::flush()` to flush available data in stream buffer up to this point to console (stdout as default).

   Once data is dequeued in consumer thread, it will first check for `sync_` member in dequeued data.
   If false, invoke `sendMessage()` to send the log message to corresponding :cpp:class:`LogSink` (current implementation).
   If true, call `syncMessage()` function to sync to console.
   When `syncMessage()` returns, the consumer thread will unblock `ara::log::Sync()` call by `syncCond.notify_all()` and the application can continue.

   .. uml:: console_sync.puml

   Other threads which invokes `LogStream::Flush()` or `LogStream::~LogStream()` will be blocked until `ara::log::Sync()` is completed.
   In order to achieve this behavior, :cpp:class:`LogManager` holds an atomic integer flag `isOnSync` to indicate that the log framework is currently on sync state and not allowed to enqueue any data into ring buffer.
   `isOnSync` is also used to know which thread to wake up first by keeping thread number (`syncOrder`) ,so that once sync is done data can be enqueued with correct time order.
   `isOnSync` is incremented by 1 when `ara::log::Sync()` is invoked and decremented by 1 when the thread is notified to wake up by `syncCond.notify_all()`.
   In `bosch::vrte::log::EnqueueLogMessage()`, this flag is checked and if it is positive value, it waits until sync is done and is at corresponding `syncOrder`.

   .. uml:: console_sync_enqueue.puml

.. des_dec:: Dlt communication with IPC FIFO
   :id: DD_LOG_IPC_FIFO
   :status: accepted
   :relates_to: SC_LOG_CORE

   The IPC ``FIFO`` communication is between the COVESA ``dlt-daemon`` and the VRTE ``librb-aralog-core.so``. This allows ``ara::log`` to communicate logging information
   with the backend through the ``FIFO`` using the COVESA DLT User protocol.

   .. uml:: fifo_ipc.puml

   IPC communication FIFO was chosen from several candidates. IPC communication candidates are FIFO and unix socket supported by COVESA, and P-IPC provided by the COM team. FIFO was adopted as the mechanism for IPC communication for the following reasons.

   - Unix sockets is not an option when Functional Safety is considered (libsocket.so by QNX is not safety certified).
   - P-IPC is safety certified. However, LOG and COM which provides P-IPC, are used by many components and can exacerbate dependency problems.
   - Also, because P-IPC is a proprietary solution, it is a difficult to maintain P-IPC enabled DLT daemon at upstream.

   FIFO is one of the IPC communication supported by DLT. And also FIFO safety certified by QNX. Thus, FIFO was adopted as IPC communication mechanism with DLT daemon.

      .. verify:: FIFO IPC Implementation
          :id: VC_DD_IPC_INTERACTION
          :status: accepted

          Log messages using the DLT protocol are transmitted successfully from the ara-log libraries to DLT Daemon.

.. des_dec:: Identification of Contexts in the DLT User Protocol
   :id: DD_LOG_DLT_USER_CONTEXT_ID
   :status: accepted
   :relates_to: SC_LOG_ADAPTER_DLT

   The DLT user protocol identifies contexts by the log_level_pos parameter which is
   transmitted when the context is registered (DltUserControlMsgRegisterContext).

   This is used for commands such as log level changes such as DltUserControlMsgLogLevel.

   There needs to be a way to generate and keep track of the ids inside the ara::log library.

   Currently the id is the offset into the libdlt context management array.
   It is also used inside dlt-daemon as an offset, meaning it cannot be arbitrary.

   **Proposals**

   1. Add additional map in LogManager to map the protocol/position ids to context id
      (maybe: ``ara::core::Map<uint32_t, ara::core::String>``).
      This map would be next to the existing map.
      There would need to be additional memory used for the mapping structure.
   2. Allocate and track LogChannels inside an array/vector structure to mimic the libdlt approach.
      Resizing is could be expensive and would require bigger rewrite of the component.

   **Decission: P1**

   The bigger rewrite necessary to preallocate and move the LogChannel objects into a new pool
   would not be wise without an existing allocator implementation or concept.
   This could change in the future.


.. des_dec:: Log Configuration
    :id: DD_CONFIGURATION_MODULE
    :status: accepted
    :relates_to: SC_LOG_CORE, SB_LOG-DLT-DAEMON

    The logging daemon :need:`SB_LOG-DLT-DAEMON` and the module/library
    component :need:`SC_LOG_CORE` need to access the log related manifest
    values.

    The C++ component `SB_LIB_FLATCFG` is used in the platform to read these
    values.

    Because :need:`SC_LOG_ADAPTER_DLT` is a C application the additional
    component :need:`SB_LOG-DLT-DAEMON` is needed.
    This also increases the separation of the OSS and custom code.

    .. uml:: dd-configuration-module.puml


**************
Build Packages
**************

.. warning::
   Build Packages are currently optional and will be introduced in a later point of time, see `/docs/misc/documentation` for details

.. needflow:: Log And Trace Software Architecture
   :filter: is_need and (type == "sw_bin" or type == "des_dec" or type == "pub_if" or type == "sw_comp")
   :link_types: includes, relates_to, realized_by
   :show_link_names:

- TODO: LogMessage has no interface
- TODO: LogManager has no interface
