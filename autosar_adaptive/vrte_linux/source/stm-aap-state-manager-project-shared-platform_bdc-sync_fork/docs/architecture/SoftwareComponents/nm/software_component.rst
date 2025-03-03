###############
Network Manager
###############

.. sw_comp:: NetworkManager
    :id: SC_STM_NM
    :status: accepted
    :relates_to: SC_STM_ECUCFG
   

        This component manages Networkhandles in dependency of FunctionGroup states. Interacts with FunctionGroupManager.

        **Detailed Design**

        * follow this :ref:`link<nm_detailed_design-reference-label>`

STM Network handling business logic
-----------------------------------

- For each "Function Group" STM can offer a TriggerInOut Service Interface.
- An Adaptive Application can subscribe to those interfaces, in order to request Function Group State transitions.
- STM maps -based on the ARXML configuration- Function Group State(s) with specific NetworkHandles.
- The NetworkState Service Interface offered by NM contains one InstanceID per NetworkHandle.
- STM can modify the Network "state" mapped to the NetworkHandle via the NetworkState Service Interface and specific InstanceID.
- The untagged VLAN represents the physical ethernet channel.

.. uml:: diagrams/component_diagrams/triggerinout_nm_one_networkhandle.puml

.. uml:: diagrams/component_diagrams/triggerinout_nm_multi_networkhandle.puml


NM Network handling business logic
----------------------------------

NetworkHandle role in STM-NM communication
******************************************

- Network Management offers only 1 Service Interface "NetworkState".
- One NetworkHandle needs its own "InstanceId" in order that the STM can request the kNoCom or kFullCom to the specific network.
- The NM business logic is capable to request state changes to the "NM State Machine" based on the "NetworkState" values.
- The "NM State Machine" controls the sending or not sending of NM messages to the physical network.

.. uml:: diagrams/component_diagrams/one_nm_handler_from_nm.puml

.. uml:: diagrams/component_diagrams/multi_nm_handler_from_nm.puml


Network state changes based on AR-21-11 configuration
-----------------------------------------------------

.. des_dec:: NetworkStateNoComFullComLogic
   :id: DD_NETWOR_STATE_NO_AND_FULL_COM_LOGIC
   :status: accepted
   :relates_to: SC_STM_NM

    - The AUTOSAR 21-11 offers only the possibility to map one NetworkHandle to a FunctionGroupState regardless on the "direction" of the mapping.
    - That means:
       - there is no possibility to specify, which FunctionGroupState shall be set, when a NetworkHandle goes active or inactive. 
           -  
               .. note::
                   This solution comes with AR-22-11.

    - Threfore:
       - As long as a FunctionGroupState is running, and is mapped to a NetworkHandle, the NetworkHandle is requested with "FullCommunication".
       - In the moment, that the FunctionGroupState is no more running, the respective NetworkHandle is requested with "noCommunication".
         
    .. uml:: diagrams/sequence_diagrams/network_state_full_and_no_com_logic.puml


Event based communication with NM-subcomponent
----------------------------------------------

.. des_dec:: EventBasedCommunicationNmSubcomponent
   :id: DD_EVENT_BASED_COM_NM_SUBCOMP
   :status: accepted
   :relates_to: SC_STM_NM

    - All subcomponents in STM communicate via events.
    - The NM-subcomponent makes use of the same event handling mechanism in order to 
       - retrieve/send messages from/to the TriggerInOut ara::com service interfaces, which are related to FunctionGroupState changes,
       - retrieve/send messages from/towards the ara::com service interface NetworkState.
    
       See also sequence diagrams below.
    
.. des_dec:: EventSetNetworkHandleState
   :id: DD_EV_NM_SET_NMH_STATE
   :status: accepted
   :relates_to: SC_STM_NM
    
       - This event is sent always by the NetworkManagement sub component towards the NetworState plugin in order to request a state change of a specific NetworkHandle.
       - The event name is EV_NM_SET_NMH_STATE
       - The data has the format: <NetworkState InstanceID>;<state value>
           - the NetworkState Instance Id is a numerical value.
           - the state value corresponds to NetworkStateType [SWS_ANM_00093]. Current values: kNoCom, kFullCom.

        See also sequence diagrams below.

.. des_dec:: EventSetNetworkHandleStateResponse
   :id: DD_EV_NM_SET_NMH_STATE_RESPONSE
   :status: accepted
   :relates_to: SC_STM_NM
    
       - This event is sent always by the NetworkState plugin towards the NetworkManagement sub-component containing the response to the request of a state change of a specific NetworkHandle.
       - The event names are EV_NM_SET_NMH_STATE_SUCCESS or EV_NM_SET_NMH_STATE_FAILED 
       - The data has the format: <NetworkState InstanceID>;<state value>
           - the NetworkState Instance Id is a numerical value.
           - the state value corresponds to NetworkStateType [SWS_ANM_00093]. Current values: kNoCom, kFullCom.

        See also sequence diagrams below.

