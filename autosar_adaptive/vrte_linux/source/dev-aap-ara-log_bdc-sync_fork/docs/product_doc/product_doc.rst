#####################
Product Documentation
#####################

************
Introduction
************

The Logging Framework is a component of VRTE AUTOSAR Adaptive Stack and provides support for sending log message of individual applications to a logging client.
Messages can be distinguished by application and context, and are rated by severity.

AUTOSAR Adaptive Platform Release (R21-11) is targeted. For detailed information, please refer :ref:`SWS_LogAndTrace`

The figure below represents the high-level overview of DLT system. The Logging Framework provides a library (ara::log) which might be used by Adaptive Applications
in order to log their messages. ara::log would take care of processing them and later on forward it to the DLT daemon. In case if there is non-adapitve applications,
they could log their messages using COVESA DLT library. Depending on the OS, there are also components (dlt-system or dlt-qnx-system) which collect system logs
and forward them to the DLT system. In order to apply the logging configuration, a flatcfg library will be provided which enables reading of the
configuration during runtime by ara::log and DLT daemon. To visualize log messages, there is a DLT viewer application that is capable to show received/stored
log messages.

.. image:: images/dlt-system-overview.png
   :width: 1200

***********
Interaction
***********

The Logging Framework is composed of Log Framework Interface, Log Framework Core library and COVESA DLT backend. Depending on the AUTOSAR version,
different named libraries may be used by the application. The Log Framework Interface require the central core library for their functionality.
Messages that are designated for the console are handled entirely within the Log Framework Core library. For messages that shall be stored on disk or sent
out via the AUTOSAR standard DLT protocol, a forwarding mechanism is in place that sends the messages to a system-central dlt-daemon process.
The dlt-daemon furthermore handled the interaction with the filesystem or network-connected clients.

Applications can forward logging information to the communication bus, the console, or to the file system.
Each of the provided logging information has its own severity level. For each severity
level, a separate method is available which can to be used by applications or Adaptive Platform
Services, e.g. ara::com, ara::diag, ara::exec, ara::per etc.

.. uml:: user_docs/interaction.puml
   :caption: Figure: Log Framework Interaction

********
Features
********

The following functionalities are available at present:

#. CreateLogger - To register a Context ID with dlt-daemon. Several contexts can be associated with one application ID.
#. IsEnabled - To check if the specified log level is enabled for a Context. For a logger with multiple log level and log mode, the lowest severity one will be used as default log level.
#. Writing Log messages - To write specific log messages (**Note**- To always be called on a Context)
#. LogStream

   * To set a defined log level for a context, and pass data using it without using Log write calls.
   * To create a temporary log object of a specified log level, and pass data to it (**Note**- this does not require a registered Context)
   * Flush - After having passed the required data, a Flush() call is necessary to send out whatever data is in the buffer.
     Otherwise, data cannot be forwarded, for example ara::core::Deinitialize() forbids later log API calls and data in the buffer will be dropped.

#. Sync - Enables the flushing of all currently buffered console messages.

*****************************
Configuration and Integration
*****************************

Please use the AUTOSAR Authoring tools for configuring the Logging Framework. Please ensure to integrate also the dlt-daemon in case REMOTE or FILE is used as final sinks for the log messages.

**Note**: At present, flatcfg mechanism is used and the respective flatcfg bin files are required for the application to configure the LogTrace parameters.
These are atleast 2 flatcfg binary files needed - one library use-case file for the application itself, and the other daemon use-case file for DLT Daemon.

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
#. Max File Size - Maximum size of a single log file in kbytes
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
..   * On Demand

#. Specific Size - Determines after how many bytes, synchronization of logging information takes place. This is enabled when Sync Behaviour 'On Specific size' is selected.
#. Disable Logging - Stop sending log messages to client.
#. LibQueueSize - Internal ara-log library ring-buffer size

.. note::

   The AUTOSAR TPS Manifest presently supports only the SyncBehavior parameter from the underlying DLT Framework.
   However, the sync strategy from DLT is not yet supported - this defines the behavior of the Offline Logstorage
   DLT module, when the maximum file-size and number of files have BOTH been exhausted.


