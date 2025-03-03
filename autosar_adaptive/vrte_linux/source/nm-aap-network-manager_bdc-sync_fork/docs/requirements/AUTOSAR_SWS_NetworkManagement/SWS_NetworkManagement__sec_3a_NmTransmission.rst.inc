Nm Transmission
===============


Transmission Scheduling
-----------------------

Note: The periodic transmission mode is used in the "Repeat Message State" and "Normal Operation State".

.. sw_req:: SWS_ANM_00044
   :id: SWS_ANM_00044
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If the Repeat Message State is entered ([:need:`SWS_ANM_00070`]), the transmission of NM message shall be delayed by `UdpNmNode.nmMsgCycleOffset`_ after entering the Repeat Message State.
   
   (`RS_Nm_00044`_, `RS_Nm_00150`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_ANM_00044
      
      <Verification criteria text>
   
.. sw_req:: SWS_ANM_00046
   :id: SWS_ANM_00046
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   If transmission of NM messages has been started and the NM Message Cycle Timer expires, a NM message transmission shall be initiated.
   
   (`RS_Nm_00044`_)
   
   .. verify:: Periodical transmission of NM message
      :id: VC_SWS_ANM_00046
      
      If transmission of NM messages has been started and the NM Message Cycle Timer expires, a NM message transmission shall be restarted.
   
.. sw_req:: SWS_ANM_00047
   :id: SWS_ANM_00047
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   If the NM Message Cycle Timer expires it shall be restarted with `UdpNmCluster.nmMsgCycleTime`_.
   
   (`RS_Nm_00044`_, `RS_Nm_00150`_)
   
   .. verify:: Restarting NM Message Cycle Timer
      :id: VC_SWS_ANM_00047
      
      If the NM Message Cycle Timer expires it shall be restarted with `UdpNmCluster.nmMsgCycleTime`_.
   
.. sw_req:: Immediate Nm Transmissions
   :id: SWS_ANM_00094
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   Upon an active network request (corresponding NetworkRequestedState has been set to true) immediate Nm messages shall be sent according to PRS_Nm_00334 using `UdpNmCluster.nmImmediateNmCycleTime`_ as NmImmediateNmCycleTime and `UdpNmCluster.nmImmediateNmTransmissions`_ as NmImmediateNmTransmissions.
   
   (`RS_Nm_02528`_)
   
   .. note:: The following are not yet supported:
   
      -  Sends short cycle messages on active network request only.
   
   .. verify:: Immediate Nm Transmissions
      :id: VC_SWS_ANM_00094
      
      Upon corresponding NetworkRequestedState (for channels/VLANs or associated partial networks) has been set to true, immediate Nm messages shall be sent according to PRS_Nm_00334 using `UdpNmCluster.nmImmediateNmCycleTime`_ as NmImmediateNmCycleTime and `UdpNmCluster.nmImmediateNmTransmissions`_ as NmImmediateNmTransmissions.
   
