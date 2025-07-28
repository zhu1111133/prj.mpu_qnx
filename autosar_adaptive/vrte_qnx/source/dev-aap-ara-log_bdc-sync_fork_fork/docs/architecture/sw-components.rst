###################
Software Components
###################

********
Overview
********

.. uml:: diagrams/sw-components/sc_overview.puml


*********************
Component Description
*********************

.. sw_comp:: LOG Library Core Module
    :id: SC_LOG_CORE
    :status: accepted

    Description
    ===========

    The core-logic of the ara-log library is responsible for:

    - library lifetime management (via ``ara::core::(De-)Initialize``)
    - logging context/logger object lifecycle management

    Provided Interfaces
    ===================

    .. uml:: diagrams/sw-components/sc_log_core.puml

    Required Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Detailed Design
    ===============

    **LifeCycle Management:**
        - :cpp:class:`bosch::vrte::log::LogManagerBase`
        - :cpp:type:`bosch::vrte::log::LogManager`

    **Logging Context Management:**
        - :cpp:class:`bosch::vrte::log::LoggerImpl`
        - :cpp:class:`bosch::vrte::log::LoggerFactoryDefault`

    **Mock Classes:**
        - :cpp:class:`bosch::vrte::log::LogManagerMock`
        - :cpp:class:`bosch::vrte::log::LoggerImplMock`
        - :cpp:class:`bosch::vrte::log::LogFactoryMock`

    Dynamic Behavior
    ================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates


.. sw_comp:: LOG Library Configuration Module
    :id: SC_LOG_CONFIG
    :status: accepted

    Description
    ===========

    The configuration-logic of the ara-log library is responsible for:

    - Providing the abstract, mock and concrete interfaces to handle business logic and testing for LOG configuration
    - Interfacing with the ``flatcfg-lib`` module to use the flatbuffer accessor APIs
    - Switching between the default & user-provided configuration values, based on the use-case
    - Providing the configuration values to the ara-log library core-logic, when requested

    Provided Interfaces
    ===================

    .. uml:: ../detailed_design/diagrams/cd_core_configuration.puml

    Required Interfaces
    ===================

    - ``IF_ECUCFG_FLATCFG`` from the ``flatcfg-lib`` module, which abstracts the getter APIs for the generated
      flat-configuration provided by users of the LOG service.

    Detailed Design
    ===============

    **Default Configuration:**
        - :cpp:class:`bosch::vrte::log::core::LogConfigDefault`
        - :cpp:class:`bosch::vrte::log::LogChannelConfigDefault`

    **Flat Configuration:**
        - :cpp:class:`bosch::vrte::log::core::LogConfigFlatcfg`
        - :cpp:class:`bosch::vrte::log::LogChannelConfigFlatcfg`

    **Mock Classes:**
        - :cpp:class:`bosch::vrte::log::LogConfigMock`
        - :cpp:class:`bosch::vrte::log::LogChannelConfigMock`

    Dynamic Behavior
    ================

    .. uml:: ../detailed_design/diagrams/sd_core_config_createlogger.puml

    .. uml:: ../detailed_design/diagrams/cd_logcgflatcfg_processflatbuffer.puml


.. sw_comp:: LOG Library Message Parser
    :id: SC_LOG_MSG_PARSER
    :status: accepted

    Description
    ===========

    The message-parser component of the ara-log library contains the following:

    - Definitions of the message protocol structures
    - Logic to receive the message payload from the user application and frame the DLT message buffer header
    - Filtering of the log message based on its loglevel compared to the configured/permissible loglevel for the
      context/logger object (also referred to as "LogChannel") it is associated with

    Provided Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Required Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Detailed Design
    ===============

    **Common Message Definitions:**
        - :cpp:class:`bosch::vrte::log::LogMessage`
        - :cpp:struct:`bosch::vrte::log::LogMessageData`

    **Message Handling:**
        - :cpp:class:`bosch::vrte::log::LogStreamImpl`
        - :cpp:class:`bosch::vrte::log::LogChannel`

    **Mock Classes:**
        - :cpp:class:`bosch::vrte::log::LogStreamImplMock`
        - :cpp:class:`bosch::vrte::log::LogChannelMock`

    Dynamic Behavior
    ================

    .. uml:: ../detailed_design/diagrams/logmessage-serialization.puml


