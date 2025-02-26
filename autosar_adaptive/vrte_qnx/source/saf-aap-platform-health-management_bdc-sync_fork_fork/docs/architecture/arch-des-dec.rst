
Design Decisions
================

.. des_dec:: Wrap System Calls
    :id: DD_SW_WRAP_SYS_CALLS
    :status: accepted
    :tags: non-functional
    :relates_to: SC_BOSCH_VRTE_SAF_TIMERS, SC_BOSCH_VRTE_SAF_IPC

    All raw C system calls (static functions such as clock_nanosleep & clock_gettime) shall be wrapped by an interface.
    This allows to mock the system calls, thus enhances testability and simplifies fault injection tests (also for MC/DC test coverage).
    The performance impact by introducing virtual interfaces can be neglected as the PHM is no high-performance computing component
    and enhancing testability for quality assurance is an important factor.

    Justification: This is currently not uptraced to any requirement, as this should be linked to ISO 26262, 
    which is not part of the imported requirement documents.
    In general, this non-functional design decision is being considered as good software craftsmanship. 
    Testability by design contributes to better software quality.

.. des_dec:: PHM As Daemon
    :id: DD_PHM_AS_DAEMON
    :status: accepted
    :relates_to: SC_BOSCH_VRTE_SAF_DAEMON, SC_BOSCH_VRTE_SAF_SUPERVISION

    Platform health management implements central daemon process for following reasons.
      - Supervision is not calculated in the context of application due to cases such as:
         - QM application might do erroneous writes within process space.
         - Logical supervisions shall work across processes.
      - Monitoring applications with different ASIL categories is possible with daemon-based monitoring.
      - Daemon process acts as central master process to implement features such as security and control. (e.g., To 
        detect and block unauthorized access from applications)

    Drawbacks:
      - Load is concentrated on daemon process.

.. des_dec:: Interfacing with Application via PIPC Socket interface
    :id: DD_INTERFACE_WITH_APP_VIA_PIPC_SOCKET
    :status: accepted
    :relates_to: SC_BOSCH_VRTE_SAF_IPC

    Interfacing mechanism for PHM daemon and application is to be decided.

    Potential Alternatives:

        Shared memory:
            - Advantages:
                - Shared memory is safety certified.
                - Shared memory has the least possible delay.
                - Writes into the shared memory are atomic.

            - Drawbacks:
                - To avoid data corruption, access permission modes are needed. 
                - Concurrency issues are possible.
                - Memory usage will depend on the checkpoint reporting amount and rapidity of the process.

        Message Queue:
            - Advantages:
                - The stream of data are packetized before transmitted. Hence message headers and footers need not be 
                  defined.
                - No synchronization is required between sender and receiver. The messages in the queue remains intact 
                  until they are read.

            - Drawbacks:
                - Message queues are not safety certified.
                - The start-up time of the receiver processes will be high.
                - Serialization and de-serialization mechanisms add the complexity.
                - Security concept is missing.

        FIFO (named pipe):
            - Advantages:
                - FIFO accept any type of data. Therefore it is simple to transmit any type of data using FIFO. (e.g., 
                  class object)
                - For FIFO, writes up to PIPE_BUF bytes are guaranteed to be atomic.

            - Drawbacks:
                - FIFO is not safety certified.
                - The start-up time of the receiver processes will be high.
                - It has to be open at both ends simultaneously before any input or output operations on it.  
                  Synchronization is required between sender and receiver.

        ara::com:
            - Advantages:
                - Implementation of ara::com API takes care of safety and security issues completely.
                - Notification and polling mechanisms are available.
                - Exchanging data via method calls solves synchronization issues.

            - Drawbacks:
                - Communication overhead exists for the centrally managed shared memory and other interfaces. Memory 
                  footprint is high.
                - Serialization of data is necessary.

        PIPC Socket:
            - Advantages:
                - Same as for SharedMemory, as PIPC Socket internally uses shared memory
                - Concurrency issues are handled within PIPC implementation and need not be handled within PHM
                - PIPC Socket provides overflow detection mechanism

            - Disadvantages:
                - Same as for SharedMemory, except that concurrency is handled within PIPC
                - PIPC Socket size is currently only configurable at compile time
                - PIPC creates a TX and RX channel, even though we are only sending only in one direction 
                  (phmlib -> daemon). The second channel remains unused.

    Rationale for selecting PIPC Socket as IPC mechanism:
          - Message queues and FIFO (named pipe) are not chosen for IPC because they are not safety certified. 
            (no safety)
          - ara::com is not currently considered because of communication overhead. (reduced performance)
          - PIPC Socket is chosen as IPC mechanism because it combines the advantages of shared memory with proper 
            overflow detection and concurrency. (safety and high performance)

