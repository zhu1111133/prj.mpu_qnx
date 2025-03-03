#####################
Product Documentation
#####################

************
Introduction
************

The Logging Framework is a component of xAAP AUTOSAR Adaptive Stack and provides support for sending log message of individual applications to a logging client.
Messages can be distinguished by application and context, and are rated by severity.

AUTOSAR Adaptive Platform Release (R21-11) is targeted. For detailed information, please refer :ref:`SWS_LogAndTrace`

The figure below represents the high-level overview of the xAAP LOG service. The Logging Framework provides a library (ara::log) which might be used by Adaptive Applications
in order to log their messages. ara::log would take care of processing them and later on forward it to the DLT daemon. In case there are non-Adaptive applications,
they could log their messages using COVESA DLT library. Depending on the OS, there are also components (dlt-system or dlt-qnx-system) which collect system logs
and forward them to the DLT system. In order to apply the logging configuration, a flatcfg library will be provided which enables reading of the
configuration during runtime by ara::log and DLT daemon. To visualize log messages, there is a DLT viewer application that is capable to show received/stored
log messages.

.. note::
   dlt-system/dlt-qnx-system are OSS deliveries, the platform does not own these components & is not responsible for their maintenance.
   Please refer to the `DISCLAIMER`_ section below.

.. image:: images/dlt-system-overview.png
   :width: 1200

.. hint::
   Please refer to the dedicated chapters for further information on:

   1. :ref:`ISO26262/Safety-relevant considerations<iso26262_considerations>`

   2. :ref:`OS-Security topics<os-sec_considerations>`


.. _product_doc_disclaimer:

**********
DISCLAIMER
**********

.. important::
    Only the :need:`SB_LOG-DLT-DAEMON` binary is considered a part of the xAAP Log&Trace solution, and is subject to
    qualification testing together with :need:`SB_LOG-FRAMEWORK-CORE` & :need:`SB_LOG-FRAMEWORK-IF`.

    **PLEASE NOTE** that the :need:`SB_LOG-DLT-QNXSYSTEM` & :need:`SB_LOG-DLT-SYSTEM` binaries are directly compiled from the
    OSS `COVESA DLT-Daemon <https://github.com/COVESA/dlt-daemon>`_ sources, but are not qualified in any manner for use-cases
    rated QM or higher from the xAAP platform side.


***********
Interaction
***********

- The Logging Framework is composed of the ara-log interface-library, ara-log core-library and COVESA DLT backend.
- Depending on the AUTOSAR version, different named libraries may be used by the application.
- The ara-log interface-library requires the core-library, which contains the implementation of its interfaces/functionality.
- Messages that are designated for the console output (``DltLogSink`` = ``DLT_LOGSINK_CONSOLE``) are handled entirely
  within the ara-log core-library.
- For messages that shall be stored into a logfile on disk (``DltLogSink`` = ``DLT_LOGSINK_CONSOLE``) or sent out via the
  AUTOSAR standard DLT protocol (``DltLogSink`` = ``DLT_LOGSINK_REMOTE``), a forwarding mechanism is in place that sends
  the messages to the COVESA DLT-Daemon backend process.
- DLT-Daemon then handles the interaction with the filesystem or network-connected clients.
- Each individual log message has its own ``loglevel`` that indicates its severity. For each severity level, a separate
  API is available that can create a loglevel-specific Stream object for user-applications or Adaptive Platform Services.

.. uml:: images/diagrams/interaction.puml
   :caption: Figure: Log Framework Interaction


********
Features
********

.. important::
   
   - Users of the LOG service **MUST** call ``ara::core::Initialize()`` as the first API within their main() loop, which
     initializes the logging service and triggers the read of the LOG configuration from flatbuffers/flatcfg.

   - Users of the LOG service **MUST** call ``ara::core::Deinitialize()`` as the last API within their main() loop, which
     de-initializes the logging service and flushes any remaining log messages to the DLT-Daemon. Failure to do so will
     lead to **sporadic crashes/segmentation fault issues** (since the LOG library resources may have been cleaned up
     BUT a running thread might still be trying to log a message)


