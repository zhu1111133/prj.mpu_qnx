Detailed Design Logging Core
============================

.. _dd_logcore_config:

Configuration
-------------

The ara::log library utilizes the flatcfg component to obtain its configuration.
The LogManager is provided with a preprocessed settings structure in the form of
a configuration template typename LogConfig, which is either established during
the first instantiation of LogManager or the ara::core::Initialize() call - whichever
occurs first. The actual configuration loading takes place during the first
instantiation of the LogManager. If the flatcfg config is not loaded successfully,
then default configuration is used.

.. uml:: diagrams/cd_core_configuration.puml

.. uml:: diagrams/sd_core_config_createlogger.puml

.. uml:: diagrams/sd_core_config_initialize.puml

.. uml:: diagrams/cd_logcgflatcfg_processflatbuffer.puml

Loading configuration is handled inside UpdateLogChannelMap function,
including handling multiple log level within same log mode

.. uml:: diagrams/cd_logcgflatcfg_updatechannelmap.puml

To access multiple log levels configuration, there are two options, either with
fetching all configuration when giving only log context id, or with log mode to
get a specific confuration.

.. uml:: diagrams/cd_logcgflatcfg_getallconfig.puml

.. uml:: diagrams/cd_logcgflatcfg_getconfigwithmode.puml

Template ``typename LogConfig`` requires following function implementations:

Given:

* ``context_id``: a value of type ``ara::core::StringView``
* ``config_``: an object of type ``LogConfig``

.. list-table:: LogConfig required implementations
   :widths: 25 25 50
   :header-rows: 1

   * - Expression
     - Return type
     - Requirements
   * - ``config_.GetAllLogChannelConfig(context_id)``
     - ``std::unordered_map<ara::log::LogMode, std::shared_ptr<ILogChannelConfig>>``
     - retrieve a map with LogMode as key and with value shared pointer of type ``bosch::vrte::log::ILogChannelConfig``, which could be ``bosch::vrte::log::core::LogChannelConfigFlatcfg`` or ``bosch::vrte::log::LogChannelConfigDefault``
   * - ``config_.GetLogChannelConfigWithMode(context_id, mode)``
     - ``std::shared_ptr<ILogChannelConfig>``
     - retrieve a shared pointer of type ``bosch::vrte::log::ILogChannelConfig``, which could be ``bosch::vrte::log::core::LogChannelConfigFlatcfg`` or ``bosch::vrte::log::LogChannelConfigDefault``. Mode is given as additional input.
   * - ``config_.GetDisableLogging()``
     - ``ara::core::Result<bool>``
     - retrieve DisableLogging value from flatbuffers configuration
   * - ``config_.GetLibQueueSize()``
     - ``ara::core::Result<std::uint32_t>``
     - retrieve queue size value from flatbuffers configuration
   * - ``config_.GetApplicationId()``
     - ara::core::Result<ara::core::StringView>
     - retrieve application id from flatbuffers configuration
   * - ``config_.GetApplicationDescription()``
     - ``ara::core::Result<ara::core::StringView>``
     - retrieve application description from flatbuffers configuration
   * - ``config_.IsConsoleUsed()``
     - ``bool``
     - checking if Console DltLogSink is configured
   * - ``config_.IsDLTDUsed()``
     - ``bool``
     - checking if Remote DltLogSink i.e logging to DLT-Daemon is configured


Interaction with the Public API
-------------------------------

The adapter componet offers the ``ara::log::Logger`` and ``ara::log::LogStream``
classes that are the main entry point into the logging framework.

The ``ara::log::CreateLogger`` function can be used to retrieve a handle to a
``ara::log::Logger`` object.
Loggers are associated with one AUTOSAR *Log Channel* or DLT Context and are
able to create ``ara::log::LogStream`` instances for logging.

The abstract factory ``bosch::vrte::log::ILogFactory`` is used to seperate the
internal ``bosch::vrte::log::LogChannel`` from the public headers.
Each adapter creates it's own factory and passes it into the
``bosch::vrte::log::LogManager`` when requesting the Logger handles.

.. uml:: diagrams/cd_core_public_apis.puml


Log Message serialization
-------------------------

