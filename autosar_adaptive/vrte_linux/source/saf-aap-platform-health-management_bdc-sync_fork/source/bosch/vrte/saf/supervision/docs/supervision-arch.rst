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
   
   .. _supervision-time-diagram:

   Timing diagram
   """"""""""""""

   Alive Supervision timing diagram:

   .. uml:: alive-timing-evaluation.puml


****************
Design Decisions
****************

.. des_dec:: DataLossEvent
   :id: DD_DATA_LOSS_EVENT
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   A data loss event which might be reported from a checkpoint event or process state event to a supervision shall be 
   handled in the following way:

   - update from checkpoint event or process state event: Check for potential data loss event and don't reset it.
   - cyclic evaluation: Forward the error to the supervision via incorrect status, afterwards healing of the data loss event is allowed.
   - During data loss, local supervision forwards supervision type of the last supervision update that failed to be inserted into the buffer.

   If data loss event occurs in any state (including Deactivated state), supervision state is updated to expired state during cyclic evaluation.
   Reason: Since Platform Health Management is used for safety related functionality according to ISO26262, the fault should lead to a safe state which is failing of the supervision.

   Clock error: If an error is detected in monotonic system clock, alive/deadline/logical supervisions cannot be 
   evaluated correctly. This clock error is treated as data loss event. Triggering watchdog is not needed explicitly 
   for this clock error because triggering watchdog is implicitly considered via local supervision, global supervision 
   and notification.

   .. verify:: DataLossEvent VC
      :id: VC_DD_DATA_LOSS_EVENT
      :status: accepted

      #. Report valid checkpoint data to checkpoint based supervisions
      #. The related checkpoint based supervisions, local and global supervision are in status OK
      #. Report checkpoint data loss to checkpoint based supervisions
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

   The HealthMonitoring requirements do not specify if the supervisions shall be implement event or time based.
   In this project it was decided to do the evaluation in a dedicated daemon due to that reason the decision was taken for
   a time based evaluation in order to avoid often context switches of processes in case many checkpoints are reported within a project.

   Therefore the supervision with except of local supervision shall be:
   - triggered for evaluation in a given daemon cycle time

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

   The referenced Adaptive Autosar specifictions (Health Monitoring, Platform Health Management) do not specify a
   start condition for the supervisions (Alive, Deadline, Logical). Derived from the :ref:`mode-dependency-concept` concept,
   supervisions will start with kRunning timestamp (process context). The supervision parameters are dependent on the
   mode as described in the Adaptive Autosar requirements.

.. des_dec:: Stop of supervisions
   :id: DD_SUPERVISION_STOP
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   The referenced Adaptive Autosar specifictions (Health Monitoring, Platform Health Management) do not specify a
   stop condition for the supervisions (Alive, Deadline, Logical). Derived from the :ref:`mode-dependency-concept` concept,
   supervisions will stop with either SigTerm timestamp (EXM context) or Exit timestamp (EXM context) in case of self termination.
   For the supervision this means in detail:
     
   - Alive Supervision: Alive Reference Cycle in which SigTerm request (timestamp based) was received is ignored.
   - Deadline Supervision: Deadline Supervision in which SigTerm request (timestamp based) was received is ignored.
   - Logical Supervision: Supervision of an Graph is done till the SigTerm request (timestamp based) was received, reported checkpoints after the SigTerm request are ignored.

.. des_dec:: Logging of Function Group State
   :id: DD_SUPERVISION_LOGGING_FUNCTION_GROUP_STATE
   :status: draft
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   Events which are logged by the supervisions e.g. state changes (correct -> incorrect), will additionally log for
   which Function Group State the event occured.
   In order to save memory and code complexity the Function Group States will simply logged as Execution Management IDs,
   instead of human readable Autosar pathes to the Function Group State.
   The ID needs to be translated via a Execution Management log.

.. des_dec:: Moving Global Supervision to STOPPED in case of history buffer overflow
   :id: DD_SUPERVISION_GLOBAL_HISTORY_BUFFER_OVERFLOW
   :status: accepted
   :relates_to: SC_BOSCH_VRTE_SAF_SUPERVISION

   If a history buffer overflow is detected in a Global Supervision, the Global Supervision is moved directly to
   STOPPED state in the next evaluation. It shall be logged that the state change occurred due to the buffer overflow.

   .. verify:: Global Supervision History Buffer Overflow VC
      :id: VC_DD_SUPERVISION_GLOBAL_HISTORY_BUFFER_OVERFLOW
      :status: accepted

      Boundary Test:

      History Buffer is filled to maximum capacity -> no history buffer overflow -> No move to STOPPED

      #. Cause as many local supervision status changes as there is space in the global supervision history buffer (no state changes that cause a move to STOPPED)
      #. Verify that during the next evaluation of Global Supervision it *does not* move to STOPPED state

      History buffer is filled to maximum capacity + 1 -> history buffer overflow -> Move to STOPPED
      
      #. Cause as many local supervision status changes as there is space in the global supervision history buffer (no state changes that cause a move to STOPPED)
      #. Cause one more local supervision status change
      #. Verify that during the next evaluation of Global Supervision *it does* move to STOPPED state with log "history buffer overflow"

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