The following functionalities are available at present:

#. Logger objects - To register a DLT-Context with an ID with DLT-Daemon. Several contexts can be associated with one Application.

   * ``IsEnabled()`` - To check if the specified log level is enabled for a Context. For a logger with multiple log level and log mode,
     the lowest severity one will be used as default log level.

#. LogStream objects - To generate a log message with a specific log level, and pass the log message data to it

   * To set a defined log level for a context, and pass data using it without using Log write calls.
   * To create a temporary log object of a specified log level, and pass data to it (**Note**- this does not require a registered Context)
   * ``Flush()`` - After having passed the required data, a :cpp:func:`ara::log::LogStream::Flush` call is necessary to send out whatever
     data is in the buffer **immediately**. Otherwise, data cannot be forwarded, for example ``ara::core::Deinitialize()`` forbids afterward
     log API calls and data in the buffer will be dropped.

#. ``Sync()`` - Enables the flushing of all currently buffered console messages (requires a ``DltLogSink`` = ``DLT_LOGSINK_CONSOLE`` configured)

#. ``WithLocation(__FILE__, __LINE__)`` - Adds a formatted version of the user-provided SourceFile Name and SourceCode LineNumber information to the log message

.. hint::
   Please also refer to the Detailed Design / `API List`_ chapters for a more detailed overview on the available APIs &
   the :ref:`Example Use-Cases<example_uses>` chapter for detailed code-examples on how to use the LOG service.


.. _product_doc_cfg_int:

*****************************
Configuration and Integration
*****************************

.. note::

   Based on the relevance of elements to their contained file, such splitting is done to improve
   PRP LOG configuration:

   * DltContext, DltLogSink: ``SoftwareClusters_xxx.arxml``

   * DltLogSinkToPortPrototypeMapping, DltApplicationToProcessMapping: ``xxx_ExecutionManifest.arxml``

   * DltECU, DltApplication, LogAndTraceInstatiation: ``Machines_xxx.arxml``

Please use the AUTOSAR Authoring tools for configuring the Logging Framework. Please ensure to integrate also the dlt-daemon in case REMOTE or FILE is used as final sinks for the log messages.

**Note**: At present, flatcfg mechanism is used and the respective flatcfg bin files are required for the application to configure the LogTrace parameters.
There are at least 2 flatcfg binary files needed - one library use-case file for the application itself, and the other for DLT Daemon.

AR21-11 schema definition for LOG
---------------------------------

.. image:: images/R21-11_schema.png

Configurable LOG Parameters
---------------------------

The parameters configured in Adaptive Studio are as follows:

#. Application Id - String to identify log messages
#. Application Description
#. Context Id - Used to group functionally related messages. One context ID can be linked to multiple log sinks with different Default Log Threshold.
#. Context Description
#. Default Log Threshold - Initial log level for messages from a LogSink
#. Log Trace File Path - Destination file to which the logging information is passed
#. Non Verbose Mode - Defines whether non-Verbose DLT messages are enabled [At present, only verbose mode messages are supported]
#. Max File Size - Maximum size of a single log file in bytes
#. Max Log Files - Maximum number of log files, each of size Max File Size (defined above)
#. Overwrite Strategy - Offline Logstorage overwrite strategies [At present, only DISCARD_OLD, DISCARD_NEW strategies are supported]

   * DISCARD_OLD - Older messages are discarded and the new messages are retained
   * DISCARD_NEW - Newer messages are discarded and the old messages are retained

   .. note::

      By default, overwrite strategy is set to DISCARD_NEW. The idea behind this is console/network destinations are
      more popular for real-time usage by developers, while file logging is generally used for early logging
      use-cases - we want to retain the old logs in this case and discard new logs.

      The user can configure the overwrite strategy to DISCARD_OLD by using the SDG parameter `offlineLogstorageOverwriteStrategy`
      to retain the newest messages.

