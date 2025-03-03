Message Format
==============

Message Layout is shown in `DOC_PRS_2d_NetworkManagementProtocol`_, chapter 5.1.

Note: As mentioned in `DOC_PRS_2d_NetworkManagementProtocol`_, the length of an NM packet shall not exceed the MTU (Maximum Transmission Unit) of the underlying physical transport layer.


Source Node Identifier
----------------------

.. sw_req:: SWS_ANM_00033
   :id: SWS_ANM_00033
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The location of the source node identifier shall be configurable using `UdpNmCluster.nmNidPosition`_. If `UdpNmCluster.nmNidPosition`_ is not set, NID shall not be contained in the Nm messages.
   
   (`RS_Nm_00150`_, `RS_Nm_02505`_)
   
   .. verify:: Position of Source Node Identifier.
      :id: VC_SWS_ANM_00033
      
      The location of the source node identifier shall be configurable using `UdpNmCluster.nmNidPosition`_. If `UdpNmCluster.nmNidPosition`_ is not set, NID shall not be contained in the Nm messages.
   
.. sw_req:: SWS_ANM_00034
   :id: SWS_ANM_00034
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The source node identifier shall be set with configurable Node-Id value `NmNode.nmNodeId`_ unless the location of the source node identifier is set to Off.
   
   (`RS_Nm_02508`_, `RS_Nm_02505`_)
   
   .. verify:: Source Node Identifier in transmitted NM message.
      :id: VC_SWS_ANM_00034
      
      The source node identifier shall be set with configurable Node-Id value `NmNode.nmNodeId`_ unless the location of the source node identifier is set to Off.
   

Control Bit Vector
------------------

The format (bit-layout) and definition of the CBV is shown in `DOC_PRS_2d_NetworkManagementProtocol`_, chapter 5.1.2 Control Bit Vector.

.. sw_req:: SWS_ANM_00035
   :id: SWS_ANM_00035
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   The location of the Control Bit Vector shall be configurable using `UdpNmCluster.nmCbvPosition`_. If `UdpNmCluster.nmCbvPosition`_ is not set, CBV shall not be contained in the Nm messages.
   
   (`RS_Nm_00150`_)
   
   .. verify:: Position of Control Bit Vector.
      :id: VC_SWS_ANM_00035
      
      The location of the Control Bit Vector shall be configurable using `UdpNmCluster.nmCbvPosition`_. If `UdpNmCluster.nmCbvPosition`_ is not set, CBV shall not be contained in the Nm messages.
   
.. sw_req:: SWS_ANM_00037
   :id: SWS_ANM_00037
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MESSAGE, SC_NM_UDP
   
   Repeat Message Request Bit shall always be set to 0 in the transmitted NM message.
   
   (`RS_Nm_00151`_)
   
   .. verify:: CBV of transmitted NM message (Repeat Message Request Bit).
      :id: VC_SWS_ANM_00037
      
      Repeat Message Request Bit shall always be set to 0 in the transmitted NM message.
   
.. sw_req:: SWS_ANM_00038
   :id: SWS_ANM_00038
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MESSAGE, SC_NM_UDP
   
   Active Wakeup Bit shall always be set to 0 in the transmitted NM message.
   
   (`RS_Nm_00151`_)
   
   .. verify:: CBV of transmitted NM message (Active Wakeup Bit).
      :id: VC_SWS_ANM_00038
      
      Active Wakeup Bit shall always be set to 0 in the transmitted NM message.
   
.. sw_req:: SWS_ANM_00071
   :id: SWS_ANM_00071
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MESSAGE, SC_NM_UDP
   
   NM Coordinator Sleep Ready Bit shall always be set to 0 in the transmitted NM message.
   
   (`RS_Nm_00151`_)
   
   .. verify:: CBV of transmitted NM message (NM Coordinator Sleep Ready Bit).
      :id: VC_SWS_ANM_00071
      
      NM Coordinator Sleep Ready Bit shall always be set to 0 in the transmitted NM message.
   
.. sw_req:: SWS_ANM_00091
   :id: SWS_ANM_00091
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_MESSAGE, SC_NM_UDP
   
   Partial Network Learning Bit (PNL) shall always be set to 0 in the transmitted NM message.
   
   (`RS_Nm_00151`_)
   
   .. verify:: CBV of transmitted NM message (PNL Bit).
      :id: VC_SWS_ANM_00091
      
      Partial Network Learning Bit (PNL) shall always be set to 0 in the transmitted NM message.
   

User Data
---------

.. sw_req:: SWS_ANM_00040
   :id: SWS_ANM_00040
   :status: new/changed
   :safety_level: QM
   :securityrelevant: False
   
   If NM user data is configured (i.e. `UdpNmCluster.nmUserDataLength`_ is existing with a value greater than 0) it shall be always included in the NM message.
   
   (`RS_Nm_00150`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_ANM_00040
      
      <Verification criteria text>
   
Note: the range (in bytes) that contains the user data in the received NM message is defined by `UdpNmCluster.nmUserDataLength`_.

Note: UserData does not include the PNI in case the Partial Networking is active. Received and Transmitted UserData does not overlap with the PNI.

