LOG FAQs
========

**My application is autostarted by ExM and I have configured my logMode to be Console, but I do not see any logs from my Application**

Answer:
   ExM closes the std filehandles for in, out and err for all processes it starts, after a successful posix spawn.
   All console logs of the application would then be routed via ExM into its exm.log file, which can be found under the /tmp directory on the target.


**How can I configure the Logging parameters for my application?**

**Answer:**
   Starting with the R21-10 release, the LogTrace configuration parameters are read in from ecucfg.
   This has 2 implications -

   a) One cannot use the logging framework without ecucfg in their application
   b) One needs to mandatorily have an ecucfg file for their application, to configure the LogTrace parameters


**My process's Application ID shows up as "XXXX" in the console/DLT Viewer logs**

**Answer:**
   This can point to either one of 2 common causes -

   1. The Application Id parameter was not configured in Adaptive Studio for the process
   2. The ecucfg library was not able to retrieve the LogTrace parameters, because of an error in the location of the ecucfg nodeData file

   Please check the deployment of the ecucfg file, and ensure the **ECUCFG_ENV_VAR_ROOTFOLDER** is defined as expected.


**I see a constant "Warning: X log messages were lost due to ring buffer overflow!" message on the terminal**

**Answer:**
   The most common reason for this is that the application is not using the ara::core::Initialize() and Deinitialize() calls.
   The ``ara::core::Initialize()`` and Deinitialize() APIs are meant to be the entry points for ARA applications, to use any of the ARA APIs or services.

   Reference - see :ref:`app-example`.

   One would have to take the following steps to achieve this -

   1. Use the #include <ara/core/initialization.h> directive in the main.cpp file
   2. Call ``ara::core::Initialize()`` as the first statement post static initialization inside the application main loop
   3. Invoke ``ara::core::Deinitialize()`` before returning from the application main loop (Use the code example in the link mentioned above)
   4. Perform a find_package() to core-types via CMake and include ${ARA_CORE_LIBRARIES} in the application target_link_libraries() call

   This call is essential because it spawns the ara-log thread inside the process context, that dequeues the logs from the ringbuffer and dispatches them.
   Without its creation, the logs in the ringbuffer would simply get overwritten constantly.

   Another reason even the application calls ``ara::core::Initialize()`` and Deinitialize() calls is that the size of internal ringbuffer is too small
   and old log messages are overwritten by newly logged ones from the application before dequeuing them.

   In order to avoid message loss, ringbuffer size can be extended by changing its value in ecucfg parameter *libQueueSize*.
   Default is set to 50,000 bytes.


**I see a constant "[UpTimestamp]~DLT~<PID>~WARNING ~Buffer full! Messages will be discarded." message on the terminal**

**Answer:**
   The 2 most common reasons for this are listed below -

   **a)** The ringbuffer inside the DLT library, which is initialized inside the process, has reached its size limit for holding logs => occurs when the DLT Daemon is not yet running and messages are not dispatched.
   **b)** The ringbuffer inside the DLT Daemon is full => occurs when there is no client application connected, to which it can flush the log messages currently buffered internally.

   **How to identify whether the issue in your case is Point (a) or Point (b) -**
   If one observes a further message right after the warning in the question, saying "[UpTimestamp]~DLT~<PID>~WARNING ~X Messages discarded."
   => This log confirms that the buffer overflow scenario is happening inside the DLT library i.e Point (a)
   Else, the likely cause of the issue is Point (b)

   **Solution for Point (a):**
      Reference link =  https://github.com/COVESA/dlt-daemon/blob/master/doc/dlt_for_developers.md#library-buffer-size
      The env variable **DLT_USER_BUFFER_MAX** can be configured to a higher size than the default value mentioned in the link above.
      This will likely help resolve the buffer overflow scenario, but please note that such a high rate of logs is not a commonly encountered scenario from previous projects.
      One must identify why such a high rate of logs are being generated – could point to an underlying application error, or wrong usage of loglevels for debug statements in application code.

   **Solution for Point (b):**
      The size of the DLT Daemon ringbuffer is configurable via the RingBuffer parameters in the dlt.conf file, which is present under “/opt/vrte/dev-aap-dlt/etc/”
      They should be defined from lines 54 – 61, and look as follows -

      * The minimum size of the Ringbuffer, used for storing temporary DLT messages, until client is connected (Default: 500000)
        RingbufferMinSize = 500000

      * The max size of the Ringbuffer, used for storing temporary DLT messages, until client is connected (Default: 10000000)
        RingbufferMaxSize = 10000000

      * The step size the Ringbuffer is increased, used for storing temporary DLT messages, until client is connected (Default: 500000) RingbufferStepSize = 500000

      These values can be edited as needed, to increase the size of the DLT Daemon ringbuffer and prevent the buffer overflow/message loss scenario.


