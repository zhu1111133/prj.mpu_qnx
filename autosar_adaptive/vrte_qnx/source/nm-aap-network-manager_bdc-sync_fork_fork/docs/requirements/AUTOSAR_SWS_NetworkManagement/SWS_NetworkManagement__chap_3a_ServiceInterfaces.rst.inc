******************
Service Interfaces
******************

The services provided by *Network Management* are not intended to be used by applications. Requests for networks shall be received from *State Management*.

.. sw_req:: SWS_ANM_00093
   :id: SWS_ANM_00093
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT,
                  PUB_NM_NETWORK_CURRENT_STATE, PUB_NM_NETWORK_REQUESTED_STATE
   
   +----------------------------------------+----------------------------------------------------------------+
   | **Name**                               | NetworkStateType\ ``NetworkStateType``                         |
   +----------------------------------------+----------------------------------------------------------------+
   | **Kind**                               | TYPE_REFERENCE                                                 |
   +----------------------------------------+----------------------------------------------------------------+
   | **Derived from**                       | ``uint8_t``                                                    |
   +----------------------------------------+----------------------------------------------------------------+
   | **Description**                        | NetworkStateType                                               |
   +----------------------------------------+----------------------------------------+-----------------------+
   | **Range / Symbol**                     | **Limit**                              | **Description**       |
   +----------------------------------------+----------------------------------------+-----------------------+
   | kNoCom\ _`NetworkStateType.kNoCom`     |                                        | kNoCom                |
   +----------------------------------------+----------------------------------------+-----------------------+
   | kFullCom\ _`NetworkStateType.kFullCom` |                                        | kFullCom              |
   +----------------------------------------+----------------------------------------+-----------------------+

   
   (`RS_Nm_00051`_)
   
   .. verify:: Check with hadl file "config/ar_21_11/nm-aap-network-manager-network_state.hadl".
      :id: VC_SWS_ANM_00093
      
      - NetworkStateType is defined as uint8.
      - NetworkStateType is defined as "kNoCom" and "kFullCom".
   
.. sw_req:: SWS_ANM_91001
   :id: SWS_ANM_91001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT,
                  PUB_NM_NETWORK_CURRENT_STATE, PUB_NM_NETWORK_REQUESTED_STATE
   
   +-----------------+-----------------------------------------------------------------------------------------------------------+
   | **Name**        | NetworkState_{NetworkHandle}                                                                              |
   +-----------------+-------------------------------------------------------------------------+---------------+-----------------+
   | **Kind**        | ProvidedPort                                                            | **Interface** | `NetworkState`_ |
   +-----------------+-------------------------------------------------------------------------+---------------+-----------------+
   | **Description** | Provides information about network status per NetworkHandle. Intended to be only used by StateManagement! |
   +-----------------+-----------------------------------------------------------------------------------------------------------+
   | **Variation**   |                                                                                                           |
   |                 | .. code-block::                                                                                           |
   |                 |                                                                                                           |
   |                 |    FOR NetworkHandle   : MODEL.filterType("NmNetworkHandle");                                             |
   |                 |                                                                                                           |
   +-----------------+-----------------------------------------------------------------------------------------------------------+

   
   (`RS_Nm_00051`_)
   
   .. verify:: Confirmed execution by processing in "source/network_management/src/NmMain.cpp".
      :id: VC_SWS_ANM_91001
      
      Generate a Skeleton instance for each instanceId. In other words, a Skeleton instance is generated per handle for State Management.
   
