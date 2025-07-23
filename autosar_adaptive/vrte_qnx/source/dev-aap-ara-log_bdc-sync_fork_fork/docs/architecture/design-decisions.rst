################
Design Decisions
################

**********************
Hexagonal Architecture
**********************

.. des_dec:: Implementation of a hexagonal architecture
    :id: DD_LOG_HEXARCHITECTURE
    :status: accepted
    :relates_to: SC_LOG_CORE, SC_LOG_ADAPTER_R21-11

    Description
    ===========

    | The hexagonal architecture - also known as ports and adapters - puts inputs and outputs on the edge of the design and places the
      main-logic in the center. The software components are loosely coupled and connected to other parts of the platform by the means of
      ports and adapters. This isolates the core logic, keeping the impact of frequent changes to the code base to a minimum.
    |
    | The ara-log libraries implement the hexagonal architecture by keeping the core/main logic within :need:`SB_LOG-FRAMEWORK-CORE`, which
      is not subject to frequent code-changes from AUTOSAR Adaptive standard updates. The interfaces are exposed to consumers via the
      :need:`SB_LOG-FRAMEWORK-IF` library, inside which most API changes/updates are localized.


**********************
Adapter Design Pattern
**********************

.. des_dec:: Support for implementation of ARA-version specific adapters
    :id: DD_LOG_ADAPTER
    :status: accepted
    :relates_to: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGGER, PUB_ARA_LOG_LOGSTREAM

    Description
    ===========

    In order to ensure a clean separation between the LOG interfaces offered and their implementation and follow the rules
    of component design from ISO26262 (restricted size and complexity, strong cohesion and loose coupling), a good design
    pattern is required from an architectural standpoint.

    Available Options
    =================

    **Option 1:** Implement a monolithic log library

    Pros
    ----

      - Simpler implementation, which reduces engineering effort

    Cons
    ----

      - Long term maintenance of the library code becomes tedious due to tight coupling
      - AUTOSAR Adaptive Standard updates will force code changes in different SW Components, leading to increased complexity

    **Option 2:** Decouple the interfaces from their implementation

      - **Chosen option** for the purposes of Maintainability, Performance and Reliability

    Rationale
    =========

    The ara-log library implements the structural Adapter design pattern. This allows a smooth transition of the platform from one version
    of the AUTOSAR Adaptive (ARA) Standard to the next, and collects all ARA version-specific public APIs inside one adapter module.

    The benefit is separating the core implementation inside :need:`SB_LOG-FRAMEWORK-CORE` from the standard ARA interfaces implemented by
    :need:`SB_LOG-FRAMEWORK-IF`, which allows for loose coupling between components and easier ARA version updates.


*********************
Logging Configuration
*********************

.. des_dec:: Source of Log & Trace configuration
    :id: DD_CONFIGURATION_MODULE
    :status: accepted
    :relates_to: SC_LOG_CONFIG, SB_LOG-DLT-DAEMON, CFG_LOG_PROCESS, CFG_LOG_DAEMON, CFG_LOG_MACHINE

    Description
    ===========

    The logging daemon :need:`SB_LOG-DLT-DAEMON` and the ara-log library :need:`SB_LOG-FRAMEWORK-CORE` need to access the
    log configuration/manifest values for each user application.

    Available Options
    =================

    **Option 1:** Use the native DLT ``.conf`` file-based configuration

    Pros
    ----

      - Simpler configuration mechanism, easy to maintain
      - Current DLT implementation already supports this

    Cons
    ----

      - Standalone implementation that is different from the platform-wide flat-configuration solution
      - Does not support reading user configuration from arxml out-of-the-box
      - Robust error-handling mechanisms would require self-implementation in the Logging codebase

    **Option 2:** Use the flatbuffers and flat-configuration solution

      - **Chosen option** for the purposes of Interoperability, Reliability, Safety and Security

    Rationale
    =========

    - The flatbuffers solution is chosen as it allows users to configure the Logging service together with all the other
      AUTOSAR Adaptive platform services in a single source i.e ``arxml``.
    - The ``flatcfg-lib`` dynamic library is used in the platform to read these values, which is implemented in C++. The
      generated flat-configuration binary files are subject to the overall platform-wide constraints for safety & secure access.
    - As :need:`SB_LOG-DLT-DAEMON` is a C application, the additional component :need:`SC_LOG_DLT_MGR` is needed.
    - This also ensures clear separation between the OSS :need:`SB_LOG-DLT-DAEMON` module which has a QM safety-rating and
      :need:`SB_LOG-FRAMEWORK-CORE`/:need:`SB_LOG-FRAMEWORK-IF` modules which are ASIL-B rated (only due to Freedom From
      Interference requirements).

    .. uml:: diagrams/design-decisions/dd_configuration_module.puml