Below are the steps on how to create LOG config files for a TestApplication,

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

   1. Best Solution - Every DLT Context/Logger object used in code via CreateLogger() API should have a corresponding
   arxml element configured. (Described in Steps 1 - 10 above)

   2. Intermediate Solution - Provide a default configuration (of associated DltLogSinks and related parameters) using
   1 dummy DLT-CONTEXT element with empty CONTEXT-ID attribute. This overrides the defaults for DltLogSinks that have
   not been configured, and the Context ID is then taken from the parameter passed via CreateLogger() API.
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

* SDG editing is supported with Adaptive Studio version 5.0.0 (or later)

*****************************
Configuration Values Priority
*****************************

Log Severity & Priority Level
-----------------------------

* Priority 0: disableLogging=true (kOff)
* Priority 1: The log level specified in CreateLogger call (optional)
* Priority 2: The log level specified in the process Execution Manifest (optional)
* Priority 3: kWarn (fallback)

Explanation: CreateLogger overwrites the log level entry from Execution Manifest.

.. list-table:: Log Levels and their usage
   :widths: 25 50
   :header-rows: 1

   * - Log Levels
     - Description
   * - kOff
     - No logging
   * - kFatal
     - Fatal error, not recoverable.
   * - kError
     - Error with impact to correct functionality.
   * - kWarn
     - Warning if correct behavior cannot be ensured.
   * - kInfo
     - Informational, providing high level understanding.
   * - kDebug
     - Detailed information for programmers.
   * - kVerbose
     - Extra-verbose debug messages (highest grade of information)

For an in depth log level usage guideline please refer to the *Proposal for usage of Log Levels* section in the
`Log and Trace Protocol Specification <https://www.autosar.org/fileadmin/standards/adaptive/21-11/AUTOSAR_SWS_LogAndTrace.pdf>`_.

Context Description Priority
----------------------------

* Priority 0: context description from flatcfg configuration.
* Priority 1: context description from `CreateLogger()` call.

1. The context description configured in ARXML would have the highest priority.
2. If the context description is not configured in ARXML or if the configuration is not loaded successfully, the value is taken from `CreateLogger()` call.

DLT Daemon Configuration
------------------------
The DLT daemon loads the configuration from dlt.conf at startup.
The following parameters are the settings required to run the DLT daemon on AUTOSAR Adaptive Platform.
These parameters may need to be arranged by the customer depending on the partition configuration.

Configuration of dlt.conf:

+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| Parameters                   | Value                                                | Description                                                              |
+==============================+======================================================+==========================================================================+
| MessageFilterConfigFile      | /opt/vrte/dev-aap-dlt/etc/dlt_message_filter.conf    | DLT daemon loads the file at startup                                     |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| ControlSocketPath            | /tmp/dev-aap-dlt/data/dlt-ctrl.sock                  | Socket file which is used with DLT daemon                                |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| OfflineLogstorageMaxDevices  | 1                                                    | | OfflineLogstorage feature must be enabled for file logging of          |
|                              |                                                      | | Log and Trace Framework                                                |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+
| OfflineLogstorageDirPath     | /                                                    | | OfflineLogstorageDirPath is a root path of file logging path.          |
|                              |                                                      | | Acctual file logging path is caluculated with OfflineLogstorageDirPath |
|                              |                                                      | | and "Trace File Path" by Adaptive Studio.                              |
+------------------------------+------------------------------------------------------+--------------------------------------------------------------------------+

See `COVESA DLT-daemon <https://github.com/COVESA/dlt-daemon>`_ for configuration of dlt.conf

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

******************
Default Parameters
******************

Log Ring Buffer
---------------

The default size for the log ring buffer is `kRingbufferDefaultSize = 50000` bytes.

The maximum log message buffer size is `kLogBufMaxMsgSize = 300`.

Log Levels
----------

The default value for console logging is `ara::log::LogLevel::kWarn`.

The default value for remote/file logging is `ara::log::LogLevel::kOff`.

LibQueue Size
-------------

The default LibQueueSize is `ara::log::kRingbufferDefaultSize = 50000` bytes.

Log Channels
------------

