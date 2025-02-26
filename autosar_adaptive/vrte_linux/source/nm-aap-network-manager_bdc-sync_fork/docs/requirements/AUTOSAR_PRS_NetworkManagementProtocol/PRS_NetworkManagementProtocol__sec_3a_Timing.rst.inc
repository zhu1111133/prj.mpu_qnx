Timing behavior
===============


Sending NM message
------------------

If communication on the bus is needed i.e. requested, NM messages are sent out. If no communication is needed i.e. released, sending of NM messages is stopped.

.. sw_req:: PRS_Nm_00237
   :id: PRS_NM_00237
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MAIN, SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   NM messages shall be sent periodically in states "Repeat Message" and "Normal Operation" using configured NM Message Cycle Time (NmMsgCycleTime).
   
   (`RS_Nm_00047`_)
   
   .. verify:: The timing behavior of NmMsgCycleTime shall be correct.
      :id: VC_PRS_NM_00237
      
      (1) NM messages shall be sent periodically in states "Repeat Message" using configured NM Message Cycle Time (NmMsgCycleTime).
      (2) NM messages shall be sent periodically in states "Normal Operation" using configured NM Message Cycle Time (NmMsgCycleTime).
   
.. sw_req:: PRS_Nm_00334
   :id: PRS_NM_00334
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   When the "Repeat Message" state is entered because of network request or repeat message request and configured number of immediate NM transmissions is greater than zero (see NmImmediateNmTransmissions), these immediate NM messages shall be transmitted using Immediate NM Cycle Time (see NmImmediateNmCycleTime).
   
   .. verify:: The timing behavior of NmImmediateNmCycleTime shall be correct.
      :id: VC_PRS_NM_00334
      
      When the "Repeat Message" state is entered because of network request or repeat message request and configured number of immediate NM transmissions is greater than zero, these immediate NM messages shall be transmitted using Immediate NM Cycle Time.
   
.. sw_req:: PRS_Nm_00102
   :id: PRS_NM_00102
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE
   
   The NM messages shall be sent in the "Repeat Message" state for a configurable amount of time determined by the NM Repeat Message Time (see NmRepeatMessageTime). After this time has expired, the "Repeat Message" state shall be left.
   
   .. verify:: NM Message shall be sent for a configurable amount of time determined by the NM Repeat Message Time.
      :id: VC_PRS_NM_00102
      
      (1) NM Message shall be sent in the RepeatMessage State.
      (2) NM Message shall be sent for a configurable amount of time determined by the NM Repeat Message Time.
      (3) After NmRepeatMessageTime has expired, the "RepeatMessage" state shall be left.
   

Transition to Bus-Sleep Mode
----------------------------

When a NM node does not need the communication on a bus, it will not immediately shut down i.e. switch to Bus-Sleep Mode. Instead, it will first change to the so called Ready Sleep state. This state ensures that any NM node in the NM cluster waits to transition to the Bus-Sleep Mode as long as any other node keeps the NM cluster awake.

.. sw_req:: PRS_Nm_00103
   :id: PRS_NM_00103
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MAIN, SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP
   
   If bus communication is released, the NM algorithm shall perform transition to the Bus-Sleep Mode after a configurable amount of Ready Sleep Time has expired and no new communication request occurs in between and no NM Message has been received.
   
   (`RS_Nm_00048`_, `RS_Nm_00054`_)
   
   .. verify:: The NM algorithm shall perform transition to the Bus-Sleep Mode after a configurable amount of Ready Sleep Time has expired.
      :id: VC_PRS_NM_00103
      
      If bus communication is released, the NM algorithm shall perform transition to the Bus-Sleep Mode after a configurable amount of Ready Sleep Time has expired and no new communication request occurs in between and no NM Message has been received.
   
Note: The Ready Sleep Time depends on the used network, refer to `Networks specifics`_.

