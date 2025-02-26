Operational Modes
=================

This chapter describes the operational modes of the AUTOSAR Adaptive NM.

.. sw_req:: SWS_ANM_00062
   :id: SWS_ANM_00062
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   NM shall realize the state machine mentioned in the figure described below for every physical channel separately.
   
   (`RS_Nm_00044`_)
   
   .. note:: The following are not yet supported:
   
      -  State transitions in NetworkMode by Repeat Message Request Bit (Normal Operation State to Repeat Message State / Ready Sleep State to Repeat Message State).
      -  Multiple channels.
   
   .. verify:: Channel state machine
      :id: VC_SWS_ANM_00062
      
      NM shall realize the state machine mentioned in `State Chart Diagram`_ for every physical channel separately.
      All state transition with conditions described in `State Chart Diagram`_ are realized for each channel state machine.
   
(Figure `State Chart Diagram`_\ )

Note: The state machine in Figure `State Chart Diagram`_ is applied to physical channels. In case of partial networking, the Nm module should additionally take care of relevant PNs.

.. sw_req:: SWS_ANM_00004
   :id: SWS_ANM_00004
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES
   
   The AUTOSAR Adaptive NM shall contain three operational modes according to `DOC_PRS_2d_NetworkManagementProtocol`_:
   
   - Network Mode
   - Prepare Bus-Sleep Mode
   - Bus-Sleep Mode

   (`RS_Nm_00044`_)
   
   .. note:: The following are not yet supported:
   
      -  FullCOM when only Network Mode.
   
   .. verify:: NM operational modes.
      :id: VC_SWS_ANM_00004
      
      The AUTOSAR Adaptive NM shall contain three operational modes
         - Network Mode
         - Prepare Bus-Sleep Mode
         - Bus-Sleep Mode
      When the NM is in Network mode, the logical network information bit will be 1 and if the logical information bit of all mapped state machine is 1, corresponding :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` will be set to kFullCOM.
      When the NM is in Prepare Bus-Sleep or Bus-Sleep Mode, the logical network information bit will be 0 and if the logical information bit of at least one mapped state machine is 0, corresponding :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` will be set to kNoCOM.
   
For more information check the following chapters:

- Network Mode, see `Network Mode`_
- Prepare Bus-Sleep Mode, see `Prepare Bus-Sleep Mode`_
- Bus-Sleep Mode, see `Bus-Sleep Mode`_

These modes will not be visible to the Adaptive Application as it is.

When the NM is in Network mode it implies that the network is requested or active. And the logical network information bit will be set to 1.

When the NM is in Prepare Bus-Sleep or Bus-Sleep Mode, It implies that the network is released or inactive. And the logical network information bit will be set to 0.

The following figure shows the state diagram. Mode change related transitions are denoted in green and error handling related transmissions in red.

.. _`State Chart Diagram`:

.. figure:: img/StateChartDiagram.png
   
   State Chart Diagram
   

Network Mode
------------

.. sw_req:: SWS_ANM_00005
   :id: SWS_ANM_00005
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES, SC_NM_LOGGING
   
   The Network Mode shall consist of three internal states as described in `DOC_PRS_2d_NetworkManagementProtocol`_:
   
   - Repeat Message State
   - Normal Operation State
   - Ready Sleep State

   (`RS_Nm_00044`_)
   
   .. verify:: Internal states of the Network Mode.
      :id: VC_SWS_ANM_00005
      
      The Network Mode shall consist of three internal states.

      - Repeat Message State
      - Normal Operation State
      - Ready Sleep State  
   
For more information check the following chapters:

- Repeat Message State, see `Repeat Message State`_
- Normal Operation State, see `Normal Operation State`_
- Ready Sleep State, see `Ready Sleep State`_

.. sw_req:: SWS_ANM_00006
   :id: SWS_ANM_00006
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES
   
   When the Network Mode is entered from Bus-Sleep Mode or Prepare Bus-Sleep Mode, by default, the Repeat Message State shall be entered.
   
   (`RS_Nm_00044`_)
   
   .. verify:: From Bus-Sleep Mode or Prepare Bus-Sleep Mode to Network Mode (Repeat Message State).
      :id: VC_SWS_ANM_00006
      
      When the Network Mode is entered from Bus-Sleep Mode or Prepare Bus-Sleep Mode, the Repeat Message State shall be entered.
   
.. sw_req:: SWS_ANM_00007
   :id: SWS_ANM_00007
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When the Network Mode is entered, the NM-Timeout Timer shall be started with the value `UdpNmCluster.nmNetworkTimeout`_.
   
   (`RS_Nm_00044`_, `RS_Nm_00150`_)
   
   .. verify:: Start NM-Timeout timer.
      :id: VC_SWS_ANM_00007
      
      When the Network Mode is entered, the NM-Timeout Timer shall be started with the value `UdpNmCluster.nmNetworkTimeout`_.
   
