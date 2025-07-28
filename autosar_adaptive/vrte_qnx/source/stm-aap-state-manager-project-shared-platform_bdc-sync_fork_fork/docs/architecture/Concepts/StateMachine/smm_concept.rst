.. _state_machine_manager_concept:

State Machine Manager concept
------------------------------

The *StateMachineManager* Software component (:need:`SC_STM_SMM`) needs to interact with the rest of the STM sub-components based on 
the parsed ARXML project configuration and active *StateMachineState* requests coming from external or internal requesters, as well as 
recovery actions due to error codes.

The following sections shall explain how the :need:`SC_STM_SMM` interacts with the rest of the STM.

SMM interaction - overview
---------------------------

--------------------------------------
Before StateMachine implementation
--------------------------------------

The interaction between all STM sub-components is currently based on events, which are sent and received among the STM sub-components.

A rough overview can be seen in the following component diagram:

.. uml:: diagrams/component/components_interaction_rough_overview.puml

--------------------------------------
After StateMachine implementation
--------------------------------------

The responsibility of the *StateMachineManager* is to receive *StateMachineState* requests, and to orchestrate based on the *ActionItems* from 
that *StateMachineState* the needed further requests to *FunctionGroupStates*, *OSM states* or other *StateMachines*, and synchronize their 
state transition responses. 

In order to guarantee that *FunctionGroups* and *OSM states* change their state only within a synchronize *StateMachineState* 
transition, adjustments in the interaction between the existing sub-components has to be done in such a way, that the *StateMachineManager* 
coordinates the requests and responses from those transitions. See also :need:`DD_SMM_INTERACTION`.

**Rationale**: this implies that direct *FunctionGroupState* requests coming from other interfaces or sub-components shall no more be possible, 
otherwise the risk for **ambiguity** is very high. Assuming the configuration for the following table, any isolated *FunctionGroupState* request 
to *DefaultFG::On* cannot really define if *S_1* or *S_2* shall be requested. Therefore, the *FGM* sub-component shall listen to *FunctionGroupState* 
requests, **only** if they come from the *StateMachineManager*. 

+-----------------------+------------------------+
| **StateMachineState** | **FunctionGroupState** |
+=======================+========================+
| S_1                   | **DefaultFG::On**      |
+                       +------------------------+
|                       | UpdateFG::On           |
+-----------------------+------------------------+
| S_2                   | **DefaultFG::On**      |
+                       +------------------------+
|                       | UpdateFG::Off          |
+-----------------------+------------------------+

A split in the existing communication between the STM components is needed, so that events sent by the interfaces are only 
recognized by the *SMM* (:need:`SC_STM_SMM`).

.. uml:: diagrams/activity/smm_communication_idea.puml

The overview of the new components and the impacted existing components can be seen in the next diagram.

.. uml:: diagrams/component/smm_interaction_overview.puml

A detailed interaction between the *SMM* and the rest of the STM components is depicted in the following chapters.

---------------------------------------------------
Hierarchical StateMachineState transition requests
---------------------------------------------------

The hierarchical StateMachineState transitions can be done only by the *Controller*. The logic is as follows:

.. uml:: diagrams/activity/hierarchical_sm_transition_decision.puml

See also the chapter *Controlling multiple StateMachine Instances* in the 23-11 specifications.

.. _state_machine_controller_agent_partial_examples:

Examples SMM and StateMachineState requests
--------------------------------------------

.. note:: The following diagrams in this subchapter are partial examples.

The following diagrams show only dedicated interactions between Controller and Agents, as well as between simultaneous StateMachineState 
requests coming from different AUTOSAR applications.

The complete use-cases like Startup phase, update session via UCM interaction, etc. are depicted in :ref:`StateMachine use cases<state_machine_use_cases>`.

A detailed information about the StateMachineService interface can be found in :ref:`StateMachineService documentation<state_machine_service_concept>`.

--------------------------------
Example StateMachine "Agent_01" 
--------------------------------

This example shows the very basic StateMachineState transition performed by the :need:`SC_STM_SMM`. 

.. warning::
    Please note that this is only an example of one single Agent (StateMachine). In a real AUTOSAR project, the StateMachine "Controller"
    has to exist as well, and has to be initialized before any Agent.

+------------------+-----------------------+------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**     |
+==================+=======================+========================+
| Agent_01         | S_Off (FinalMode)     | DefaultFG::Off         |
+                  +                       +------------------------+
|                  |                       | PlatformFG::Off        |
+                  +-----------------------+------------------------+
|                  | S_On (InitialMode)    | DefaultFG::On          |
+                  +                       +------------------------+
|                  |                       | SYNC                   |
+                  +                       +------------------------+
|                  |                       | PlatformFG::On         |
+                  +-----------------------+------------------------+
|                  | S_Calibrate           | DefaultFG::Calibrate   |
+                  +                       +------------------------+
|                  |                       | SYNC                   |
+                  +                       +------------------------+
|                  |                       | PlatformFG::Calibrate  |
+------------------+-----------------------+------------------------+

