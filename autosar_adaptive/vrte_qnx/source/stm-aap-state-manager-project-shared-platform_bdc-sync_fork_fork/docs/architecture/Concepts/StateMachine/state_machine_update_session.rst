.. _state_machine_update_session:

SMM during an Update Session
------------------------------

.. note:: 
    - AUTOSAR 23-11 leaves on purpose the implementation needed by the :need:`SC_STM_SMM` during an update session unspecified.
    - Only the update session phases are defined, and some important constraints in chapter "StateMachine support for Update and Configuration Management". 
    - Therefore this chapter is based on the AUTOSAR 23-11 but also defines the project specific solutions taken for the xAAP platform.

.. warning::
    - During an Update Session, STM needs to reload the new configuration set by the user. This may cause usage of dynamic heap allocation. The amount of memory needed for the new configuration brought by the Update Session can differ case to case depending on the project specific solution.
    - According to AUTOSAR specifications, UpdateRequest::PrepareUpdate, UpdateRequest::VerifyUpdate, and UpdateRequest::PrepareRollback interfaces are specified to use vector and string. This may cause usage of dynamic heap allocation.


Needed service interfaces:

- :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST`, used by the UCM.
- :need:`SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE`, used by the SMControllApplication.

.. uml:: diagrams/component/updateallowedserviceif.puml


.. _state_machine_update_session_smm_vs_controller:

------------------------------------------
SMM vs Controller during an update session 
------------------------------------------

.. note:: It is paramount to understand the roles of the Controller and the :need:`SC_STM_SMM` during an update session.

The :need:`SC_STM_SMM` overtakes the control of all *StateMachineState* transitions since the *RequestUpdateSession* is granted 
until the *StopUpdateSession* is requested. During all that time the *Controller* is *freezed*.

In case of a *ResetMachine* the *Controller* performs the first *StateMachineState* transition and gives the control 
back to the :need:`SC_STM_SMM`.

.. uml:: diagrams/activity/smm_vs_controller_update_session.puml

-----------------------------
Starting an update session
-----------------------------

Requesting an update session is done by the *UCM* via the :need:`PUB_ARA_STM_REQUESTUPDATE` and verified with the *SMControllApplication* via 
the :need:`SC_PLUGIN_INTERFACE_UPDATE_ALLOWED_SERVICE`.

.. note:: Please read the following diagram together with the AUTOSAR SWS_StateManagement 23-11 in order to fully understand this new approach.

The configuration of the two service interfaces will not be covered in this chapter, since both follow the ara::com service interface approach
as any other service interface.

**Deviation to SWS_SM_00646**

See please rational for :need:`SWS_SM_00646` deviation in :ref:`StopUpdateSession()<stopupdatesession_deviation>` section.


**Example for configuration**

.. uml:: diagrams/sequence/ucm_startupdatesession.puml


-----------------------------------------------------------
Configuring not updatable FunctionGroups 
-----------------------------------------------------------

The xAAP STM solution provides the possibility to define which FunctionGroups shall under any circumstance not be updated during an 
update session. A possible example could be the *MachineFG* FunctionGroup.

.. note:: Please note, that the usage of the "blacklist" is a mandatory attribute to be configured.

In order to activate this functionality the FunctionGroup names have to be added in the ARXML model as semi-colon-separated list.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>  <--- mandatory name
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="STM">                    
                    <SD GID="rejectUpdateFGList">FG1;FG2;FG3</SD>   <--- not updatable FunctionGroups
                </SDG>

..

**Expected reaction**

Once the *UCM* sends the list of *FunctionGroups* as parameter from the *PrepareUpdate()*, *VerifyUpdate()* or *PrepareRollback()* APIs,
*STM* will reject the call if the list contains at least one of the *FunctionGroup* names configured as "*rejectUpdateFGList*".

.. _state_machine_prepare_update_rollback:

-----------------------------------------------------------
PrepareUpdate and PrepareRollback during an update session
-----------------------------------------------------------

Once the update session is officially accepted, the *UCM* can perform at any time and several times the *PrepareUpdate()* and *PrepareRollback()* 
requests. For the *State Manager* these calls mean that each affected (to be modified/deleted) *FunctionGroup* has to go to the *Off* state. 
The *UCM* lists all *FunctionGroups* as parameter to the *PrepareUpdate()* and *PrepareRollback()* methods. 

**UCM used APIs**

- :need:`PUB_ARA_STM_PREPAREUPDATE`
- :need:`PUB_ARA_STM_PREPAREROLLBACK`

**Convertion of FunctionGroups to StateMachines**

Inferring the affected *StateMachine(s)* based on the list of *FunctionGroup(s)* has no ambiguity, since of :need:`SWS_SM_CONSTR_00018`, 
:need:`SWS_SM_CONSTR_00013` and the fact that the *UCM* has to send always the list of all *FunctionGroups* from the *SoftwareCluster* to be updated.

**Mandatory StateMachineStates - ARXML configuration**

.. _deviation_prepare_update_prepare_rollback:

.. warning::
    **DEVIATION from AUTOSAR 23-11 for SWS_SM_CONSTR_00021 and SWS_SM_CONSTR_00023**

    AUTOSAR expects that the ARXML configuration from each *StateMachine* contains one *StateMachineState* with the Shortname *PrepareUpdate* 
    (:need:`SWS_SM_CONSTR_00021`) and *PrepareRollback* (:need:`SWS_SM_CONSTR_00023`).

    But to identify *StateMachineStates* via attributes (metadata) instead of hard-coded ShortNames is the trend for AUTOSAR 24-11 
    (see AR-121304). It is much efficient, less error prune and clearer to the configurator. 


In the xAAP solution the Shortname of each *StateMachineState* is free to choose in each project. Each *StateMachine* has to define a 
*StateMachineState* for the purpose of prepare to update and prepare for rollback by setting specific roles via attributes: "PrepareUpdate" 
(:need:`SWS_SM_EXT_CONSTR_00002`) and "PrepareRollback" (:need:`SWS_SM_EXT_CONSTR_00004`).

.. note:: 
    Since the purpose of the *PrepareUpdate* and *PrepareRollback* *StateMachineStates* is very similar to the *FinalState*, it is 
    perfectly possible, that the same *StateMachineState* is of type *FinalState*, *PrepareUpdate* and *PrepareRollback*.

Here an example:

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="Agent1">                
                    <SDG GID="Functionality_Type">
                        <SD GID="">Agent</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        ...
                        <SD GID="">S_PrepareForUpdate</SD>      <-- Example with specific state for PrepareUpdate
                        <SD GID="">S_PrepareForRollback</SD>    <-- Example with specific state for PrepareRollback
                        ...
                        <SD GID="">S_Off</SD>
                    </SDG>
                    <SDG GID="PrepareUpdate">                   <-- mandatory attribute SWS_SM_EXT_CONSTR_00002
                        <SD GID="">S_PrepareForUpdate</SD>
                    </SDG>
                    <SDG GID="PrepareRollback">                 <-- mandatory attribute SWS_SM_EXT_CONSTR_00004
                        <SD GID="">S_PrepareForRollback</SD>
                    </SDG>
                    <SDG GID="FinalMode">                       <-- mandatory attribute SWS_SM_EXT_CONSTR_00008
                        <SD GID="">S_Off</SD>
                    </SDG>
                    ...
                </SDG>
                <SDG GID="Agent2">
                    <SDG GID="Functionality_Type">
                        <SD GID="">Agent</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        ...
                        <SD GID="">S_Off</SD>       <-- Example for reusing the S_Off state for several purposes
                        ...
                    </SDG>
                    <SDG GID="PrepareUpdate">       <-- mandatory attribute SWS_SM_EXT_CONSTR_00002
                        <SD GID="">S_Off</SD>
                    </SDG>
                    <SDG GID="PrepareRollback">     <-- mandatory attribute SWS_SM_EXT_CONSTR_00004
                        <SD GID="">S_Off</SD>
                    </SDG>
                    <SDG GID="FinalMode">           <-- mandatory attribute SWS_SM_EXT_CONSTR_00008
                        <SD GID="">S_Off</SD>
                    </SDG>
                </SDG>
            </SDG>
            ...
        </ADMIN-DATA>

..

**Example for configuration of StateMachines affected by Update Session**

+------------------+----------------------------------------+------------------------+
| **StateMachine** | **StateMachineState**                  | **ActionItemList**     |
+==================+========================================+========================+
| agent_01         | S_Off (FinalState),                    | FG50::Off              |
+                  +                                        +------------------------+
| (SWCluster_01)   | (PrepareUpdate), (PrepareRollback)     | FG60::Off              |
+                  +----------------------------------------+------------------------+
|                  | S_On (InitialMode)                     | FG50::On               |
+                  +                                        +------------------------+
|                  |                                        | SYNC                   |
+                  +                                        +------------------------+
|                  |                                        | FG60::On               |
+                  +----------------------------------------+------------------------+
|                  | S_Verify                               | FG50::Verify           |
+                  +                                        +------------------------+
|                  | (VerifyUpdate)                         | SYNC                   |
+                  +                                        +------------------------+
|                  |                                        | FG60::Verify           |
+                  +----------------------------------------+------------------------+
|                  | S_Minimal                              | FG50::On               |
+                  +                                        +------------------------+
|                  |                                        | FG60::Off              |
+------------------+----------------------------------------+------------------------+

+------------------+----------------------------------------+------------------------+
| **StateMachine** | **StateMachineState**                  | **ActionItemList**     |
+==================+========================================+========================+
| agent_02         | S_Off (FinalState)                     | FG1000::Off            |
+                  +                                        +------------------------+
| (SWCluster_01)   |                                        | FG2000::Off            |
+                  +----------------------------------------+------------------------+
|                  | S_On (InitialMode)                     | FG1000::On             |
+                  +                                        +------------------------+
|                  |                                        | FG2000::On             |
+                  +----------------------------------------+------------------------+
|                  | S_PersistAndShutdown                   | FG1000::PersistData    |
+                  +                                        +------------------------+
|                  |                                        | FG2000::PersistData    |
+                  +                                        +------------------------+
|                  |                                        | SYNC                   |
+                  +                                        +------------------------+
|                  |                                        | FG1000::Off            |
+                  +                                        +------------------------+
|                  | (PrepareUpdate)                        | FG2000::Off            |
+                  +----------------------------------------+------------------------+
|                  | S_VerifyState                          | FG1000::Verify         |
+                  +                                        +------------------------+
|                  | (VerifyUpdate)                         | FG2000::Verify         |
+                  +----------------------------------------+------------------------+
|                  | S_SafeOff                              | FG1000::SafeMode       |
+                  +                                        +------------------------+
|                  | (PrepareRollback)                      | FG2000::SafeMode       |
+                  +                                        +------------------------+
|                  |                                        | SYNC                   |
+                  +                                        +------------------------+
|                  |                                        | FG1000::Off            |
+                  +                                        +------------------------+
|                  |                                        | FG2000::Off            |
+------------------+----------------------------------------+------------------------+

**Example with UCM sending a FunctionGroup list for PrepareUpdate() and PrepareRollback()**

.. note:: Note that the PrepareUpdate and PrepareRollback sequence diagrams are identical from the *StateManagement* perspective.

.. uml:: diagrams/sequence/ucm_prepareupdate_preparerollback_part1.puml
.. uml:: diagrams/sequence/ucm_prepareupdate_preparerollback_part2.puml

-----------------------------------------
VerifyUpdate during an update session
-----------------------------------------

.. note:: 
    Please refer to the explanations in the previous section for *PrepareUpdate* and *PrepareRollback*.
    See :ref:`PrepareUpdate and PrepareRollback<state_machine_prepare_update_rollback>`.

**UCM used API**

- :need:`PUB_ARA_STM_VERIFYUPDATE`

.. _deviation_verify_update:

**Mandatory StateMachineState - ARXML configuration**

.. warning:: **DEVIATION from AUTOSAR 23-11 for SWS_SM_CONSTR_00022**. Please read the rationale in the previous section.

In the xAAP solution the *Shortname* of each *StateMachineState* is free to choose in each project. Each *StateMachine* has to define a 
*StateMachineState* for the purpose of verify the update by setting the specific role: "VerifyUpdate" (:need:`SWS_SM_EXT_CONSTR_00003`).

Here an example:

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME> <-- 
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="Agent1">                
                    <SDG GID="Functionality_Type">
                        <SD GID="">Agent</SD>
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        ...
                        <SD GID="">S_VerifyUpdate</SD>
                        ...
                    </SDG>
                    <SDG GID="VerifyUpdate">                   <-- mandatory attribute SWS_SM_EXT_CONSTR_00003
                        <SD GID="">S_VerifyUpdate</SD>
                    </SDG>
                    ...
                </SDG>
            </SDG>
            ...
        </ADMIN-DATA>

..

**Example for configuration of StateMachines affected by Update Session**

See previous section :ref:`PrepareUpdate and PrepareRollback<state_machine_prepare_update_rollback>`.

**Example with UCM sending a FunctionGroup list for VerifyUpdate**

.. uml:: diagrams/sequence/ucm_verifyupdate_part1.puml
.. uml:: diagrams/sequence/ucm_verifyupdate_part2.puml

------------------------------------------
StopUpdateSession during an update session
------------------------------------------

This call signals the termination of the update session.

**UCM used API**
- :need:`PUB_ARA_STM_STOPUPDATE`


.. _stopupdatesession_deviation:

**Rational for deviation to AUTOSAR 23-11**

.. warning:: **DEVIATION from AUTOSAR 23-11 for :need:`SWS_SM_00646`**. See AR-122515. 

The *StopUpdateSession()* is the last call done by the *UCMS* during an update session. This means, that from that moment on, the 
*StateManagement* needs to "re-activate" the responsibilities of the *Controller*, as well as to ensure, that all blocked Service interfaces
due to the update session activity are unblocked.

The remaining question is: at the end of the update session ... which *StateMachineState* shall the *Controller* and each *Agent* transit to?

**AUTOSAR 23-11 :need:`SWS_SM_00646`** says that the *Controller* shall return to the *StateMachineState* which was running when the *RequestUpdateSession()* 
was granted.

Raised questions:

- What will happen if that *StateMachineState* does no longer exists after the update?
- If the *Controller* has to perform :need:`SWS_SM_00646` where the *StateMachineState* defines as *ActionItem* e.g. "AgentX.start()"; any running Agent in "*VerifyUpdate*" will remain in that *StateMachineState*, since *SWS_SM_00612* will not request any transition.

.. warning:: 
    Summary: the :need:`SWS_SM_00646` cannot guarantee that the *Controller* can bring the *StateManagement* to the same point previous to the update session.

The following sections depict the xAAP solution for the *StopUpdateSession* (:need:`SWS_SM_EXT_00646`).

**Mandatory StateMachineState - ARXML configuration**

The *Controller* (and only the *Controller*!) has to define a *StateMachineState* for the purpose to transit to it once the *StopUpdateSession()* 
is performed. This *StateMachineState* shall be marked with the "**AfterUpdate**" attribute (:need:`SWS_SM_EXT_CONSTR_00001`).

.. note::
    Please note that during an update session the configuration for the *Controller* shall also be updated if needed.

    Examples:
    
    - *MachineFG* *FunctionGroupStates* were added or removed (except for the mandatory *FunctionGroupStates*, :need:`TPS_MANI_01330`)
    - Agents were added/removed --> all *ActionItemLists* from the *Controller* have to contain only the existing agents.
    - The integrator/update-manager has to ensure that there is a *Controller's StateMachineState* marked as *AfterUpdate*.

Here an example:

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="Agent1">                
                    <SDG GID="Functionality_Type">
                        <SD GID="">Controller</SD>              <-- only needed for the Controller
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        ...
                        <SD GID="">S_OtherState</SD>
                        ...
                    </SDG>
                    <SDG GID="AfterUpdate">                   <-- mandatory attribute SWS_SM_EXT_CONSTR_00001
                        <SD GID="">S_OtherState</SD>
                    </SDG>
                    ...
                </SDG>
            </SDG>
            ...
        </ADMIN-DATA>

..


**Partial example for Controller configuration**

The *S_OtherState* marked as *AfterUpdate* state will ensure that once the *StopUpdateSession()* is called, the *Controller* will set 
the *MachineFG* as well as each *Agent* in a well defined state.

+------------------+-----------------------+------------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**           |
+==================+=======================+==============================+
| Controller       | S_Off                 | MachineFG::Off               |
+                  +                       +------------------------------+
|                  |                       | Agent_01::stop               |
+                  +                       +------------------------------+
|                  |                       | Agent_02::stop               |
+                  +-----------------------+------------------------------+
|                  | S_On (InitialMode)    | MachineFG::Startup           |
+                  +                       +------------------------------+
|                  |                       | SYNC                         |
+                  +                       +------------------------------+
|                  |                       | Agent_01::start              |
+                  +                       +------------------------------+
|                  |                       | Agent_02::start              |
+                  +-----------------------+------------------------------+
|                  | S_OtherState          | MachineFG::Running           |
+                  +                       +------------------------------+
|                  | (AfterUpdate)         | Agent_01::stop               |
+                  +                       +------------------------------+
|                  |                       | Agent_02::start(S_On)        |
+------------------+-----------------------+------------------------------+


.. uml:: diagrams/sequence/ucm_stopupdatesession.puml


.. _update_session_restart:

-----------------------------------------
ResetMachine during an update session
-----------------------------------------

Since the UCMS can request to reset the adaptive machine in the middle of an update session, the *StateManagement* has to be 
prepared for that, so that even after the restart, the update session can proceed without any issue. Therefore additional 
mechanisms like persisting data and timeout-handling have to be considered.

.. warning:: please note that this section is designed to support unwanted hard-resets as well.

.. note:: 
    In general, the scope of the ResetMachine encloses a Shutdown-phase and a Startup-phase. 
    Where the Shutdown-phase is driven by the *MachineFG::Restart* and not the *MachineFG::Shutdown*.
    See also :need:`SWS_SM_EXT_00077` and :need:`SWS_SM_EXT_00078`.

The *ResetMachine()* call is only valid while an update session is on going. The *Controller* is at that moment 
*freezed* and the :need:`SC_STM_SMM` is the one, which shall process the restart of the adaptive machine. See more in the 
upper session :ref:`SMM vs. Controller overview<state_machine_update_session_smm_vs_controller>`.

.. note::
    Once the adaptive machine is restarted, the *SMM* continues with the control, and the *Controller* is still partially **freezed**.

**Mandatory StateMachineState before Restart - ARXML configuration**

In order to process the required *ActionList* for the restart, its StateMachineState shall be identifiable with the 
"**RestartState**" attribute (:need:`SWS_SM_EXT_CONSTR_00005`). (See also AR-122607)

.. note::
    Please note that the *RestartState* attribute as well as the *AfterUpdate* attribute are unique for the *Controller*.

Here an example:

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="Agent1">                
                    <SDG GID="Functionality_Type">
                        <SD GID="">Controller</SD>              <-- only needed for the Controller
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        ...
                        <SD GID="">S_RestartSystem</SD>
                        ...
                    </SDG>
                    <SDG GID="RestartState">                   <-- mandatory attribute SWS_SM_EXT_CONSTR_00005
                        <SD GID="">S_RestartSystem</SD>
                    </SDG>
                    ...
                </SDG>
            </SDG>
            ...
        </ADMIN-DATA>

..

**Startup scenario after restart of the adaptive machine**

1. The ExecutionManagement daemon will be started and it will automatically start MachineFG::Startup.
2. The StateManagement daemon is part of the MachineFG::Startup.
3. Some of the StateManagement SwComponents recognize that an update session is ongoing (e.g. :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST` and :need:`SC_STM_SMM`)

