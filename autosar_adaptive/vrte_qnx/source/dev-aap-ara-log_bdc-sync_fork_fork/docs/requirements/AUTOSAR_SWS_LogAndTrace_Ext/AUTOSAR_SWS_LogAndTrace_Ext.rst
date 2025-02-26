#####################################
AUTOSAR Adaptive Log&Trace Extensions
#####################################

*****************
ara-log libraries
*****************

Functional Specification
========================

.. sw_req:: ara::log shall fully implement the DLT protocol as specified by AUTOSAR_PRS_LogAndTraceProtocol
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_178448
   :dng_id: 178448
   :status: obsolete
   :reject_reason: This requirement is no longer valid as only specific parts of the DLT protocol relevant to AUTOSAR Adaptive are implemented

   ara::log shall implement the DLT protocol as defined by the AUTOSAR_PRS_LogAndTraceProtocol specification.


.. sw_req:: ara::log shall use ara::com events to pass the log messages to the DLT
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_192176
   :dng_id: 192176
   :status: obsolete
   :reject_reason: This requirement is no longer valid due to the design-decision :need:`DD_LOG_IPC_FIFO`

   ara::log shall use ara::com events to transmit the log messages to DLT-Daemon.


.. sw_req:: ara::log shall be available on all operating systems that are supported by VRTE (eg. Linux, QNX)
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181242
   :dng_id: 181242
   :status: obsolete
   :reject_reason: This is a product/system level requirement that is implicitly satisfied by the xAAP platform

   ara::log shall be available on all operating systems that are supported by VRTE (eg. Linux, QNX).


.. sw_req:: Multiple instances of ara::log backend instances (DLT-Daemon), each on a different AUTOSAR machines, shall be able to communicate on the same network to the DLT-Viewer without interfering with each other
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181243
   :dng_id: 181243
   :status: rejected
   :reject_reason: This requirement cannot be realised since a multi-domain setup requires 1 DLT-Daemon to act as a gateway receiving logs from all other passive DLT-Daemon instances and forwarding them to DLT-Viewer

   Multiple instances of ara::log backend instances (DLT-Daemon), each on a different AUTOSAR machines, shall be able to communicate on the same network to the DLT-Viewer without interfering with each other.


.. sw_req:: No heap memory allocations after platform initialization phase
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_183621
   :dng_id: 183621
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_MSG_HANDLER, SC_LOG_MSG_PARSER, PUB_ARA_LOG_LOGGER, PUB_ARA_LOG_LOGGING, PUB_ARA_LOG_LOGSTREAM

   The logging library shall not dynamically allocate heap memory after AUTOSAR Adaptive platform/application initialization phase.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_183621
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_183621

      Using a combination of binary tests & memory profiling tools, validate that no heap memory allocations occur from
      within the ara-log library after the Initialization API call returns and the user application enters runtime phase.


.. sw_req:: ara::log shall be able to log over network using the DLT protocol
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181109
   :dng_id: 181109
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_DLT_MGR, PUB_ARA_LOG_LOGSTREAM, CFG_LOG_PROCESS, CFG_LOG_DAEMON

   ara::log shall be able to log over a network communication interface using the DLT protocol.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181109
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181109

      Log messages can be viewed by a DLT Client application connected to the network interface if a user/test application
      is configured to log over the network with a Remote DltLogSink.


.. sw_req:: ara::log shall be able to log into a file
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181108
   :dng_id: 181108
   :status: rejected
   :reject_reason: To satisfy Freedom-From-Interference (FFI) safety requirements by the ara-log libraries, file-logging is performed via the DLT-Daemon backend process

   ara::log shall be able to log into a file.


.. sw_req:: The logfile size shall be limited to a configurable value
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181110
   :dng_id: 181110
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CONFIG, DD_CONFIGURATION_MODULE, CFG_LOG_PROCESS

   It shall be possible for users of the LOG service to configure the logfile size and limit it beyond a desired value.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181110
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181110

      With a binary test, verify that the logfile size is configurable and that the size of the logfile does not grow
      or exceed the configured value, especially in cases of excessive logging frequency.


.. sw_req:: For ara::log freedom from interference shall be guaranteed within user process context
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181157
   :dng_id: 181157
   :status: rejected
   :reject_reason: The Freedom-From-Interference (FFI) requirement is part of the Functional Safety requirements defined in the overall platform Safety Manual, and is to be traced down to Software level

   For ara::log freedom from interference shall be guaranteed within user process context. The libraries that are linked
   into the applications that wish to use the LOG service have to be developed according to ISO26262 development process.
   (DLT-Daemon is a standalone process and not affected)