.. sw_comp:: LOG Library Message Handler
    :id: SC_LOG_MSG_HANDLER
    :status: accepted

    Description
    ===========

    The message-handling logic of the ara-log library is responsible for:

    - log message buffering in case of unavailability of the DLT-Daemon backend process
    - log message dispatch towards one or more of the available egress adapters called "Sinks" (console, remote/file)

    Provided Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Required Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Detailed Design
    ===============

    **Buffer Management:**
        - :cpp:class:`bosch::vrte::log::LogSemaphore`
        - :cpp:class:`bosch::vrte::log::RingBuffer`

    **Message Handling:**
        - :cpp:class:`bosch::vrte::log::ConsumerThread`
        - :cpp:class:`bosch::vrte::log::ReceiverThread`
        - :cpp:class:`bosch::vrte::log::StreamSink`
        - :cpp:class:`bosch::vrte::log::RemoteSink`

    **Mock Classes:**
        - :cpp:class:`bosch::vrte::log::LogBufferMock`
        - :cpp:class:`bosch::vrte::log::LogConsumerMock`
        - :cpp:class:`bosch::vrte::log::LogReceiverMock`
        - :cpp:class:`bosch::vrte::log::LogSinkMock`

    Dynamic Behavior
    ================

    .. uml:: diagrams/sw-components/sc_msg_handler.puml


.. sw_comp:: LOG Library DLT Manager
    :id: SC_LOG_DLT_MGR
    :status: accepted

    Description
    ===========

    | This component is in charge of managing the connection setup and handling with the DLT-Daemon backend process.
      It is responsible for:

    - establishing and handling the connection between :need:`SB_LOG-DLT-DAEMON` and :need:`SB_LOG-FRAMEWORK-CORE`
    - performing message serialization for the respective transport connection
    - distribution of DLT "injection" messages received from DLT-Daemon to :need:`SC_LOG_CORE`

    Provided Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Required Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Detailed Design
    ===============

    **Connection Handling:**
        - :cpp:class:`bosch::vrte::log::FifoTransport`

    **Message Dispatch Handling:**
        - :cpp:class:`bosch::vrte::log::MessageDispatcher`
        - :cpp:class:`bosch::vrte::log::ControlMessageDispatcher`

    **Mock Classes:**
        - :cpp:class:`bosch::vrte::log::MessageDispatcherMock`
        - :cpp:class:`bosch::vrte::log::MessageHandlerMock`

    Dynamic Behavior
    ================

    .. uml:: ../detailed_design/diagrams/sd_core_control_processing.puml


.. sw_comp:: LOG Library Adapter for ARA 21-11 Interfaces
    :id: SC_LOG_ADAPTER_R21-11
    :status: accepted

    Description
    ===========

    The LOG library R21-11 API Adapter offers the Logging service APIs according to the AUTOSAR Adaptive R21-11 specification.
    The adapter provides the interface classes:

    - :cpp:class:`ara::log::Logger` (via the public header ``logger.h``)
    - :cpp:class:`ara::log::LogStream` (via the public header ``log_stream.h``)

    that correspondingly offer the following functions for consumption by users of the LOG service:

    - :cpp:func:`ara::log::CreateLogger`
    - :cpp:func:`ara::log::RegisterConnectionStateHandler`
    - stream ``operator<<`` overloads for all supported data-types

    Common user-defined datatypes and utility APIs required by the LOG service are offered via the ``common.h`` file.

    Provided Interfaces
    ===================

    - :need:`PUB_ARA_LOG_LOGGER`
    - :need:`PUB_ARA_LOG_LOGGING`
    - :need:`PUB_ARA_LOG_LOGSTREAM`
    - :need:`PUB_ARA_LOG_SYNC`

    Required Interfaces
    ===================

    .. TODO: Refer to the guidelines in the process-work-instructions DataModel FC-Level templates

    Detailed Design
    ===============

    **Units/Classes:**
        - :cpp:class:`ara::log::Logger`
        - :cpp:class:`ara::log::LogStream`

    **Enumeration Classes:**
        - :cpp:enum:`ara::log::LogLevel`
        - :cpp:enum:`ara::log::LogMode`
        - :cpp:enum:`ara::log::ClientState`
        - :cpp:enum:`ara::log::internal::LogReturnValue`

    **Mock Classes:**
        - :cpp:class:`ara::log::LoggerMock`
        - :cpp:class:`ara::log::LoggingMock`
        - Stubs for the :cpp:class:`ara::log::LogStream` class stream operator overloads

    Dynamic Behavior
    ================

    .. uml:: ../detailed_design/diagrams/dd_log_state_change_handler.puml