- **Challenges**
    - the *Controller* may have in its new *InitMode* ActionList new installed Agents. Therefore the *Controller* should not "just process" the *ActionList*, since the impacted *Agents* shall be started first in the *VerifyState* after the *UCMS* requests the *VerifyUpdate()* call.
    - since the *Controller*'s *InitialMode* is freezed, then only the *MachineFG::Startup* transition is performed, but how to ensure that the *UCMS* process will be started if it is not part of the *MachineFG::Startup*?
        - Note: the *UCMS* process is not identifiable neither by the *StateManagement* nor by the *ExecutionManagement* (no specific *SwClusterAffiliation*)

.. note:: 
    Only the project specific *Integrator* knows the name of the process doing the role of the *UCMS*
    and to which *FunctionGroupState(s)* it is assigned to.

.. warning::
    Without the *UCMS* been started after the restart of the adaptive machine, the update session cannot continue, additionally 
    the *StateManagement* is blocking any other external requests, since the Agents were not yet started and the *Controller*'s 
    interface is **freezed**.

The following 2 options are considered at this moment.

**########################### OPTION 1 ###########################**

**Mandatory StateMachineState after Restart - ARXML configuration**

To solve the upper problem, a well identifiable *StateMachineState* is needed, so that the :need:`SC_STM_SMM` can perform its *ActionList*
after a (unwanted) restart.