.. sw_req:: During runtime ara::log shall periodically collect log messages from applications (eg. Hypervisor, OS) that do not include the ara::log library
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181188
   :dng_id: 181188
   :status: rejected
   :reject_reason: This requirement cannot be practically realized since ara::log is a middleware library whose services will not be available during system startup phase.

   During runtime ara::log shall periodically collect log messages from applications (eg. Hypervisor, OS) that do not include the ara::log library because they are started long before the system and log-daemon are started.


.. sw_req:: ara::log ELF binaries shall contain a .VersionInfo section with their semantic-version number
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_183944
   :dng_id: 183944
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE

   The ara::log libraries shall contain a ``.VersionInfo`` section inside its ELF binary that holds their semantic-version number.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_183944
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_183944

      Verify with a test that the ``.VersionInfo`` section of the LOG libraries contain their semantic-version number.


.. sw_req:: ara::log shall provide an interface that accepts a custom timestamp as an argument, and be used as the timestamp parameter by the DLT library when framing the corresponding log message
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_219781
   :dng_id: 219781
   :status: rejected
   :reject_reason: This requirement was valid when the old ara-log library was a thin wrapper around the DLT library, but is now explicitly specified by :need:`SWS_LOG_00083`

   ara::log shall provide an interface that accepts a custom timestamp as an argument, and be used as the timestamp parameter
   by the DLT library when framing the corresponding log message.


.. sw_req:: The custom timestamp supplied to the ara::log interface shall be the uptime from the start of the boot process, in accordance with the Log&Trace specification and have a resolution of 0.1 milliseconds.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_219889
   :dng_id: 219889
   :status: rejected
   :reject_reason: This requirement was valid when the old ara-log library was a thin wrapper around the DLT library, but is now explicitly specified by :need:`SWS_LOG_00083`

   The custom timestamp supplied to the ara::log interface shall be the uptime from the start of the boot process, in accordance with the Log&Trace specification and have a resolution of 0.1 milliseconds.


.. sw_req:: ara::log shall use a safe IPC mechanism, to communicate with the DLT backend
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_DLT_MGR, DD_LOG_SAFETY, DD_LOG_IPC_FIFO

   The ara-log libraries shall use a safe IPC mechanism in order to communicate with the DLT-Daemon process (bidirectional),
   in order to offer its services within the context of safety-relevant applications.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10005
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10005

      Covered by Design Review (:need:`DD_LOG_SAFETY`) and verified with binary tests that a safe IPC mechanism allowed
      by the underlying OS and C/C++ library implementations is used by the ara-log libraries.


.. sw_req:: ara::log shall support independent configuration of loglevels for different output destinations
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CONFIG, CFG_LOG_PROCESS, CFG_LOG_DAEMON

   ara::log shall support the independent loglevel configuration for each output DltLogSink, ensuring that the Console and
   File sinks' loglevels are not overwritten by the Remote sink loglevel after context registration.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10006
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10006

      Verify that the loglevel for each DltLogSink can be configured separately and that the Console & File DltLogSink loglevels
      remain unaffected after connection is established with DLT Daemon for registration using the Remote loglevel.


.. sw_req:: ara::log shall use the system uptime as the source of timestamp values
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10015
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_MSG_HANDLER, DD_LOG_TIMESTAMP_OVERFLOW

   ara::log shall use the system uptime i.e time elapsed since the system started as the source of timestamp values for
   log messages, with a resolution of 0.1 milliseconds for compatibility with the COVESA DLT implementation.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10015
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10015

      Verify that the system uptime is used as the source of timestamp values for log messages, with a resolution of 0.1
      milliseconds.


.. sw_req:: ara::log shall reset the timestamp value when it overflows
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_MSG_HANDLER, DD_LOG_TIMESTAMP_OVERFLOW

   ara::log shall reset the timestamp value when it overflows a 32-bit unsigned integer range as implemented by the ara-log
   library, for compatibility with the COVESA DLT implementation.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10016
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10016

      Verify that when the timestamp exceeds the maximum value of a 32-bit unsigned integer, the timestamp value is reset
      and starts over again from zero.


API Specification
=================

Console Sync
------------

.. sw_req:: ara::log shall provide an API to support synchronous dispatch of log messages
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, DD_LOG_CONSOLE_SYNC, PUB_ARA_LOG_SYNC

   The ara::log libraries shall offer an API :cpp:func:`ara::log::Sync` that flushes all available log messages in the internal
   ringbuffer immediately. It shall only return once all buffered messages were forwarded to the standard output stream i.e it
   is a blocking call.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10001
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10001

      Implement a binary test that streams a console log message and calls ``Sync()``, while writing a special character to ``stdout``
      using a non buffering mechanism (such as write). Verify that the log message is streamed out before the special character.


