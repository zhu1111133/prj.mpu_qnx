********
LOG FAQs
********

An application is autostarted by ExM and logMode configured as Console, but no logs are received
================================================================================================

- ExM closes the std filehandles for in, out and err for all processes it starts, after a successful ``posix_spawn``.
- All console logs of the application would then be routed via ExM into its exm.log file, which can be found under the
  directory it is created on the target (specified in the ``startup.sh`` script).


How must one configure the Logging parameters for their application?
====================================================================

- The Log&Trace configuration parameters are read in from flatcfg.
- Every user of the LOG service needs to mandatorily have a flatbuffers binary file for their application, with the configured LogTrace parameters
- A more detailed overview on the deployment of the config files can be found :ref:`here <dummy_app_cfg>`.
- A walkthrough on configuring the Log&Trace configuration parameters is available :ref:`here <product_doc_cfg_howto>`.


The Application/Context ID shows up as "XXXA" or "XXXC" in the received logs
============================================================================

- This can point to either one of 2 common causes:

   - The Application ID parameter was not configured in Adaptive Studio for the process
   - The flatcfg library was unable to retrieve the LogTrace parameters, because of an error in the location of the flatbuffers binary file

- Please check the deployment of the flatbuffers cfg files, and ensure that ``ECUCFG_ENV_VAR_ROOTFOLDER`` is defined as expected.


"Warning: X log messages were lost due to ring buffer overflow!" message is observed
====================================================================================

Reason 1
--------

- The most common reason for this is that the application is not using the ``ara::core::Initialize()`` and ``Deinitialize()`` calls.
- The ``ara::core::Initialize()`` and ``Deinitialize()`` APIs are meant to be the entry points for ARA applications, to use any of
  the ARA APIs or services.
- For reference, see :ref:`app-example`.
- One would have to take the following steps to achieve this -

   - Use the ``#include <ara/core/initialization.h>`` directive in the main.cpp file
   - Call ``ara::core::Initialize()`` as the first statement post static/dynamic initialization inside the application ``main()`` function
   - Invoke ``ara::core::Deinitialize()`` before exiting the application main function (Use the code example in the link mentioned above)
   - Perform a ``find_package()`` to ``core-types`` via CMake and include ``${ARA_CORE_LIBRARIES}`` in the application ``target_link_libraries()`` call

- This call is essential because it spawns the ara-log thread inside the process context, that dequeues the logs from the ringbuffer and dispatches them.
- Without its creation, the logs in the ringbuffer would simply get overwritten constantly.

Reason 2
--------

- If the application is using ``ara::core::Initialize()`` and ``Deinitialize()``, another reason could be that the size of
  the internal ringbuffer is too small and old log messages are overwritten by newly logged ones from the application before
  dequeuing them.
- In order to avoid message loss, the ringbuffer size can be increased by changing its value in the arxml/configuration
  SDG parameter *libQueueSize*. The default is set to 50,000 bytes.


"[UpTimestamp]~DLT~<PID>~WARNING ~Buffer full! Messages will be discarded." message on the terminal
===================================================================================================

- The 2 most common reasons for this are listed below -

   - (a) The ringbuffer inside the DLT library, which is initialized inside the process, has reached its size limit for holding logs => occurs when the DLT Daemon is not yet running and messages are not dispatched.
   - (b) The ringbuffer inside the DLT Daemon is full => occurs when there is no client application connected, to which it can flush the log messages currently buffered internally.

How to identify which reason is causing the issue?
--------------------------------------------------

- If one observes a further message right after the warning in the question, saying - ``"[UpTimestamp]~DLT~<PID>~WARNING ~X Messages discarded."``,
  this log confirms that the buffer overflow scenario is happening inside the DLT library i.e Point (a)
- Else, the likely cause of the issue is Point (b) above

Solution for Point (a)
----------------------

- Reference link =  https://github.com/COVESA/dlt-daemon/blob/master/doc/dlt_for_developers.md#library-buffer-size
- The env variable ``DLT_USER_BUFFER_MAX`` can be configured to a higher size than the default value mentioned in the link above.
- This will likely help resolve the buffer overflow scenario, but please note that such a high rate of logs is not a commonly
  encountered scenario from previous projects.
- One must identify why such a high rate of logs are being generated. This could point to:

   - An underlying application error
   - Wrong usage of loglevels for debug statements in application code

Solution for Point (b)
----------------------

- The size of the DLT Daemon ringbuffer is configurable via the RingBuffer parameters in the ``dlt.conf`` file.
- They should be defined from lines 54 – 61, and look as follows:

.. code-block::
   :caption: dlt.conf Ringbuffer parameters

   # The minimum size of the Ringbuffer, used for storing temporary DLT messages, until client is connected (Default: 500000)
   RingbufferMinSize = 500000

   # The max size of the Ringbuffer, used for storing temporary DLT messages, until client is connected (Default: 10000000)
   RingbufferMaxSize = 10000000

   # The step size the Ringbuffer is increased, used for storing temporary DLT messages, until client is connected (Default: 500000)
   RingbufferStepSize = 500000

- These values can be edited as needed, to increase the size of the DLT Daemon ringbuffer and prevent the buffer overflow/message loss scenario.


Using Log&Trace inside a shared library
=======================================

- ``ara::log`` supports generation of log messages from a shared library, using the ARA APIs.
- Please ensure the following:

Shared Lib developers must only create Logger objects in their code, and use them to log relevant messages
----------------------------------------------------------------------------------------------------------

