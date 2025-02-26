Partial Networking
==================


Partial Network State Machine
-----------------------------

The partial network state machine mentioned in Figure `Overview Of Network Management`_ is supposed to be implementation specific. Note: Although being implementation specific, the implemented behaviour shall conform to the Partial Networking requirements described in `DOC_PRS_2d_NetworkManagementProtocol`_.


Rx Handling of NM messages
--------------------------

Note : Reception Handling of PN Information as described in `DOC_PRS_2d_NetworkManagementProtocol`_ is switched on/off by :ref:`NmCluster<ARMetaClass_NmCluster>`.`NmCluster.nmPncParticipation`_

.. sw_req:: SWS_ANM_00051
   :id: SWS_ANM_00051
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If `NmCluster.nmPncParticipation`_ is *TRUE* and the PNI bit in the received NM message is 1, the NM shall update the value of the associated NetworkCurrentState, every time a BitVector has been received in the NM message that leads to a change in the actual request state of a relevant Partial Network or a channel to kFullCom.
   
   (`RS_Nm_00150`_, `RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
      -  Setting a user data to NM message.
   
   .. verify:: NM Message reception in case of nmPncParticipation being TRUE
      :id: VC_SWS_ANM_00051
      
      The followings shall be satisfied relating to nmPncParticipation being TRUE
         - If `NmCluster.nmPncParticipation`_ is *TRUE* and the PNI bit in the received NM message is 1, the NM shall update the value of the associated NetworkCurrentState, reception of the BitVector in the NM message leads to a change in the actual request state of a relevant Partial Network or a channel to kFullCom.
         - If NmCluster.nmPncParticipation is TRUE and the PNI bit in the received NM message is 0, NM module still will process the user data information.
         - PnResetTime shall be configured by MachineDesign.pnResetTimer.
         - MachineDesign.pnResetTimer shall be configured to a value greater than UdpNmCluster.nmMsgCycleTime.
   
Note: If `NmCluster.nmPncParticipation`_ is *TRUE* and the PNI bit in the received NM message is 0, NM module still will process the user data information.

Note: PnResetTime specified in `DOC_PRS_2d_NetworkManagementProtocol`_ shall be configured by `MachineDesign.pnResetTimer`_ Note: `MachineDesign.pnResetTimer`_ shall be configured to a value greater than `UdpNmCluster.nmMsgCycleTime`_.


Tx Handling of NM messages
--------------------------

Note: `NmCluster.nmPncParticipation`_ enable/disable the PNI transmission as specified in chapter "Handling of Tx NM messages" of `DOC_PRS_2d_NetworkManagementProtocol`_.

Note: The usage of the CBV is mandatory in case Partial Networking is used. This has to be ensured by configuration in the respective platform.


NM message Filter Algorithm
---------------------------

.. sw_req:: SWS_ANM_00055
   :id: SWS_ANM_00055
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The range (in bytes) that contains the Partial Network request information (PN Info Range) in the received NM message shall be defined by PN Info Offset (\ `System.pncVectorOffset`_\ ) starting from byte 0 and PN Info Length (\ `System.pncVectorLength`_\ ).
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: PN Info
      :id: VC_SWS_ANM_00055
      
      The range (in bytes) that contains the Partial Network request information (PN Info Range) in the received NM message shall be defined by PN Info Offset (\ `System.pncVectorOffset`_\ ) starting from byte 0 and PN Info Length (\ `System.pncVectorLength`_\ ).
      Every bit of the PN Info Range represents one Partial Network. 
         - If the bit is set to 1 the Partial Network is requested. 
         - If the bit is set to 0 there is no request for this Partial Network
   
Example:

- PN Info Offset = 3
- PN Info Length = 2

In the above example only Byte 3 and Byte 4 of the NM message contain Partial Network request information.

Note: Every bit of the PN Info Range represents one Partial Network. If the bit is set to 1 the Partial Network is requested. If the bit is set to 0 there is no request for this Partial Network.

.. sw_req:: SWS_ANM_00081
   :id: SWS_ANM_00081
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The Nm shall optionally filter out messages containing Partial Network request information if they do not contain at least one bit set to 1 that corresponds to a Partial Network that is configured for this ECU.
   
   (`RS_Nm_00150`_, `RS_Nm_02527`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: The Nm shall optionally filter out messages containing Partial Network request information if they do not contain at least one bit set to 1 that corresponds to a Partial Network that is configured for this ECU.
      :id: VC_SWS_ANM_00081
      
      If nmPncParticipation is TRUE and the PNI bit in a received NM message is 1, the received message is filtered if any of the partial network information mapped to the received NM message is not set to 1.
   
Note: When activated the Nm Message Filter Algorithm will filter out any Nm Message not containing at least one relevant Partial Network being requested (its Bit in the PN bit vector set to 1).

.. sw_req:: allNmMessagesKeepAwake
   :id: SWS_ANM_00089
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   If no relevant Partial Network is requested in the received NM Message and `UdpNmNode.allNmMessagesKeepAwake`_ is TRUE the Message shall not be filtered out from further Rx Indication handling.
   
   (`RS_Nm_00150`_)
   
   .. note:: The following are not yet supported:
   
      -  Set allNmMessagesKeepAwake to TRUE
   
   .. verify:: In case that allNmMessagesKeepAwake is TRUE
      :id: VC_SWS_ANM_00089
      
      If no relevant Partial Network is requested in the received NM Message and `UdpNmNode.allNmMessagesKeepAwake`_ is TRUE the Message shall NOT be filtered out from further Rx Indication handling.
   
Note: This is required to enable the ECU to stay awake on any kind of NM Message.