**I wish to use logging inside my shared library. How can I do so?**

**Answer:**
   The logging framework does support generation of log messages from a shared library, using the ara-log APIs.
   Please ensure the following -

   **a) Shared Lib developers must only create Logger objects in their code, and use them to log relevant messages.**

      * Shared Libraries are loaded in memory of the process using them => their logs must be visible under the Application ID of the client application
      * The shared lib context ID (generated via the CreateLogger() call) will show up under the user Application ID on console/DLT Viewer

   **b) The shared lib provides 2 callback implementations - ara_core_fcinit() and ara_core_fc_deinit()**

      * These would be invoked by the ``ara::core::Initialize()`` and Deinitialize() calls from the user application, and need to be supported


**I see almost all expected log messages from my application BUT a few traces at process startup are missing! What is going wrong?**

**Answer:**
   There are 2 scenarios that need to be considered here -

   **a) The CreateLogger() call for the Logger object, being used to send the missing log messages, is made AFTER a call to ``ara::core::Initialize()`` -**

      * The described error should not happen in this scenario. Please contact the FUN Team PO/SM to setup a debug session.

   **b) CreateLogger() call is made BEFORE a call to ``ara::core::Initialize()`` -**

      * In this case, the default loglevel of a created Logger object is set to kWarn, because this is mandated by AUTOSAR when no loglevel has been configured.
        Now the configured loglevel via Adaptive Studio is read when ``ara::core::Initialize()`` is invoked, but there is a latency involved due to communication via the ara-core and ecucfg libraries.
        Until the ara-log library receives these values from ecucfg and reconfigures the loglevel for all logger objects created in the process, the default loglevel kWarn will still be enforced.
        So in this time gap, when the initial startup log statements are encountered – they are simply filtered out IF their loglevel is of lesser severity than kWarn (i.e kInfo, kDebug or kVerbose)

   **Solution:**
      We provide an overloaded version of the CreateLogger() API, that accepts a 3rd parameter as the default loglevel.
      Setting the context loglevel explicitly via the API call ensures that in this small time-gap between the Initialize() call and ara-log resetting the context loglevel to the configured ecucfg value -
      => All the startup traces you wish to see are available.

**My Application uses ara::log and has memory leak, when it receives a terminating signal**

**Answer:**
   It could be that your application signal handler doesn't have ``ara::core::Deinitialize()``. Inside ``ara::core::Deinitialize()``, resources should be taken care correctly before exit.

**System log doesn't shown-up in my dlt-viewer**

**Answer:**
   Firstly, we would recommend to have a look on the documentation about dlt-qnx-system. There will be information about dlt-qnx-system.conf: structure of conf file and how to start dlt-qnx-system
   with that configuration. Afterward, the enviroment variable ```DLT_INITIAL_LOG_LEVEL``` should be checked. Since this variable holds information about log threshold for specific application and context,
   system log can be disappeared from dlt-viewer.

**Log level injection does not work for console-only contexts**

**Answer:**
   Since console-only loggers are never registered in the backend, their loglevel cannot be changed at runtime via a DLT Client injection.