Look up table Agent_01

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 1000    | S_Off         | S_On        |
+---------+---------------+-------------+
| 1000    | S_On          | S_Off       |
+---------+---------------+-------------+
| 1001    | S_On          | S_Calibrate |
+---------+---------------+-------------+

.. uml:: diagrams/sequence/example_agent01_sync.puml

---------------------------------------------------------
Example StateMachines "Agent_01", "Agent_02", "Agent_03"
---------------------------------------------------------

This example shall depict the :need:`SC_STM_SMM` behavior while executing several StateMachineState transitions in parallel.

.. note::
    Please note that this is only an example of one single Agent (StateMachine). In a real AUTOSAR project, the StateMachine "Controller"
    has to exist as well, and has to be initialized before any Agent.

+------------------+-----------------------+------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**     |
+==================+=======================+========================+
| Agent_02         | S_Off (FinalMode)     | FG10::Off              |
+                  +                       +------------------------+
|                  |                       | FG11::Off              |
+                  +-----------------------+------------------------+
|                  | S_On (InitialMode)    | FG10::On               |
+                  +                       +------------------------+
|                  |                       | FG11::On               |
+                  +-----------------------+------------------------+
|                  | S_Calibrate           | FG10::Calibrate        |
+                  +                       +------------------------+
|                  |                       | FG11::Calibrate        |
+------------------+-----------------------+------------------------+

Look up table Agent_02

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 2000    | S_Off         | S_On        |
+---------+---------------+-------------+
| 2001    | S_On          | S_Off       |
+---------+---------------+-------------+
| 2002    | S_On          | S_Calibrate |
+---------+---------------+-------------+

+------------------+-----------------------+------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**     |
+==================+=======================+========================+
| Agent_03         | S_Off (FinalMode)     | FG20::Off              |
+                  +-----------------------+------------------------+
|                  | S_On (InitialMode)    | FG20::On               |
+                  +-----------------------+------------------------+
|                  | S_Calibrate           | FG20::Calibrate        |
+------------------+-----------------------+------------------------+

Look up table Agent_03

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 3000    | S_Off         | S_On        |
+---------+---------------+-------------+
| 3001    | S_On          | S_Off       |
+---------+---------------+-------------+
| 3002    | S_On          | S_Calibrate |
+---------+---------------+-------------+

.. uml:: diagrams/sequence/example_multiple_agents.puml

.. _example_controller_agents_interaction:

-----------------------------------------------------------
Example StateMachines "Controller", "Agent_01", "Agent_02"
-----------------------------------------------------------

This example shall illustrate the interaction between *Controller* and *Agents*, as well as how the :need:`SC_STM_SMM` handles hierarchical 
StateMachineState transition requests.

.. note:: Please note that this is also a partial example, since several mandatory StateMachineStates are omitted.

+------------------+-------------------------+------------------------------+
| **StateMachine** | **StateMachineState**   | **ActionItemList**           |
+==================+=========================+==============================+
| Controller       | S_Off (FinalMode)       | MachineFG::Shutdown          |
+                  +                         +------------------------------+
|                  |                         | Agent_01::stop               |
+                  +                         +------------------------------+
|                  |                         | Agent_02::stop               |
+                  +-------------------------+------------------------------+
|                  | S_Startup (InitialMode) | MachineFG::Startup           |
+                  +                         +------------------------------+
|                  |                         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | Agent_01::start              |
+                  +                         +------------------------------+
|                  |                         | Agent_02::stop               |
+                  +-------------------------+------------------------------+
|                  | S_Full                  | MachineFG::Startup           |
+                  +                         +------------------------------+
|                  |                         | Agent_01::start              |
+                  +                         +------------------------------+
|                  |                         | Agent_02::start              |
+                  +-------------------------+------------------------------+
|                  | S_Calibrate             | MachineFG::Startup           |
+                  +                         +------------------------------+
|                  |                         | Agent_02::stop               |
+                  +                         +------------------------------+
|                  |                         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | Agent_01::start(S_Calibrate) |
+------------------+-------------------------+------------------------------+

Look up table Controller

+---------+---------------+-------------+
| trigger | current state | next state  |
+=========+===============+=============+
| 100     | S_Startup     | S_Calibrate |
+---------+---------------+-------------+
| 101     | S_Startup     | S_Full      |
+---------+---------------+-------------+
| 100     | S_Full        | S_Calibrate |
+---------+---------------+-------------+

.. uml:: diagrams/sequence/example_controller_agents.puml


