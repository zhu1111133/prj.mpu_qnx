Introduction and functional overview
====================================

.. sw_req:: ara::log shall fully implement the DLT protocol as specified by AUTOSAR_PRS_LogAndTraceProtocol.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_178448
   :dng_id: 178448
   :status: obsolete
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: obsolete

   ara::log shall fully implement the DLT protocol as specified by AUTOSAR_PRS_LogAndTraceProtocol.

   .. verify:: Design inspection & Review
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_178448

      Design inspection & Review


.. sw_req:: ara::log shall use ara::com events to pass the log messages to the DLT
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_192176
   :dng_id: 192176
   :status: obsolete
   :safety_level: QM
   :securityrelevant: False
   :reject_reason: Not required, open source compatible safe IPC will be used instead of ara::com

   ara::log shall use ara::com events to pass the log messages to the DLT

   .. verify:: Log Messages can be traced in ara:com
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_192176

      Log Messages can be traced in ara:com


.. sw_req:: ara::log shall be available on all operating systems that are supported by VRTE (eg. Linux, QNX).
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181242
   :dng_id: 181242
   :status: obsolete
   :safety_level: QM
   :securityrelevant: False
   :tags: This is a requirement for entire VRTE
   :reject_reason: This extension requirement is no longer relevant

   ara::log shall be available on all operating systems that are supported by VRTE (eg. Linux, QNX).

   .. verify:: Binaries and libraries for ara::log are available for all OS variants supported by VRTE.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181242

      Binaries and libraries for ara::log are available for all OS variants supported by VRTE.


.. sw_req:: Multiple instances of ara::log backend instances (DLT-Daemon), each on a different AUTOSAR machines, shall be able to communicate on the same network to the DLT-Viewer without interfering with each other.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181243
   :dng_id: 181243
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Multiple instances of ara::log backend instances (DLT-Daemon), each on a different AUTOSAR machines, shall be able to communicate on the same network to the DLT-Viewer without interfering with each other.

   .. verify:: Run multiple PDs with applications that log via ara::log.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181243

      Run multiple PDs with applications that log via ara::log.
      DLT-Viewer shall show all logs from all PDs without any problems (like scrambled logs, cut logs, lost logs, ...).

.. note:: Backend implementation is a design/architecture decision


.. sw_req:: The logging library shall not dynamically allocate memory after adaptive platform initialization.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_183621
   :dng_id: 183621
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The logging library shall not dynamically allocate memory after adaptive platform initialization.

   .. verify:: Covered by code review, verify that no dynamic memory allocation calls occur outside the library Initialization API, and validate with a memory profiler
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_183621

      Covered by code review, verify that no dynamic memory allocation calls occur outside the library Initialization API, and validate with a memory profiler


.. sw_req:: ara::log shall be able to log into a file.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181108
   :dng_id: 181108
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   ara::log shall be able to log into a file.

   .. verify:: Log Messages can be retrieved and read from a file when the adaptive application is configured to forward logging information to a file
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181108

      Log Messages can be retrieved and read from a file when the adaptive application is configured to forward logging information to a file


.. sw_req:: ara::log shall be able to log over network using the DLT protocol.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181109
   :dng_id: 181109
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   ara::log shall be able to log over network using the DLT protocol.

   .. verify:: Log messages can be viewed by a DLT Viewer over network if the application is configured to log over network.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181109

      Log messages can be viewed by a DLT Viewer over network if the application is configured to log over network.


.. sw_req:: The logfile size shall be limited to a configurable value.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181110
   :dng_id: 181110
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The logfile size shall be limited to a configurable value.

   .. verify:: The size of the logfile does not exceed the configured value even in case of excessive logging
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181110

      The size of the logfile does not exceed the configured value even in case of excessive logging


.. sw_req:: For ara::log freedom from interference shall be guaranteed within user process context.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181157
   :dng_id: 181157
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False

   For ara::log freedom from interference shall be guaranteed within user process context.
   Info:
   The libraries that are linked into the applications that want to log have to be developed according to ISO26262 development process. (DLT-Daemon is currently not affected)

   .. verify:: Process conformance check.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181157

      Process conformance check.


.. sw_req:: When the dlt-qnx-system component is started it shall first transfer all messages that are already present in the system log buffer to DLT.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181187
   :dng_id: 181187
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   When the dlt-qnx-system component is started it shall first transfer all messages that are already present in the system log buffer to DLT.

   .. verify:: After starting the system the log messages from Hypervisor and boot appear in the selected log-output (eg. file or DLT-Viewer in case of network).
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181187

      After starting the system the log messages from Hypervisor and boot appear in the selected log-output (eg. file or DLT-Viewer in case of network).


