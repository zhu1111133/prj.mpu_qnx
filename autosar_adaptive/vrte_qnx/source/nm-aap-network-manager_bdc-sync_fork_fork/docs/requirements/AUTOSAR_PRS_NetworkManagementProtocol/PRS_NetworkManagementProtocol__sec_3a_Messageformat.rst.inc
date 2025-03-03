NM message format
=================


.. _tab_3a_NM_meage_layout__ae9c1a1f:
   
   +------------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
   |            | **Bit 7** | **Bit 6** | **Bit 5** | **Bit 4** | **Bit 3** | **Bit 2** | **Bit 1** | **Bit 0** |
   +============+===========+===========+===========+===========+===========+===========+===========+===========+
   | **Byte 0** | Control Bit Vector (default)                                                                  |
   +------------+-----------------------------------------------------------------------------------------------+
   | **Byte 1** | Source Node Identifier (default)                                                              |
   +------------+-----------------------------------------------------------------------------------------------+
   | **Byte 2** | User data 0                                                                                   |
   +------------+-----------------------------------------------------------------------------------------------+
   | **Byte 3** | User data 1                                                                                   |
   +------------+-----------------------------------------------------------------------------------------------+
   | **Byte 4** | User data 2                                                                                   |
   +------------+-----------------------------------------------------------------------------------------------+
   | **Byte 5** | User data 3                                                                                   |
   +------------+-----------------------------------------------------------------------------------------------+
   | **...**    | ...                                                                                           |
   +------------+-----------------------------------------------------------------------------------------------+
   | **Byte n** | User data n-2                                                                                 |
   +------------+-----------------------------------------------------------------------------------------------+

.. sw_req:: PRS_Nm_00076
   :id: PRS_NM_00076
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MESSAGE
   
   The length of a NM message shall not exceed the MTU of the underlying physical transport layer.
   
   .. verify:: NM processes a maximum NM message size of 64 bytes.
      :id: VC_PRS_NM_00076
      
      | PRS_NM_00076 is implemented in “source/nm_message/include/NmMessage.h”, “source/nm_message/src/NmMessage.cpp” and “source/udp/src/UdpServer.cpp”.
      | In “source/nm_message/include/NmMessage.h”, the max size of a NM message processed is defined as 64 bytes by the UDPNM_PDU_LENGTH_MAX.
      | When processing a NM message, do not access the buffer beyond UDPNM_PDU_LENGTH_MAX.
   
.. sw_req:: PRS_Nm_00077
   :id: PRS_NM_00077
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   The length (in bytes) of the user data in a NM message shall be configured by [UserDataLength].
   
   .. verify:: <VC Head>
      :id: VC_PRS_NM_00077
      
      <Verification criteria text>
   

Source Node Identifier
----------------------

.. sw_req:: PRS_Nm_00074
   :id: PRS_NM_00074
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The location of the source node identifier shall be configurable to position Byte 0 or Byte 1 or Off (default: Byte 1). For FlexRay the source node identifier shall only be configurable to position Byte 1 or Off (default: Byte 1).
   
   (`RS_Nm_00150`_, `RS_Nm_02505`_)
   
   .. verify:: The location of the source node identifier shall be configurable.
      :id: VC_PRS_NM_00074
      
      (1) The location of the source node identifier shall be configurable to position Byte 0. 
      (2) The location of the source node identifier shall be configurable to position Byte 1. 
      (3) The location of the source node identifier shall be configurable to position Off. 
      (4) If the location of the source node identifier is not specified in the configuration file, it shall be configured to position Byte 1 as default. 
   
.. sw_req:: PRS_Nm_00013
   :id: PRS_NM_00013
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The source node identifier shall be available (set to a configurable value) unless the location of the source node identifier is set to Off.
   
   (`RS_Nm_00150`_, `RS_Nm_02505`_)
   
   .. verify:: The source node identifier shall be available.
      :id: VC_PRS_NM_00013
      
      (1) If the NmNidPosition is set to 0 or 1, the soucenode identifier shall be available.
      (2) If the NmNidPosition is set to Off, the soucenode identifier shall be unavailable.
   

Control Bit Vector
------------------