************
Safe Logging
************

.. des_dec:: Support usage of Logging service in safety-relevant applications
    :id: DD_LOG_SAFETY
    :status: accepted
    :relates_to: SC_LOG_MSG_HANDLER, SC_LOG_MSG_PARSER

    Description
    ===========

    The xAAP AUTOSAR Adaptive middleware stack is intended to be used in safety-relevant contexts (ASIL-B). In order to
    facilitate this, the technical constraints outlined in the ISO26262 specification need to be followed by the LOG
    implementation.

    Available Options
    =================

    **Option 1:** Use the native DLT library and DLT logging APIs internal to ara-log library

    Pros
    ----

      - Supported out of the box by the COVESA DLT implementation
      - Reduced engineering effort

    Cons
    ----

      - COVESA DLT implementation is Open Source Software (OSS)
      - The socket library (``libsocket.so``) is not safety-certified
      - For both the above reasons, the ara-log library would then not be usable by safety-relevant applications

    **Option 2:** Reimplement the DLT protocol layer with ara-log library

      - **Chosen option** for the purposes of Modifiability, Reliability, Safety and Security

    Rationale
    =========

    - DLT currently has a shared library and Daemon module, but for ASIL scenarios – it would be forbidden to have OSS
      code running inside a safety-relevant application context, when using the DLT library.
    - We completely remove the dependency on the DLT library by re-engineering the ara-log library (which the AUTOSAR
      Consortium intended to be a thin façade around the DLT library, exposing standardardized ARA APIs)
    - The relevant parts of the DLT protocol are henceforth implemented as part of the ara-log library :need:`SB_LOG-FRAMEWORK-CORE`.

    Design before Safe-Logging
    ==========================

    .. uml:: diagrams/design-decisions/dd_internal_qm_ipc.puml

    Design with Safe-Logging support
    ================================

    .. uml:: diagrams/design-decisions/dd_internal_safe_ipc.puml

    The Final Design elements
    =========================

    - **Remote Sink**: Remote Sink class in Consumer thread takes care of all communication to DLT-Daemon from ara-log library
    - **Receiver Thread**: Receiver thread class is responsible for communication from DLT-Daemon to ara-log library
    - **Two named FIFOs**: Two unidirectional FIFOs are established between ara-log and DLT-Daemon:

      - **Log Message FIFO**: To send the log message that the application wants to log
      - **App Control FIFO**: To receive any request from the DLT client


***************************
IPC Communication Interface
***************************