The default session ID is `12345`, and the default log level is `ara::log::LogLevel::kWarn`.

The default context ID is `"XXXC"`, and the default context description is `"ERROR: Unconfigured log channel"`.

The default log mode is `ara::log::LogMode::kConsole`.

Log storage Cache Size
----------------------

The default size for the log storage cache is `30000` KB.

LogSink Category
----------------

The following options are available for the LogSink category:

"DLT_LOGSINK_CONSOLE"
"DLT_LOGSINK_FILE"
"DLT_LOGSINK_DLT"
"DLT_LOGSINK_REMOTE"

The default LogSink category is "DLT_LOGSINK_CONSOLE".

Disable Logging
---------------

Logging is enabled by default.

Log User FIFO Parameters
------------------------

The default waiting time for re-connection for registering an application is `500` ms.

The `kLogReceiverThreadName` is set to `"RbLogControl"`.

The `kLogUserControlPath` is set to `"/dltpipes"`.

The `kLogUserFifoAgainWait` is set to `100` ms.

The `kLogUserFifoLoopWait` is set to `200` ms.

DLT Application
---------------

The default logging trace application ID is `"XXXA"`, and the default application description is `"ERROR: Unconfigured application"`.

ECU ID
------

The default ECU ID that is sent with each DLT message is `ECU1`.

DLTSink Daemon Parameters
-------------------------

The default `logStorageMaxFileSizeB` is `8192`.

The default `logStorageMaxNoFiles` is `4`.

The default `logStorageSpecificSizeB` is `512`.

The default `logStoragePath` is `"./"`.

The default `logStorageOverwriteStrategy` is `"DISCARD_NEW"`.

IPC Parameters
--------------

The `receiverThreadName` is set to `"RbLogControl"`.

The `ipcPath` is set to `"/tmp/dev-aap-dlt/data/dlt-sockets"`.

The `ipcUserDirPath` is set to `"/dltpipes"`.

The `fifoWaitMillisec` is set to `100` ms.

The `fifoAgainWait` is set to `100` ms.

.. note::
   The below-mentioned parameters are specific to DLT.

DLT Ring Buffer
---------------

The minimum size of the Ring Buffer used for storing temporary DLT messages until the client is connected is `RingbufferMinSize = 500000`.

The maximum size of the Ring Buffer used for storing temporary DLT messages until the client is connected is `RingbufferMaxSize = 10000000`.

The default step size of the Ring Buffer used for storing temporary DLT messages until the client is connected is `RingbufferStepSize = 500000`.

Size of Shared Memory
---------------------

The default size of shared memory is `100000`.

Daemon FIFO Size
----------------

The default minimum size of the daemon FIFO is `65536` bytes.

Context Log Level
-----------------

The default initial log-level that is sent when an application registers is `DLT_LOG_INFO`.

Logging Locations
-----------------

The logging console for internal logging of dlt-daemon is LoggingMode set to log to `stdout`.

The logging filename if internal logging mode is log to file is LoggingFilename = `/tmp/dlt.log`.

The internal log level, up to which logs are written is `LOG_INFO`.

Socket Timeout
--------------

The default socket timeout for sending to clients is `4 sec`.

Persistence Storage Path
------------------------

The default persistence storage path is `/var/ADIT/persistent`.

Offline Trace Memory
--------------------

The default offline trace directory is `/tmp`.

The default maximum size of one trace file is `1000000` bytes.

The default maximum size of all trace files is `4000000` bytes.

Daemon FIFO Group
-----------------

The default owner group of the daemon FIFO directory is the group of the dlt-daemon process (`/tmp/dlt`).

Control Socket Path
-------------------

The default path to the control socket is `/tmp/dlt-ctrl.sock`.

Offline Log Storage Options
---------------------------

The default offline log storage directory path is `off`.

The default offline log storage delimiter is `_`.

The default offline log storage maximum counter is `UINT_MAX`.

The default offline log storage cache size is `30000` KB.

*************
Miscellaneous
*************

Used OSS components
===================

This section lists all OSS components used in the implementation of the Functional Cluster.

* COVESA DLT daemon
* Google Test (for tests)
* Google Mock (for tests)