.. sw_req:: The Sync() API shall only take effect for the Console DltLogSink
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, DD_LOG_CONSOLE_SYNC, PUB_ARA_LOG_SYNC

   The :cpp:func:`ara::log::Sync` API shall only take effect if a Console DltLogSink is configured for the Logger context object.
   For the Remote and File DltLogSinks, the Sync() API shall be ignored by the ara::log libraries.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10002
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10002

      Verify with a binary test that the ``ara::log::Sync()`` call will:

      - Not block for Remote/File only configured DltLogSinks
      - Be executed in less than a specified minimum timeout value


Retrieve Logger Context ID
--------------------------

.. sw_req:: ara::log shall support the retrieval of Logger instance/DLT-Context ID at runtime
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10012
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGGER

   The ara-log library shall offer an API that offers the Context ID parameter that is associated with its respective
   Logger instance provided via the ``ara::log::CreateLogger()`` API.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10012
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10012

      Verify with a test the following behavior:

      - Create a test Logger object using the ``CreateLogger()`` API by passing the required parameters
      - Call ``GetId()`` on the test Logger instance and compare the returned Context-ID with the provided test Context-ID
      - The comparison must return TRUE, validating that the user-supplied paramter was used to create the Logger object


Built-in operators for extra types
----------------------------------

.. sw_req:: It shall be possible for users to log data of type ara::core::String via the LOG APIs
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Kind:**             | function                                                                                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Symbol:**           | operator<<(core::String value)                                                                                                                                      |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Scope:**            | class ara::log::LogStream                                                                                                                                           |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Syntax:**           | ``LogStream& operator<< (core::String value) noexcept;``                                                                                                            |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+----------------------------------------------------+
   | **Parameters (in):**  | ``value``                                                                                                      |Value to be appended to the internal message buffer.|
   +-----------------------+----------------------------------------------------------------------------------------------------------------+----------------------------------------------------+
   | **Return value:**     | LogStream &                                                                                                    | \*this                                             |
   +-----------------------+----------------------------------------------------------------------------------------------------------------+----------------------------------------------------+
   | **Exception Safety:** | noexcept                                                                                                                                                            |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Header file:**      | #include "ara/log/log_stream.h"                                                                                                                                     |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Description:**      | Writes payload data of type ``ara::core::String`` into a log message.                                                                                               |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10003
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10003

      A test that writes data of type ``ara::core::String`` to the overloaded LogStream ``operator<<`` is implemented
      and the correct console print of the string payload is validated.


.. sw_req:: ara::log shall be capable of handling empty instances of ara::core::Span<Byte>
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_00128
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_ARA_LOG_LOGSTREAM

   As an extension of :need:`SWS_LOG_00128`, the ara::log library shall print an empty string when passed an empty instance
   of type ``core::Span<const core::Byte>``.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_00128
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_00128

      A test that writes an empty ``core::Span<core::Byte>`` instance to the overloaded LogStream ``operator<<``  is
      implemented and the correct console output of an empty string being printed is validated.


Configuration Specification
===========================

Library RingBuffer Size
-----------------------

.. sw_req:: It shall be possible for users to configure the ara::log library ringbuffer size
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, SC_LOG_CONFIG, CFG_LOG_PROCESS

   The size of the internal ringbuffer inside the ara::log library shall be configurable by users of the LOG service.
   It shall have a pre-determined default value if left unspecified, else read in from the user arxml configuration.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10004
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10004

      Verify with a test application the following behavior when configuring the ringbuffer size:

      - Call ``CreateLogger()`` and generate log messages before ``ara::core::Initialize()``
      - After ``ara::core::Initialize()`` is called, logged messages are printed based on configured size in
        *libQueueSize* arxml parameter
      - If the size is configured to a smaller value than the default (**50,000 bytes**), a warning message should be
        printed to notify some messages could be dropped and lesser amount of log messages are dequeued
      - If the size is configured to larger than default, all the messages enqueued in ring buffer are printed


.. sw_req:: The Ring buffer used to store messages in case of non-availability of the logging framework shall be configured with the following values
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_178806
   :dng_id: 178806
   :status: obsolete
   :reject_reason: The requirement was valid when ara-log was a thin wrapper around the DLT library, since these configuration parameters/values were relevant for the DLT library only

   The ring buffer used to store messages in case of non-availability of the logging framework shall be configured with the following values:
   - Start size (Minimum size)   30KB
   - Maximum size                50KB
   - Step size (increment)       5KB