#. Sync Behaviour - Options to select disk storage behaviour for log file(s)

   * On message
   * On Daemon Exit
   * On File size
   * On Specific size

#. Specific Size - Determines after how many bytes, synchronization of logging information takes place. This is enabled when Sync Behaviour 'On Specific size' is selected.
#. Disable Logging - Stop sending log messages to client.
#. LibQueueSize - Internal ara-log library ring-buffer size

.. note::

   The AUTOSAR TPS Manifest presently supports only the SyncBehavior parameter from the underlying DLT Framework.
   However, the sync strategy from DLT is not yet supported - this defines the behavior of the Offline Logstorage
   DLT module, when the maximum file-size and number of files have BOTH been exhausted.

.. _product_doc_cfg_howto:

Below are the steps on how to create LOG config files for a Test Application:

Step 1: Launch VRTE Adaptive Studio and create a project from VRTE_AdaptiveApp_Example
--------------------------------------------------------------------------------------

Step 2: Create Machine Design
-----------------------------

.. image:: images/AdaptiveStudio_CreateMachineDesign_1.png
.. image:: images/AdaptiveStudio_CreateMachineDesign_2.png

Step 3: Create Machine
----------------------

.. image:: images/AdaptiveStudio_CreateMachine_1.png
.. image:: images/AdaptiveStudio_CreateMachine_2.png
.. image:: images/AdaptiveStudio_CreateMachine_3.png

Step 4: Create Executable and Process
-------------------------------------

.. image:: images/AdaptiveStudio_CreateExecutable_1.png
.. image:: images/AdaptiveStudio_CreateExecutable_2.png
.. image:: images/AdaptiveStudio_CreateProcess_1.png

Step 5: Process To Machine Mapping
----------------------------------

.. image:: images/AdaptiveStudio_CreateProcessToMachineMapping_1.png

Step 6: LogAndTraceInstantiation
--------------------------------

Add a child Log And TraceInstantiation as shown below,

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_1.png

.. note::

   Mandatory elements that needs to be added are Dlt Application To Process Mapping, DltContext, Dlt Ecu, Dlt Log Sink,
   Dlt Log Sink To Port Prototype Mapping

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_2.png
.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_3.png

Step 7: Add values to the properties of the LOG elements
--------------------------------------------------------

Dlt Ecu: Add a child Dlt Application

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_4.png

Add values to Dlt Application properties in Properties section

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_5.png
.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_6.png

Dlt Application To Process Mapping: Map Dlt Application To Process by setting the properties as shown below

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_7.png

DltContext:

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_8.png

Dlt Log Sink:

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_9.png

.. note::

   DLT_LOGSINK_DLT is not supported.

Dlt Log Sink To Port Prototype Mapping:

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_10.png

Map Log Sink

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_11.png
.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_12.png

Step 8: Add Dlt Ecu and Dlt Log Sink
------------------------------------

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_13.png
.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_14.png

Step 9: Create Software Cluster
-------------------------------

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_15.png
.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_16.png

Add all AR Elements created in under ContainedARElements, Process under ContainedProcess

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_17.png

Add LogAndTraceInstantiation under ModuleInstantiations

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_18.png

ARXML files are now available.

.. image:: images/AdaptiveStudio_LogAndTraceInstantiation_19.png

Step 10: Generate bin file from the ARXML files
-----------------------------------------------

.. literalinclude:: arxml/MachineDesigns_TestApplication_MD.arxml
   :language: xml
   :linenos:

.. literalinclude:: arxml/Machines_TestApplication_M.arxml
   :language: xml
   :linenos:

.. literalinclude:: arxml/SoftwareClusters_swcl.arxml
   :language: xml
   :linenos:

.. literalinclude:: arxml/TestApplication_Ex_ExecutionManifest.arxml
   :language: xml
   :linenos:

.. code-block:: bash
   :linenos:

   source activate.sh
   VRTE_FS="${VRTEB_FS_PROCESSOR_CLI_HOME}/vrte_fs"

   $VRTE_FS -v -b <path_to_root_arxml_folder> -fp "**.arxml" flatbuffers -o <output-directory>
   flatc -o <header_file> -b <dsl_file> <json_file>

.. note::

   According to the R21-11 TPS Manifest, EACH DLT Context/ara-log Logger object now needs to be configured in the
   central configuration (arxml) by using the DltContext element. Since there is a huge overhead in performing the
   migration from R20-11 to R21-11 configuration in LOG, we presently support 3 mechanisms for performing this -

   1. Best Solution - Every DLT Context/Logger object used in code via ``CreateLogger()`` API should have a corresponding
   arxml element configured. (Described in Steps 1 - 10 above)

   2. Intermediate Solution - Provide a default configuration (of associated DltLogSinks and related parameters) using
   1 dummy DLT-CONTEXT element with empty CONTEXT-ID attribute. This overrides the defaults for DltLogSinks that have
   not been configured, and the Context ID is then taken from the parameter passed via ``CreateLogger()`` API.
   (Please refer to Step 7 above, perform the "DltContext:" step ONLY once, and use the same DltContext element when
   linking against all DltApplication elements for all processes)

   3. Worst Solution - Use Logging service without providing any configuration at all (NO log_<process-name>_*_flatcfg.bin file must be present)
   This forces the ara-log library to use defaults which are autogenerated by flatcfg if the LOG parameters are not set via the Adaptive Studio Tool.
   (ONLY console logging would then be enabled)

   The Intermediate solution provides backward compatibility for customers who wish to use R21-11 LOG with R20-11 configuration
   i.e the DLT-CONTEXT elements are not modeled for the user process.
   However, we strongly recommend adding in configuration/arxml ALL the DLT Contexts/Logger objects used in code ("Best Solution" above).


Creating an SDG Parameter
-------------------------

Below are the steps on how to add a SDG parameter using Adaptive Studio,

Step 1: Launch VRTE Adaptive Studio and Open ARNext Editor
----------------------------------------------------------

Create a project and open ARNext Editor,

.. image:: images/AdaptiveStudio_OpenARNextEditor_1.png

Step 2: Create SDG Definition
-----------------------------

Create SDG Definition element as a child to Machine,

.. image:: images/AdaptiveStudio_CreateSdgDefination_1.png
.. image:: images/AdaptiveStudio_CreateSdgDefination_2.png

Step 3: Create SDG Class
------------------------

Create a SDG Class element as a child to SDG Definition,

.. image:: images/AdaptiveStudio_CreateSdgClass_1.png

`Extends Meta Class` should be set to a LOG element where the SDG parameter is expected to be created.
For example, if this value is set to DltLogSink, the SDG parameter will appear for each DltLogSink element
in Adaptive Studio.

.. image:: images/AdaptiveStudio_CreateSdgClass_2.png

Step 4: Create SDG Attribute
----------------------------

Create a SDG Attribute as a child element to SDG Class element, in this step we are selecting
`Sdg Primitve Attribute` to create a primitive type attribute. The user can select the attribute
depending on their requirement.

.. image:: images/AdaptiveStudio_CreateSdgAttribute_1.png

* Sdg Primitve Attribute: short name of SDG parameter
* Category: cateory/type of the sdg parameter, this can be INTEGER, STRING, ENUMERATOR etc
* Gid: name of SDG parameter
* Lower Multiplicity: Minimum number of arguments expected for the SDG parameter
* Upper Multiplicity: Maximum number of arguments expected for the SDG parameter
* Pattern: Expected values