.. des_dec:: IPC communication interface between ara-log library & daemon process
    :id: DD_LOG_IPC_FIFO
    :status: accepted
    :relates_to: SC_LOG_CORE, SC_LOG_DLT_MGR

    Description
    ===========

    The logging service requires IPC communication between :need:`SB_LOG-FRAMEWORK-CORE` and :need:`SB_LOG-DLT-DAEMON`.
    This facilitates the transfer of log messages, using the DLT protocol, from the application generating the logs to
    output destinations like a logfile or a remote client via the DLT-Daemon backend-process.

    Available Options
    =================

    **Option 1:** Use the native DLT Unix Domain Socket based communication

    Pros
    ----

      - Supported out of the box by the COVESA DLT implementation
      - Offers better performance compared to its peers, single interface supports bidirectional communication

    Cons
    ----

      - The socket library (``libsocket.so``) is not safety-certified and cannot be used in safety-relevant applications

    **Option 2:** Use the AUTOSAR Adaptive COM stack communication with Polite-IPC (P-IPC)

    Pros
    ----

      - Harmonized communication interface with other services in the xAAP middleware stack
      - Adaptive COM stack is developed in-house for RT_8 ASIL-B quality

    Cons
    ----

      - Using the Adaptive COM APIs inside OSS DLT-Daemon code would require a separate version of the DLT codebase to be
        maintained, since it would not be usable for the OSS Community and likely not aceeptable to upstream
      - Integrating Adaptive COM into DLT-Daemon would require modifications of OSS code, which increases maintenance
        efforts and design complexity to achieve clean segregation

    **Option 3:** Use the native DLT named-pipe/FIFO based communication

      - **Chosen option** for the purposes of Interoperability, Maintainability, Reliability and Safety

    Rationale
    =========

    IPC communication named-pipes/FIFO was chosen from the above candidates, for the following reasons:

    - Unix sockets is not an option when Functional Safety is considered (``libsocket.so`` by QNX is not safety certified)
    - P-IPC is safety certified. However, LOG and COM which provides P-IPC, are used by many components and can exacerbate dependency problems
    - Additionally, P-IPC is a proprietary solution, it is difficult to maintain P-IPC enabled OSS DLT-Daemon upstream in the community
    - FIFOs are natively supported by the OSS COVESA DLT implementation and well tested through usage in multiple domains & projects
    - The FIFO implementation also part of the safety-certified ``libc`` delivery by QNX and can be used in safety-relevant applications

    The Final Design
    ----------------

    .. uml:: diagrams/design-decisions/dd_fifo_ipc.puml


**************************
IPC Filepath Configuration
**************************

.. des_dec:: Provide a configuration parameter for the IPC path
    :id: DD_CONFIGURATION_IPC_PATH
    :status: accepted
    :relates_to: SC_LOG_CONFIG, SC_LOG_DLT_MGR

    Description
    ===========

    The IPC path between the LOG libraries and DLT Daemon backend-process must be configurable by users/system integrators,
    which allows for more fine-grained control on file-system permissions and security-related constraints. There are
    a couple of options available in order to facilitate this.

    Available Options
    =================

    **Option 1:** Provide a compile-time configuration parameter

    Pros
    ----

      - The OSS COVESA DLT implementation supports this via the CMake parameter ``DLT_USER_IPC_PATH``.

    Cons
    ----

      - Any changes to the configuration path would require a complete recompilation of **ALL** the LOG cluster binaries.

    **Option 2:** Provide a runtime configuration parameter

    Pros
    ----

      - Can be easily changed at start-up, no recompilation of code necessary.
      - The DLT framework supports runtime configuration of the IPC path via the ``DLT_PIPE_DIR`` environment variable.

    Cons
    ----

      - :need:`SB_LOG-DLT-QNXSYSTEM` & :need:`SB_LOG-DLT-SYSTEM` do not use the xAAP platform-specific ``flat-configuration``
        mechanism, whereas :need:`SB_LOG-FRAMEWORK-CORE` & :need:`SB_LOG-DLT-DAEMON` are configured using it. This would
        mean using an alternative mechanism e.g via environment variables.

    - **Chosen Option:** Option 2, for the purposes of Interoperability, Maintainability, Modifiability and Scalability.

    Rationale
    =========

    The configuration parameter for IPC path shall support runtime configuration, since:

    - The OSS COVESA DLT implementation already supports this via ``DLT_PIPE_DIR`` environment variable
    - The only adaptations necessary would be in :need:`SB_LOG-FRAMEWORK-CORE`, which is minimal effort
    - There is a huge benefit to users of the Log&Trace framework not having to recompile the whole codebase,
      when the path changes


******************************
Logging Context Identification
******************************

