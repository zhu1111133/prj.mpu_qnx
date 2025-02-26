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

   - :cpp:class:`bosch::vrte::saf::logging::ISafetyLogger`
   - :cpp:class:`bosch::vrte::saf::logging::PhmLogger`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::logging::ISafetyLogger`
   - :cpp:class:`bosch::vrte::saf::logging::LogDisabled`
   - :cpp:class:`bosch::vrte::saf::logging::LogToConsole`
   - :cpp:class:`bosch::vrte::saf::logging::LogToDlt`
   - :cpp:class:`bosch::vrte::saf::logging::PhmLogger`

***************************
Design Decisions
***************************

.. des_dec:: GlobalLoggingMethod
   :id: DD_GLOBAL_LOG_METHOD
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_LOGGING

   It is currently assumed that logging methods e.g.: log to console, log to dlt remote,
   log to dlt file are only required to be globally modified/set. The design does not support to select the
   logging method locally e.g. in a class / method that uses the SwComponent 'logging'. This was done intentionally.

   Advantages:

   - All logging is always at a common expected interface e.g. dlt remote.

   Disadvantages:

   - Mixed usage is not supported.

   If mixed usage gets mandatory a specialized getInstance() method could be created to select a specific log method.
   This however should not be the common approach and only done where explicitly required.


.. des_dec:: NoMultithreadingSupport
   :id: DD_NO_MULTI_THREAD_SUPPORT
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_LOGGING

   The current design of SwComponent logging was not done for multithreading.
   The getInstance() method is thread save but the logging of the different threads cannot be distinguished at the moment.
   How to distinguish the logs from different threads needs to be explored.


.. des_dec:: RestrictedInterfaceClassSafetyLogger
   :id: DD_RESTRICTED_INTERFACE_CLASS
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_LOGGING

   A template implementation was also consider for logging to easier support different types to be logged (value types).
   This however was conflicting with the adapter pattern approach since a template cannot contain virtual functions.
   Since there are only a limited set of use cases what is typically logged, it was decided to go with the interface
   class and a limited set of log method that fulfill the use cases:

   - const string
   - const string + variable string
   - const string + value

   Advantages:
   - New log types can easily be supported.
   - Fixed number of interfaces are easy to test.
   - Typical usecase are covered.

   Disadvantages:

   - New types need to be added explicitly (new variant for logMessage() )
     => Explore other methods if support of many new types gets mandatory.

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

      - e.g. Local Supervision (localSupervision0)...
      - Global Supervision (Global Supervision 1)...
      - Notification (StmRecoveryNotification)...
      - Special cases:
        In case the configured entity is known to be a large string (e.g. a long pathname), 
        it could be provided in a message footer instead of the header.

   - If the log message conveys a state change , the new state shall be in capitals.
        e.g. ...switched to EXPIRED.
   - The log messages shall contain commas(',') for item separation.

   Note:

      - The log messages should provide as much information needed by users of PHM module, 
        with the intent that it is understandable without knowledge of source code. 
      - Also refer Log&Trace documentation, it provides important information on proper usage of logging.
        https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-DevelopmentSupport/log-framework-if/develop-vrte/docs/product_doc/product_doc.html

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