.. image:: images/AdaptiveStudio_CreateSdgAttribute_2.png

Step 5: Set SDG Parameters
--------------------------

Once the SDG schema is added, SDG parameter input field will appear
in the element which is set with `Extends Meta Class` in Step 3.

.. image:: images/AdaptiveStudio_SetSdgParameter_1.png

SDG schema generated from the above steps,

.. literalinclude:: arxml/LOG_SDG_schema.arxml
   :language: xml
   :linenos:

* SDG editing is supported with Adaptive Studio version 5.0.0 and later.


*****************************
Configuration Values Priority
*****************************

Log Severity & Priority Level
-----------------------------

* Priority 0: disableLogging=true via arxml configuration (kOff)
* Priority 1: The optional log level parameter is explicitly specified in ``CreateLogger()`` call (optional)
* Priority 2: The log level specified in the process Execution Manifest (optional)
* Priority 3: kWarn (fallback)

**Explanation:** ``CreateLogger()`` call [Prio 1] overwrites the log level entry from arxml configuration [Prio 2], when specified.

.. image:: images/log-levels-overview.png

.. list-table:: Log Levels and their usage
   :widths: 10 50 50
   :header-rows: 1

   * - Log Levels
     - Description
     - Usage Scenarios
   * - kOff
     - No logging
     - When logs are needed to be completely turned off/disabled for an application
   * - kFatal
     - Unrecoverable error. Indicates imminent program crash, often the last message
     - Corrupted boot environment, critical software component exited unexpectedly etc.
   * - kError
     - Application stops functioning correctly, but might be a recoverable scenario
     - Required resource (file, IPC, memory etc.) is missing/inaccessible/broken, missing configuration leading to defaults being loaded etc.
   * - kWarn
     - Deviation from normal execution detected, if not handled - could lead to an Error or Fatal Error
     - Number of resources in a pool decrease below a threshold, unusual-but-expected timeouts, loss of connections with retry attempts etc.
   * - kInfo
     - Informational prints for major state changes, and important runtime events
     - Successful entry and exit from key program states/phases (startup/initialization/runtime etc.)
   * - kDebug
     - Detailed, diagnostically helpful information for programmers/testers. Must be disabled for production systems
     - Entry and exit points into functions, function parameters passed, return values etc.
   * - kVerbose
     - More fine-grained information than Debug level (highest grade of information). Must be disabled for production systems
     - Dump of buffers/arrays or memory segments, information about loops and iterations etc.

For an in depth log level usage guideline please refer to the *Proposal for usage of Log Levels* section in the
`Log and Trace Protocol Specification <https://www.autosar.org/fileadmin/standards/R21-11/FO/AUTOSAR_PRS_LogAndTraceProtocol.pdf>`_.

Context Description Priority
----------------------------

* Priority 0: Context description from arxml/flatcfg configuration.
* Priority 1: Context description from ``CreateLogger()`` call.

1. The context description configured in ARXML would have the highest priority.
2. If the context description is not configured in ARXML or if the configuration is not loaded successfully, the value is taken from `CreateLogger()` call.

DLT Daemon Configuration
------------------------

- The DLT Daemon loads the configuration from dlt.conf at startup.
- The parameters described below are the minimal settings required to run DLT Daemon on AUTOSAR Adaptive Platform.
- These parameters may need to be arranged by the customer depending on the partition configuration.

Mandatory configuration settings in ``dlt.conf`` file:

+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| Parameters                   | Value                                                | Description                                                              |
+==============================+======================================================+==========================================================================+
| MessageFilterConfigFile      | /opt/vrte/dev-aap-dlt/etc/dlt_message_filter.conf    | DLT daemon loads the file at startup                                     |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| ControlSocketPath            | /tmp/dlt-ctrl.sock                                   | Control Socket used in DLT daemon (DISABLED BY DEFAULT VIA BUILD SWITCH) |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| OfflineLogstorageMaxDevices  | 1                                                    | | OfflineLogstorage feature must be enabled for file logging of          |
|                              |                                                      | | Log and Trace Framework                                                |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| OfflineLogstorageDirPath     | /                                                    | | OfflineLogstorageDirPath is a root path of file logging path.          |
|                              |                                                      | | Actual file logging path is calculated with OfflineLogstorageDirPath   |
|                              |                                                      | | and "Trace File Path" by Adaptive Studio.                              |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+

