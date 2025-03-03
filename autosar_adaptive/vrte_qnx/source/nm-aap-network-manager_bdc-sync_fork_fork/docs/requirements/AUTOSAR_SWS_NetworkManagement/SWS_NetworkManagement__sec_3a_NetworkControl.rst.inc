NetworkControl
==============

Logical network handles are a mapped to one or more partial or physical networks, while a partial network itself can be mapped to one or multiple physical networks. By using the logical network hanlde all assigned partial networks, VLANs and underlying physical channel(s) are controlled together.

With the introduction of the *State Management* functional cluster, *Network Management* no longer receives logical network requests from applications, instead they are controlled by the *State Management*. *State Management* can split the one or more applications in multiple functions that might require network communication. Applications (or part of) would then request different functions to be activated/deactivated from *State Management* and then *State Management* would in turn, depending on configuration, request/release different logical networks. NM checks then the requested state over all logical networks handles and will activate or deactivate the according physical networks.

.. sw_req:: SWS_ANM_00063
   :id: SWS_ANM_00063
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT
   
   Each port offered by *NM* shall enable control of one logical :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` which in turn can be mapped to partial networks or VLANs.
   
   (`RS_Nm_00050`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
      -  Associating to one instance form multiple PNCs and VLANs.
   
   .. verify:: Controlling VLANs or partial networks by way of a NmNetworkHandle.
      :id: VC_SWS_ANM_00063
      
      Each port offered by *NM* shall enable control of one logical :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` which is mapped to 
         - a VLAN
         - a partial network
         - any partial networks and VLANs.
   
Note: In the Manifest the untagged VLAN represents the physical ethernet channel.

.. sw_req:: SWS_ANM_00066
   :id: SWS_ANM_00066
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT
   
   Each logical :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` shall be mapped to partial networks(via :ref:`PncMappingIdent<ARMetaClass_PncMappingIdent>`\ ) and/or VLANs (via :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>`\ ). Configurations where a logical :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` maps the same VLAN directly and via partial network(s) shall not be possible.
   
   (`RS_Nm_00047`_)
   
   .. verify:: A logical NmNetworkHandle mapping to the same VLAN via different partial networks.
      :id: VC_SWS_ANM_00066
      
      A logical :ref:`NmNetworkHandle<ARMetaClass_NmNetworkHandle>` mapping to the same VLAN via different partial networks shall be detected and Nm terminates itself.
   
.. sw_req:: SWS_ANM_00067
   :id: SWS_ANM_00067
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE
   
   If partial networking is used a mapping between partial network(s) and :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` shall be configured in :ref:`PncMapping<ARMetaClass_PncMapping>`.
   
   (`RS_Nm_02517`_, `RS_Nm_02519`_, `RS_Nm_02520`_)
   
   .. note:: The following are not yet supported:
   
      -  PartialNetworks(PNC)
   
   .. verify:: a mapping between partial networks(s) and Class:EthernetCommunicationConnector is configured in Class:PncMapping.
      :id: VC_SWS_ANM_00067
      
      Sending and receiving NM messages as set by Class:PncMapping works correctly. If a mapping between partial networks(s) and Class:EthernetCommunicationConnector is not match, NM will not use the incorrect setting.
   
Note: One Partial Network can be mapped to several VLAN(s)