.. sw_req:: During runtime ara::log shall periodically collect log messages from applications (eg. Hypervisor, OS) that do not include the ara::log library.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_181188
   :dng_id: 181188
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   During runtime ara::log shall periodically collect log messages from applications (eg. Hypervisor, OS) that do not include the ara::log library because they are started long before the system and log-daemon are started.

   .. verify:: Messages being logged by Hypervisor and OS appear after a short period of time in the selected log-output (eg. file or DLT-Viewer in case of network).
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_181188

      Messages being logged by Hypervisor and OS appear after a short period of time in the selected log-output (eg. file or DLT-Viewer in case of network).


.. sw_req:: ara::log shall contain a .VersionInfo-section that contains the version-number of the library.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_183944
   :dng_id: 183944
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   ara::log shall contain a .VersionInfo-section that contains the version-number of the library.
   (Can be used to check against architecture)

   .. verify:: When dumping the .VersionInfo-Section the version-number of the library shall be displayed
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_183944

      When dumping the .VersionInfo-Section the version-number of the library shall be displayed


.. sw_req:: ara::log shall provide an interface that accepts a custom timestamp as an argument, and be used as the timestamp parameter by the DLT library when framing the corresponding log message.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_219781
   :dng_id: 219781
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   ara::log shall provide an interface that accepts a custom timestamp as an argument, and be used as the timestamp parameter by the DLT library when framing the corresponding log message.

   .. verify:: The log message viewed in DLT Viewer should display the custom timestamp, provided as an argument to the interface.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_219781

      The log message viewed in DLT Viewer should display the custom timestamp, provided as an argument to the interface.


.. sw_req:: The custom timestamp supplied to the ara::log interface shall be the uptime from the start of the boot process, in accordance with the Log&Trace specification and have a resolution of 0.1 milliseconds.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_219889
   :dng_id: 219889
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The custom timestamp supplied to the ara::log interface shall be the uptime from the start of the boot process, in accordance with the Log&Trace specification and have a resolution of 0.1 milliseconds.

   .. verify:: The log message viewed in DLT Viewer should display the custom timestamp as uptime/elapsed-time.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_219889

      The log message viewed in DLT Viewer should display the custom timestamp as uptime/elapsed-time.


.. sw_req:: Log & Trace shall provide a module (dlt_qnx_system) which is capable of forwarding the system logs present in QNX slogger2 buffers into DLT.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222467
   :dng_id: 222467
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Log & Trace shall provide a module (dlt_qnx_system) which is capable of forwarding the system logs present in QNX slogger2 buffers into DLT.

   .. verify:: The slogger2 messages should be visible in any DLT Client application on the Host PC (Eg- DLT Viewer)
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222467

      The slogger2 messages should be visible in any DLT Client application on the Host PC (Eg- DLT Viewer)


.. sw_req:: The dlt_qnx_system module shall support the configuration of log Application ID and Context IDs for various applications logging to slog2, via a json mapping configuration file.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222468
   :dng_id: 222468
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The dlt_qnx_system module shall support the configuration of log Application ID and Context IDs for various applications logging to slog2, via a json mapping configuration file.

   .. verify:: A mapping file is available and it can be shown that the configuration content is visible in DLT output.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222468

      A mapping file is available and it can be shown that the configuration content is visible in DLT output.


.. sw_req:: The dlt-qnx-system component shall support that a configuration item (application/context ID) can be defined in the configuration file that is used in the mapping to DLT log messages if no specific configuration for a particular logging entity in the syste
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222469
   :dng_id: 222469
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The dlt-qnx-system component shall support that a configuration item (application/context ID) can be defined in the configuration file that is used in the mapping to DLT log messages if no specific configuration for a particular logging entity in the system log is defined.

   .. verify:: The default configuration is used.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222469

      The default configuration is used.


.. sw_req:: The dlt_qnx_system module shall have its configuration files stored in the default path defined for DLT i.e "/opt/vrte/dev-aap-dlt/etc". They must be auto-referenced at start-up by the module.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222470
   :dng_id: 222470
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The dlt_qnx_system module shall have its configuration files stored in the default path defined for DLT i.e "/opt/vrte/dev-aap-dlt/etc". They must be auto-referenced at start-up by the module.

   .. verify:: The file is available in the SWE package output in the respective place so that integration tasks will place them in the right place in the system image.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222470

      The file is available in the SWE package output in the respective place so that integration tasks will place them in the right place in the system image.