An application creates the `ara::log::LogStream` object that is required to
distribute logs either to console or to another component. `Logstream` creates 
a `bosch::vrte::log::LogMessage` instance in order to initialize, store 
and retrieve logs in a buffer (array with characters).
More specifically, 

[1] When a new `LogStream` object is created, the buffer is initialized with 
zeros by calling `LogMessage::UserLogMessageWriteStart()` function.

[2] The application uses the `<<` `LogStream` operator in order to store logs 
with different data types. For each data type, `LogStream` operator calls 
a specific LogMessage function for storing the input logs into the buffer. 
For example, `LogMessage::UserLogMessageWriteUtf8String()` is called for 
storing string values and `LogMessage::UserLogMessageWriteFloat64()` is called 
for storing double values into the buffer. 

[3] When `LogStream::Flush` or `Destructor` is called, `LogManager::enqueueLogMessage()` 
parses buffer's logs and adds more information to them such as the `LogChannel` and 
`isDequeued`. `LogChannel` indicates the sink type and `isDequeued` indicates, if the logs 
are dequeued or not from the buffer. 

.. uml:: diagrams/logmessage-serialization.puml

Log Message Buffering
---------------------

This subsection follows a log message from `ara::log::LogStream` into
the `bosch::vrte::log::RingBuffer` and finally it's forwarding in the
`bosch::vrte::log::ConsumerThread`.

Here is brief sequence explanation for the user thread
(`bosch::vrte::log::LogMessage`) and consumer thread:

* User thread
  Once a log message is ready to send, invoke `EnqueueLogMessage()` to store data into the ring buffer.
  In the function it will notify consumer thread that new data is available.
* Consumer thread
  Wait until new data is available in the ring buffer by `WaitForNewLogMessageData()` call
  Read new data by `Dequeue()` call
  Check if new data is newer than the one send before and not sent yet (`LogMessageData.counter`)
  If not sent yet, send log message via a `LogSink` *from oldest message*. Message order shall be kept here
  Once all log messages are sent, wait for notification again (`WaitForNewLogMessageData()`)

Log Message forwarding
----------------------

- When ara-core initializes the data structures and threads of the AUTOSAR Adaptive Runtime for applications, 
  it calls `ara_core_fcinint()` for creating the `LogManager` and for starting a `ConsumerThread` thread.
- In addition, this function:

  - sets the `_buffer` of the `ConsumerThread` that is used for storing the enqueued log messages.  
  - defines the sink type for each `LogChannel` of `LogManager` according to the log mode. LogChannel uses `StreamSink` 
    for forwarding the log messages to the console and `RemoteSink` for forwarding the log messages to the DLT client (via FIFOs)

- `ConsumerThread` is monitoring the enqueued log messages.
- If there are enqueued log messages, it retrieves them and their sink type from the `_buffer` by using `Dequeue()` and
  sends them either to the console or to DLT-Daemon.

Console Sink
^^^^^^^^^^^^
  
.. uml:: diagrams/logmessage-forwarding-console-sink.puml

RemoteSink
^^^^^^^^^^

.. uml:: diagrams/logmessage-forwarding-remote-sink.puml

- :cpp:class:`bosch::vrte::log::RemoteSink` is the final class for the dlt logging functionality.
- It implements the :cpp:class:`bosch::vrte::log::ILogSink` interface and sends the framed log message in DLT protocol 
  to dlt-daemon, or in other words, write to an internal file descriptor.
- The supported DLT protocol message-types include:

  - `bosch::vrte::log::RegisterAppMsg`
  - `bosch::vrte::log::UnregisterAppMsg`
  - `bosch::vrte::log::RegisterCtxMsg`
  - `bosch::vrte::log::UnregisterCtxMsg`
  - `bosch::vrte::log::LltsMsg`
  - `bosch::vrte::log::LogsMsg`

- The environment variable `DLT_IPC_FIFO` can be used to build secure IPC remote sink.
- Together with FIFO path variable ``addr_``, FIFO can be constructed in local path. When it is unavailable, an error message
  will be printed before another try opening thr FIFO will take place, but instead at a default path.
- This should be the last FIFO opening attempt before the running system is assumed to have an issue and has to be stopped.

