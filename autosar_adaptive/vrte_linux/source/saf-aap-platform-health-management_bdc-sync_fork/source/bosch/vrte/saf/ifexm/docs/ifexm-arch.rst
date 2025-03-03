###################################
Interface Execution Manager (IfExm)
###################################

.. sw_comp:: Interface Execution Manager
   :id: SC_BOSCH_VRTE_SAF_IFEXM
   :status: accepted

   The software component 'interface execution manager' read process state updates via exm library. The following
   information is distributed within the PHM daemon via the observer pattern (SupervisedEntityIfDaemon and
   ICheckpointSupervisions are informed):

      - Function Group State
      - Process State (spawn, kRunning, sigterm, exit)

   .. uml:: ifexm.puml

   **Provided Interface**:

   - :cpp:class:`bosch::vrte::saf::ifexm::ProcessStateReader`
   - :cpp:class:`bosch::vrte::saf::ifexm::ProcessState`

   **Detailed Design**:

   - :cpp:class:`bosch::vrte::saf::ifexm::ProcessStateReader`
   - :cpp:class:`bosch::vrte::saf::ifexm::ProcessState`

   .. _initialize-process-state-reader:

   Initialize Process State Reader
   """""""""""""""""""""""""""""""
   .. uml:: ifexm-init-process-state-reader.puml

   .. _distribute-process-state-information:

   Distribute Process State Information
   """"""""""""""""""""""""""""""""""""
   .. uml:: ifexm-distribute-process-states.puml

   References:
      - :ref:`Activate Supervised Entity Interface<seq-activate-supervised-entity-interface>`.

***************************
Design Decisions
***************************

.. des_dec:: Distribute Process state information via Observer pattern
   :id: DD_INTERFACE_EXM_OBSERVER_PATTERN
   :status: accepted
   :relates_to:
      SC_BOSCH_VRTE_SAF_IFEXM,
      SC_BOSCH_VRTE_SAF_SUPERVISION

   The PHM shall be able to start/stop supervision depending on a function group state as explained within the
   :ref:`mode-dependency-concept` concept. Since it was decided to do de/activate supervisions on process basis e.g.
   start alive supervision 'Alive A1' for 'Process A' once it reports 'kRunning'. The activation condition of a
   supervision gets highly supervision specific e.g.:

      - Alive A1 active when
         - One of the referenced Function Group State is active
            - FG1 - State A
            - FG1 - State B
            - FG1 - State C
         - All of the following process reported kRunning
            - Proc A
      - Deadline D1 active when
         - One of the referenced Function Group State is active
            - FG1 - State C
         - All of the following process are spawned
            - Proc A
      - Deadline D2 active when
         - One of the referenced Function Group State is active
            - FG2 - State B
            - FG2 - State C
         - All of the following process are spawned
            - Proc C
            - Proc D

   This lead to the decision that:

      - Supervision shall store their respectivate activation conditions.
      - Need to be informed about process state changes.

   The information distribution shall be done as observer pattern (only update observers that required the information).

   Disgarded alternative:

   Central coordinator, which de/activates the supervision based upon the process state. Since the activation condition
   get highly specific loading the required information for one central coordinator gets too complex. With the choosen
   approach the problem can be divided into small pieces.

***************************
Satisfies Requirements
***************************

.. needtable::
   :filter: type == "sw_req" and "SC_BOSCH_VRTE_SAF_IFEXM" in satisfied_by
   :style: table
   :columns: id;content

***************************
Tested by
***************************

.. needtable::
   :filter: type == "test_spec" and "SC_BOSCH_VRTE_SAF_IFEXM" in tests
   :style: table
   :columns: id;status