.. sw_req:: SWS_ANM_91000
   :id: SWS_ANM_91000
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT,
                  PUB_NM_NETWORK_CURRENT_STATE, PUB_NM_NETWORK_REQUESTED_STATE
   
   +---------------+----------------------------------+
   | **Name**      | NetworkState\ _`NetworkState`    |
   +---------------+----------------------------------+
   | **NameSpace** | ara::nm                          |
   +---------------+----------------------------------+

   
   +-----------------+----------------------------------------------------------+
   | **Field**       | NetworkCurrentState\ _`NetworkState.NetworkCurrentState` |
   +-----------------+----------------------------------------------------------+
   | **Description** | PNC / VLAN / Physical Network is currently active or not |
   +-----------------+----------------------------------------------------------+
   | **Type**        | ``NetworkStateType``                                     |
   +-----------------+----------------------------------------------------------+
   | **HasGetter**   | true                                                     |
   +-----------------+----------------------------------------------------------+
   | **HasNotifier** | true                                                     |
   +-----------------+----------------------------------------------------------+
   | **HasSetter**   | false                                                    |
   +-----------------+----------------------------------------------------------+

   
   +-----------------+------------------------------------------------------------------------------+
   | **Field**       | NetworkRequestedState\ _`NetworkState.NetworkRequestedState`                 |
   +-----------------+------------------------------------------------------------------------------+
   | **Description** | Request or Release PNC / VLAN / Physical Network to get active or to release |
   +-----------------+------------------------------------------------------------------------------+
   | **Type**        | ``NetworkStateType``                                                         |
   +-----------------+------------------------------------------------------------------------------+
   | **HasGetter**   | true                                                                         |
   +-----------------+------------------------------------------------------------------------------+
   | **HasNotifier** | true                                                                         |
   +-----------------+------------------------------------------------------------------------------+
   | **HasSetter**   | true                                                                         |
   +-----------------+------------------------------------------------------------------------------+

   
   (`RS_Nm_00051`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: Check with hadl file "config/ar_21_11/nm-aap-network-manager-network_state.hadl".
      :id: VC_SWS_ANM_91000
      
      - Define "hasGetter" and "hasNotifier" to true and "hasSetter" to false for the field "NetworkCurrentState".
      - Define "hasGetter", "hasNotifier" and "hasSetter" to true for the field "NetworkRequestedState".
   
.. sw_req:: SWS_ANM_00083
   :id: SWS_ANM_00083
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_NM_NETWORK_CURRENT_STATE
   
   The value of the field *NetworkCurrentState* shall be kFullCom if all PNCs, VLANs and/or physical channels associated to this instance of the *NetworkState* service are in *FULL_COM*. Otherwise the value shall be kNoCom.
   
   (`RS_Nm_00150`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
      -  Associating to one instance form multiple PNCs and VLANs.
   
   .. verify:: Condition of kFullCOM for NetworkCurrentState.
      :id: VC_SWS_ANM_00083
      
      The value of the field *NetworkCurrentState* shall be kFullCom if all PNCs, VLANs and/or physical channels associated to this instance of the *NetworkState* service are in *FULL_COM*. Otherwise the value shall be kNoCom.
   
Note: The consequence of [:need:`SWS_ANM_00083`] is, that a lowest wins strategy is applied.

.. sw_req:: SWS_ANM_00084
   :id: SWS_ANM_00084
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_NM_NETWORK_REQUESTED_STATE
   
   Network Management shall consider each PNC, VLAN and/or physical channel as internally requested that is associated to an instance of the service *NetworkState* and the value of the field *NetworkRequestedState* has the value kFullCom.
   
   (`RS_Nm_00150`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: Internally request for a NetworkState.
      :id: VC_SWS_ANM_00084
      
      NM shall consider each PNC, VLAN and/or physical channel as internally requested that is associated to an instance of the service *NetworkState* and the value of the field *NetworkRequestedState* has the value kFullCom.
   
Note:The consequence of [:need:`SWS_ANM_00084`] is, that a highest wins strategy is applied, that means that if in any instance of the *NetworkState* Service the field *NetworkRequestedState* is set to kFullCom the target state of the associated PNC/VLAN/channel(s) is *Network Mode*.

.. sw_req:: SWS_ANM_00085
   :id: SWS_ANM_00085
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
                  PUB_NM_NETWORK_CURRENT_STATE
   
   Network Management shall bring (or keep) all networks/physical channels to *kFullCom* that are either internally requested or externally requested.
   
   (`RS_Nm_00150`_)
   
   .. verify:: Keeping kFullcom while being requested.
      :id: VC_SWS_ANM_00085
      
      Network Management shall keep all channels to *kFullCom* that are either internally requested or externally requested.
   
.. sw_req:: SWS_ANM_00086
   :id: SWS_ANM_00086
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   A PNC shall be considered in *kFullCom*, if all physical channels, to which it is mapped, are in *kFullCom* and the PNC is internally or externally requested. This includes the change notification to the corresponding *NetworkState.NetworkCurrentState(s)*.
   
   (`RS_Nm_00047`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: Condition of kFullCOM for a partial network.
      :id: VC_SWS_ANM_00086
      
      A PNC shall be considered in *kFullCom*, if the PNC is internally or externally requested. (In internal request case, all physical channels to which the PNC is mapped shall keep kFullCOM by Application). 
      This includes the change notification to the corresponding *NetworkState.NetworkCurrentState(s)*.
   
.. sw_req:: Handling of external wake-up
   :id: SWS_ANM_00087
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   Upon detection of of an external wake-up, *kFullCom* shall be the target state for the corresponding channel(s). If Network Management is configured for that channel, the target state shall be *Network Mode*, with the default initial sub state *Repeat Message*.
   
   (`RS_Nm_00047`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_ANM_00087
      
      <Verification criteria text>
   
Note: Its up to the Platfrom Implementation how an external wakeup event is detected.

.. sw_req:: Default target state after start-up
   :id: SWS_ANM_00088
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT
   
   The default target state after start up for channels for which no external wake-up has been detected shall be *kNoCom*.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Default state after start up for channels.
      :id: VC_SWS_ANM_00088
      
      The default target state after start up for channels shall be *kNoCom*.
   