Dlt message protocol contains at least two structs. The first struct is always `DltUserHeader`,
in which dlt `pattern` and message type are defined. Dlt pattern is fixed to `DUH\x01` and
message type can be found and chosen in dlt include library. The rest of dlt message protocol is
message content, which varies beyong message types. This could be, for most of the cases, one
struct, e.g., `DltUserControlMsgAppLogLevelTraceStatus` in `LltsMsg`, or could be three more
structs, e.g., `usrHeader`, `stdHeader`, `exStdHeader` in `LogsMsg`. Since `apid_` is used in
every message sending, there is a requirement to set it in advance with function `SetApid` before
sending any message.

DLT protocol
------------

Dlt translates and serializes the messages transferred from the user API into a byte
stream. The stream data can also be saved in a file in the external client.

VRTE platform only supports verbose mode, and non-verbose mode is out of scope from our usage. In the verbose mode, the
complete description of the transferred data is provided within the protocol. The result is a self-describing data format.

Dlt Message Format in General
-----------------------------

The byte stream consists of one or more Dlt messages that are ordered back to back, without any separation marks. One Dlt Message consists of a mandatory
Standard Header, which contains essential information for processing the message, of an optional Extended Header, which provides detailed information about the
message and of mandatory payload. Reducing the size of the Standard Header by skipping optional fields have advantages if bandwidth is very limited.

- **Standard Header (Mandatory)**: Contains essential information for interpreting the Dlt message. Length is 4,8,12 or 16 bytes.
- **Extended Header (Optional)**: Can be added optionally for providing more information or for use in control messages. Length is 10 bytes.
- **Payload (Mandatory)**: Contains information about a specific log and trace message.

The string is crafted into DLT protocol format using RemoteSink::SendMessage for the DLT Daemon to understands that it received the "DLT" message.

Control Message Processing
--------------------------

Control messages are received from the backend in a dedicated thread though a FIFO channel.

.. uml:: diagrams/dot_dlt_ipc.puml


Each message id can be assigned an :cpp:class:`bosch::vrte::log::IMessageHandler` by registering
it with the :cpp:class:`bosch::vrte::log::ControlMessageDispatcher`.
The :cpp:class:`bosch::vrte::log::ReceiverThread` connects the :cpp:class:`bosch::vrte::log::FifoTransport`
with the `ControlMessageDispatcher`.

.. uml:: diagrams/cd_core_control_msgs.puml


Message processing starts in he :cpp:class:`bosch::vrte::log::ReceiverThread` where the
message start and type are identified.
The :cpp:class:`bosch::vrte::log::FifoTransport` is then forwarded to an appropriate
:cpp:class:`bosch::vrte::log::IMessageHandler` that is responsible for reading the
payload and processing.
After processing or on error the loop starts again with identification in the
:cpp:class:`bosch::vrte::log::ReceiverThread`.

.. uml:: diagrams/sd_core_control_processing.puml

Register a Connection State Handler
-----------------------------------

ara::log provides a public API `ara::log::RegisterConnectionStateHandler()` which registers a callback to be invoked
whenever the client connection state with DLT Daemon changes.

.. uml:: diagrams/dd_log_state_change_handler.puml

.. note::
   Only a single function can be installed this way. If a callback was already registered before,
   the newly registered one overrides it and is used instead.

- In an adaptive application, the user can register the callback using `ara::log::RegisterConnectionStateHandler()`

    - `bosch::vrte::log::LogManager` uses two methods `SetConnectionStateHandler()` to save callback internally and
      `FireConnectionStateHandler()` to invoke the callback when the connection state changes.
    - Calling `RegisterConnectionStateHandler()` multiple times will override the saved callback. The newly registered
      the callback is used always.

- The connection state is set to `kUnknown` by default. When the client is connected to DLT Daemon, DLT Daemon will
  write a control message to Application Control FIFO (`ACF`) created by each adaptive application.

    - ara-log's receiver thread reads the control message from `ACF` and responsible to call `bosch::vrte::log::ILogManager::LogStateChange`
    - `LogStateChange()` in-turn sets the new connection state to `kConnected` and invokes the callback through `FireConnectionStateHandler()`