.. sw_req:: PRS_Nm_00075
   :id: PRS_NM_00075
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The location of the Control Bit Vector shall be configurable to position Byte 0 or Byte 1 or Off (default: Byte 0). For FlexRay the Control Bit Vector shall be non-configurable and always be set to position Byte 0.
   
   (`RS_Nm_00150`_)
   
   .. verify:: The location of the Control Bit Vector shall be configurable.
      :id: VC_PRS_NM_00075
      
      (1) The location of the Control Bit Vector shall be configurable to position Byte 0. 
      (2) The location of the Control Bit Vector shall be configurable to position Byte 1. 
      (3) The location of the Control Bit Vector shall be configurable to position Off. 
      (4) If the location of the Control Bit Vector is not specified in the configuration file, it shall be configured to position Byte 0 as default. 
   
.. sw_req:: PRS_Nm_00045
   :id: PRS_NM_00045
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MESSAGE
   
   The Control Bit Vector shall consist of:
   
   - 
     - [] Bit 0: Repeat Message Request
     - [] 0: Repeat Message State not requested
     - [] 1: Repeat Message State requested

   - 
     - [] Bit 1: PN Shutdown Request Bit (PNSR)
     - [] 0: NM message does not contain synchronized Partial Network shutdown request
     - [] 1: NM message does contain synchronized Partial Network shutdown request for at least one PNC

   - 
     - [] Bit 3: NM Coordinator Sleep Ready Bit
     - [] 0: Start of synchronized shutdown is not requested by main coordinator
     - [] 1: Start of synchronized shutdown is requested by main coordinator

   - 
     - [] Bit 4: Active Wakeup Bit
     - [] 0: Node has not woken up the network (passive wakeup)
     - [] 1: Node has woken up the network (active wakeup)

   - 
     - [] Bit 5: Partial Network Learning Bit (PNL)
     - [] 0: PNC learning is not requested
     - [] 1: PNC learning is requested

   - 
     - [] Bit 6: Partial Network Information Bit (PNI)
     - [] 0: NM message contains no Partial Network request information
     - [] 1: NM message contains Partial Network request information

   - 
     - [] Bits 2,7 are reserved for future extensions
     - [] 0: Disabled/Reserved for future usage


   (`RS_Nm_00150`_)
   
   .. note:: The following are not yet supported:

      -  PartialNetworks(PNC)
      -  Repeat Message Request
   
      The following features are permanently not supported:

      -  PN Shutdown Request Bit (PNSR)
      -  NM Coordinator Sleep Ready Bit
      -  Active Wakeup Bit
   
   .. verify:: The behavior of CBV bits shall be correct.
      :id: VC_PRS_NM_00045
      
      (1) The "Repeat Message Request" bit (Bit0) shall be recognized as :
         value 0: Repeat Message State not requested
         value 1: Repeat Message State requested
      (2) The PN Shutdown Request Bit (PNSR) (Bit1) shall be recognized as :
         value 0: NM message does not contain synchronized Partial Network shutdown request
         value 1: NM message does contain synchronized Partial Network shutdown request for at least one PNC
      (3) Partial Network Information Bit (PNI) (Bit6) shall be recognized as :
         value 0: NM message contains no Partial Network request information
         value 1: NM message contains Partial Network request information
   

.. _tab_3a_CBV_layout__56e478d6:
   
   +--------------+-----------+-----------------------------+--------------------------+---------------+----------------------------+-----------+-------------------------+------------------------+
   |              | **Bit 7** | **Bit 6**                   | **Bit 5**                | **Bit 4**     | **Bit 3**                  | **Bit 2** | **Bit 1**               | **Bit 0**              |
   +==============+===========+=============================+==========================+===============+============================+===========+=========================+========================+
   | **Byte 0/1** | Reserved  | Partial Network Information | Partial Network Learning | Active Wakeup | NM Coordinator Sleep Ready | Reserved  | PN Shutdown Request Bit | Repeat Message Request |
   +--------------+-----------+-----------------------------+--------------------------+---------------+----------------------------+-----------+-------------------------+------------------------+

Note: For FlexRay bit 7 is used as the Vote bit in certain schedule variants.

Note: Bit 1 and 2 were used in R3.2 as NM Coordinator ID (Low Bit)


User Data
---------

User Data is considered all data not being part of CBV and NID.

.. sw_req:: PRS_Nm_00158
   :id: PRS_NM_00158
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   It shall be possible to enable or disable the support of NM user data (NM user data is optional).
   
   (`RS_Nm_00150`_)
   
   .. verify:: <VC Head>
      :id: VC_PRS_NM_00158
      
      <Verification criteria text>
   