- Shared Libraries are loaded in memory of the process using them => their logs must be visible under the Application ID of the client application
- The shared lib context ID (generated via the ``CreateLogger()`` call) will show up under the user Application ID on console/DLT Viewer

The shared lib provides 2 callback implementations - ara_core_fcinit() and ara_core_fc_deinit()
-----------------------------------------------------------------------------------------------

- These would be invoked by the ``ara::core::Initialize()`` and ``Deinitialize()`` calls from the user application, and need to be supported
- Please refer to the Initialization Framework documentation of the ``core-types`` module, for more information on this topic.


Almost all expected log messages are received BUT a few traces at process startup are missing
=============================================================================================

- There are 2 scenarios that need to be considered here:

  - The ``CreateLogger()`` call for the Logger object, being used to send the missing log messages, is made AFTER a call to ``ara::core::Initialize()``:

     - The described error should not happen in this scenario. Please contact us to setup a debug session.

   - The ``CreateLogger()`` call is made BEFORE a call to ``ara::core::Initialize()``:

      - In this case, the default loglevel of a created Logger object is set to ``kWarn``, because this is mandated by AUTOSAR when no loglevel has been configured.
      - Now the configured loglevel via Adaptive Studio is read when ``ara::core::Initialize()`` is invoked, but there is a latency involved due to communication via
        the ara-core and flatcfg libraries.
      - Until the ara-log library receives these values from flatcfg and reconfigures the loglevel for all Logger objects created in the process, the default loglevel
        ``kWarn`` will still be enforced.
      - So in this time delta, when the initial startup log statements are encountered – they are simply filtered out **IF** their loglevel is of lesser severity than
        ``kWarn`` (i.e ``kInfo``, ``kDebug`` or ``kVerbose``)

Solution for Point 2
--------------------

- We provide an overloaded version of the ``CreateLogger()`` API, that accepts a 3rd parameter as the default loglevel.
- Setting the context loglevel explicitly via the API call ensures that in this small time-gap between the ``Initialize()``
  call and ara-log resetting the context loglevel to the configured flatcfg value - the passed loglevel is enforced.
- With this, all the startup traces should once again be available.


Memory Leak and/or Process abort seen, when Application is shutting down/receives a terminating signal
======================================================================================================

- It could be that your application signal handler doesn't call ``ara::core::Deinitialize()``.
- Inside the callback that is invoked within the log library, the LOG relevant resources are torn-down in a well-defined manner before exit.
- **Please ensure** that ``ara::core::Deinitialize()`` is invoked before process exit, to avoid memory leaks and/or aborts.


System logs from the OS are not seen in the DLT Client application
==================================================================

- First, we would recommend having a look at the documentation of ``dlt-qnx-system`` / ``dlt-system``.
- There is information about ``dlt-qnx-system.conf`` & ``dlt-system.conf`` files: their structure and how to start ``dlt-qnx-system`` / ``dlt-system``
  with that configuration.
- Afterward, the environment variable ``DLT_INITIAL_LOG_LEVEL`` should be checked. Since this variable holds information about the log-level
  threshold for a specific application and context, it can sometimes cause the system logs to be filtered out.


Log level injection does not work for console-only contexts
===========================================================

- Since console-only ``DltContexts`` are never registered with DLT-Daemon, their loglevel cannot be changed at runtime
  via a DLT Client loglevel injection command.


Using a custom IPC file-path instead of the defaults
====================================================

- From LOG release ``v5.0.2``, a custom IPC file-path can be exported using an environment variable.
- All we need to do is:

  - Start DLT-Daemon i.e ``rb-dltd`` with the option ``-t <IPC path>``
  - Export the enviroment variable ``DLT_PIPE_DIR`` **with the same IPC path**, before starting the user application
    consuming the ara-log libraries.

- A detailed example can be found here - :ref:`custom_ipc_path_example`.

.. note::
   Please keep in mind that the DLT-Daemon and ara-log libraries work hand in hand. This means the IPC path for DLT-Daemon
   and IPC path for process using the ara-log libraries **must always be identical**. Using the log library without exporting
   variable ``DLT_PIPE_DIR`` implies that the user agrees to use the default IPC path (``/tmp`` at present)


How many LOG flatbuffers binary configuration files are needed to use logging and where should they be deployed?
================================================================================================================

- From LOG release ``v5.0.2``, there should be 3 separate log configuration flatbuffers files generated.
- Their names, number, properties as well as deployment locations are listed below:

.. list-table::
   :widths: 20 20 20 40
   :header-rows: 1

   * - Name
     - Number
     - Properties
     - Location
   * - log_<FC/App>__<SWCL>_flatcfg.bin
     - 1 per FC
     - log library configuration, contains FC/Application specific log configuration
     - FC/Application dedicated configuration folder
   * - log_dltd__<SWCL>_flatcfg.bin
     - 1 per SWCL
     - DLT-Daemon configuration, contains SWCL-level log configuration
     - DLT-Daemon configuration folder ("/opt/vrte/dev-aap-dlt/etc/")
   * - dltd__<MACHINE>_flatcfg.bin
     - 1 per machine
     - DLT-Daemon configuration, contains machine-level log configuration
     - DLT-Daemon configuration folder ("/opt/vrte/dev-aap-dlt/etc/")

.. hint::
   For each process or user-application, ``ECUCFG_ENV_VAR_ROOTFOLDER`` must be set appropriately for each FC/Application process
