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

The responsibility of the *StateMachineManager* is to receive *StateMachineState* requests, and to orchestrate based on the *ActioItems* from 
that *StateMachineState* the needed further requests to *FunctionGroupStates*, *OSM states* or other *StateMachines*, and synchronize their 
state transition reponses. 

In order to guarantee that *FunctionGroups*, *Component states* and *OSM states* change their state only within a synchronize *StateMachineState* 
transition, adjustments in the interaction between the existing sub-components has to be done in such a way, that the *StateMachineManager* 
coordinates the requests and responses from those transitions. See also :need:`DD_SMM_INTERACTION`.

**Rationale**: this implies that direct *FunctionGroupState* requests comming from other interfaces or sub-components shall no more be possible, 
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



SMM and StateMachineState requests
---------------------------------------

Based on AUTOSAR 22-11 the new way of requesting information or state transition to StateMachines is done via the *StateMachine* service 
interface, which contains the Method *RequestState(TransitionRequestType StateMachineState)*. See :need:`SWS_SM_91022` and :need:`SWS_SM_91023`.

.. note:: 
    (from :need:`TPS_MANI_01391`) In particular, the State Management accepts requests for state changes in two different flavors
    
    - “triggers” (i.e. request for a state change from select functional clusters), modeled by mean of meta-class StateManagementRequestTrigger, see section 10.14.2.1.
    - “errors” (i.e. error report from a functional cluster), modeled by means of meta-class StateManagementRequestError, see section 10.14.2.2.
    
For each *StateMachine* parsed from the project configuration, a *ServiceInstance* of the *StateMachineService* is provided (provided Port :need:`SWS_SM_91021`).
See :need:`PUB_ARA_STM_REQUESTSTATE_STATEMACHINESTATE`, :need:`SC_PLUGIN_INTERFACE_STATE_MACHINE_SERVICE`, :need:`DD_TRIGGER_OR_ERROR_FOR_EVENT_HANDLER_DATA_EVENT`.

-----------------------------------------------
Example ActionItem FunctionGroupState and Sync
-----------------------------------------------

+------------------+-------------+-----------------------+------------------------+
| **StateMachine** | **Trigger** | **StateMachineState** | **ActionItemList**     |
+==================+=============+=======================+========================+
| SM_Core          |  ev_On      | S_On                  | DefaultFG::On          |
+                  +             +                       +------------------------+
|                  |             |                       | UpdateFG::On           |
+                  +             +                       +------------------------+
|                  |             |                       | SYNC                   |
+                  +             +                       +------------------------+
|                  |             |                       | PlatformFG::On         |
+------------------+-------------+-----------------------+------------------------+

.. uml:: diagrams/sequence/requeststate_fg_sync.puml

-----------------------------------------------
Example ActionItem StateMachine start and stop
-----------------------------------------------

+------------------+-------------+-----------------------+------------------------+
| **StateMachine** | **Trigger** | **StateMachineState** | **ActionItems**        |
+==================+=============+=======================+========================+
| SM_Core          |  ev_S_INIT  | S_INIT                | DefaultFG::On          |
+                  +             +                       +------------------------+
|                  |             |                       | SM_1::Start            |
+------------------+-------------+-----------------------+------------------------+
| SM_1             |  ev_On      | S_On (init mode)      | FG1::On                |
+------------------+-------------+-----------------------+------------------------+

.. uml:: diagrams/sequence/requeststate_fg_sm.puml

SMM and Startup
----------------

.. warning:: The Startup concept is still under analyze...

**TODO** prepare some design decisions. Defining an init StateMachine(s), which should start without waiting at any trigger, are needed.

-----------------------------------------------
Example Startup sequence at SMM level
-----------------------------------------------