.. des_dec:: EventNetworkHandleNotify
   :id: DD_EV_NM_NOTIFY_NMH_STATE
   :status: accepted
   :relates_to: SC_STM_NM

        - This event is sent always by the NetworState towards the NetworkManagement sub-component, triggered after a state change of a specific NetworkHandle.
        - The event name is EV_NM_NOTIFY_NMH_STATE
        - The data has the format: <FunctionGroup>;<FunctionGroupState>
           - the FunctionGroup and FunctionGroupState are inferred thanks to the mappings in the ARXML configuration.
           - the possible network state values (NetworkStateType) [SWS_ANM_00093] are: kNoCom, kFullCom.
           - if kFullCom, then the mapped FunctionGroupState shall be requested.
           - if mapped kNoCom, there is nothing to be done in AUTOSAR 21-11, since there is no configuration specifying which FunctionGroupState shall be requested if the network is no more active. 
               - this problem is solved in AUTOSAR 22-11. 

        See also sequence diagrams below.

.. des_dec:: EventNetworkHandleGet
   :id: DD_EV_NM_GET_NMH_STATE
   :status: accepted
   :relates_to: SC_STM_NM

        - This event is sent always by the NetworkManagement sub component towards the NetworState plugin in order to ask for the current state of a specific NetworkHandle.
        - The event name is EV_NM_GET_NMH_STATE
        - The data has the format: <NetworkState InstanceID>
           - the NetworkState Instance Id is a numerical value.
        - The response with the state value is done by the NetworkState using the event EV_NM_NOTIFY_NMH_STATE. See :need:`DD_EV_NM_NOTIFY_NMH_STATE` 

        .. note:: No use case found for this event during the current implementation.

.. des_dec:: Simultaneous transition requests for FunctionGroup and NetworkHandle
   :id: DD_SIMULTANEOUS_TRANSITION_REQUESTS
   :status: accepted
   :relates_to: SC_STM_NM

        - In order to avoid too big latence between a FunctionGroup state transition and its related NetworkHandle state change, both requests are processed simultaneously.
        - Advantage:
            - If no errors occur, both transitions will be done faster as if they are done sequencially.
        - Disadvantage:
            - If errors occur, the previous states for FunctionGroup and NetworkHandle shall be rollbacked.

        See also sequence diagrams below.


FunctionGroup state transition causes NetworkHandle state change
****************************************************************

Sequence diagram showing sucessfull workflow (no errors).

.. uml:: diagrams/sequence_diagrams/workflow_networkstate_change_request.puml

NetworkHandle state change causes FunctionGroup state transition
****************************************************************

Sequence diagram showing sucessfull workflow (no errors).

.. uml:: diagrams/sequence_diagrams/workflow_functiongroup_state_transition_request.puml

Unsuccessfull FunctionGroup state transition causes NetworkHandle state rollback
********************************************************************************

Sequence diagram showing reaction after errors occur during FunctionGroup state transition.

.. uml:: diagrams/sequence_diagrams/workflow_networkstate_change_request_nok.puml

Unsuccessfull NetworkHandle state change causes FunctionGroup state rollback
****************************************************************************

.. note::
    Open points:
       - In order to rollback to a previous FunctionGroup state, since the mapped Network state could not be set, the previous FunctionGroup state must be retrieved. 
       - In the moment that the NM-subcomponent receives the event <EV_EH_SET_FG_STATE;FunctionGroup;FunctionGroupState>, it could be already to late to ask for the current state of that FunctionGroup.
       - Possible solutions: 
           - Add a new event in order to ask FGM about the previous state of a specific FunctionGroup. 


STM NN configuration
---------------------

ARXML Configuration
*******************

- Based on AUTOSAR 21-11 it is possible to define the mapping between a specific NetworkHandle and a specific Function Group State.
   - AUTOSAR element: NmHandleToFunctionGroupStateMapping. See TPS_MANI_01343.
- Additionally the mapping between a specific NetworkHandle and its InstanceID can be specified via ADMIN-DATA elements.
   - See :need:`SWS_SM_EXT_00049`. 

.. uml:: diagrams/class_diagrams/arxml_configuration_overview.puml


Configuration loading overview
******************************

- The loading of the ARXML model happens in several steps.
   1. Convertion from ARXML to Flatbuffers binary file(s).
   2. Loading the configuration from binary file(s) via the Flatbuffers library.
   3. Configuration available at CPP level, and ready to be analyzed by the Network Management Component.