The Integrator has then the control at configuration level to define which *FunctionGroup* or *Agent* shall be started, so that the *UCMS*
process is guaranteed to be spawned, as well as ensure that the rest of the *Agents* remain stopped.

Here an example:

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDG GID="StateMachineDefinitions">
                <SDG GID="Agent1">                
                    <SDG GID="Functionality_Type">
                        <SD GID="">Controller</SD>              <-- only needed for the Controller
                    </SDG>
                    <SDG GID="StateMachineStateDefinitions">
                        ...
                        <SD GID="">S_StartupAfterRestart</SD>
                        ...
                    </SDG>
                    <SDG GID="ContinueUpdate">                  <-- mandatory attribute SWS_SM_EXT_CONSTR_00006
                        <SD GID="">S_StartupAfterRestart</SD>
                    </SDG>
                    ...
                </SDG>
            </SDG>
            ...
        </ADMIN-DATA>

..

The table also shows an example, where **more Agents are now installed** after the restart was triggered by the *UCMS*.
The example assumes that the *Agent_01* contains the *UCMS* process. The Integrator starts *Agent_01* only in the *S_Minimal* 
state, where only the *UCMS* process will be started (via *FG50::On*), and leave the rest of the *Agents* stopped. 

+------------------+-------------------------+------------------------------+
| **StateMachine** | **StateMachineState**   | **ActionItemList**           |
+==================+=========================+==============================+
| Controller       | S_Off                   | MachineFG::Off               |
+                  +                         +------------------------------+
|                  |                         | Agent_01::stop               |
+                  +                         +------------------------------+
|                  |                         | Agent_02::stop               |
+                  +                         +------------------------------+
|                  |                         | **Agent_03::stop**           |
+                  +                         +------------------------------+
|                  |                         | **Agent_04::stop**           |
+                  +-------------------------+------------------------------+
|                  | S_On (InitialMode)      | MachineFG::Startup           |
+                  +                         +------------------------------+
|                  |                         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | Agent_01::start              |
+                  +                         +------------------------------+
|                  |                         | **Agent_03::start**          |
+                  +                         +------------------------------+
|                  |                         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | Agent_02::stop               |
+                  +                         +------------------------------+
|                  |                         | **Agent_04::stop**           |
+                  +-------------------------+------------------------------+
|                  | S_OtherState            | MachineFG::Running           |
+                  +                         +------------------------------+
|                  | (AfterUpdate)           | Agent_01::start              |
+                  +                         +------------------------------+
|                  |                         | Agent_02::start(S_On)        |
+                  +                         +------------------------------+
|                  |                         | **Agent_03::stop**           |
+                  +                         +------------------------------+
|                  |                         | **Agent_04::start(S_Full)**  |
+                  +-------------------------+------------------------------+
|                  | S_RestartSystem         | Agent_01::stop               |
+                  +                         +------------------------------+
|                  | (RestartState)          | Agent_02::stop               |
+                  +                         +------------------------------+
|                  |                         | **Agent_03::stop**           |
+                  +                         +------------------------------+
|                  |                         | **Agent_04::stop**           |
+                  +                         +------------------------------+
|                  |                         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | MachineFG::Restart           |
+                  +                         +------------------------------+
|                  |                         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | MachineFG::RestartOS         |
+                  +-------------------------+------------------------------+
|                  | S_StartupAfterRestart   | MachineFG::Startup           |
+                  +                         +------------------------------+
|                  |(ContinueUpdate)         | SYNC                         |
+                  +                         +------------------------------+
|                  |                         | Agent_01::start(S_Minimal)   |
+                  +                         +------------------------------+
|                  |                         | Agent_02::stop               |
+                  +                         +------------------------------+
|                  |                         | **Agent_03::stop**           |
+                  +                         +------------------------------+
|                  |                         | **Agent_04::stop**           |
+------------------+-------------------------+------------------------------+