+------------------+----------+-------------+-----------------------+----------------------------+
| **StateMachine** | **Type** | **Trigger** | **StateMachineState** | **ActionItems**            |
+==================+==========+=============+=======================+============================+
| SM_Core          | FGM      | ev_S_INIT   | S_INIT (init mode)    | MachineFG::Startup         |
+------------------+----------+-------------+-----------------------+----------------------------+
|                  |          |             |                       | PlatformFG::On             |
+------------------+----------+-------------+-----------------------+----------------------------+
|                  |          |             |                       | SYNC                       |
+------------------+----------+-------------+-----------------------+----------------------------+
|                  |          |             |                       | SM_1::Start                |
+------------------+----------+-------------+-----------------------+----------------------------+
|                  |          |             |                       | SM_OSM_1::ev_S_RUN         |
+------------------+----------+-------------+-----------------------+----------------------------+
| SM_1             | FGM      | ev_On       | S_On (init mode)      | FG1::On                    |
+------------------+----------+-------------+-----------------------+----------------------------+

.. note:: ActionItem for StateMachine:StateMachineState will we added to AUTOSAR 23-11!

+------------------+----------+------------------------+------------------+---------------+
| **StateMachine** | **Type** | **Trigger**            | **CurrentState** | **NextState** |
+==================+==========+========================+==================+===============+
| SM_OSM_1         | OSM      |                        |                  |               |
+------------------+----------+------------------------+------------------+---------------+
|                  |          | EV_FGM_STARTUP_SUCCESS | S_INIT           | S_RUN         |
+------------------+----------+------------------------+------------------+---------------+

.. uml:: diagrams/sequence/smm_startup.puml


SMM and the UpdateRequest interface
-------------------------------------

The *UCM* interaction with *STM* via the *UpdateRequest* happens only during an update session. Here both *FunctionGroupStates* and *OSM* states are
impacted. With the *StateMachine* approach, also other *StateMachines* may be impacted.

.. note:: 

    Important constraints and remarks: 

    - the *UpdateSession* is based on *SoftwareClusters*
    - *FunctionGroups* cannot be referenced into more than one *StateMachine*. :need:`SWS_SM_CONSTR_00013`
    - *FunctionGroups* cannot belong to more than one *SoftwareCluster*.
        - while it is possible to reuse a *Function Group* across different software components, it cannot belong to multiple *SoftwareClusters* at the same time.
        - this is because each *SoftwareCluster* represents a distinct set of software components and dependencies, and the same *FunctionGroup* cannot be shared across
           different *SoftwareClusters* without causing conflicts and issues.
    - *StateMachines* could mix *FunctionGroups* from different *SoftwareClusters*
        - the configurator has to carefully design which *FunctionGroups* belong to which *StateMachines*.
    - Each *StateMachine* should have a *StateMachineState* *Off*, where all *FunctionGroups* are set to *Off*. --> **TODO follow within AUTOSAR last decisions**
        - needed for :need:`PUB_ARA_STM_PREPAREUPDATE`, :need:`PUB_ARA_STM_PREPAREROLLBACK`
        - event "*Trigger*" for requesting the *Off* *StateMachineState*
    - Each *StateMachine* should have a *StateMachineState* Verify, where all *FunctionGroups* are set to *Verify*. --> **TODO follow within AUTOSAR last decisions**
        - needed for :need:`PUB_ARA_STM_VERIFYUPDATE` 
        - event "*Trigger*" for requesting the *Verify* *StateMachineState*
    - A *StateMachineState* can be empty (no ActionItemList).

-----------------------------
Starting an update session
-----------------------------

Since AUTOSAR 22-11 configuring all *StateMachines* from STM is responsibility from the configurator. Assuming that there is an OSM *StateMachine* 
configured, transiting to an *Update* state could be configured as follows. See also :need:`PUB_ARA_STM_REQUESTUPDATE`.

**Example for configuration**

+------------------+------------------------+--------------------+---------------+
| **StateMachine** | **Trigger**            | **CurrentState**   | **NextState** |
+==================+========================+====================+===============+
| SM_OSM_1         | EV_EH_START_UPDATE     | S_RUN              | S_UPDATE      |
+                  +------------------------+--------------------+---------------+
|                  | EV_EH_START_UPDATE     | S_DIAGNOSTIC       | S_UPDATE      |
+                  +------------------------+--------------------+---------------+
|                  | EV_FGM_STARTUP_SUCCESS | S_INIT (init mode) | S_RUN         |
+                  +------------------------+--------------------+---------------+
|                  | <other Trigger>        | S_RUN              | S_DIAGNOSTIC  |
+------------------+------------------------+--------------------+---------------+

