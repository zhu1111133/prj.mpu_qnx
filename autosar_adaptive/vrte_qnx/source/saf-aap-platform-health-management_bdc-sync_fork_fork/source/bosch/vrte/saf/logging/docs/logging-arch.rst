#################################
Logging
#################################

.. sw_comp:: Logging
   :id: SC_BOSCH_VRTE_SAF_LOGGING
   :status: accepted

   'logging' centralizes the logging for PHM, it provides switching between different logging mechanisms e.g. dlt, console, off.

   **Main design pattern:**
      - Singleton
      - Adapter

   .. uml:: logging.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::logging::PhmLogger`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::logging::PhmLogger`

***************************
Design Decisions
***************************

.. des_dec:: NoMultithreadingSupport
   :id: DD_NO_MULTI_THREAD_SUPPORT
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_LOGGING

   Limitation:
   The current design of SwComponent logging was not done for multithreading.
   The getInstance() method is thread save but the logging of the different threads cannot be distinguished at the moment.
   How to distinguish the logs from different threads needs to be explored.

.. des_dec:: PatternForLogMessages
   :id: DD_LOG_MESSAGE_PATTERN
   :status: accepted
   :relates_to:
      SC_BOSCH_VRTE_SAF_LOGGING,
      SC_BOSCH_VRTE_SAF_DAEMON,
      SC_BOSCH_VRTE_SAF_FACTORY,
      SC_BOSCH_VRTE_SAF_IFAPPL,
      SC_BOSCH_VRTE_SAF_RECOVERY,
      SC_BOSCH_VRTE_SAF_SUPERVISION,
      SC_BOSCH_VRTE_SAF_TIMERS,
      SC_BOSCH_VRTE_SAF_WATCHDOG

   The log messages shall follow the below patterns whenever possible:

   - The log messages shall use appropriate log levels (LogFatal, LogError, ...) as recommended by ara::log::Logger.
   - The messages shall begin with a "message header". The message header shall mention the well known Autosar element,
     or class name if understandable in user space and may be followed by a configuration name/path in parentheses "()".

      - <Class/Component/Functionality> (<configuration short-name>) <user/customer perspective description of what happened>
         - e.g. Local Supervision (localSupervision0) switched to FAILED, due to failed Alive Supervision.
      - <Class/Component/Functionality> <user/customer perspective description of what happened> (<configuration short-name/autosar-path>)
      - <Class/Component/Functionality> <user/customer perspective description of what happened> (<error-code>)
      - Special cases:
        In case the configured entity is known to be a large string (e.g. a long pathname), 
        it could be provided in a message footer instead of the header.

   - If the log message conveys a state change, the new state shall be in capitals.
        e.g. ...switched to EXPIRED.
   - The log messages shall contain commas(',') for item separation.

   Note:

      - The log messages should provide as much information needed by users of PHM module, 
        with the intent that it is understandable without knowledge of source code. 
      - Also refer Log&Trace documentation, it provides important information on proper usage of logging.
        https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-DevelopmentSupport/log-framework-if/docs/product_doc/product_doc.html

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_LOGGING" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_LOGGING" in tests
   :style: table
   :columns: id;status