.. sw_req:: SWS_ANM_00008
   :id: SWS_ANM_00008
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   Upon successful reception of a NM message in Network Mode, the NM-Timeout Timer shall be restarted with the value `UdpNmCluster.nmNetworkTimeout`_.
   
   (`RS_Nm_00044`_)
   
   .. verify:: Restart NM-Timeout timer by reception of a NM Message.
      :id: VC_SWS_ANM_00008
      
      Upon successful reception of a NM message in Network Mode, the NM-Timeout Timer shall be restarted with the value `UdpNmCluster.nmNetworkTimeout`_.
   
.. sw_req:: SWS_ANM_00009
   :id: SWS_ANM_00009
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   Upon successful transmission of a NM message in Network Mode, the NM-Timeout Timer shall be restarted with the value `UdpNmCluster.nmNetworkTimeout`_.
   
   (`RS_Nm_00044`_)
   
   .. verify:: Restart NM-Timeout timer by transmission of a NM Message.
      :id: VC_SWS_ANM_00009
      
      Upon successful transmission of a NM message in Network Mode, the NM-Timeout Timer shall be restarted with the value `UdpNmCluster.nmNetworkTimeout`_.
   

Repeat Message State
^^^^^^^^^^^^^^^^^^^^

The Repeat Message State ensures, that any transition from Bus-Sleep or Prepare Bus-Sleep to the Network Mode becomes visible for the other nodes on the network. Additionally, it ensures that any node stays active for a minimum amount of time.

.. sw_req:: SWS_ANM_00011
   :id: SWS_ANM_00011
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   When the Repeat Message State of Network Mode is entered from Bus-Sleep Mode, Prepare-Bus-Sleep Mode or from within Network Mode (Normal Operation State or Ready Sleep State) transmission of NM messages shall be (re-) started.
   
   (`RS_Nm_00047`_)
   
   .. note:: The following are not yet supported:
   
      -  Transition from Normal Operation State / Ready Sleep State to Repeat Message State in Network Mode.
   
   .. verify:: NM message transmission which is (re)started upon state transition to the Repeat Message State.
      :id: VC_SWS_ANM_00011
      
      When the Repeat Message State is entered from Bus-Sleep Mode, Prepare-Bus-Sleep Mode or from within Network Mode (Normal Operation State or Ready Sleep State) transmission of NM messages shall be (re-) started.
   
.. sw_req:: SWS_ANM_00012
   :id: SWS_ANM_00012
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES
   
   When the NM-Timeout Timer expires in the Repeat Message State, the NM-Timeout Timer shall be restarted.
   
   (`RS_Nm_00044`_)
   
   .. verify:: Restart NM-Timeout timer after time expired.
      :id: VC_SWS_ANM_00012
      
      When the NM-Timeout Timer expires in the Repeat Message State, the NM-Timeout Timer shall be restarted.
   
.. sw_req:: SWS_ANM_00013
   :id: SWS_ANM_00013
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   The NM shall stay in the Repeat Message State for a configurable amount of time determined by the `UdpNmCluster.nmRepeatMessageTime`_; after that time the Repeat Message State shall be left.
   
   (`RS_Nm_00044`_, `RS_Nm_00150`_)
   
   .. verify:: Transition from Repeat Message State by nmRepeatMessageTime expiration.
      :id: VC_SWS_ANM_00013
      
      The NM shall stay in the Repeat Message State for a configurable amount of time determined by the `UdpNmCluster.nmRepeatMessageTime`_; after that time the Repeat Message State shall be left.
   
.. sw_req:: SWS_ANM_00014
   :id: SWS_ANM_00014
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When Repeat Message State is left, the Normal Operation State shall be entered, if the network has been requested.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Transition to Normal Operation State.
      :id: VC_SWS_ANM_00014
      
      When Repeat Message State is left, the Normal Operation State shall be entered, if the network has been requested.
   
.. sw_req:: SWS_ANM_00015
   :id: SWS_ANM_00015
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When Repeat Message State is left, the Ready Sleep State shall be entered, if the network has been released.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Transition to Ready Sleep State.
      :id: VC_SWS_ANM_00015
      
      When Repeat Message State is left, the Ready Sleep State shall be entered, if the network has been released.
   