.. sw_req:: To prevent the duplication of DLT logs via the dlt_qnx_system module, the slog2 buffer shall not be linked to stdout or stderr in the startup script.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222471
   :dng_id: 222471
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   To prevent the duplication of DLT logs via the dlt_qnx_system module, the slog2 buffer shall not be linked to stdout or stderr in the startup script.

   .. verify:: check that in startup script that no slog2 redirection is configured.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222471

      check that in startup script that no slog2 redirection is configured.


.. sw_req:: Since the dlt_qnx_system uses APIs defined in the DLT shared library and links to it dynamically, the same limitations on the startup buffer sizes as mandated for all other platform processes using logging shall be applicable here .
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_222472
   :dng_id: 222472
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Since the dlt_qnx_system uses APIs defined in the DLT shared library and links to it dynamically, the same limitations on the startup buffer sizes as mandated for all other platform processes using logging shall be applicable here .

   .. verify:: Startup buffer configuration is available and enforced.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_222472

      Startup buffer configuration is available and enforced.

.. sw_req:: The logging library shall use a safe IPC mechanism, to communicate with the backend.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, DD_LOG_IPC_FIFO

   The logging library shall use a safe IPC mechanism, to communicate with the backend.

   .. verify:: Covered by Design Review, verify that a safe IPC mechanism is used by the logging library.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10005

      Covered by Design Review, verify that a safe IPC mechanism is used by the logging library.

.. sw_req:: ara::log shall create a safe IPC application control to receive injection message from logging backend.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, DD_LOG_IPC_FIFO

   ara::log shall create a safe IPC application control to receive injection message from logging backend.

   .. verify:: Verify that a safe IPC application control is created by ara::log and able to receive injection messages.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10006

      Verify that a safe IPC application control is created by ara::log and able to receive injection messages.


.. sw_req:: Log & Trace shall provide a Linux OS-specific module (dlt-system) which is capable of forwarding the system logs from journal into DLT.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10007
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Log & Trace shall provide a Linux OS-specific module (dlt-system) which is capable of forwarding the system logs from journal into DLT.

   .. verify:: The journal messages should be visible in any DLT Client application on the Host PC (Eg- DLT Viewer)
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10007

      The journal messages should be visible in any DLT Client application on the Host PC (Eg- DLT Viewer)


.. sw_req:: The dlt-system module shall support the configuration of DLT-related Application ID and Context ID parameters for journal logs in a configuration file.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10008
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The dlt-system module shall support the configuration of DLT-related Application ID and Context ID parameters for journal logs in a configuration file.

   .. verify:: A configuration file is available and it can be shown that the configuration content is visible in DLT output.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10008

      A configuration file is available and it can be shown that the configuration content is visible in DLT output.


.. sw_req:: The dlt-system component shall read in parameters defined in the default configuration file that is used in the mapping to DLT protocol, if no specific configuration for a particular logging entity in the system log is defined.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10009
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The dlt-system component shall read in parameters defined in the default configuration file that is used in the mapping to DLT protocol, if no specific configuration for a particular logging entity in the system log is defined.

   .. verify:: The default configuration is used.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10009

      The default configuration is used.


.. sw_req:: The dlt-system module shall have its configuration files stored in the default path defined for DLT i.e "/opt/vrte/dev-aap-dlt/etc". They must be auto-referenced at start-up by the module.
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10010
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The dlt-system module shall have its configuration files stored in the default path defined for DLT i.e "/opt/vrte/dev-aap-dlt/etc". They must be auto-referenced at start-up by the module.

   .. verify:: The file is available in the SWE package output in the respective place so that integration tasks will place them in the right place in the system image.
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10010

      The file is available in the SWE package output in the respective place so that integration tasks will place them in the right place in the system image.


These buffer-size limitations are specified under Chapter/Heading 7 of this document.

Acronyms and Abbreviations
==========================

Related documentation
=====================

Constraints and assumptions
===========================

Dependencies to other Functional Clusters
=========================================

Requirements Tracing
====================

Functional specification
========================