.. des_dec:: Shared Memory Naming
    :id: DD_SHARED_MEMORY_NAMING
    :status: accepted
    :relates_to: SC_BOSCH_VRTE_SAF_IPC, SC_BOSCH_VRTE_SAF_SUPERVISION

    Shared memory has to be named uniquely for each supervised entity.

    Potential Alternatives:

        Option 1: (currently implemented)
            Naming of shared memory is using process name + hash value (64bit) of Instance Specifier Path.

            - Template: /phm_<processname>_<hash value>
            - Example: /phm_phm_se0Normal_2349823429

            Constraint: Process names should be unique across AR packages. Before deployment, hash collision shall be 
            detected by tooling.

        Option 2: (preferred long-term solution)
            Naming of shared memory is based on Process UID + hash value (64bit) of Instance Specifier Path.

            - Template: /phm_<Process_UID>_<hash value>
            - Example: /phm_50_294239429842

            Constraint: Process UIDs should be unique across AR packages.   
            Hint: UID here refers to the field which is configured in execution editor from Adaptive studio.

        Option 3: (alternative for option 1)
            Naming of shared memory is the hash value (64bit) on:

            - Process AR package Path
            - Instance Specifier Path
            - Template: /phm_<hash value>
            - Example: /phm_8349823429

            Constraint: Tooling check is needed to ensure unique path. EcuCfg handling is to be checked for this case.

    General constraints:

    - The complete name of shared memory cannot exceed 255 characters. (including "/" and "0" termination)
    - Shared memory name should fit to NAME_MAX, PATH_MAX from target platform.

    Note:

    - Alternative options need to be evaluated based on uniqueness of shared memory path.
    - In order to implement alternative options, availability of concept and features from EXM and Security is 
      required.

    Rationale for selected alternative:

    - Option 1 is selected as current design for following reasons.

        - Concept for verification for unique UID is not available.
        - Option 1 is similar to long-term solution (Option 2) in which process UID is used instead of process 
          shortname. (modifiability)

.. des_dec:: PHM Daemon behavior on shared memory after termination
    :id: DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY
    :status: verified
    :relates_to: SC_BOSCH_VRTE_SAF_DAEMON, SC_BOSCH_VRTE_SAF_IPC

    PHM daemon shall not be restarted at all during runtime. Accordingly PHM shall ignore signal SIGTERM requests and
    continue running. In case of PHM daemon was restarted using signal SIGKILL PHM will not be able to monitor
    the running applications anymore.

    For development purpose only, termination handling is made configurable via an sdg configuration parameter
    (Please refer to product documentation)

    Shared memory behavior at daemon restart:

    - Shared memory files are not cleaned up by the OS or PHM process after the reception of
      termination signal (SIGKILL).
    - Shared memory files are cleaned up by the OS after the reception of termination signal (SIGTERM).

    Rationale:

    - PHM daemon should be monitoring the system all time and system will not be monitored during the restart gap.
    - Monitored applications will keep accessing the old shared memory after the phm daemon termination although it is
      not referenced by the daemon anymore.
    - After restart, monitored applications must be restarted in order to access the new shared memory.

    .. verify:: PHM Daemon behavior on shared memory after termination
        :id: VC_DD_PHMD_BEHAVIOR_ON_TERMINATION_FOR_SHARED_MEMORY

        Binary test:

        1. Ensure PHM is running without any supervision failures
        2. For a supervised entity which has Supervision configured, report its checkpoint and
           verify that the Supervision status is set to correct
        3. Verify that the shared memory files were not removed if the PHMD process is terminated with the SIGKILL and
           the shared memory files were removed if the PHMD process is terminated with the SIGTERM
        4. Verify that the reporting of checkpoint is not accepted after the PHMD process restart