.. des_dec:: Identification of Contexts in the DLT User Protocol
    :id: DD_LOG_DLT_CONTEXT
    :status: accepted
    :relates_to: SC_LOG_DLT_MGR, PUB_ARA_LOG_LOGGING

    Description
    ===========

    | The DLT user protocol identifies contexts by the ``log_level_pos`` parameter which is transmitted when the context
      is registered (using the ``DltUserControlMsgRegisterContext`` service).
    |
    | This is used for DLT control commands e.g log-level changes such as ``DltUserControlMsgLogLevel`` service.
    |
    | There must be a defined way to generate and keep track of such service ``id``\s inside :need:`SB_LOG-FRAMEWORK-CORE`,
      which is also compatible with the OSS COVESA DLT implementation (since :need:`SB_LOG-DLT-DAEMON` is used)
    |
    | Currently the ``id`` is the offset into the :need:`SB_LOG-DLT-LIB` context management array. It is also used inside
      DLT-Daemon as an offset, meaning it cannot be arbitrary.

    Available Options
    =================

    **Option 1:** Allocate and track LogChannels inside an Array/Vector structure to mimic the :need:`SB_LOG-DLT-LIB` approach.

    Pros
    ----

      - This would be in alignment with the COVESA DLT implementation

    Cons
    ----

      - Resizing the Vector structure could be expensive from a memory footprint perspective
      - Using a Vector could potentially lead to heap allocations and require a bigger refactor of the component in future
      - Usage of an Array type is not possible since the number of contexts registered by the user is not known before runtime

    **Option 2:** Maintain an additional Map structure in the LogManager class, to map the protocol/position ID to Context-ID

      - **Chosen option** for the purposes of Performance, Maintainability, and Scalability

    Rationale
    =========

    - A new Map structure (likely of type ``ara::core::Map<uint32_t, ara::core::String>``) would sit next to the existing 
      context map structure inside the LogManager class.
    - The biggest benefit would be having the relationships between both the Maps well-established i.e Logger object to
      Context ID in Map 1, together with log_level_pos to Context ID in Map 2, which facilitates quick and easy lookups.
    - The pre-allocation of memory for the ``LogChannel`` objects and the Map can either be done at Initialization phase
      (or) accounted for inside the ara-log library safe memory pool.


****************************
Synchronous Message Dispatch
****************************

.. des_dec:: Synchronous message delivery via Console
    :id: DD_LOG_CONSOLE_SYNC
    :status: accepted
    :relates_to: SC_LOG_CORE, SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_SYNC

    Description
    ===========

    There is a need from consumers of the logging service to have Synchronous message dispatch i.e immediate generation
    and output of the log message. This is useful in scenarios where users wish to test timing related constraints and
    validate the generated logs.

    Available Options
    =================

    **Option 1:** Offer a configuration parameter to enable synchronous message dispatch

    Pros
    ----

      - Simpler implementation, which is also configurable at runtime

    Cons
    ----

      - The nature of synchronous message delivery would imply that it is blocking in nature. This is forbidden in a safety-relevant
        application context by ISO26262, that the ara-log libraries must satisfy due to Freedom From Interference (FFI) constraints.

    **Option 2:** Provide a separate API that performs synchronous message dispatch

      - **Chosen option** for the purposes of Maintainability, Performance and Reliability

    Rationale
    =========

    A new API `ara::log::Sync()` is introduced to guarantee that all log messages up to this call will be printed to console when kConsole is set to log mode.
    When this API is called, the application will be blocked until flushing to console is completed by :cpp:class:`bosch::vrte::log::StreamSink`.
    Other threads are also blocked in case they call any logging API. Other Adaptive applications are not affected with this behavior.

    Through `ara::log::Sync()`, `bosch::vrte::log::EnqueueSyncMessage()` function enqueues a new message data (Sync message) into the ring buffer.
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

    .. uml:: diagrams/design-decisions/dd_console_sync.puml

    Other threads which invoke `LogStream::Flush()` or `LogStream::~LogStream()` will be blocked until `ara::log::Sync()` is completed.
    In order to achieve this behavior, :cpp:class:`LogManager` holds an atomic integer flag `isOnSync` to indicate that the log framework is currently on sync state and not allowed to enqueue any data into ring buffer.
    `isOnSync` is also used to know which thread to wake up first by keeping thread number (`syncOrder`) ,so that once sync is done data can be enqueued with correct time order.
    `isOnSync` is incremented by 1 when `ara::log::Sync()` is invoked and decremented by 1 when the thread is notified to wake up by `syncCond.notify_all()`.
    In `bosch::vrte::log::EnqueueLogMessage()`, this flag is checked and if it is positive value, it waits until sync is done and is at corresponding `syncOrder`.

    .. uml:: diagrams/design-decisions/dd_console_sync_enqueue.puml


