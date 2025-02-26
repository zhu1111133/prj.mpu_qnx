Known Limitations
===================

This section provides information about the known limitations that must be revealed to NM users.

Known Defects
------------------
None.

Incomplete Functionalities
--------------------------
The following features are not supported.

Configuration file required by Network Manegement NOT supported by Tool.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 36804
* **Status:** New
* **Detailed Description:** Network Manegement requires JSON configuration file to start-up, although Tools (VRTE Studio and vrte_fs) do not support generating the configuration file.
* **Problem Context:** N/A
* **Impact:** Users cannot generate NM configuration file by VRTE Studio or vrte_fs.
* **Possible Workarounds:** JSON manual configuration.
* **Fix planned for:** PI_2023-II

PartialNetworks(PNC)
^^^^^^^^^^^^^^^^^^^^
* **ID**: 37074
* **Status:** New
* **Detailed Description:** PartialNetworks(PNC).[RS_Nm_00044]([SWS_ANM_00070])[RS_Nm_00047]([SWS_ANM_00086])[RS_Nm_00050]([SWS_ANM_00063])[RS_Nm_00051]([SWS_ANM_91000])[RS_Nm_00150]([SWS_ANM_00051][SWS_ANM_00081][SWS_ANM_00083][SWS_ANM_00084][PRS_Nm_00045][PRS_Nm_00405])[RS_Nm_02517]([SWS_ANM_00067][SWS_ANM_00092][PRS_Nm_00341][PRS_Nm_00332])[RS_Nm_02518]([PRS_Nm_00340])[RS_Nm_02519]([SWS_ANM_00067])[RS_Nm_02520]([SWS_ANM_00051][SWS_ANM_00055][SWS_ANM_00067][PRS_Nm_00335][PRS_Nm_00337][PRS_Nm_00338][PRS_Nm_00339][PRS_Nm_00340][PRS_Nm_00407][PRS_Nm_00408])[RS_Nm_02521]([PRS_NM_00332][PRS_Nm_00341])[RS_Nm_02527]([SWS_ANM_00081]
* **Problem Context:** N/A
* **Impact:** Channel state transition by requesting PartialNetwork not available.
* **Possible Workarounds:** Nothing
* **Fix planned for:** PI_2023-IV

State transitions by nmPnHandleMultipleNetworkRequests(Specifications related to PN are not supported).
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 37074
* **Status:** New
* **Detailed Description:** State transitions by nmPnHandleMultipleNetworkRequests(Specifications related to PN are not supported).[RS_Nm_00044]([SWS_ANM_00092])[RS_Nm_00047]([SWS_ANM_00011])[RS_Nm_02517]([SWS_ANM_00092])
* **Problem Context:** N/A
* **Impact:** PartialNetwork feature not available.
* **Possible Workarounds:** Nothing
* **Fix planned for:** PI_2023-IV

State transitions in NetworkMode by Repeat Message Request Bit (Normal Operation State to Repeat Message State / Ready Sleep State to Repeat Message State).
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39366
* **Status:** New
* **Detailed Description:** State transitions in NetworkMode by Repeat Message Request Bit (Normal Operation State to Repeat Message State / Ready Sleep State to Repeat Message State).[RS_Nm_00044]([SWS_ANM_00062])[RS_Nm_00150]([PRS_Nm_00045])[RS_Nm_00047]([SWS_ANM_00019][SWS_ANM_00023])
* **Problem Context:** N/A
* **Impact:** Reception of Repeat Message Reqest Bit ignored.
* **Possible Workarounds:** Nothing
* **Fix planned for:** 2024

Delaying the transmission of NM message by nmMsgCycleOffset after entering the Repeat Message State.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39369
* **Status:** New
* **Detailed Description:** Delaying the transmission of NM message by nmMsgCycleOffset after entering the Repeat Message State.[RS_Nm_00044]([SWS_ANM_00044])[RS_Nm_00150]([SWS_ANM_00044])
* **Problem Context:** N/A
* **Impact:** nmMsgCycleOffset not available.
* **Possible Workarounds:** Nothing
* **Fix planned for:** 2024

Setting a user data to NM message.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39370
* **Status:** New
* **Detailed Description:** Setting a user data to NM message.[RS_Nm_00150]([SWS_ANM_00040][SWS_ANM_00051][PRS_Nm_00158])[RS_Nm_02520]]([SWS_ANM_00051])[PRS_Nm_00077]
* **Problem Context:** N/A
* **Impact:** User Data functionality not available.
* **Possible Workarounds:** Nothing
* **Fix planned for:** Not planned