Disable Logging
---------------

.. sw_req:: It shall be possible for users to completely disable the generation of log messages
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10011
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CONFIG, SC_LOG_MSG_HANDLER, CFG_LOG_PROCESS

   Users of the LOG service should be able to completely disable the generation of log messages from within their process
   context via a configuration parameter. It shall have a pre-determined default value if left unspecified, else read in
   from the user arxml configuration.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10011
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10011

      Since this requirement involves the interaction between :need:`SC_LOG_CONFIG` to read this configuration parameter
      in and :need:`SC_LOG_MSG_PARSER` to filter the log based on the configuration, we verify this requirement and the
      following points with a Component-Test:

      - Create a LOG application configuration by setting the ``DisableLogging`` arxml parameter to ``True``
      - Invoke ``ara::core::Initialize()`` to trigger reading of the configuration via :need:`SC_LOG_CONFIG`
      - Invoke ``CreateLogger()`` and trace out a few log messages with any loglevel
      - Verify that the messages are not output to any of the configured destinations, since :need:`SC_LOG_MSG_PARSER`
        should ignore the log statements as ``DisableLogging = True``
      - Repeat the same test-case with ``DisableLogging = False`` to verify that the same log messages are then received


Default configuration values
----------------------------

.. sw_req:: The ara::log library shall define default configuration-values for all its parameters when left unspecified
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_00004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CONFIG, DD_LOG_CFG_DEFAULT, CFG_LOG_PROCESS, CFG_LOG_DAEMON, CFG_LOG_MACHINE

   If the LOG configuration parameters are not specified by users or cannot be read in at runtime, then the ara::log libraries
   shall have default values specified that shall instead be used - while printing a warning message to users about their usage.
   This approach is taken as an alternative to :need:`SWS_LOG_00004`.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_00004
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_00004

      A binary test that successfully verifies the default configuration of all the Log&Trace parameters as specified in
      the design-decision :need:`DD_LOG_CFG_DEFAULT`.


**********************
DLT OS Adaptor modules
**********************

QNX OS
======

.. sw_req:: Log & Trace shall support the forwarding of QNX system log messages to DLT
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222467
   :dng_id: 222467
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-QNXSYSTEM, SC_LOG-DLT-LIB, CFG_DLT_QNX_SYS

   Log & Trace shall provide a module (``dlt-qnx-system``) which is capable of forwarding the system logs present in QNX
   slog2 buffers to DLT-Daemon.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222467
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222467

      For the QNX variant, upon the xAAP middleware startup, the slogger2 system messages should be visible in any
      DLT Client application (Eg- DLT Viewer)


.. sw_req:: The dlt-qnx-system component shall, on startup, first trace out all messages already present in the system log buffers
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181187
   :dng_id: 181187
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CONFIG, DD_LOG_CFG_DEFAULT, CFG_DLT_QNX_SYS

   When the dlt-qnx-system component is started, it shall first transfer all messages that are already present in the slog2
   system buffers to DLT-Daemon, before supporting live-logging.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181187
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181187

      After starting the system, the QNX Hypervisor and bootlogs appear first in the configured log output-sink/destination
      (eg. file or DLT-Viewer in case of network)


.. sw_req:: The dlt-qnx-system module shall support configuring the DLT Application & Context IDs for system services
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222468
   :dng_id: 222468
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-QNXSYSTEM, CFG_DLT_QNX_SYS

   The dlt-qnx-system module shall support the configuration of DLT Application ID and Context IDs for various system services
   and applications logging to slog2, via a configuration mapping file.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222468
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222468

      Verify with a binary test that the configured Application/Context ID in the mapping file is available and the same
      values shown in the log messages captured by a DLT Client application.


.. sw_req:: The dlt-qnx-system component shall support that a configuration item (application/context ID) can be defined in the configuration file that is used in the mapping to DLT log messages if no specific configuration for a particular logging entity in the system
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222469
   :dng_id: 222469
   :status: rejected
   :reject_reason: The requirement is not clear in its intent and not concise/atomic in its content. It lacks a precise scope for implementation

   The dlt-qnx-system component shall support that a configuration item (application/context ID) can be defined in the configuration file that is used in the mapping to DLT log messages if no specific configuration for a particular logging entity in the system log is defined.


.. sw_req:: The dlt-qnx-system module shall have its configuration files stored in a default directory path
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222470
   :dng_id: 222470
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-QNXSYSTEM, CFG_DLT_QNX_SYS

   The dlt-qnx-system module shall have its configuration files stored in the default path defined centrally for DLT.
   They must be auto-referenced at start-up by the module, to parse and load the configuration.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222470
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222470

      Verify that the configuration files for dlt-qnx-system module are present at the default specified directory path
      for DLT and are read during startup by the module to load its configuration.


