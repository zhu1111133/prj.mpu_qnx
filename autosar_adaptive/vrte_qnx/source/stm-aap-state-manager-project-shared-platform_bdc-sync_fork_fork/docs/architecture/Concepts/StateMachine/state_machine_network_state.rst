.. _state_machine_network_state:

State Machine and the NetworkHandle interface
----------------------------------------------

.. warning:: 
    The xAAP solution combines the AUTOSAR 23-11 solution, which offers a more manageable way for configuring NmNetworkHandles 
    in the StateManagement logic, but implements the NetworkState service interface as per AUTOSAR 21-11, in order to guarantee
    complete compatibility wit the xAAP NM module.

The three "directions"-concepts for NM-STM interaction remains the same

- StateMachineState changed --> triggers --> NmNetworkHandle state change (kFullCom or kNoCom based on configuration)
- NmNetworkHandle goes to kFullCom (Active) --> triggers --> StateMachineState request (if configured and transition valid)
- NmNetworkHandle goes to kNoCom (Inactive) --> triggers --> StateMachineState request (if configured and transition valid)

In the following sections, each of this three combinations is explained in detailed.


NM Network handling business logic
----------------------------------

NetworkHandle role in STM-NM communication
******************************************

- The Network Management offers only 1 Service Interface "NetworkState".
- Each NmNetworkHandle needs its own "InstanceId" in order that the STM can request the kNoCom or kFullCom to that specific NmNetworkHandle or receive state change notifications from it.
- The NM business logic is capable to request state changes to the "NM State Machine" based on the "NetworkState" values from the NmNetworkHandles.
- The "NM State Machine" controls the sending or not sending of NM messages to the physical network.

.. warning:: 
    NmNetworkHandle proxies start service discovery after STM daemon reports kRunning and this may cause heap allocation.

.. uml:: diagrams/component/one_nm_handler_from_nm.puml

.. uml:: diagrams/component/multi_nm_handler_from_nm.puml


Event based communication with NetworkState Interface
-------------------------------------------------------

.. des_dec:: EventSetNetworkHandleState
   :id: DD_EV_NM_SET_NMH_STATE
   :status: accepted
   :relates_to: SC_STM_SMM
    
       - This event is sent always by the StateMachine agent towards the NetworkState plugin in order to request a state change of a specific NetworkHandle.
       - The event name is EV_NM_SET_NMH_STATE
       - The data has the format: <NetworkState InstanceID>;<state value>
           - the NetworkState Instance Id is a numerical value.
           - the state value corresponds to NetworkStateType [SWS_ANM_00093]. Current values: kNoCom, kFullCom.

        See also sequence diagrams below.

.. des_dec:: EventSetNetworkHandleStateResponse
   :id: DD_EV_NM_SET_NMH_STATE_RESPONSE
   :status: accepted
   :relates_to: SC_STM_SMM
    
       - This event is sent always by the NetworkState plugin towards the StateMachine agent containing the response to the request of a state change of a specific NetworkHandle.
       - The event names are EV_NM_SET_NMH_STATE_SUCCESS or EV_NM_SET_NMH_STATE_FAILED 
       - The data has the format: <NetworkState InstanceID>;<state value>
           - the NetworkState Instance Id is a numerical value.
           - the state value corresponds to NetworkStateType [SWS_ANM_00093]. Current values: kNoCom, kFullCom.

        See also sequence diagrams below.

.. des_dec:: EventNetworkHandleNotify
   :id: DD_EV_NM_NOTIFY_NMH_STATE
   :status: accepted
   :relates_to: SC_STM_SMM

        - This event is sent always by the NetworkState towards the StateMachineManager sub-component, triggered after a state change of a specific NetworkHandle.
        - The event name is EV_NM_NOTIFY_NMH_STATE
        - The data has the format: <FunctionGroup>;<FunctionGroupState>
           - the FunctionGroup and FunctionGroupState are inferred thanks to the mappings in the ARXML configuration.
           - the possible network state values (NetworkStateType) [SWS_ANM_00093] are: kNoCom, kFullCom.
           - if kFullCom, then the mapped FunctionGroupState shall be requested.

        See also sequence diagrams below.

-----------------------------------------------------------------------
StateMachineState transition triggers NmNetworkHandle state transition 
-----------------------------------------------------------------------

**Needed ARXML configuration**

Related specifications: :need:`[SWS_SM_00625]` and :need:`[SWS_SM_00626]`.

In order to compensate the non existing model for :need:`[TPS_MANI_01446]` and the *StateManagementNmActionItem*, 
the xAAP solution defines the following simplified configuration at ARXML.

The *ActionItem* in the role of *StateManagementNmActionItem* has to follow the pattern: 

- <NmNetworkHandle_ShortName>/<state>
    - *NmNetworkHandle_ShortName* has to match with the NM-NETWORK-HANDLE ARXML element.
    - *state* must have the same allowed enum elements as *StateManagementNmActionItem.NmStateRequestEnum* (see TPS ManifestSpecification). As for now fullCom and noCom.