**Relevant persistent data**

- The persisted *update_session* flag can inform if an update session is active even after a restart (including unwanted restart).
- To persist the impacted *Agents* is not necessary because:
    - the Integrator has fully control of the *ActionList* "*ContinueUpdate*" to be processed after a (unwanted) restart.
    - once the *StopUpdateSession* is requested, there is no need to know which Agents were impacted during the update session, since the *Controller* will perform the ActionList from the *StateMachineState* "*AfterUpdate*".


**########################### OPTION 2 ###########################**

**SMM performing a partial InitMode from Controller's ActionList**

Preconditions:
- Once the *RequestUpdateSession()* is granted, the *ActionList* from the *Controller*'s *InitMode* shall be persisted.
- During each *PrepareUpdate()* and *PrepareRollback()* call, the name of the affected Agents and FunctionGroups shall be persisted.

   - Note: the *VerifyUpdate()* list is not useful for "Option 2".

Startup after restart:

4. :need:`SC_STM_SMM` continues blocking the *Controller* and its interface.
5. :need:`SC_STM_SMM` retrieves the (new) *ActionList* marked as *InitalMode* from the *Controller*.
    
.. warning::
    After the restart the *Controller*'s *InitialMode* *ActionList* may be different! 
    - More or less Agents could be present, 
    - Agents could have a specific state to be started, 
    - SYNC or SLEEP elements added or removed, etc.

