
Design Decisions
=====================

.. des_dec:: Wrap System Calls
   :id: DD_SW_WRAP_SYS_CALLS
   :status: accepted
   :tags: non-functional
   :relates_to: SC_BOSCH_VRTE_SAF_TIMERS, SC_BOSCH_VRTE_SAF_IPC

   All raw C system calls (static functions such as clock_nanosleep & clock_gettime) shall be wrapped by an interface.
   This allows to mock the system calls, thus enhances testability and simplifies fault injection tests (also for C/DC test coverage).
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

.. des_dec:: Interfacing with Application via Shared Memory
   :id: DD_INTERFACE_WITH_APP_VIA_SHARED_MEMORY
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IPC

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
          - The stream of data are packetized before transmitted. Hence message headers and footers need not be defined.
          - No synchronization is required between sender and receiver. The messages in the queue remains intact until 
            they are read.

      - Drawbacks:
          - Message queues are not safety certified.
          - The start-up time of the receiver processes will be high.
          - Serialization and de-serialization mechanisms add the complexity.
          - Security concept is missing.

    FIFO (named pipe):
      - Advantages:
          - FIFO accept any type of data. Therefore it is simple to transmit any type of data using FIFO. (e.g., class 
            object)
          - For FIFO, writes up to PIPE_BUF bytes are guaranteed to be atomic.

      - Drawbacks:
          - FIFO is not safety certified.
          - The start-up time of the receiver processes will be high.
          - It has to be open at both ends simultaneously before any input or output operations on it.  Synchronization 
            is required between sender and receiver.

    ara::com:
      - Advantages:
          - Implementation of ara::com API takes care of safety and security issues completely.
          - Notification and polling mechanisms are available.
          - Exchanging data via method calls solves synchronization issues.

      - Drawbacks:
          - Communication overhead exists for the centrally managed shared memory and other interfaces. Memory footprint 
            is high.
          - Serialization of data is necessary.

    Shared memory as IPC mechansim:
      - Message queues and FIFO (named pipe) are not chosen for IPC because they are not safety certified.
      - ara::com is not currently considered because of communication overhead.
      - Shared memory is chosen as IPC mechanism because it is safety certified and lean mechansim for IPC.

.. des_dec:: Shared Memory Naming
   :id: DD_SHARED_MEMORY_NAMING
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_IPC, SC_BOSCH_VRTE_SAF_SUPERVISION

    Option 1: (preferred)
        Naming of shared memory is the hash value (uint64_t type) on:
         - Process Name
         - Instance Specifier Path

        - Template: /phm_<hash value>
        - Example: /phm_2349823429

        Constraint: Process names should be unique across AR packages. Before deployment, hash collision shall be 
        detected by tooling.

    Option 2: (preferred long-term solution)
        Naming of shared memory is based on Process UID + hash value of Instance Specifier Path.
    
        - Template: /phm_<Process_UID>_<hash value>
        - Example: /phm_50_294239429842

        Constraint: Process UIDs should be unique across AR packages.
        Hint: UID here refers to the field which is configured in execution editor from Adaptive studio.

    Option 3: (alternative for option 1)
        Naming of shared memory is the hash value (uint64_t type) on:
         - Process AR package Path
         - Instance Specifier Path
    
        - Template: /phm_<hash value>
        - Example: /phm_8349823429

        Constraint: Tooling check is needed to ensure unique path. EcuCfg handling is to be checked for this case.

    Option 4: (currently implemented)
        Naming of shared memory is applied using process name, supervised entity id and port prototype name.
    
        - Template: /phm_<processname>_<supervised_entity_id>_<port_prototype_name>
        - Example: /phm_phm_se0Normal_299653193_Prototype0

    General constraints: 
        - The complete name of shared memory cannot exceed 255 characters. (including / and NULL termination)
        - Shared memory name should fit to NAME_MAX, PATH_MAX from target platform.

    Summary:
        - Option 4 is used as current design.
        - Alternative options need to be evaluated based on uniqueness of shared memory path.
        - In order to implement alternative options, availability of concept and features from EXM and Security is 
          required.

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

.. des_dec:: Proxy Skeletopn Concurrency
   :id: DD_PHM_PROXY_SKELETON_CONCURRENCY
   :status: accepted
   :relates_to: SC_ARA_PHM_RECOVERY-NOTIFICATION, PUB_ARA_PHM_RECOVERYACTION

    Proxy Skeletons can be created with different concurrency configuration 
    
      Option 1: (preferred)
        For every service, Create number of threads equal to number of available cores.
          - Advantages:
            - multiple notifications can be sent simultaneously.
            - RPC can still be blocking at STM side.
          - Disadvantages:
            - In case of creating multiple Recovery action ports then a huge number of threads can be created
              which negatively impacts scalability of resource consumption.
            - High resource consumption.

      Option 2:
        For every service. Create only 1 thread 
          - Advantages:
            - Low resource consumption.
            - No thread handling at user side required.
          - Disadvantages:
            - Blocking implementation of RecoveryHandler method can delay notifications in case of multiple 
              failures, higher probability of timeout.

    Rationale: 
      - Because STM is using a blocking call anyways then using multiple threads shall reduce the probablity 
        that notification call is blocked by STM.