.. sw_req:: SWS_ANM_00070
   :id: SWS_ANM_00070
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   The Repeat Message State of Network Mode is entered from Bus-Sleep Mode or Prepare-Bus-Sleep Mode by default, when a network (channel/PNC/VLAN) is requested by setting the value of NetworkRequestedState to kFullCom and the NM module shall transmit a NM message immediately.
   
   (`RS_Nm_00044`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: Transmission when entering Repeat Message State
      :id: VC_SWS_ANM_00070
      
      The Repeat Message State is entered from Bus-Sleep Mode or Prepare-Bus-Sleep Mode, when a network (channel/PNC/VLAN) is requested by setting the value of NetworkRequestedState to kFullCom and the NM module shall transmit a NM message immediately.
   
.. sw_req:: nmPnHandleMultipleNetworkRequests
   :id: SWS_ANM_00092
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   If in Ready Sleep State, Normal Operation State or Repeat Message State and `UdpNmNode.nmPnHandleMultipleNetworkRequests`_ is set to true and the requested state of the channel/VLAN or an associated PNC changes, Repeat Message State shall be (re-)entered.
   
   (`RS_Nm_00044`_, `RS_Nm_02517`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: State transition by nmPnHandleMultipleNetworkRequests
      :id: VC_SWS_ANM_00092
      
      If in Ready Sleep State, Normal Operation State or Repeat Message State and `UdpNmNode.nmPnHandleMultipleNetworkRequests`_ is set to true and the requested state of the channel/VLAN or an associated PNC changes, Repeat Message State shall be (re-)entered.
   

Normal Operation State
^^^^^^^^^^^^^^^^^^^^^^

The Normal Operation State ensures that any node can keep the NM-cluster awake as long as the network functionality is required.

.. sw_req:: SWS_ANM_00016
   :id: SWS_ANM_00016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   When the Normal Operation State is entered from Ready Sleep State, transmission of NM messages shall be started immediately.
   
   (`RS_Nm_00047`_, `RS_Nm_00044`_)
   
   .. verify:: Transition from Ready Sleep State to Normal Operation State.
      :id: VC_SWS_ANM_00016
      
      When the Normal Operation State is entered from Ready Sleep State, transmission of NM messages shall be started immediately.
   
.. sw_req:: SWS_ANM_00017
   :id: SWS_ANM_00017
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When the NM-Timeout Timer expires in the Normal Operation State, the NM-Timeout Timer shall be restarted.
   
   (`RS_Nm_00044`_)
   
   .. verify:: Restarting NM-Timeout Timer in Normal Operation State.
      :id: VC_SWS_ANM_00017
      
      When the NM-Timeout Timer expires in the Normal Operation State, the NM-Timeout Timer shall be restarted.
   
.. sw_req:: SWS_ANM_00018
   :id: SWS_ANM_00018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When the network is released and the current state is Normal Operation State, the Normal Operation State shall be left and the Ready Sleep state shall be entered.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Transition from Normal Operation State to Ready Sleep State.
      :id: VC_SWS_ANM_00018
      
      When the network is released and the current state is Normal Operation State, the Normal Operation State shall be left and the Ready Sleep state shall be entered.
   
.. sw_req:: SWS_ANM_00019
   :id: SWS_ANM_00019
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If Repeat Message Request Bit (set in the CBV of the received NM message) is received in the Normal Operation State, the Normal Operation State shall be left and the Repeat Message State shall be entered.
   
   (`RS_Nm_00047`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_ANM_00019
      
      <Verification criteria text>
   

Ready Sleep State
^^^^^^^^^^^^^^^^^

The Ready Sleep State ensures that any node in the NM-cluster waits with the transition to the Prepare Bus-Sleep Mode as long as any other node keeps the NM-cluster awake.

.. sw_req:: SWS_ANM_00020
   :id: SWS_ANM_00020
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES
   
   When the Ready Sleep State is entered from Repeat Message State or Normal Operation State, transmission of NM messages shall be stopped.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Stopping NM Message transmission when transition to Ready Sleep State.
      :id: VC_SWS_ANM_00020
      
      When the Ready Sleep State is entered from Repeat Message State or Normal Operation State, transmission of NM messages shall be stopped.
   
.. sw_req:: SWS_ANM_00021
   :id: SWS_ANM_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When the NM-Timeout Timer expires in the Ready Sleep State, the Ready Sleep State shall be left and the Prepare Bus-Sleep Mode shall be entered.
   
   (`RS_Nm_00044`_)
   
   .. verify:: Transition from Ready Sleep State to Prepare Bus-Sleep Mode.
      :id: VC_SWS_ANM_00021
      
      When the NM-Timeout Timer expires in the Ready Sleep State, the Ready Sleep State shall be left and the Prepare Bus-Sleep Mode shall be entered.
   
.. sw_req:: SWS_ANM_00022
   :id: SWS_ANM_00022
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   When the network is requested (by setting the value of NetworkRequestedState to kFullCom) and the current state is the Ready Sleep State, the Ready Sleep State shall be left and the Normal Operation State shall be entered.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Transition from Ready Sleep State to Normal Operation State.
      :id: VC_SWS_ANM_00022
      
      When kFullCOM is requested to a channel and its current state is the Ready Sleep State, the Ready Sleep State shall be left and the Normal Operation State shall be entered.
   
.. sw_req:: SWS_ANM_00023
   :id: SWS_ANM_00023
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If Repeat Message Request Bit (set in the CBV of the received NM message) is received in the Ready Sleep State, the Ready Sleep State shall be left and the Repeat Message State shall be entered.
   
   (`RS_Nm_00047`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_ANM_00023
      
      <Verification criteria text>
   
**Note:** Handling of multiple transition conditions which might arise at the same time (e.g. NM-Timeout timer expires vs. network is requested) is considered to be implementation-specific.


Prepare Bus-Sleep Mode
----------------------

The purpose of the Prepare Bus Sleep state is to ensure that all nodes have time to stop their network activity before the Bus Sleep state is entered. Bus activity is calmed down (i.e. queued messages are transmitted in order to empty all TX-buffers) and finally there is no activity on the bus in the Prepare Bus-Sleep Mode.

.. sw_req:: SWS_ANM_00024
   :id: SWS_ANM_00024
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   The NM shall stay in the Prepare Bus-Sleep Mode for an amount of time determined by the `UdpNmCluster.nmWaitBusSleepTime`_; after that time, the Prepare Bus-Sleep Mode shall be left and the Bus-Sleep Mode shall be entered.
   
   (`RS_Nm_00048`_, `RS_Nm_00054`_)
   
   .. verify:: Transition to Bus-Sleep Mode.
      :id: VC_SWS_ANM_00024
      
      The NM shall stay in the Prepare Bus-Sleep Mode for an amount of time determined by the `UdpNmCluster.nmWaitBusSleepTime`_; after that time, the Prepare Bus-Sleep Mode shall be left and the Bus-Sleep Mode shall be entered.
   
.. sw_req:: SWS_ANM_00025
   :id: SWS_ANM_00025
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   Upon successful reception of a NM message in the Prepare Bus-Sleep Mode, the Prepare Bus-Sleep Mode shall be left and the Network Mode shall be entered; by default, the Repeat Message State is entered.
   
   (`RS_Nm_00047`_)
   
   .. verify:: Passive transition form Prepare Bus-Sleep Mode to Repeat Message State.
      :id: VC_SWS_ANM_00025
      
      Upon successful reception of a NM message in the Prepare Bus-Sleep Mode, the Prepare Bus-Sleep Mode shall be left and the Repeat Message State shall be entered.
   
Rationale: Other nodes in the cluster are still in Prepare Bus-Sleep Mode; in the exceptional situation described above, transition into the Bus-Sleep Mode shall be avoided and bus-communication shall be restored as fast as possible.


Bus-Sleep Mode
--------------

The purpose of the Bus-Sleep state is to reduce power consumption in the node, when no messages are to be exchanged. Transmission and reception capabilities can be switched off if supported by hardware.

If a configurable amount of time determined by `UdpNmCluster.nmNetworkTimeout`_ + `UdpNmCluster.nmWaitBusSleepTime`_ is identically configured for all nodes in the network management cluster, all nodes in the network management cluster that are coordinated with use of the AUTOSAR NM algorithm perform the transition into the Bus-Sleep Mode at approximately the same time.

.. sw_req:: SWS_ANM_00028
   :id: SWS_ANM_00028
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   If bus communication is released and there are no NM messages on the bus for a configurable amount of time, determined by `UdpNmCluster.nmNetworkTimeout`_ + `UdpNmCluster.nmWaitBusSleepTime`_, transition into the Bus-Sleep Mode shall be performed from the Network Mode.
   
   (`RS_Nm_00150`_)
   
   .. verify:: Transition to Bus-Sleep Mode.
      :id: VC_SWS_ANM_00028
      
      If kNoCOM is requested to a channel and there are no NM messages on the bus for a configurable amount of time, determined by `UdpNmCluster.nmNetworkTimeout`_ + `UdpNmCluster.nmWaitBusSleepTime`_, transition into the Bus-Sleep Mode shall be performed from the Network Mode by way of Prepare Bus-Sleep Mode.
      In Bus-Sleep Mode the value of the corresponding *NetworkCurrentState* is kNoCom.

Note: In Bus-Sleep Mode the value of the corresponding *NetworkState.NetworkCurrentState* field(s) are kNoCom (see also [:need:`SWS_ANM_00083`]).

Note: Reception of a message during bus sleep (if receiving capability is not switched off) is not explicitly handled in this specification as for example wake-up is considered project specific.

Note: In Bus-Sleep Mode, it is assumed that all nodes in a cluster are in this state. Typically, all nodes request the communication approximately at the same time by a common trigger, for instance a wake-up line.