6. :need:`SC_STM_SMM` starts processing *ActionItem* after *ActionItem* from the *InitialMode* ActionList following the following rules:
    - if the FunctionGroup was in the persisted *ActionList* (see precondition 1), and is not in the persisted *FunctionGroups* from precondition 2, the ActionItem shall be executed.
        - It is not relevant if the FunctionGroupState is different. since this FunctionGroup was not updated.
    - if the Agent was in the persisted *ActionList* (see precondition 1), and is not in the persisted Agents from precondition 2, the ActionItem shall be executed.
        - It is not relevant if the Agent has a different action (stop, or start with other state), since this Agent was not updated.
    - any *SYNC* and *SLEEP* element can be processed as per the "new" *ActionList*.

**Problems with this option**
- It cannot be guaranteed that the *UCMS* process will be started, since the it is uncertain if the *UCMS* was started during the *Controller*'s *InitialMode* *ActionList* or later on via another Agent and *Controller*'s *StateMachineState*.

.. note:: Option 1 solves all current problems, but increases ARXML configuration effort.

**########################### ResetMachine solution ###########################**

*Option 1* remains the current solution, which can ensure a proper *ResetMachine()* workflow in the scope of an update session (see 
:need:`SWS_SM_EXT_CONSTR_00006` and AR-122647).