********************************
Timezone for message time stamps
********************************

.. des_dec:: Choice of timezone for message time stamps
    :id: DD_LOG_MESSAGE_TZ
    :status: accepted
    :relates_to: SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGSTREAM

    Description
    ===========

    Each log message contains a timestamp. According to the Log&Trace specification, this timestamp should be
    generated by calling the `Now()` function provided by TSYNC. TSYNC is not mature yet to be integrated into
    LOG, so an alternative time source needs to be identified.

    Available Options
    =================

    **Option 1:** Use the local timezone

    Pros
    ----

      - Easier to correlate a log message to the time it was actually sent

    Cons
    ----

      - Unclear what happens if the system moves from one timezone to another one. Timezone information is obtained
        by querying the ``TZ`` environment variable. If this is updated, there will be jumps in the logs.
      - After the timezone has changed, the next log message will dynamically allocate memory in its call to ``tzset()``,
        which is forbidden in safety-relevant applications.

    **Option 2:** Use the UTC timezone

      - **Chosen option** for the purposes of Safety and Reliability

    Rationale
    =========

    - The logging framework will add the current time in UTC into each log message.
    - All applications will log with the same ground truth time, ensuring that the sequence of events in the logs will be accurate.
    - This also prevents changing of the local timezone, which lead to inconsistencies in the log times and possible dynamic
      memory allocations.


****************************
Default Configuration Values
****************************

.. des_dec:: Specification of default LOG configuration parameter values
    :id: DD_LOG_CFG_DEFAULT
    :status: accepted
    :relates_to: SC_LOG_CONFIG, CFG_LOG_PROCESS, CFG_LOG_DAEMON, CFG_LOG_MACHINE

    Description
    ===========

    If the LOG configuration parameters are not specified by users or cannot be read in from the flat-configuration binary
    files at runtime, then the behavior of the ara::log libraries & DLT-Daemon needs to be well defined. For that reason,
    we need to identify the best possible solution for such an eventuality.

    Available Options
    =================

    **Option 1:** Terminate the user-process/DLT-Daemon when the LOG configuration parameters are missing/cannot be read

    Pros
    ----

      - Implementation requires very little engineering effort

    Cons
    ----

      - Logging in production scenarios is not considered a critical service, hence terminating a user process (especially
        safety applications) cannot be sufficiently justified.
      - It is always advised to look for alternatives, where feasible, instead of process termination - especially for
        services of reduced criticality like LOG.

    **Option 2:** Specify and use default configuration values

      - **Chosen option** for the purpose of Safety, Scalability, Performance and Reliability

    Rationale
    =========

    Since the LOG service is not critical in production, it shall continue to function if active with default values.
    The logging framework is initialized with the following configuration parameters and their default values, if unspecified:

    .. list-table::
       :widths: auto
       :header-rows: 1

       * - Configuration Parameter
         - Default Value
       * - Application ID
         - ``XXXA``
       * - Application Description
         - ``WARN: Application LOG parameters not fully configured, using defaults!``
       * - Context ID
         - ``XXXC``
       * - Context Description
         - ``WARN: Logger Context is not fully configured, using defaults!``
       * - Log Level
         - **WARNING** i.e ``kWarn``
       * - Log Mode
         - ``kConsole`` is used with log level ``kWarn`` (**NOTE:** ``kRemote`` & ``kFile`` also exist but have loglevel ``kOff``)
       * - The directory path for file-logging (only necessary if ``LogMode::kFile`` is configured)
         - ``/tmp``

    In relation to initialized behavior, the following is implemented by the Manifest configuration and Logging framework:

    - Inside the Manifest configuration, a ``DltContext`` with empty Context ID ("") is used as the common/"dummy" context

      - When configured, its configuration values are used for all contexts with no specified LogMode
      - A context is defined to contain an unspecified LogMode, only if neither a common context and nor LogMode is found for such a context

    - Inside the Logging framework, each ``DltContext`` always has 3 log modes, e.g., ``LogMode::kConsole``, ``LogMode::kRemote`` and ``LogMode::kFile``

      - By default, unconfigured Log Modes have Log Level = ``kOff``, turning them "off"
      - The Manifest configuration is permitted to have no LogMode, but if it exists, it must have an associated Log Level