.. sw_req:: The Ring buffer used to store messages in case of non-availability of the logging framework shall be configured with the following values:
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_178806
   :dng_id: 178806
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The ring buffer used to store messages in case of non-availability of the logging framework shall be configured with the following values:
   Start size (Minimum size)   30KB
   Maximum size                   50KB
   Step size (increment)           5KB

   .. verify:: Configure the values and evaluate the memory usage while logging - the sizes shall be as configured
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_178806

      Configure the values and evaluate the memory usage while logging - the sizes shall be as configured


Console Sync
------------

.. sw_req:: Sync console messages
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, DD_LOG_CONSOLE_SYNC, SB_LOG-FRAMEWORK-CORE, PUB_LOG_SYNC_INTERFACE

   The ``ara::log::Sync()`` function shall only return once all console messages currently
   buffered in the logging framework were forwarded to the operating system (e.g. stdout write).

   .. verify:: Sync and close
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10001

      Stream a console message, then call ``Sync()`` and write a special character to ``stdout`` using
      a non buffering mechanism (such as write). The log message should be streamed before a special character.

.. sw_req:: Ignore Sync for non console modes
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, DD_LOG_CONSOLE_SYNC, SB_LOG-FRAMEWORK-CORE, PUB_LOG_SYNC_INTERFACE

   ``ara::log::Sync()`` shall only block if a logger is configured with mode ``kConsole``.

   .. verify:: Sync without console
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10002

      The application shall ensure that `ara::log::Sync()` call will not block for network only configured applications.
      The `Sync()` function will be executed in less than specified minimum time.
      The `Sync()` function does not block until all log messages have been streamed to network.

Library Queue Size Configuration
--------------------------------

.. sw_req:: Library queue size shall be configurable from user
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_CORE, SB_LOG-FRAMEWORK-CORE

   Size of internal ring buffer in ara::log shall be configurable from other FC/AA which uses ara::log library.
   Its size is set from the central configuration management, which will be read during ``ara::core::Initialize()``.
   Default ring buffer size: 50,000 bytes

   .. verify:: Library queue size is resized after ``ara::core::Initialize()``
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10004

      Call CreateLogger() and log messages before ``ara::core::Initialize()``.
      After ``ara::core::Initialize()`` is called, logged messages are printed
      based on configured size in *libQueueSize* parameter.
      If the size is configured to smaller than default, warning message will be printed to
      notify some messages could be dropped and lesser amount of log messages are dequeued.
      If the size is configured to larger than default, all the messages enqueued in ring buffer
      are printed.


API specification
=================

Type definitions
----------------

Function definitions
--------------------

Class definitions
-----------------

Class LogStream
----------------

Built-in operators for extra types
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. sw_req:: LogStream Support for core::String
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_10003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_LOG_LOGGER_INTERFACE_R21-11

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
   | **Description:**      | Writes ara::core::String into message.                                                                                                                              |
   +-----------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. verify:: Check the log message payload data format upon printing
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_10003

      A test-case that passes a core::String type to the overloaded LogSteam << operator is implemented
      and the correct console print of the string payload is validated.

.. sw_req:: Extension of SWS_LOG_00128
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_00128
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11, PUB_LOG_LOGGER_INTERFACE_R21-11

   For an empty ``core::Span< const core::Byte >`` an empty string shall be printed.

   .. verify:: Check the log message payload data format upon printing
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_00128

      A test-case that passes an empty core::Span<core::Byte> to the overloaded LogSteam << operator is implemented
      and the correct console output of an empty string being printed is validated.

.. sw_req:: SWS_AUTOSAR_LOGANDTRACE_EXT_LOG_00004
   :id: SWS_AUTOSAR_LOGANDTRACE_EXT_LOG_00004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_LOG_ADAPTER_R21-11

   Logging framework shall be initialized if the execution manifest provides the following information for the `Logging framework`_ :

   - [-] An application ID (if missing, we use XXXA as default application ID)
   - [-] An application description (if missing, it can be filled with string with no characters or default values)
   - [-] The default `Log severity level`_ (default value: ``kWarn`` \ )
   - [-] The log mode (default value: ``kConsole`` \ )
   - [-] The directory path (only necessary if ``LogMode::kFile``  is given as log mode)

   (`RS_LT_00003`_, `RS_LT_00047`_, `RS_LT_00048`_)

   .. verify:: Successful start of any Application which uses ara::log applications
      :id: VC_SWS_AUTOSAR_LOGANDTRACE_EXT_LOG_00004

      Successful start of any Application which uses ara::log applications