The following diagram shows the main parts of the *ResetMachine* workflow using *Option 1*.

.. uml:: diagrams/sequence/ucm_resetmachine.puml

.. _update_session_timeouts:


-------------------------------------------------------------------------------------
Handling NmNetworkHandler changes and RequestState requests during an update session
-------------------------------------------------------------------------------------

This chapter summarizes the expected reactions from the *StateManagement* when incoming requests from the *NetworkManager* 
(via :need:`SC_PLUGIN_INTERFACE_NETWORK_STATE`) or any *Application* (via :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`) before,
during and after an update session occurs.

Here an overview:

+------------------+-------------------------------------------------------------------------------------+------------------+
| **StateMachine** | **Condition to block incoming requests**                                            | **Comment**      |
+==================+=====================================================================================+==================+
| Controller       | update_session == true & (controller_fully_blocked OR controller_partially_blocked) | See *Note_1*     |
+------------------+-------------------------+-----------------------------------------------------------+------------------+
| Agent            | StateMachine == state marked as *PrepareUpdate* & update_session == true            | See *Note_2*     |
+                  +-------------------------+-----------------------------------------------------------+                  +
|                  | StateMachine == state marked as *VerifyUpdate* & update_session == true             |                  |
+                  +-------------------------+-----------------------------------------------------------+                  +
|                  | StateMachine == state marked as *PrepareRollback* & update_session == true          |                  |
+                  +-------------------------+-----------------------------------------------------------+                  +
|                  | StateMachine == state marked as *FinalMode* & update_session == true                |                  |
+------------------+-------------------------+-----------------------------------------------------------+------------------+

**Note_1:**

- The *Controller* is **partially blocking** incoming requests between the *RequestUpdateSession()* is granted until any other *UpdateRequest* method call is requested by *UCMS*, since any *Shutdown* or *Restart* not coming from the *UCMS* should be rejected.
- The *Controller* is **fully blocking** incoming requests once any *UpdateRequest* method call different to *RequestUpdateSession()* is requested (after the update session is granted) and until the *StopUpdateSession()* comes or the update session timeout elapses.
    - This also includes the restart of the Adaptive Machine due to *ResetMachine()* or unwanted restart during an update session.

**Note_2:**

- The *Agent* is **fully blocking** incoming requests in any of the mentioned *StateMachineStates* in the table above.

The following diagram shows some examples for accepting as well as ignoring incoming requests.

.. uml:: diagrams/sequence/ucm_blocking_incoming_requests.puml

.. _update_session_timeouts_concept:

--------------------------------------------
Internal timeout during the UpdateSession 
--------------------------------------------

It is important that an update session does not enter a dead-lock. Some examples could be:

- The *StateManagement* is indefinitely waiting for some ActionItem(s) to be processed and the *UCM* cannot proceed with the next method call.
- The *UCM* started an update session but did not continue, so that the *StateManagement* is indefinitely waiting for the next "never coming" method call.

These problems can be solved by implementing a single timeout handling on the *StateManagement* side. 
See :need:`DD_PLUGIN_INTERFACE_UPDATE_REQUEST_TIMEOUT_HANDLING` for further details.

**Global update session timeout**

A *global-update-session-timeout* for monitoring the time between a successful *UpdateRequest::RequestUpdateSession()* call (update session 
granted) and the *UpdateRequest::StopUpdateSession()* has to be set.

.. warning:: 
    - If the *global-update-session-timeout* elapses during an *UCM* method call the return value will be *kRejected*.
    - But if it elapses between *UCM* method calls, the *UCM* will not be notified that the *UpdateSession* was "cancelled"!
    - *UCM* will notice that the update session is no longer active once the next *UpdateRequest* method call returns *kRejected*, 
    - as well as when the next request to *RequestUpdateSession()* is accepted, instead of returning *kRejected* or *kNotAllowedMultipleUpdateSessions*.

**Configuring update session timeout in ARXML**

The *global-update-session-timeout* is configured in the ARXML as *shutdownPreventionTimeout*.
Please see more information also under :ref:`configuration_and_integration<generic_module_instantiation_config>`.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="STM">                    
                    <SD GID="shutdownPreventionTimeout">600</SD>        <--- mandatory timeout value in seconds
                </SDG>

..

**Global update session timeout robust against machine reset**

In order to ensure that the timer continuous its countdown-task even after a reset of the adaptive machine, its value has to be 
periodically persisted.

.. note:: each 10 minutes the current timer-value based on the **shutdownPreventionTimeout** shall be persisted.

**Timeouts implementation in the current project example**

.. uml:: diagrams/sequence/ucm_timeouts_concept.puml