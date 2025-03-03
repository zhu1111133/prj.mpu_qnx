Partial Networking
==================

.. sw_req:: PRS_Nm_00405
   :id: PRS_NM_00405
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT
   
   It shall be possible to enable or disable the PN support (PN feature is optional).
   
   (`RS_Nm_00150`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: It shall be possible to enable or disable the PN support.
      :id: VC_PRS_NM_00405
      
      (1) It shall be possible to enable the PN support.
      (2) It shall be possible to disable the PN support.
   
.. sw_req:: PRS_Nm_00406
   :id: PRS_NM_00406
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support synchronized PNC shutdown.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   It shall be possible to enable or disable the handling of synchronized PNC shutdown (handling is optional). If handling is enabled, then also PN support shall be enabled.
   
   (`RS_Nm_00150`_, `RS_Nm_02531`_)
   
.. sw_req:: PRS_Nm_00335
   :id: PRS_NM_00335
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT
   
   Nodes participating in the communication of partial networking shall be pre-configured with the offset and range (in bytes) of the Partial Network Information within the NM message.
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: The layout of the PN Information shall be pre-configured.
      :id: VC_PRS_NM_00335
      
      (1) If PN Support is enabled, the layout of the PN Information within the NM message shall be pre-configured with PnInfoOffset and PnInfoRange (in byte).
      (2) In case of PN Support is enabled, PNI bit =1 and PNSR = 0, If the PN bit is set to 1 the Partial Network is Externally requested. Then NM state transit to the Requested state (like the Ready Sleep State).
      (3) In case of PN Support is enabled, PNI bit =1 and PNSR = 0, If the PN bit is set to 0 the Partial Network is Externally released. Then NM state keep or transit to the Not-Requested state (like the Prepare Bus-Sleep Mode).
      (4) In case of PN Support is enabled, PNI bit =1 and PNSR = 1, the PN bit is recognized the same as if PNI bit =1 and PNSR = 0. Then it shall be behaved the same.

   
Note:

Every bit (PN bit) of the PN Info Range represents one Partial Network. The following interpretation has to be considered:

- PNI bit ="'1"' and PNSR = "\`0"': If the PN bit is set to 1 the Partial Network is requested. If the bit is set to 0 there is no request for this PN.

- PNI bit ="'1"' and PNSR = "\`1"' (received by a top-level PNC coordinator): discard the PN information, because a top-level PNC coordinator should never receive a PN shutdown request. This is an error case, were an intermediate PNC coordinator or subordinated PNC node set the PNSR bit within the Nm message by accident.

- PNI bit ="'1"' and PNSR = "\`1"' (received by an intermediate PNC coordinator): All the Partial Network were the corresponding PN bits in PN info are set to 1 are indicated to be released. The remaining Partial Network (the corresponding PN bits are set to 0) are not affected.

- PNI bit ="'1"' and PNSR = "\`1"' (received by a subordinated PNC node): same as if PNI bit ="'1"' and PNSR = "\`0"'

.. sw_req:: PRS_Nm_00337
   :id: PRS_NM_00337
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   If PN support is enabled, the NM algorithm shall only process messages containing PN request information if they contain at least one bit set to 1 that corresponds to a PNC which is relevant for the ECU.
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: The behavior should be correct when PN support is enabled and All Nm Messages Keep Awake functionality is disabled.
      :id: VC_PRS_NM_00337
      
      If PN support is enabled, and All Nm Messages Keep Awake functionality is disabled, the NM algorithm shall only process messages containing PN request information if they contain at least one bit set to 1 that corresponds to a PNC which is relevant for the ECU.
   
Note: Relevance means all PNC where the ECU is interested in (e.g. configured PNCs).

.. sw_req:: PRS_Nm_00338
   :id: PRS_NM_00338
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If a message containing a PNC bit set to 1 is received, that PNC shall be considered "externally requested".
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: NM state keep awake while next period if there are any message that meaning of "externally requested".
      :id: VC_PRS_NM_00338
      
      If the PN Support is enabled, and if a message containing a PNC bit set to 1 is received, and the ECU is interested in this PNC, that PNC shall be considered "externally requested".
      Then If there is no internal request, NM state keep awake while next period. (This is like keeping ReadySleepState state when NMmsg is received at the Physical Channel.)
   
.. sw_req:: PRS_Nm_00407
   :id: PRS_NM_00407
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If a message containing a PNC bit set to 0 is received, that PNC shall be considered "externally released".
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: The behavior of "externally released" shall be correct.
      :id: VC_PRS_NM_00407
      
      (1) If the PN Support is enabled, and if a message containing a PNC bit set to 0 is received, and the ECU is interested in this PNC, that PNC shall be considered "externally released".
          Then If there is no internal request, NM state transit towards the BusSleep mode (this is like from the ReadySleepState to Prepare Bus-Sleep Mode or from the Prepare Bus-Sleep Mode to the BusSleepMode).
      (2) If the PN Support is enabled, and if a message containing a PNC bit set to 0 is received, and the ECU is interested in this PNC, that PNC shall be considered "externally released".
          Then If there is internal request, NM state keep the Requested state (like the NormalOperationState).

   
.. sw_req:: PRS_Nm_00339
   :id: PRS_NM_00339
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If one or more applications are requesting a PNC this PNC shall be considered "internally requested".
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: When NM get any "internally request" from application, NM state keep the Requested state and send the NMmsg containing a PNC bit set to 1.
      :id: VC_PRS_NM_00339
      
      If the PN Support is enabled, and if one or more applications are requesting a PNC, and the ECU is interested in this PNC, this PNC shall be considered "internally requested". 
      Then NM state keep the Requested state (like the NormalOperationState) and send the NMmsg containing a PNC bit set to 1.
   
.. sw_req:: PRS_Nm_00408
   :id: PRS_NM_00408
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If no application of an ECU requesting a PNC anymore, then this PNC shall be considered as "internally released".
   
   (`RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: The behavior of "internally released" shall be correct.
      :id: VC_PRS_NM_00408
      
      If the PN Support is enabled, and if no application of an ECU is requesting a PNC anymore, then this PNC shall be considered as "internally released".
      Then NM state transit to the Not-Requested state (like the ReadySleepState) and send the NMmsg containing a PNC bit set to 0.
   

Handling of Rx NM messages
--------------------------

.. sw_req:: PRS_Nm_00328
   :id: PRS_NM_00328
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE, SC_NM_UDP
   
   If PN support is disabled on a specific node, then its NM shall ignore any partial networking information contained in the received message.
   
   (`RS_Nm_00150`_, `RS_Nm_02517`_, `RS_Nm_02518`_)
   
   .. verify:: In case of PN support is disabled and PNI bit is true, NM shall interpret it correctly.
      :id: VC_PRS_NM_00328
      
      In case of PN support is disabled, even if NM received NM message contained any partial networking information with PNI bit is true, then NM shall interpret it correctly except for this partial networking information bytes.
   
.. sw_req:: PRS_Nm_00329
   :id: PRS_NM_00329
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE, SC_NM_UDP
   
   If the PN support is enabled on a specific node and the PNI bit in the received NM message is 0, the node's NM shall ignore the partial networking information bytes of the message.
   
   (`RS_Nm_02518`_, `RS_Nm_02520`_)
   
   .. verify:: PNI bit in the received NM message is 0, partial networking information bytes shall be ignored.
      :id: VC_PRS_NM_00329
      
      If the PN support is enabled, and the PNI bit in the received NM message is 0, the node’s NM shall ignore the partial networking information bytes of the message. 
   
.. sw_req:: PRS_Nm_00331
   :id: PRS_NM_00331
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support synchronized PNC shutdown.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   If the PN support is enabled, the PNI bit is set to 1 and the PNSR bit is set to 0 in the received NM message, NM shall process the Partial Networking Information of the NM message.
   
   (`RS_Nm_02518`_, `RS_Nm_02520`_)
   
.. sw_req:: PRS_Nm_00409
   :id: PRS_NM_00409
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support synchronized PNC shutdown.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   If synchronized PNC shutdown is enabled, a NM message is received in the role of a top-level PNC coordinator and PNI bit and PNSR bit are set to 1, then NM shall discard the NM message.
   
   (`RS_Nm_02518`_, `RS_Nm_02520`_, `RS_Nm_02531`_)
   
Note: A PN shutdown message (PNI bit = 1 and PNSR bit = 1) should never be received by a top-level PNC coordinator, because only the top-level PNC coordinator could initiate a PN shutdown message. This is an error case were an intermediate PNC coordinator or a subordinated PNC transmit a PN shutdown message by accident to top-level PNC coordinator. Therefore the top-level PNC coordinator shall discard the NM message.



.. sw_req:: PRS_Nm_00410
   :id: PRS_NM_00410
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support PN synchronized shutdown.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   If the PN synchronized shutdown error reaction is enabled and the received NM message is discarded due to [:need:`PRS_NM_00409`], then the top-level PNC coordinator shall immediately transmit an NM message with all "\`internally requested"' and "\`externally requested"' PNCs as Partial Network Information.
   
   (`RS_Nm_02518`_, `RS_Nm_02520`_)
   
.. sw_req:: PRS_Nm_00411
   :id: PRS_NM_00411
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support synchronized PNC shutdown.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   If synchronized PNC shutdown is enabled, a NM message is received in the role of an intermediate PNC coordinator and PNI bit and PNSR bit are set to 1, then NM shall release the indicated PNCs (PN bits which are set to 1 within the PN info), reset the PN reset timer and forward the received NM message with PNI bit and PNSR bit set to 1 and the according PNCs set to 1 to all subordinated ECUs.
   
   (`RS_Nm_02518`_, `RS_Nm_02520`_, `RS_Nm_02531`_)
   
Note:



- An intermediate PNC coordinator has to forward the received NM message to all remaining communication channels.

- Subordinated ECUs could be either further intermediate PNC coordinators and/or subordinated PNC nodes.

- A subordinated PNC node has no special handling upon reception of a PN shutdown message. It just handle the received NM message as specified in [:need:`PRS_NM_00331`].

.. sw_req:: PRS_Nm_00340
   :id: PRS_NM_00340
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   If one PNC is not requested again (relevant PNC bit is not set to 1 again) within [PnResetTime] this PN shall be considered as "not requested".
   
   (`RS_Nm_02518`_, `RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: NM state transit to the Not-Requested state when one PNC is not requested again within [PnResetTime].
      :id: VC_PRS_NM_00340
      
      If the PN support is enabled, and if one PNC is not requested again (relevant PNC bit is not set to 1 again) within [PnResetTime] this PN shall be considered as "not requested" and "externally Released".
      Then NM state transit to the Not-Requested state (like the ReadySleepState).
   

Handling of Tx NM messages
--------------------------

.. sw_req:: PRS_Nm_00332
   :id: PRS_NM_00332
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   If the PN support is enabled in a node, its NM shall set the value of the transmitted PNI bit in the CBV to 1.
   
   (`RS_Nm_02517`_, `RS_Nm_02521`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: NM shall set the value of the transmitted PNI bit correctly.
      :id: VC_PRS_NM_00332
      
      If the PN support is enabled, its NM shall set the value of the transmitted PNI bit in the CBV to 1.
   
.. sw_req:: PRS_Nm_00333
   :id: PRS_NM_00333
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   If the PN support is disabled in a node, its NM shall set the value of the transmitted PNI bit in the CBV to 0.
   
   (`RS_Nm_02517`_, `RS_Nm_02521`_)
   
   .. verify:: If the PN support is disabled, its NM shall set the value of the transmitted PNI bit in the CBV to 0.
      :id: VC_PRS_NM_00333
      
      If the PN support is disabled, its NM shall set the value of the transmitted PNI bit in the CBV to 0.
   
.. sw_req:: PRS_Nm_00341
   :id: PRS_NM_00341
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   For PNCs that are "internally requested" the corresponding bit in the PN request information shall be set to 1 before sending the NM message.
   
   (`RS_Nm_02517`_, `RS_Nm_02521`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: For PNCs that are "internally requested" the corresponding bit in the PN request information shall be set to 1.
      :id: VC_PRS_NM_00341
      
      If the PN support is enabled, for PNCs that are "internally requested" the corresponding bit in the PN request information shall be set to 1 before sending the NM message.

Constraint: The usage of the CBV is mandatory in case Partial Networking is used. This must be ensured by configuration in the respective platform.

.. sw_req:: PRS_Nm_00412
   :id: PRS_NM_00412
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support a top-level PNC coordinator or an intermediate PNC coordinator, only a subordinated PNC node.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   For PNCs that are "\`internally requested"' or "\`externally requested"' the corresponding bit in the PN request information shall be set to 1 before sending the NM message in the role of a top-level PNC coordinator or an intermediate PNC coordinator.
   
   (`RS_Nm_02517`_, `RS_Nm_02521`_, `RS_Nm_02531`_)
   
.. sw_req:: PRS_Nm_00413
   :id: PRS_NM_00413
   :status: rejected
   :reject_reason: AUTOSAR Adaptive is not support synchronized PNC shutdown.(Known Limitations of AUTOSAR Adaptive SWS)
   :safety_level: QM
   :securityrelevant: False
   
   If synchronized PNC shutdown is enabled and NM detect an transition of PNCs from "\`requested"' to "\`released"' (independent if externally or internally requested), the corresponding bit of those released PNCs shall be set to 1, the remaining shall be set 0 and the PNSR bit in CBV shall be set to 1 before sending the PN shutdown message.
   
   (`RS_Nm_02517`_, `RS_Nm_02521`_, `RS_Nm_02531`_)
   