Please refer to the `COVESA DLT-daemon documentation <https://github.com/COVESA/dlt-daemon/blob/master/doc/dlt.conf.5.md>`_ for more configuration details of the ``dlt.conf`` file.


*********************
Default Configuration
*********************

* When the configuration is empty or could not be loaded during `ara::core::Initialize()` or `ara::log::CreateLogger()`

   #. logging trace application id is set to :cpp:member:`bosch::vrte::log::kLogDefaultApplicationId`
   #. the application description is is set to :cpp:member:`bosch::vrte::log::kLogDefaultApplicationDescription`
   #. vrte_disableLogging is set to :cpp:member:`bosch::vrte::log::kLogDefaultDisableLogging`
   #. the logging level is set to :cpp:member:`bosch::vrte::log::kLogDefaultChannelLogLevel`
   #. the logging mode is set to :cpp:member:`bosch::vrte::log::kLogDefaultChannelLogMode`
   #. LibQueueSize is set to :cpp:member:`bosch::vrte::log::kLogDefaultLibQueueSize`

* If a logger is created and there is no `<DLT-CONTEXT>` element explicitly configured in ARXML
  (and `DLT-CONTEXT-REF` referenced in `<DLT-LOG-SINK-TO-PORT-PROTOTYPE-MAPPING>`), the configuration of
  `<DLT-LOG-SINK-TO-PORT-PROTOTYPE-MAPPING>` is saved with an empty context id `""`.


.. _product_doc_default_cfgval:

********************************
Default Configuration Parameters
********************************