.. uml:: diagrams/sequence/ucm_startupdatesession.puml

-----------------------------------------------------------
PrepareUpdate and PrepareRollback during an update session
-----------------------------------------------------------

Once the update session is officially accepted, the *UCM* can perform at any time and several times the *PrepareUpdate()* and *PrepareRollback()* 
requests. For the State Manager these calls mean that each affected (to be modified/deleted) *FunctionGroup* has to go to the *Off* state. 
The *UCM* lists all *FunctionGroups* as parameter to the *PrepareUpdate()* and *PrepareRollback()* methods. 

.. note:: 

    **APPROACH USING FUNCTION-GROUPS**

    Since the UCM sends a list of FunctionGroups. Then the *UpdateRequest* implemented by :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST`
    would forward the *FunctionGroup* names, and the :need:`SC_STM_SMM` should infer the affected *StateMachines*, requests the state *OFF* for each 
    *StateMachine*, and properly interact with the *EH_PluginThread*, which should stop the provided *StateMachineService* for the affected *StateMachines*.


.. warning:: 
    Before the *StateMachine* approach it was expected that the *UCM* lists **always** all the *FunctionGroups* from the affected *SoftwareCluster*.
    With the new *StateMachine* concept, it may be possible to add *FunctionGroups* from other *SoftwareCluster*, e.g. containing *StateMachineAgents*,
    which controlls other *StateMachines* from other *SoftwareClusters*.

**Example for configuration of StateMachines affected by Update Session**

+---------------------+------------------+--------------------+------------------+---------------+-------------------------+
| **SoftwareCluster** | **StateMachine** | **Trigger**        | **CurrentState** | **NextState** | **FunctionGroupStates** |
+=====================+==================+====================+==================+===============+=========================+
| SWCL_1              | SM_1             | ev_Off             | S_On             | S_Off         | FG1::Off FG2::Off       |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | ev_Off             | S_Verify         | S_Off         | FG1::Off FG2::Off       |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | ev_Verify          | S_Off            | S_Verify      | FG1::Verify FG2::Verify |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | EV_EH_AFTER_UPDATE | S_Off            | S_On          | FG1::On FG2::On         |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | EV_EH_AFTER_UPDATE | S_Verify         | S_On          | FG1::On FG2::On         |
+                     +------------------+--------------------+------------------+---------------+-------------------------+
|                     | SM_2             | ev_Off             | S_On             | S_Off         | FG3::Off FG4::Off       |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | ev_Off             | S_Verify         | S_Off         | FG3::Off FG4::Off       |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | ev_Off             | S_Calibrate      | S_Off         | FG3::Off FG4::Off       |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | ev_Verify          | S_Off            | S_Verify      | FG3::Verify FG4::Verify |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | EV_EH_AFTER_UPDATE | S_Off            | S_On          | FG3::On FG4::On         |
+                     +                  +--------------------+------------------+---------------+-------------------------+
|                     |                  | EV_EH_AFTER_UPDATE | S_Verify         | S_Calibrate   | FG3::On FG4::Calibrate  |
+---------------------+------------------+--------------------+------------------+---------------+-------------------------+

**Example with UCM sending a FunctionGroup list for PrepareUpdate() and PrepareRollback()**

.. uml:: diagrams/sequence/ucm_prepareupdate_fg_list.puml

-----------------------------------------
VerifyUpdate during an update session
-----------------------------------------

Once the update session is officially accepted, the *UCM* can perform at any time and several times the *VerifyUpdate()* 
request. For the State Manager this call means that each affected (modified/added) *FunctionGroup* has to go to the *Verify* state. 
The *UCM* lists all impacted *FunctionGroups* as parameter to the *VerifyUpdate()* method. 

.. note:: It is expected that the *UCM* lists **always** all the *FunctionGroups* from the affected *SoftwareCluster*.

.. note:: 

    **APPROACH USING FUNCTION-GROUPS**

    Then the *UpdateRequest* implemented by :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST` sends the *FunctionGroup* names, and the :need:`SC_STM_SMM` 
    has to infer the affected *StateMachines*, has to request the state *VERIFY* for each *StateMachine*, and properly interact with the 
    *EH_PluginThread*, which should start the provided *StateMachineService* for the affected *StateMachines*.