.. sw_comp:: DLT Adaptor for QNX System Logs
    :id: SC_LOG-DLT-QNXSYSTEM
    :status: accepted

    Description
    ===========

    | :need:`SC_LOG-DLT-QNXSYSTEM` manages the QNX-specific logging features of the DLT logging solution. It currently
      contains the message forwarder from ``slog2`` to DLT. When launched, this daemon process reads the system logs
      on QNX (from the slog2 buffer) and forwards them to DLT. The prerequisite is that :need:`SB_LOG-DLT-DAEMON` is
      already started and running.
    |
    | :need:`SC_LOG-DLT-QNXSYSTEM` loads by default the configuration file ``dlt-qnx-system.conf``. In order to capture
      all logs via ``slog2``, the syslog needs to forward to slogger2 in ``syslog.conf`` file. To change the log level,
      use the Application ID and Context ID set inside the config file when sending an "injection" command.
    |
    | The ``DLT_INITIAL_LOG_LEVEL`` environment variable can be set during the startup phase (or) a control message can
      be sent from a DLT client application (e.g. dlt-control, DLT Viewer) at runtime, to change the default loglevel.

    Provided Interfaces
    ===================

    - None

    Required Interfaces
    ===================

    - DLT logging APIs offered by :need:`SB_LOG-DLT-LIB`

    Detailed Design
    ===============

    - Not available due to OSS code being present in a different repository

    Dynamic Behavior
    ================

    .. TODO: Introduce later on


.. sw_comp:: DLT Adaptor for Linux System Logs
    :id: SC_LOG-DLT-SYSTEM
    :status: accepted

    Description
    ===========

    | :need:`SC_LOG-DLT-SYSTEM` manages the Linux-specific logging features of the DLT logging solution. It currently
      contains the message forwarder from ``syslog`` to DLT. When launched, this daemon process reads the system logs
      on Linux (from the syslog buffer) and forwards them to DLT. The prerequisite is that :need:`SB_LOG-DLT-DAEMON` is
      already started and running.
    |
    | :need:`SC_LOG-DLT-SYSTEM` loads by default the configuration file ``dlt-system.conf``. It also supports the forwarding
      of ``Journal`` logs from the Linux system via a configuration parameter in the same file. To change the log level, use
      the Application ID and Context ID set inside the config file when sending an "injection" command.
    |
    | The ``DLT_INITIAL_LOG_LEVEL`` environment variable can be set during the startup phase (or) a control message can
      be sent from a DLT client application (e.g. dlt-control, DLT Viewer) at runtime, to change the default loglevel.

    Provided Interfaces
    ===================

    - None

    Required Interfaces
    ===================

    - DLT logging APIs offered by :need:`SB_LOG-DLT-LIB`

    Detailed Design
    ===============

    - Not available due to OSS code being present in a different repository

    Dynamic Behavior
    ================

    .. TODO: Introduce later on


.. sw_comp:: LOG DLT Library
    :id: SC_LOG-DLT-LIB
    :status: accepted

    Description
    ===========

    | :need:`SC_LOG-DLT-LIB` exposes the OSS DLT APIs to **Non-Adaptive** user-applications to create DLT log messages
      and forward them to :need:`SB_LOG-DLT-DAEMON` via the IPC interface.
    |
    | It is required **only** by :need:`SB_LOG-DLT-QNXSYSTEM` and :need:`SB_LOG-DLT-SYSTEM`, and is **NOT** meant to be
      used directly by any AUTOSAR Adaptive Application.

    Provided Interfaces
    ===================

    - The DLT Library is only provided because the LOG OS-Adaptors i.e :need:`SC_LOG-DLT-QNXSYSTEM` and :need:`SC_LOG-DLT-SYSTEM`
      require it. It is **NOT** a part of the xAAP AUTOSAR Adaptive stack and **SHALL NOT** be used by any Adaptive Applications

    Required Interfaces
    ===================

    - None

    Detailed Design
    ===============

    - Not available due to OSS code being present in a different repository

    Dynamic Behavior
    ================

    .. uml:: diagrams/sw-binaries/dlt-library-interaction.puml
        :align: center
        :scale: 80%
