Networks specifics
==================


CAN and Ethernet
----------------

On the transition path from Network to Bus-Sleep Mode, CAN NM and UDP NM introduce Prepare Bus Sleep Mode. The purpose of this state is to ensure that all nodes have time to stop their network activity before the Bus Sleep state is entered.

.. sw_req:: PRS_Nm_00115
   :id: PRS_NM_00115
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES
   
   The NM shall stay in the Prepare Bus-Sleep Mode for an amount of time determined by the Wait Bus-Sleep Time. After this time has expired, the Prepare Bus-Sleep Mode shall be left, and the Bus-Sleep Mode shall be entered.
   
   (`RS_Nm_00048`_, `RS_Nm_00054`_)
   
   .. verify:: The NM shall stay in the Prepare Bus-Sleep Mode for an amount of time determined by the Wait Bus-Sleep Time.
      :id: VC_PRS_NM_00115
      
      (1) The NM shall stay in the Prepare Bus-Sleep Mode for an amount of time determined by the Wait Bus-Sleep Time.
      (2) After Wait Bus-Sleep time has expired, the Prepare Bus-Sleep Mode shall be left, and the Bus-Sleep Mode shall be entered.
   
Note: Thus the Ready Sleep Time is extended by Wait Bus-Sleep Time (NmWaitBusSleepTime). The Ready Sleep Time on CAN and Ethernet starts when bus communication is released and it ends NM Timeout Time (NmTimeoutTime) after last NM messages was transmitted or received on the bus.


FlexRay
-------

In addition to NM message containing data (see Figure 5.1), the FlexRay NM specifies so-called NM-Vote messages.

In fact, the FlexRay NM algorithm is based on periodic NM-Vote messages received by all nodes in the cluster. Reception of a NM-Vote message indicates that the sending node wants to keep the NM cluster awake.


.. _tab_3a_NM_2d_ote_meage_layout__38966f33:
   
   +------------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
   |            | **Bit 7** | **Bit 6** | **Bit 5** | **Bit 4** | **Bit 3** | **Bit 2** | **Bit 1** | **Bit 0** |
   +============+===========+===========+===========+===========+===========+===========+===========+===========+
   | **Byte 0** | Vote      | Set to "0"                                                                        |
   +------------+-----------+-----------------------------------------------------------------------------------+

.. sw_req:: PRS_Nm_00116
   :id: PRS_NM_00116
   :status: rejected
   :reject_reason: AUTOSAR Adaptive only supports Udp, FlexRay is not supported.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   The NM-Vote message format shall contain a Voting Bit (Vote) with the following meaning:
   
   - [] 0 - vote against keeping awake
   - [] 1 - vote for keeping awake

.. sw_req:: PRS_Nm_00117
   :id: PRS_NM_00117
   :status: rejected
   :reject_reason: AUTOSAR Adaptive only supports Udp, FlexRay is not supported.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   The FlexRay NM shall be able to separately transmit NM-Data and NM-Vote, or to combine them within one NM message (in either static or dynamic slot). Transmission format shall be configurable (Schedule Variant).
   
When the NM-Vote and NM-Data are combined (by Bit OR-ing) within one NM message, the content of the NM-Vote will be combined with the content of the Control Bit Vector Byte.


.. _tab_3a_Comned_NM_2d_ote_and_CBV__2044f234:
   
   +------------+-----------+-----------------------------+--------------------------+---------------+----------------------------+-----------+-----------+------------------------+
   |            | **Bit 7** | **Bit 6**                   | **Bit 5**                | **Bit 4**     | **Bit 3**                  | **Bit 2** | **Bit 1** | **Bit 0**              |
   +============+===========+=============================+==========================+===============+============================+===========+===========+========================+
   | **Byte 0** | Vote      | Partial Network Information | Partial Network Learning | Active Wakeup | NM Coordinator Sleep Ready | Reserved  | Reserved  | Repeat Message Request |
   +------------+-----------+-----------------------------+--------------------------+---------------+----------------------------+-----------+-----------+------------------------+

Each ECU, which participates in the FlexRay NM, is synchronized to a global time based on periodic repetition of the FlexRay communication cycle. To assure synchronous behaviour of all ECUs in a NM cluster, the FlexRay NM aligns the state changes to a NM Repetition Cycle, which is aligned to a FlexRay communication cycle.

Every transition is bound to repetition cycles (refer to configuration parameter NmRepetitionCycle). Therefore the Ready Sleep Time is defined as the time that starts when a new repetition cycle starts after bus communication has been released and ends NmReadySleepCnt+1 repetition cycles without any NM-Vote.

.. sw_req:: PRS_Nm_00118
   :id: PRS_NM_00118
   :status: rejected
   :reject_reason: AUTOSAR Adaptive only supports Udp, FlexRay is not supported.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   The FlexRay NM shall specify the following cycle configuration parameters:
   
   - [] Voting Cycle - number of cycles needed to transmit NM-Vote of every node at least once
   - [] Data Cycle - number of cycles needed to transmit the NM-Data of every node at least once
   - [] Repetition Cycle - number of repetitions of Voting Cycle