.. sw_req:: QNX system logs shall not be duplicated via the dlt-qnx-system module
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222471
   :dng_id: 222471
   :status: rejected
   :reject_reason: This is a product/system level requirement relevant for the system integrator, and cannot be satisfied on Software level by Log&Trace

   To prevent the duplication of DLT logs via the dlt-qnx-system module, the slog2 buffer shall not be linked to ``stdout``
   or ``stderr`` in the startup script.


.. sw_req:: The dlt-qnx-system module shall adhere to the startup buffer sizes mandated for the whole xAAP platform
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222472
   :dng_id: 222472
   :status: rejected
   :reject_reason: There is no specific requirement or limitation on the startup buffer sizes for the xAAP platform

   Since dlt-qnx-system uses APIs defined in the DLT library and links to it dynamically, it shall adhere to the same limitations
   on the startup buffer sizes as mandated for all other platform processes using logging.


.. sw_req:: The QNX-OS DLT Adapter shall support runtime configuration changes
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10013
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The ``dlt-qnx-system`` module shall be capable of supporting the following changes to its runtime configuration via the
   reverse channel communication i.e injection messages from a DLT-Client:

   - Modify the default loglevel to filter out log messages
   - Enable/Disable the forwarding of QNX system logs to DLT-Daemon

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10013
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10013

      Verify with a binary test that it is possible to inject DLT commands from a DLT-Client application to change the default
      loglevel and enable/disable the forwarding of QNX slog2 messages to DLT-Daemon.


Linux OS
========

.. sw_req:: Log & Trace shall support the forwarding of Linux system log messages to DLT
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10007
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-SYSTEM, SC_LOG-DLT-LIB, CFG_DLT_SYS

   Log & Trace shall provide a module (``dlt-system``) which is capable of forwarding the system logs present in Linux
   system and journal buffers to DLT-Daemon.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10007
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10007

      For the Linux variant, upon the xAAP middleware startup, the system and journal log messages should be visible in
      any connected DLT Client application (Eg- DLT Viewer)


.. sw_req:: The dlt-system component shall, on startup, first trace out all messages already present in the system log buffers
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181189
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CONFIG, DD_LOG_CFG_DEFAULT, CFG_DLT_SYS

   When the dlt-system component is started, it shall first transfer all messages that are already present in the ``Journal``
   to DLT-Daemon, before supporting live-logging.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181189
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181189

      After starting the system, the Linux bootlogs appears first in the configured log output-sink/destination
      (eg. file or DLT-Viewer in case of network)


.. sw_req:: The dlt-system module shall support configuring the DLT Application & Context ID for Journal logs
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10008
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-SYSTEM, CFG_DLT_SYS

   The ``dlt-system`` module shall, via a configuration file, support the configuration of DLT Application ID and Context
   ID for system logs in the Linux Journal file.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10008
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10008

      Verify with a binary test that the configured Application/Context ID in the ``dlt-system`` configuration file is used
      at startup and the same values shown in the log messages captured by a DLT Client application.


.. sw_req:: The dlt-system component shall read in parameters defined in the default configuration file that is used in the mapping to DLT protocol, if no specific configuration for a particular logging entity in the system log is defined
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10009
   :status: rejected
   :reject_reason: The requirement is not clear in its intent and not concise/atomic in its content. It lacks a precise scope for implementation

   The dlt-system component shall read in parameters defined in the default configuration file that is used in the mapping to DLT protocol, if no specific configuration for a particular logging entity in the system log is defined.


.. sw_req:: The dlt-system module shall have its configuration files stored in a default directory path
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10010
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-SYSTEM, CFG_DLT_SYS

   The dlt-system module shall have its configuration files stored in the default path defined centrally for DLT.
   They must be auto-referenced at start-up by the module, to parse and load the configuration.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10010
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10010

      Verify that the configuration files for dlt-system module are present at the default specified directory path
      for DLT and are read during startup by the module to load its configuration.


.. sw_req:: The Linux-OS DLT Adapter shall support runtime configuration changes
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10014
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG-DLT-SYSTEM, CFG_DLT_SYS

   The ``dlt-system`` module shall be capable of modifying the default loglevel to filter out log messages via the
   reverse channel communication i.e injection messages from a DLT-Client.

   .. verify:: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10014
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10014

      Verify with a binary test that it is possible to inject DLT commands from a DLT-Client application to change the default
      loglevel of ``dlt-system`` module, allowing the filtering of journal-log messages before being forwarded to DLT-Daemon.
