###########
Supervision
###########

.. sw_comp:: Supervision
   :id: SC_BOSCH_VRTE_SAF_SUPERVISION
   :status: accepted

   The 'supervision' Software Component collects all supervision functionalities of the Health Monitoring Module from
   Adaptive Autosar, as these functionalities are tightly affecting each other. In addition to functional complexity
   in the referenced version is low enough to group them into one Software Component.

   The main design pattern for this Software Component is oriented on the Observer pattern. The full flexibility
   of the Observer pattern is not required, as the fixed data flow between the supervisions is expected to be stable,
   meaning each observer type has typically one observable type.
   The benefits are seen in the flexibility of the amount of observers and that polling of all objects can be avoided.
   Only objects that received data will forward it to their corresponding observers.

   The connection between Global- and Local Supervision breaks this pattern on intend, since evaluation shall be
   done for a configurable cycle time (ASWS_HM_00214), which is expected to be slower than the event based local
   supervision.

   .. uml:: supervision.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::supervision::Alive`
   - :cpp:class:`bosch::vrte::saf::supervision::Deadline`
   - :cpp:class:`bosch::vrte::saf::supervision::Logical`
   - :cpp:class:`bosch::vrte::saf::supervision::Local`
   - :cpp:class:`bosch::vrte::saf::supervision::Global`


   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::supervision::ISupervision`
   - :cpp:class:`bosch::vrte::saf::supervision::ICheckpointSupervision`
   - :cpp:class:`bosch::vrte::saf::supervision::Alive`
   - :cpp:class:`bosch::vrte::saf::supervision::Deadline`
   - :cpp:class:`bosch::vrte::saf::supervision::Logical`
   - :cpp:class:`bosch::vrte::saf::supervision::Local`
   - :cpp:class:`bosch::vrte::saf::supervision::Global`
   - :cpp:class:`bosch::vrte::saf::supervision::ProcessStateTracker`

   .. _seq-supervisions-process-update:

   Update Process Data
   """""""""""""""""""
   .. uml:: seq-phm-supervisions-process-update.puml

   .. _seq-supervisions-checkpoint-update:

   Update Checkpoint Data
   """"""""""""""""""""""
   .. uml:: seq-phm-supervisions-checkpoint-update.puml

   .. _seq-icheckpointsupervision-evaluate:

   Evaluate ICheckpointSupervisions
   """"""""""""""""""""""""""""""""
   .. uml:: seq-phm-icheckpoint-supervisions-evaluate.puml

   .. _seq-local-evaluate:

   Evaluate Local Supervision
   """"""""""""""""""""""""""
   .. uml:: seq-phm-local-supervision-evaluate.puml

   .. _seq-global-evaluate:

   Evaluate Global Supervision
   """""""""""""""""""""""""""
   .. uml:: seq-phm-global-supervision-evaluate.puml

   References:
      - :ref:`Send supervision error information<recovery-notification-send>`

   .. _supervision-state-machine-overview:

   State machine overview
   """"""""""""""""""""""

   +-----------------------------------------------+--------------------------------------------------+-------------------------------------------------+
   || Checkpoint Supervisions                                                                                                                           |
   +-----------------------------------------------+--------------------------------------------------+-------------------------------------------------+
   || Alive Supervision                            || Deadline Supervision                            || Logical Supervision                            |
   +===============================================+==================================================+=================================================+
   | .. uml:: alive-supervision-state-machine.puml | .. uml:: deadline-supervision-state-machine.puml | .. uml:: logical-supervision-state-machine.puml |
   +-----------------------------------------------+--------------------------------------------------+-------------------------------------------------+
   | **Local Supervision**                                                                                                                              |
   +----------------------------------------------------------------------------------------------------------------------------------------------------+
   | .. uml:: local-supervision-state-machine.puml                                                                                                      |
   |    :align: center                                                                                                                                  |
   +----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Global Supervision**                                                                                                                             |
   +----------------------------------------------------------------------------------------------------------------------------------------------------+
   | .. uml:: global-supervision-state-machine.puml                                                                                                     |
   |    :align: center                                                                                                                                  |
   +----------------------------------------------------------------------------------------------------------------------------------------------------+
   
   Alive Timing diagrams
   """""""""""""""""""""
   - :ref:`Alive timing diagram for normal reference cycle<alive-timing-evaluation-normal-ref-cycle>`
   - :ref:`Alive timing diagram for small reference cycle<alive-timing-evaluation-small-ref-cycle>`
   - :ref:`Alive timing diagram for large reference cycle<alive-timing-evaluation-large-ref-cycle>`

   Deadline Timing diagrams
   """"""""""""""""""""""""
   - :ref:`Deadline timing diagram for running process<deadline-timing-evaluation-process-running>`
   - :ref:`Deadline timing diagram for restarted process with error<deadline-timing-evaluation-process-restart-error>`
   - :ref:`Deadline timing diagram for restarted process with ok<deadline-timing-evaluation-process-restart-ok>`
   - :ref:`Deadline timing diagram for multiple processes<deadline-timing-evaluation-multi-process>`

   Logical Timing diagrams
   """""""""""""""""""""""
   - :ref:`Logical timing diagram for running process<logical-timing-evaluation-process-running>`
   - :ref:`Logical timing diagram for restarted process<logical-timing-evaluation-process-restart>`
   - :ref:`Logical timing diagram for multiple processes<logical-timing-evaluation-multi-process>`

   Global Timing diagrams
   """"""""""""""""""""""
   - :ref:`Global timing diagram for single function group state<global-timing-evaluation-no-fun-grp-change>`
   - :ref:`Global timing diagram for changed function group state<global-timing-evaluation-fun-grp-change>`

   Graphs
   """"""
   - :ref:`Logical graph example<logical-graph-example>`

   Process Execution Error
   """""""""""""""""""""""
   The ProcessExecutionError is optionally configured for a supervised process as part of the StartupConfiguration.
   In case of a STOPPED Global Supervision the ProcessExecutionError of the process that caused the failure, shall be sent via RecoveryHandler invocation to STM.
   The "process that caused the failure" is defined in the following way:

      - Alive supervision: The process that is supervised by the Alive supervision.
      - Deadline Supervision:

         - min error: The process that reports the target checkpoint
         - max error: The process that reports the target checkpoint
         - consecutive source error: The process that reports the source checkpoint

      - Logical Supervision: The process that reported the invalid checkpoint (invalid transition, invalid initial checkpoint).
      - Local Supervision: The ProcessExecutionError of the first elementary supervision that caused the Local Supervision to switch to EXPIRED sate.
      - Global Supervision: The ProcessExecutionError of the first Local Supervision that caused the Global Supervision to switch to EXPIRED/STOPPED state.

   Phm will send a predefined ProcessExecutionError (currently 0) in case of Supervision failures due to internal errors such as:
      - History Buffer overflow
      - Shared Memory Overflow
      - Integer Overflows

   In case no ProcessExecutionError is configured for the supervised process, the default ProcessExecutionError 0 will be sent to STM.

****************
Design Decisions
****************

.. des_dec:: DataLossEvent
   :id: DD_DATA_LOSS_EVENT
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   If data loss from checkpoint event or process state event or clock error occurs in any state (including 
   Deactivated state), supervision state is updated to expired state during cyclic evaluation.
   Reason: Since Platform Health Management is used for safety related functionality according to ISO26262, the fault 
   should lead to a safe state which is failing of the supervision.

   Hint: Data loss refers to buffer overflow, ipc error, invalid clock and so on.

   .. verify:: DataLossEvent VC
      :id: VC_DD_DATA_LOSS_EVENT
      :status: accepted

      #. Report valid checkpoint data to checkpoint based supervisions
      #. The related checkpoint based supervisions, local and global supervision are in status OK
      #. Report data loss from checkpoint event to checkpoint based supervisions
      #. The related checkpoint based supervisions and local are in status Expired and the global supervision is either in status Expired or Stopped
      #. Report data loss from process state event to checkpoint based supervisions
      #. The related checkpoint based supervisions and local are in status Expired and the global supervision is either in status Expired or Stopped
      #. Report data loss from clock error to checkpoint based supervisions
      #. The related checkpoint based supervisions and local are in status Expired and the global supervision is either in status Expired or Stopped

.. des_dec:: HealingOfCheckpointBasedSupervision
   :id: DD_HEAL_CP_SUPERVISION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   Checkpoint based supervisions (Alive, Deadline, Logical) are implemented according to Health Monitoring and Platform 
   Health Monitoring requirements. In the Health Monitoring requirements only a in/correct state exists.
   In combination with the Local Supervision requirements from Platform Health Monitoring a in/active state depending
   on the mode is added.
   These requirements will be combined and limit the healing of Checkpoint Based supervision. Once they reach a debounced
   error state (Expired) healing will only be allowed by deactivating the supervision (Deactivated).

   Reason: With introduction of the Supervision Mode dependent Supervisions, healing for all states becomes more 
   complex. In order to reduce the complexity the needs of checkpoint based Supervisions and Local Supervision are combined.

   .. verify:: HealingOfCheckpointBasedSupervision VC
      :id: VC_DD_HEAL_CP_SUPERVISION
      :status: accepted

      #. Report valid supervision checkpoint data to checkpoint based supervisions
      #. The related checkpoint based, local and global supervisions are in status correct / OK
      #. Report checkpoint data that causes an error within the checkpoint based supervision (incorrect state)
      #. The related checkpoint based, local and global supervisions are in status incorrect / not OK
      #. Report valid checkpoint data to checkpoint based supervisions
      #. The related checkpoint based, local and global supervisions remain in status incorrect / not OK
      #. De- and Reactivate the checkpoint based supervisions
      #. The related checkpoint based, local and global supervisions are in status correct / OK

.. des_dec:: LocalSupervisionInitialization
   :id: DD_LOCAL_SUPERVISION_INITIALIZATION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   Initialization of local supervision status is done in the constructor of local supervision class.  This constructor
   initialization can have only one initialization state.  Supervision mode dependent initialization is not considered 
   because initialization phase is not considered in 22-11. Currently LOCAL_STATUS_DEACTIVATED is considered as 
   initialization state because this state is aligned with global supervision initialization state.

   .. verify:: LocalSupervisionInitialization VC
      :id: VC_DD_LOCAL_SUPERVISION_INITIALIZATION
      :status: accepted

      #. Start supervision
      #. The local supervision and global supervision are in status DEACTIVATED

.. des_dec:: SupervisionEvaluation
   :id: DD_SUPERVISION_EVALUATION
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   The HealthMonitoring requirements do not specify if the supervisions are implemented using event-based or time-based 
   triggers. The supervision implementation methodology shall be chosen here.

   Potential Alternatives:

      Option 1: (preferred)
         - Time-based implementation for evaluation of supervisions. The supervision is triggered for evaluation in a 
           given daemon cycle time.

      Option 2: 
         - Event-based implementation for evaluation of supervisions. The supervision is triggered for evaluation when
           a checkpoint event or process event is received.

   Rationale for selecting option 1:
      - Option 1 is selected due to following reasons.
         - In this project it was decided to do the evaluation in a dedicated daemon. Due to this reason, the decision 
           was taken for a time-based evaluation in order to avoid often context switches of processes in case many 
           checkpoints are reported within a project. (performance) 

   .. verify:: SupervisionEvaluation VC
      :id: VC_DD_SUPERVISION_EVALUATION
      :status: accepted

      #. Report valid checkpoint data to checkpoint based supervisions
      #. The related local and global supervision is in status OK
      #. Report checkpoint data that causes an error within the checkpoint based supervision (incorrect state)
      #. Don't trigger the evaluation of the supervisions
      #. All states are still correct and OK
      #. Trigger the evaluation of supervisions
      #. States are now incorrect, Expired (Local Supervision), Expired or Stopped (Global Supervision)

.. des_dec:: Start of Supervisions
   :id: DD_SUPERVISION_START
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   The referenced Adaptive Autosar specifications (Health Monitoring R21-11, Platform Health Management R21-11) do not specify a
   start condition for the supervisions (Alive, Deadline, Logical). Derived from the :ref:`mode-dependency-concept` concept,
   supervisions will start with kRunning timestamp (process context). The supervision parameters are dependent on the
   mode as described in the Adaptive Autosar requirements.

   Hint: Autosar specification for Platform Health Management R22-11 specifies start of supervision in requirement 
   SWS_PHM_01331.

   .. verify:: Start of Supervisions VC
      :id: VC_DD_SUPERVISION_START
      :status: accepted

      #. Start a process which has a configured alive supervision.
      #. The related alive supervision switches to OK.
      #. Don't report any alive checkpoint.
      #. The related alive supervision switches to FAILED.

.. des_dec:: Stop of supervisions
   :id: DD_SUPERVISION_STOP
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   The referenced Adaptive Autosar specifications (Health Monitoring R21-11, Platform Health Management R21-11) do not specify a
   stop condition for the supervisions (Alive, Deadline, Logical). Derived from the :ref:`mode-dependency-concept` concept,
   supervisions will stop with either SigTerm timestamp (EXM context) or Exit timestamp (EXM context) in case of self termination.
   The state of elementary supervision is set to Deactivated to stop the elementary supervision.
   For the supervision this means in detail:

   - Alive Supervision: Alive Reference Cycle in which SigTerm request (timestamp based) was received is ignored.
   - Deadline Supervision: Deadline supervision is done till the SigTerm request (timestamp based) was received. 
     Reported checkpoints after the SigTerm request are ignored.
   - Logical Supervision: Supervision of an Graph is done till the SigTerm request (timestamp based) was received. 
     Reported checkpoints after the SigTerm request are ignored.

   Note: In case Sigterm request and checkpoint have exactly the same timestamp, the Sigterm request takes precedence.

   Hint: Autosar specification for Platform Health Management R22-11 specifies stop of supervision in requirement 
   SWS_PHM_01333.

.. des_dec:: Logging of Function Group State
   :id: DD_SUPERVISION_LOGGING_FUNCTION_GROUP_STATE
   :status: draft
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   Events which are logged by the supervisions e.g. state changes (correct -> incorrect), will additionally log for
   which Function Group State the event occured.
   In order to save memory and code complexity the Function Group States will simply logged as Execution Management IDs,
   instead of human readable Autosar pathes to the Function Group State.
   The ID needs to be translated via a Execution Management log.

.. des_dec:: Keep expiration timer running in case of FG State changes
   :id: DD_SUPERVISION_GLOBAL_EXPIRATION_TIMER_FUNC_GROUP_CHANGES
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   The Global Supervision is in state EXPIRED in a function group state A that has a non-zero expiration timeout configured.
   When the function group states changes to another state B with a different expiration timeout configured, the Global Supervision expiration timer is
   not being reset but continues running.

   .. verify:: Keep expiration timer running in case of FG State changes VC
      :id: VC_DD_SUPERVISION_GLOBAL_EXPIRATION_TIMER_FUNC_GROUP_CHANGES 
      :status: accepted

      #. Configure a two function group states with different expiration timeouts
      #. Cause Global Supervision to move to expired in the first function group state
      #. Before the expiration timeout is reached, switch the function group state
      #. Verify that the timer is not reset, but continues running until the expiration timeout of the new function group state is reached 

.. des_dec:: Forward default supervision type to STM in case of internal error
   :id: DD_SUPERVISION_GLOBAL_STOPPED_INTERNAL_ERROR_SUPERVISION_TYPE
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   In case a Global Supervision is moved to STOPPED state in response to an internal error (data corruption or history buffer overflow), 
   we specify the supervision type `Alive Supervision` in the `SupervisionErrorInfo` structure.
   There is no specific rationale for choosing `Alive Supervision` over any other supervision type.

.. des_dec:: Intermediate Global Supervision state transitions
   :id: DD_SUPERVISION_GLOBAL_TRANSITIONS
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   The following transitions are not directly possible:
      DEACTIVATED -> FAILED,
      DEACTIVATED -> EXPIRED,
      DEACTIVATED -> STOPPED,
      OK -> STOPPED,

   Instead these transitions will always go through one or more intermediate states first when the associated process is (re-)started, i.e.
      DEACTIVATED -> OK -> FAILED,
      DEACTIVATED -> OK -> EXPIRED,
      DEACTIVATED -> OK -> STOPPED,
      OK -> FAILED/EXPIRED -> STOPPED,

**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_SUPERVISION" in satisfied_by
   :style: table
   :columns: id;content

*********
Tested by
*********

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_SUPERVISION" in tests
   :style: table
   :columns: id;status