**Example with UCM sending a FunctionGroup list for VerifyUpdate**

.. uml:: diagrams/sequence/ucm_verifyupdate_fg_list.puml

-----------------------------------------
State transitions by StopUpdateSession
-----------------------------------------

By the *StopUpdateSession()* (:need:`PUB_ARA_STM_STOPUPDATE`) request, *FunctionGroups* have to go to an *AFTER_UPDATE* state. If all affected
*FunctionGroups* reach that state, then the *OSM* *StateMachine* can be set out of the *S_UPDATE* state, e.g. *S_RUN*. 

**Example for configuration**

+------------------+----------------------------+--------------------+---------------+
| **StateMachine** | **Trigger**                | **CurrentState**   | **NextState** |
+==================+============================+====================+===============+
| SM_OSM_1         | EV_EH_START_UPDATE         | S_RUN              | S_UPDATE      |
+                  +----------------------------+--------------------+---------------+
|                  | EV_EH_START_UPDATE         | S_DIAGNOSTIC       | S_UPDATE      |
+                  +----------------------------+--------------------+---------------+
|                  | EV_FGM_STARTUP_SUCCESS     | S_INIT (init mode) | S_RUN         |
+                  +----------------------------+--------------------+---------------+
|                  | <other Trigger>            | S_RUN              | S_DIAGNOSTIC  |
+                  +----------------------------+--------------------+---------------+
|                  | EV_EH_AFTER_UPDATE         | S_UPDATE           | S_RUN         |
+------------------+----------------------------+--------------------+---------------+

.. uml:: diagrams/sequence/ucm_stopupdatesession.puml

-----------------------------------------
State transitions for ResetMachine
-----------------------------------------


SMM and the NetworkHandle interface
-------------------------------------

.. note:: 
    The AUTOSAR 21-11, 22-11 and 23-11 have considerable changes at configuration level. Therefore this concept is based already on the 
    AUTOSAR 23-11.

The three "directions" for NM-STM interaction remains the same

- StateMachineState/FunctionGroupState changed --> NmNetworkHandle state change to kFullCom/kNoCom
- NmNetworkHandle goes to kFullCom (Active) --> mapped StateMachineState is requested
- NmNetworkHandle goes to kNoCom (Inactive) --> mapped StateMachineState is requested

-----------------------------------------------------------------------
StateMachineState transition triggers NmNetworkHandle state transition 
-----------------------------------------------------------------------

**Configuration example**

.. _nm_smm_interaction_look_up_table_example:
+------------------+----------+----------------+-----------------------+----------------------------+
| **StateMachine** | **Type** | **Trigger**    | **StateMachineState** | **ActionItems**            |
+==================+==========+================+=======================+============================+
| SM_1             | FGM      | ev_S_On        | S_On                  | FG1::On                    |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_1::kFullCom |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_2::kNoCom   |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          | ev_S_Calibrate | S_Calibrate           | FG1::Calibrate             |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_1::kNoCom   |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_2::kFullCom |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          | ev_S_RUN       | S_RUN                 | FG1::Run                   |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_1::kFullCom |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_1::kFullCom |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          | ev_S_Off       | S_Off                 | FG1::Off                   |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_1::kNoCom   |
+------------------+----------+----------------+-----------------------+----------------------------+
|                  |          |                |                       | PartialNetwork_2::kNoCom   |
+------------------+----------+----------------+-----------------------+----------------------------+


.. note:: 
    This proposal for configuration would give fully flexibility for activating or deactivating NmNetworkHandles as needed.