Additionally the existing implemented solution (*ServiceInstanceIdToNmNetworkHandleMapping*), which consists in modeling a new mapping between 
the *NmNetworkHandle* Shortname and the *ServiceId* offered by the *Network Manager* is still mandatory.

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


**Configuration example**

.. _nm_smm_interaction_look_up_table_example:

+------------------+-----------------------+--------------------------+
| **StateMachine** | **StateMachineState** | **ActionItemList**       |
+==================+=======================+==========================+
| Agent_01         | S_Off (FinalMode)     | PlatformFG::Off          |
+                  +                       +--------------------------+
|                  |                       | PartialNetwork_1/noCom   |
+                  +                       +--------------------------+
|                  |                       | SYNC                     |
+                  +                       +--------------------------+
|                  |                       | FG100/Off                |
+                  +-----------------------+--------------------------+
|                  | S_On (InitialMode)    | PlatformFG::On           |
+                  +                       +--------------------------+
|                  |                       | PartialNetwork_1/fullCom |
+                  +                       +--------------------------+
|                  |                       | SYNC                     |
+                  +                       +--------------------------+
|                  |                       | FG100/On                 |
+------------------+-----------------------+--------------------------+

**Extended example with additional ServiceInstanceIdToNmNetworkHandleMapping**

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
                </SDG>
            </SDGS>
        </ADMIN-DATA>
        ...
..


.. uml:: diagrams/sequence/nm_statemachinestate_to_nmh.puml

----------------------------------------------------------------------
Active/Inactive NmNetworkHandle triggers StateMachineState transition 
----------------------------------------------------------------------

AUTOSAR 23-11 solves also at modelling level how to map a *NetworkHandle* with a *StateMachine* via the *NmInteractsWithSmMapping* class and
:need:`TPS_MANI_01447`, :need:`constr_10515`, :need:`constr_10516`.

.. note:: 
    Note that the AUTOSAR 23-11 solves the mapping in a complex manner, where the *NmInteractsWithSmMapping.StateManagementStateRequest* points
    to a port, which should have an *Interface* and also indirectly a mapped *TransitionRequestTable* of a *StateMachine*.

    Since the xAAP solution uses the AUTOSAR 21-11 model, there is no need so emulate the same complex relationships via AdminData.

**Needed ARXML configuration**

- Mapping between the NmNetworkHandle and a specific StateMachine: *NmNetworkHandleToStateMachineMapping*
    - The mapping shall be present as AdminData as child element of the NM-INSTANTIATION.

.. code-block:: xml

    <NM-INSTANTIATION>
        <SHORT-NAME>NM_Inst_EcuA</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="NM-Config">
                    <SDG GID="NM-NETWORK-HANDLE-TO-STATE-MACHINE-MAPPING">
                        <SD GID="StateMachine">Shortname of the StateMachine</SD>
                        <SDX-REF DEST="NM-NETWORK-HANDLE">/path-to-Nm-Network-Handle/PartialNetwork or VLAN</SDX-REF>
                    </SDG>
                </SDG>
            </SDGS>
        </ADMIN-DATA>
        ...

..

- The entry in the TransitionRequestTable with action for fullCom or noCom
    - Follows :need:`SWS_SM_00620` and :need:`SWS_SM_00621`
    - The entry shall follow the pattern: <NmNetworkHandle Shortname>/<enum value based on StateManagementNmActionItem.NmStateRequestEnum>
    - e.g. PartialNetwork_1/fullCom, PartialNetwork_1/noCom

.. note::
    The AUTOSAR 23-11 already foresees, that the condition rule (*StateManagementRequestRule*) in the *TransitionRequestTable* (Look-up table) 
    can be as complex as needed. See also :need:`TPS_MANI_01384` and related constraints.
    Therefore not only integer values are expected as "trigger" values!

**Configuration example**

TransitionRequestTable for Agent_01

+-----------------------------+---------------+-------------+
| trigger                     | current state | next state  |
+=============================+===============+=============+
| 1000                        | S_Off         | S_On        |
+-----------------------------+---------------+-------------+
| 1000                        | S_On          | S_Off       |
+-----------------------------+---------------+-------------+
| PartialNetwork_1/fullCom    | S_Off         | S_On        |
+-----------------------------+---------------+-------------+
| PartialNetwork_1/noCom      | S_On          | S_Off       |
+-----------------------------+---------------+-------------+

**Extended example with additional mapping**

Example for *PartialNetwork_1* with mapped *ServiceId* and mapped *StateMachine*.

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
                    <SDG GID="NM-NETWORK-HANDLE-TO-STATE-MACHINE-MAPPING">
                        <SD GID="StateMachine">Agent1</SD>
                        <SDX-REF DEST="NM-NETWORK-HANDLE">/path-to-Nm-Network-Handle/PartialNetwork_1</SDX-REF>
                    </SDG>
                </SDG>
            </SDGS>
        </ADMIN-DATA>
        ...

..

.. uml:: diagrams/sequence/nm_change_to_statemachinestate.puml