.. des_dec:: Proxy Skeleton Concurrency
    :id: DD_PHM_PROXY_SKELETON_CONCURRENCY
    :status: accepted
    :relates_to: SC_ARA_PHM_RECOVERY-NOTIFICATION, PUB_ARA_PHM_RECOVERYACTION

    Proxy Skeletons can be created with different concurrency configuration.

    Potential Alternatives:
    
    Option 1: (preferred)
    For every service, create number of threads equal to number of available cores.

    - Advantages:
        - multiple notifications can be sent simultaneously.
        - RPC can still be blocking at STM side.

    - Disadvantages:
        - In case of creating multiple Recovery action ports then a huge number of threads can be created
          which negatively impacts scalability of resource consumption.
        - High resource consumption.

    Option 2:
    For every service, create only 1 thread.
    
    - Advantages:
        - Low resource consumption.
        - No thread handling at user side required.

    - Disadvantages:
        - Blocking implementation of RecoveryHandler method can delay notifications in case of multiple 
          failures, higher probability of timeout.

    Rationale for selecting option 1:

    - Because the Autosar API is using a blocking call, using multiple threads shall reduce the probability  
      that notification call is blocked by STM. (reliability, performance)

.. des_dec:: PHM configuration limits
    :id: DD_PHM_CONFIG_LIMITS
    :status: accepted
    :relates_to: SC_BOSCH_VRTE_SAF_FACTORY, SC_BOSCH_VRTE_SAF_SUPERVISION

    Supported value ranges for PHM configuration elements have to be decided.

    Potential Alternatives:

        Option 1:
        PHM configuration (flatbuffer) supports full range of values for all parameters.
        
        - Advantages:
            - No limitation on configuration.

        - Disadvantages:
            - Increased code complexity for handling all possible values.

        Option 2: (preferred)
        PHM configuration (flatbuffer) supports only a limited range of values for selected parameters.
        
        - Advantages:
            - Reduced code complexity, handling all possible values not always required.

    Rationale for selecting option 2:
        - Option 2 is preferred because full range of values is not required for all parameters. (performance) 
          e.g. time based values accept unreasonable high values (9.0E300ms). 

    Generic limitations:
        - Time based values: 1ns - 10min
            - 1ns is the theoretical precision of time based values in the code.
            - 1ms is the expected precision need for PHM.
            - 10min is a value beyond the highest imaginable Fault Tolerance Time Interval (FTTI) and should
              therefore not be limiting.

    .. note::
        PHM Flatbuffer generation throws warnings for:
            - Time values below millisecond precision, to be below the expected PHM time value precision.
            - Time values below nanosecond precision, to cause precision loss (round nearest).
        PHM Flatbuffer generation throws errors for:
            - Time values above 10min.

.. des_dec:: PHM Recovery Notification Memory Resource Configuration
    :id: DD_PHM_RECOVERY_NOTIFICATION_MEMORY_RESOURCE_CONFIGURATION
    :status: accepted
    :relates_to: SC_ARA_PHM_RECOVERY-NOTIFICATION, PUB_ARA_PHM_RECOVERYACTION

    The memory resource size which can be allocated for the promise resp. future must be defined.

    Potential Alternatives:

        Option 1: (preferred long-term solution)
        Provide a constructor which takes the number of maximal parallel recovery notification handler invocations.

            - Advantages:
                - Easy to be defined by the user (State Manager).
                - Could be extracted from the configuration via ecucfgdsl.
            
            - Disadvantages:
                - The needed memory is hard to judge and might differ between various platforms.

        Option 2: (preferred short-term solution)
        Provide a constructor which takes the number of bytes to be allocated at maximum via the memory resource.
        Furthermore provide a default value which is large enough for most use cases.

            - Advantages:
                - Reduced code complexity, no wrong assumptions regarding the needed memory for one promise/future.
                - If needed the user could implement an own checking mechanism based on the In case of a memory resource which is not able to allocate the needed memory, the user (State Manager) can handle this case.
            
            - Disadvantages:
                - Not very user friendly, in case of out-of memory issues, as it is difficult to judge the needed memory:
                - Workaround: Check used/available memory via the used/available memory functions provided by the memory resource.

    Rationale for selecting option 2:

        - Option 2 is preferred because it is much more simple. By providing a large enough buffer per default no memory issues appear in common configurations.
        - If the user is running into problems, he can implement an own checking mechanism based on the used/available memory functions provided by the memory resource.