allNmMessagesKeepAwake setting only supports FALSE.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39365
* **Status:** New
* **Detailed Description:** allNmMessagesKeepAwake setting only supports FALSE.[RS_Nm_00150]([SWS_ANM_00089])
* **Problem Context:** N/A
* **Impact:** UdpNm Message always filtered when PN bit not match with any PartialNetwork IDs.
* **Possible Workarounds:** Nothing
* **Fix planned for:** 2024

Multiple channels(Support only one channel).
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 37508
* **Status:** New
* **Detailed Description:** Multiple channels(Support only one channel).[RS_Nm_00044]([SWS_ANM_00062])
* **Problem Context:** N/A
* **Impact:** ECU cannot control bus status of multipule phisical/virtual LANs.
* **Possible Workarounds:** Nothing
* **Fix planned for:** PI_2023-V

Associating to one instance form multiple PNCs and VLANs.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39368
* **Status:** New
* **Detailed Description:** Associating to one instance form multiple PNCs and VLANs.[RS_Nm_00050]([SWS_ANM_00063])[RS_Nm_00150]([SWS_ANM_00083])
* **Problem Context:** N/A
* **Impact:** Application cannot control multipule PNCs and VLANs from with one NM instance or one NM Handle.
* **Possible Workarounds:** Application can control each required PNC and VLAN instances simultaneously via State Management.
* **Fix planned for:** 2024

FullCOM when only Network Mode.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39372
* **Status:** New
* **Detailed Description:** FullCOM when only Network Mode.[RS_Nm_00044]([SWS_ANM_00004])
* **Problem Context:** N/A
* **Impact:** NM notify StM of FullCOM in case of Prepare Bus-Sleep Mode.
* **Possible Workarounds:** Nothing
* **Fix planned for:** 2024

Sends short cycle messages on active network request only.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **ID**: 39371
* **Status:** New
* **Detailed Description:** Sends short cycle messages on active network request only.[RS_Nm_02528]([SWS_ANM_00094])
* **Problem Context:** N/A
* **Impact:** Sends short cycle messages in case of both active and passive network request.
* **Possible Workarounds:** Nothing
* **Fix planned for:** 2024

Permanent Limitations
---------------------
The following features are permanently not supported.

Functions for an ECU that acts as PNC gateway.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **Detailed Description:** Functions for an ECU that acts as PNC gateway.[RS_Nm_00150]([PRS_Nm_00406])[RS_Nm_02517]([PRS_Nm_00412][PRS_Nm_00413])[RS_Nm_02518]([PRS_Nm_00409][PRS_Nm_00410][PRS_Nm_00411])[RS_Nm_02520]([PRS_Nm_00409][PRS_Nm_00410][PRS_Nm_00411])[RS_Nm_02521]([PRS_Nm_00412][PRS_Nm_00413])[RS_Nm_02531]([PRS_Nm_00406][PRS_Nm_00409][PRS_Nm_00411][PRS_Nm_00412][PRS_Nm_00413])
* **Problem Context:** N/A
* **Impact:** N/A
* **Possible Workarounds:** Nothing

PN Shutdown Request Bit(PNSR) in The Control Bit Vector are not supported.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **Detailed Description:** PN Shutdown Request Bit(PNSR) in The Control Bit Vector are not supported. Always set to 0 when sending NM messages.[RS_Nm_00150]([PRS_Nm_00045])[RS_Nm_02518]([PRS_Nm_00331])[RS_Nm_02520]([PRS_Nm_00331])
* **Problem Context:** N/A
* **Impact:** N/A
* **Possible Workarounds:** Nothing

NM Coordinator Sleep Ready Bit in The Control Bit Vector are not supported.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **Detailed Description:** NM Coordinator Sleep Ready Bit in The Control Bit Vector are not supported. Always set to 0 when sending NM messages.[RS_Nm_00150]([PRS_Nm_00045])
* **Problem Context:** N/A
* **Impact:** N/A
* **Possible Workarounds:** Nothing

Active Wakeup Bit in The Control Bit Vector are not supported.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **Detailed Description:** Active Wakeup Bit in The Control Bit Vector are not supported. Always set to 0 when sending NM messages.[RS_Nm_00150]([PRS_Nm_00045])
* **Problem Context:** N/A
* **Impact:** N/A
* **Possible Workarounds:** Nothing

Handling of external wake-up.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **Detailed Description:** Handling of external wake-up.[RS_Nm_00047]([SWS_ANM_00087])
* **Problem Context:** N/A
* **Impact:** N/A
* **Possible Workarounds:** Application detects external wake-up and then requests FullCOM via State Management.

Communication using FlexRay.
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
* **Detailed Description:** Communication using FlexRay.[PRS_Nm_00116][PRS_Nm_00117][PRS_Nm_00118]
* **Problem Context:** N/A
* **Impact:** N/A
* **Possible Workarounds:** Nothing