.. list-table::
   :widths: 25 25 50
   :header-rows: 1

   * - Category
     - Parameter
     - Value
   * - Ring Buffer Size
     - kRingbufferDefaultSize
     - 50000 bytes
   * - Ring Buffer Size
     - kLogBufMaxMsgSize
     - 300 bytes
   * - Log Levels
     - console logging
     - ara::log::LogLevel::kWarn
   * - Log Levels
     - remote/file logging
     - ara::log::LogLevel::kOff
   * - LibQueueSize SDG
     - ara::log::kRingbufferDefaultSize
     - 50000 bytes
   * - Log Channels
     - session ID
     - 12345
   * - Log Channels
     - log level
     - ara::log::LogLevel::kWarn
   * - Log Channels
     - log mode
     - ara::log::LogMode::kConsole
   * - LogStorage Cache Size
     - log storage cache size
     - 30000 KB
   * - LogSink Category
     - LogSink category
     - DLT_LOGSINK_CONSOLE
   * - Disable Logging
     - disableLogging
     - false
   * - Log User FIFO Parameters
     - re-connection time for registering an application
     - 500 ms
   * - Log User FIFO Parameters
     - kLogReceiverThreadName
     - RbLogControl
   * - Log User FIFO Parameters
     - kLogUserControlPath
     - /: meaning same path with message path
   * - Log User FIFO Parameters
     - kLogUserFifoAgainWait
     - 100 ms
   * - Log User FIFO Parameters
     - kLogUserFifoLoopWait
     - 200 ms
   * - Application/Context Parameters
     - application ID
     - XXXA
   * - Application/Context Parameters
     - application description
     - "ERROR: Unconfigured application"
   * - Application/Context Parameters
     - context ID
     - XXXC
   * - Application/Context Parameters
     - context description
     - "ERROR: Unconfigured log channel"
   * - Application/Context Parameters
     - description Length Max size
     - 255 bytes
   * - Application/Context Parameters
     - maximum number of Context registrations
     - 20
   * - ECU ID
     - ECU ID in DLT message
     - ECU1
   * - DLTSink Daemon Parameters
     - logStorageMaxFileSizeB
     - 8192
   * - DLTSink Daemon Parameters
     - logStorageMaxNoFiles
     - 4
   * - DLTSink Daemon Parameters
     - logStorageSpecificSizeB
     - 512
   * - DLTSink Daemon Parameters
     - logStoragePath
     - ./
   * - DLTSink Daemon Parameters
     - logStorageOverwriteStrategy
     - DISCARD_NEW
   * - IPC Parameters
     - receiverThreadName
     - RbLogControl
   * - IPC Parameters
     - ipcPath
     - /tmp
   * - IPC Parameters
     - ipcUserDirPath
     - /
   * - IPC Parameters
     - fifoWaitMillisec
     - 100 ms
   * - IPC Parameters
     - fifoAgainWait
     - 100 ms
   * - Daemon FIFO Size
     - the daemon FIFO size
     - 65536 bytes
   * - DLT Internal Logging Parameters
     - internal console logging of dlt-daemon
     - stdout
   * - DLT Internal Logging Parameters
     - internal LoggingFilename
     - /tmp/dlt.log
   * - DLT Internal Logging Parameters
     - internal log level
     - LOG_INFO
   * - Daemon FIFO Group
     - daemon FIFO directory
     - /tmp
   * - Control Socket Path
     - the control socket path (if enable)
     - /tmp/dlt-ctrl.sock
   * - Offline Log Storage Options
     - directory path
     - off
   * - Offline Log Storage Options
     - delimiter
     - The character "_"
   * - Offline Log Storage Options
     - maximum counter
     - UINT_MAX
   * - Offline Log Storage Options
     - cache size
     - 30000 KB

.. important::
   If the RingBuffer size is not sufficient and it is observed that log messages are being dropped, please configure the
   ``libQueueSize`` SDG in the arxml configuration to an appropriate larger value than the default.


*******
Threads
*******

Thread Safety
=============

- Unless otherwise specified, the APIs of the ara-log libraries do **not** guarantee thread-safety.
- The AUTOSAR Adaptive standard for Log&Trace does not mandate thread-safety for the LOG service, as described in
  the :ref:`Requirements Specification<aralog_not_mtsafe>`.
- Users are responsible for either ensuring that the Logging APIs are called from a single thread, or using any suitable
  synchronization mechanisms to ensure MT-safe behaviour.

Thread Lifecycle within ara::log libraries
==========================================

.. list-table::
   :widths: auto
   :stub-columns: 1

   * - Name of the Thread created by the ara-log libraries
     - ``RbCosThread``
     - ``RbLogControl``
   * - Is it created conditionally? If yes, based on what?
     - Always created
     - When users of the LOG service communicate with DLT-Daemon i.e when they have a ``Remote`` or ``File`` DltLogSink configured
   * - When is it created?
     - During the call to ``ara::core::Initialize()``
     - During the call to ``ara::core::Initialize()``
   * - When is it started?
     - Before the call to ``ara::core::Initialize()`` returns
     - Before the call to ``ara::core::Initialize()`` returns
   * - When is it stopped?
     - Before the call to ``ara::core::Deinitialize()`` returns
     - Before the call to ``ara::core::Deinitialize()`` returns
   * - When is it deleted?
     - During static de-initialization phase after return of ``main()``
     - During static de-initialization phase after return of ``main()``


********
API List
********

Please refer to the :ref:`ara-log Detailed Design <aralog_detailed_design>` section for a comprehensive overview on all
the APIs offered by the LOG service to users.


*****************
Known Limitations
*****************

.. toctree::
   :maxdepth: 1

   ../delivery_notes/known_limitations.rst