************************************
Log Message Timestamp Value Overflow
************************************

.. des_dec:: Behavior in case of Log Message timestamp value overflow
    :id: DD_LOG_TIMESTAMP_OVERFLOW
    :status: accepted
    :relates_to: SC_LOG_MSG_HANDLER

    Description
    ===========

    The COVESA DLT timestamp field is specified as a 32-bit unsigned integer and DLT timestamp resolution is 0.1 milliseconds.
    Therefore, DLT timestamps overflow after ~119 hours have passed - but there is no specification how to count DLT timestamp
    after its value overflows.

    Available Options
    =================

    **Option 1:** Maximum value of 32-bit unsigned integer is used for sending timestamp

    Pros
    ----

      - Easy to implement. Maximum value of 32-bit unsigned integer is used as timestamp, if steady time of 64-bit
        unsigned integer exceeds the maximum value of 32-bit unsigned integer.

    Cons
    ----

      - After 119 hours, any user of LOG can no longer confirm the actual time of the event that generated the log message
        by using the DLT timestamp.

    **Option 2:** Reset the timestamp value and start from zero once again

      - **Chosen option** for the purposes of Safety and Reliability

    Rationale
    =========

    LOG users can calculate the time elapsed between 2 time points because the DLT timestamp value is incremented even
    after it overflows, as opposed to only using the maximum value of the type (32-bit unsigned integer) and stopping.


*****************************
LOG OS-Adaptors Configuration
*****************************

.. des_dec:: LOG OS-Adaptors Configuration
    :id: DD_DLT_SYSTEM_CONFIGURATION
    :status: accepted
    :relates_to: SC_LOG-DLT-SYSTEM, SB_LOG-DLT-SYSTEM, SC_LOG-DLT-QNXSYSTEM, SC_LOG-DLT-LIB, SB_LOG-DLT-QNXSYSTEM, CFG_DLT_SYS, CFG_DLT_QNX_SYS

    Description
    ===========

    The Linux system logging adaptor :need:`SB_LOG-DLT-SYSTEM` and the QNX system logging adaptor :need:`SB_LOG-DLT-QNXSYSTEM`
    need to access the log configuration/manifest values for system logging information.

    Available Options
    =================

    **Option 1:** Use the flatbuffers and flat-configuration solution

    Pros
    ----

      - Uniform implementation that is same from the platform-wide flat-configuration solution
      - Does support reading user configuration from arxml out-of-the-box
      - Robust error-handling mechanisms would require self-implementation in the Logging codebase

    Cons
    ----

      - Complex configuration mechanism, time-consuming add-on for OSS component
      - Current DLT implementation doesn't support this

    **Option 2:** Use the existing OSS DLT configuration solution

      - **Chosen option** for the purposes of Interoperability, Maintainability and Scalability

    Rationale
    =========

    The existing OSS DLT configuration solution is chosen as it serves the purpose of configuring the LOG OS-Adaptors
    without having to introduce the proprietary flatbuffers solution into OSS code and having additional effort
    overhead of maintaining it.