.. warning:: 
    Once the :need:`SC_STM_SMM` retrieves the needed PartialNetwork or VLAN to be set to active or inactive, the *NetworkState* plugin 
    needs to infer the **Service Id** mapped to the requested PartialNetwork or VLAN.

The previous limitation on the xAAP can be solved by using the existing implemented solution, which consists in modeling a new mapping
between the NmNetworkHandle Shortname and the ServiceId offered by the Network Manager.

.. code-block:: xml

    <NM-INSTANTIATION>
        <SHORT-NAME>NM_instantiation</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="NM-Config">
                    <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
                        <SD GID="InstanceID">1000</SD>
                        <SDX-REF DEST="NM-NETWORK-HANDLE">/path-to-Nm-Network-Handle/PartialNetwork or VLAN</SDX-REF>
                    </SDG>
                </SDG>
            </SDGS>
        </ADMIN-DATA>
        ...
..

**Extended example with additional mapping**

.. code-block:: xml

    <NM-INSTANTIATION>
        <SHORT-NAME>NM_Inst_EcuA</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="NM-Config">
                    <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
                        <SD GID="InstanceID">1000</SD>
                        <SDX-REF DEST="NM-NETWORK-HANDLE">/path-to-Nm-Network-Handle/PartialNetwork_1</SDX-REF>
                    </SDG>
                    <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
                        <SD GID="InstanceID">2000</SD>
                        <SDX-REF DEST="NM-NETWORK-HANDLE">/path-to-Nm-Network-Handle/PartialNetwork_2</SDX-REF>
                    </SDG>
                </SDG>
            </SDGS>
        </ADMIN-DATA>
        ...
..

.. uml:: diagrams/sequence/nm_statemachinestate_to_nmh.puml

----------------------------------------------------------------------
Active/Inactive NmNetworkHandle triggers StateMachineState transition 
----------------------------------------------------------------------

In the same manner as the *StateMachineService* (:need:`SC_STM_SMS`) sends to the *StateMachineManager* (:need:`SC_STM_SMM`) the requested 
*StateMachineState*, and the *StateMachineManager* infers the *Trigger* to be used in the Look-up table, the *NetworkState* plugin has to 
"know" either which *StateMachineState* or which *Trigger* is needed if a *PartialNetwork* or *VLAN* becomes *active* or *inactive*.

Based on the example from the previous table (:ref:`link<nm_smm_interaction_look_up_table_example>`):

- if the *S_On* or *S_RUN* is requested, then *PartialNetwork_1* will be *activated*.
- but if *PartialNetwork_1* is *activated*, which *StateMachineState* shall be requested (*S_On* or *S_Run*)? This cannot be inferred by :need:`SC_STM_SMM`!
- if the *S_Off* or *S_Calibrate* is requested, then *PartialNetwork_1* will be *deactivated*.
- and if *PartialNetwork_1* is *deactivated*, which *StateMachineState* shall be requested (*S_Off* or *S_Calibrate*)? This cannot be inferred by :need:`SC_STM_SMM`!

.. warning:: An additional mapping is still needed for defining the *Network Management* configuration mapped to certain StateMachineStates.

