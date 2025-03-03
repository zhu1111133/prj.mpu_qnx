#################
Known Limitations
#################

.. hint::
   Please also refer to the :ref:`Default Configuration Values<product_doc_default_cfgval>` chapter for further
   information on the LOG configuration attributes and their default values.

**********************
Functional Limitations
**********************

.. _known_lim_cxts_num:

Number of Logger Contexts
=========================

.. list-table::
   :widths: 5 20

   * - Detailed Description
     - The number of supported ``Logger`` objects/DLT-Contexts per user-process is limited to **20**.
   * - Problem Context
     - Creating Logger context objects to generate log messages
   * - Impact
     - Developers can only create upto 20 contexts for each individual process
   * - Possible Workarounds
     - None, the current upper threshold of 20 is deemed more than sufficient per-process

DLT Daemon Retry Timeout
========================

.. list-table::
   :widths: 5 20

   * - Detailed Description
     - DLT Daemon retry-timeout value is set at ``500 milliseconds``
   * - Problem Context
     - The wait-time for DLT Daemon to start, in order for the ara-log library to establish IPC connection
   * - Impact
     - Connection status is re-checked only after 500 millisecond intervals
   * - Possible Workarounds
     - None, this design was chosen to prevent the user-process from being blocked waiting on the IPC channel


*************
Known Defects
*************

* None


**************************
Incomplete Functionalities
**************************

Using custom TimeBaseResource
=============================

.. list-table::
   :widths: 5 20

   * - ID
     - 1491
   * - Status
     - Known
   * - Detailed Description
     - Configuration of Time Base Resource for Log Messages as part of :need:`SWS_LOG_00082`, :need:`SWS_LOG_00083` and :need:`SWS_LOG_00091`
   * - Problem Context
     - Configuring a custom timebase resource for log messages is not supported (see :need:`DD_LOG_MESSAGE_TZ`)
   * - Impact
     - Currently no impact foreseen
   * - Possible Workarounds
     - The system time is used (specifically steady-clock time to denote system uptime) for log message timestamps
   * - Fix planned for
     - Not planned

Modeled Messages
================

.. list-table::
   :widths: 5 20

   * - ID
     - 16032
   * - Status
     - Known
   * - Detailed Description
     - Logging Support of Modeled Messages as part of :need:`SWS_LOG_00204`
   * - Problem Context
     - Modeled Message creation is currently not supported by ara-log
   * - Impact
     - Currently no impact foreseen
   * - Possible Workarounds
     - Verbose logging using complete log message strings shall be used
   * - Fix planned for
     - Not planned

WithLevel() API
===============

.. list-table::
   :widths: 5 20

   * - ID
     - 16031
   * - Status
     - Known
   * - Detailed Description
     - API ``Logger::WithLevel(LogLevel logLevel)`` as part of :need:`SWS_LOG_00131` is not implemented
   * - Problem Context
     - API is currently not supported by ara-log
   * - Impact
     - Currently no impact foreseen
   * - Possible Workarounds
     - Please create a ``LogStream`` object with the registered ``Logger`` using the respective loglevel API explicitly. E.g ``Logger.LogInfo() << "Hello!";``.
   * - Fix planned for
     - Not planned

SessionID Support
=================

.. list-table::
   :widths: 5 20

   * - ID
     - 27942
   * - Status
     - Known
   * - Detailed Description
     - Support for ``sessionIdSupport`` and ``sessionId`` as part of ``TPS_MANI_03282``
   * - Problem Context
     - Support for the ``sessionId`` parameter is currently not available in the ara-log library
   * - Impact
     - Currently no impact foreseen
   * - Possible Workarounds
     - None possible at present
   * - Fix planned for
     - Not planned

Network Settings Support
========================

.. list-table::
   :widths: 5 20

   * - ID
     - 1490
   * - Status
     - Known
   * - Detailed Description
     - The ARXML configured network settings are taken into account for the DLT-Daemon as part of TPS_MANI_03162 and TPS_MANI_03163
   * - Problem Context
     - Modelling network settings for DLT-Daemon is currently not supported via ``arxml``
   * - Impact
     - Currently no impact foreseen
   * - Possible Workarounds
     - This is currently supported via the native DLT-Daemon configuration file (``dlt.conf``)
   * - Fix planned for
     - Not planned


*********************
Permanent Limitations
*********************

* None