.. note:: 
    This ambiguity could be solved by reusing and -slightly modifying- the existing *NmHandleToFunctionGroupStateMapping* (See "Specification 
    of Manifest") and create a *NmHandleToStateMachineStateMapping*. With the enum **nmHandleActiveToStateMachineState** or **nmHandleInactiveToStateMachineState**.

**Extended example with additional mapping**

.. code-block:: xml

    <NM-HANDLE-TO-STATE-MACHINE-STATE-MAPPING>
        <SHORT-NAME>PartialNetwork_1_ActiveToS_On_StateMachineState</SHORT-NAME>
        <STATE-MACHINE-IREFS>
            <STATE-MACHINE-IREF>
                <TARGET-MODE-DECLARATION-REF DEST="MODE-DECLARATION">path-to-StateMachineState/S_On</TARGET-MODE-DECLARATION-REF>
            </STATE-MACHINE-IREF>
        </STATE-MACHINE-IREFS>
        <MAPPING-DIRECTION>nmHandleActiveToStateMachineState</MAPPING-DIRECTION>
        <NM-HANDLE-REF DEST="NM-NETWORK-HANDLE">path-to-Nm-Network-Handle/PartialNetwork_1</NM-HANDLE-REF>
    </NM-HANDLE-TO-STATE-MACHINE-STATE-MAPPING>

    <NM-HANDLE-TO-STATE-MACHINE-STATE-MAPPING>
        <SHORT-NAME>PartialNetwork_1_InactiveToS_Calibrate_StateMachineState</SHORT-NAME>
        <STATE-MACHINE-IREFS>
            <STATE-MACHINE-IREF>
                <TARGET-MODE-DECLARATION-REF DEST="MODE-DECLARATION">path-to-StateMachineState/S_Calibrate</TARGET-MODE-DECLARATION-REF>
            </STATE-MACHINE-IREF>
        </STATE-MACHINE-IREFS>
        <MAPPING-DIRECTION>nmHandleInactiveToStateMachineState</MAPPING-DIRECTION>
        <NM-HANDLE-REF DEST="NM-NETWORK-HANDLE">path-to-Nm-Network-Handle/PartialNetwork_1</NM-HANDLE-REF>
    </NM-HANDLE-TO-STATE-MACHINE-STATE-MAPPING>

..

Now the decisions are clear:

- if the *S_On* or *S_RUN* is requested, then *PartialNetwork_1* will be *activated*.
- if *PartialNetwork_1* is *activated*, only *S_On* will be requested.
- if the *S_Off* or *S_Calibrate* is requested, then *PartialNetwork_1* will be *deactivated*.
- if *PartialNetwork_1* is *deactivated*, only *S_Calibrate* will be requested.


.. uml:: diagrams/sequence/nm_nm_active_to_statemachinestate.puml


SMM and Diag interfaces
------------------------

.. warning:: STILL UNDER ANALYZE


SMM and ExecutionError handling
---------------------------------

The ExecutionError event can come from two diffenrent components: PHM Interface (RecoverAction), Execution Manager (StateClient API).

The impacted PHM Interface is the RecoveryAction, since the ErrorCode passed by PHM shall be seen as the Trigger (Error) to a specific
StateMachineState, and no longer shall be mapped to a FunctionGroupState directly.

The following diagram depicts the interaction of the SMM with the RecoverAction feature.

.. note:: 
    At ARXML level (AUTOSAR 22-11) the Trigger and Error elements are well defined, but both are "just" numerical values. 
    
    Assumption
    
    - Trigger values can be only arrived via the StateMachineState service interface.
       - non existing trigger-values found in the lookup tables from the *StateMachines* will be rejected to the requester.
    - Error values can only arrived via the PHM RecoveryAction API. 
       - non existing error-values found in the lookup tables from the *StateMachines* will be mapped to ANY (:need:`SWS_SM_CONSTR_00014`).

    :need:`SC_STM_SMM` can easily identify both cases, since the internal event is different (EV_EH_SET_SM_STATE vs EV_EH_PHM_EXEC_ERROR)

----------------------
Configuraton example
----------------------

+------------------+-------------+-----------------------+------------------------+
| **StateMachine** | **Trigger** | **StateMachineState** | **FunctionGroupState** |
+==================+=============+=======================+========================+
| SM_1             | ev_S_On     | S_On                  | DefaultFG::On          |
+------------------+-------------+-----------------------+------------------------+
|                  |             |                       | UpdateFG::On           |
+------------------+-------------+-----------------------+------------------------+
|                  | 45 (error)  | S_Off                 | DefaultFG::Off         |
+------------------+-------------+-----------------------+------------------------+
|                  |             |                       | UpdateFG::Off          |
+------------------+-------------+-----------------------+------------------------+

**Example for ErrorCode coming from PHM RecoverAction API**

.. uml:: diagrams/sequence/smm_recoveryaction.puml

**Example for ErrorCode coming from EXM StateClient API**

.. uml:: diagrams/sequence/smm_exm_errorcode.puml

