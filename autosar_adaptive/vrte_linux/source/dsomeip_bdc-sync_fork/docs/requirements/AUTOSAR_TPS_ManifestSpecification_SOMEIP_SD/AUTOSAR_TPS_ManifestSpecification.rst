.. _TPS_ManifestSpecification:

#########################
Specification of Manifest
#########################

   ========================== =================================
   Document Title             Specification of Manifest
   Document Owner             AUTOSAR
   Document Responsibility    AUTOSAR
   Document Identification No 713
   Document Classification    
   Document Status            published
   Part of AUTOSAR Standard   Adaptive Platform
   Part of Standard Release   R21-11
   ========================== =================================
   
   +-------------------------------------------------------------------------------------------------------------------------+
   | Document Change History                                                                                                 |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | Date       | Release | Changed by                 | Description                                                         |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2021-11-25 | R21-11  | AUTOSAR Release Management | - Removal of REST support                                           |
   |            |         |                            | - Rework of signal-to-service conversion                            |
   |            |         |                            | - Rework of raw data stream configuration                           |
   |            |         |                            | - Rework of diagnostic mapping                                      |
   |            |         |                            | - minor corrections / clarifications / editorial changes            |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2020-11-30 | R20-11  | AUTOSAR Release Management | - Remodeling of Phm contribution                                    |
   |            |         |                            | - Reporting of Security Events                                      |
   |            |         |                            | - Support for cryptographic Operations                              |
   |            |         |                            | - Remodeling of Diagnostic Mapping                                  |
   |            |         |                            | - minor corrections / clarifications / editorial changes            |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2019-11-28 | R19-11  | AUTOSAR Release Management | - Overhaul of Signal-to-Service Translation                         |
   |            |         |                            | - Support for Raw Data Streams                                      |
   |            |         |                            | - Support for Vehicle Package                                       |
   |            |         |                            | - Support for Service Versioning                                    |
   |            |         |                            | - Changed Document Status from Final to published                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2019-03-29 | 19-03   | AUTOSAR Release Management | - Introduction of Diagnostic Port Interfaces                        |
   |            |         |                            | - Overhaul of Software Cluster and introduction of Software Package |
   |            |         |                            | - Support for Identity and Access Management                        |
   |            |         |                            | - Network Management Configuration                                  |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2018-10-31 | 18-10   | AUTOSAR Release Management | - Finish introduction of CppImplementationDataType                  |
   |            |         |                            | - Support for optional elements in structures                       |
   |            |         |                            | - Rework configuration of adaptive platform modules                 |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2018-03-29 | 18-03   | AUTOSAR Release Management | - Time Synchronization                                              |
   |            |         |                            | - DDS Deployment                                                    |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2017-10-27 | 17-10   | AUTOSAR Release Management | - Optional elements in Service Interfaces                           |
   |            |         |                            | - Interaction with web services                                     |
   |            |         |                            | - Secure Communication                                              |
   |            |         |                            | - Support for interaction with crypto and persistency               |
   |            |         |                            | - Signal-to-Service translation                                     |
   |            |         |                            | - Support for E2E communication                                     |
   |            |         |                            | - Platform Health Management                                        |
   |            |         |                            | - Uploadable Software Package                                       |
   +------------+---------+----------------------------+---------------------------------------------------------------------+
   | 2017-03-31 | 17-03   | AUTOSAR Release Management | - Initial release                                                   |
   +------------+---------+----------------------------+---------------------------------------------------------------------+

 


.. _Disclaimer:

**Disclaimer**

This work (specification and/or software implementation) and the material contained in it, as released by AUTOSAR, is for the purpose of information only. AUTOSAR and the companies that have contributed to it shall not be liable for any use of the work.

The material contained in this work is protected by copyright and other types of intellectual property rights. The commercial exploitation of the material contained in this work requires a license to such intellectual property rights.

This work may be utilized or reproduced without any modification, in any form or by any means, for informational purposes only. For any other purpose, no part of the work may be utilized or reproduced, in any form or by any means, without permission in writing from the publisher.

The work has been developed for automotive applications only. It has neither been developed, nor tested for non-automotive applications.

The word AUTOSAR and the AUTOSAR logo are registered trademarks.

_`DOC_EXP_2d_LayeredSoftwareArchitecture`: "Layered Software Architecture"; Publisher: AUTOSAR

_`DOC_TR_2d_Glossary`: "Glossary"; Publisher: AUTOSAR

_`DOC_SOA_2d_RM_2d_CS`: "Reference Model for Service Oriented Architecture 1.0"; Publisher: OASIS; URL: https://www.oasis-open.org/committees/download.php/19679/soa-rm-cs.pdf

_`DOC_SWS_2d_Persistency`: "Specification of Persistency"; Publisher: AUTOSAR

_`DOC_IEEE1003_2e_13_2d_2003`: "IEEE Standard for Information Technology- Standardized Application Environment Profile (AEP)-POSIX Realtime and Embedded Application Support"; Publisher: ; URL: https://standards.ieee.org/findstds/standard/1003.13-2003.html

_`DOC_SWS_2d_IdentityAndAccessManagement`: "Specification of Identity and Access Management"; Publisher: AUTOSAR

_`DOC_EXP_2d_ARAComAPI`: "Explanation of ara::com API"; Publisher: AUTOSAR

_`DOC_ISO_2d_10646`: "Information technology -- Universal Coded Character Set (UCS)"; Publisher: ISO; URL: http://www.iso.org

_`DOC_PRS_2d_SOMEIPProtocol`: "SOME/IP Protocol Specification"; Publisher: AUTOSAR

_`DOC_TPS_2d_DiagnosticExtractTemplate`: "Diagnostic Extract Template"; Publisher: AUTOSAR

_`DOC_SWS_2d_Diagnostics`: "Specification of Diagnostics"; Publisher: AUTOSAR

_`DOC_SWS_2d_ExecutionManagement`: "Specification of Execution Management"; Publisher: AUTOSAR

_`DOC_TPS_2d_SecurityExtractTemplate`: "Security Extract Template"; Publisher: AUTOSAR

_`DOC_SWS_2d_PlatformHealthManagement`: "Specification of Platform Health Management"; Publisher: AUTOSAR

_`DOC_SWS_2d_TimeSynchronization`: "Specification of Time Synchronization"; Publisher: AUTOSAR

_`DOC_ISO_2d_13400`: "Road vehicles -- Diagnostic communication over Internet Protocol (DoIP)"; Publisher: ISO; URL: http://www.iso.org

_`DOC_PRS_2d_LogAndTraceProtocol`: "Log and Trace Protocol Specification"; Publisher: AUTOSAR

_`DOC_SWS_2d_Cryptography`: "Specification of Cryptography"; Publisher: AUTOSAR

_`DOC_PRS_2d_SOMEIPServiceDiscoveryProtocol`: "SOME/IP Service Discovery Protocol Specification"; Publisher: AUTOSAR

_`DOC_DDS_2d_RPC`: "RPC over DDS, Version 1.0"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-RPC/1.0

_`DOC_DDS`: "Data Distribution Service (DDS), Version 1.4"; Publisher: OMG; URL: http://www.omg.org/spec/DDS/1.4

_`DOC_DDS_2d_XML`: "DDS Consolidated XML Syntax, Version 1.0"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-XML

_`DOC_SWS_2d_E2ELibrary`: "Specification of SW-C End-to-End Communication Protection Library"; Publisher: AUTOSAR

_`DOC_PRS_2d_E2EProtocol`: "E2E Protocol Specification"; Publisher: AUTOSAR

_`DOC_DDS_2d_SECURITY`: "DDS Security, Version 1.1"; Publisher: OMG; URL: https://www.omg.org/spec/DDS-SECURITY/1.1

_`DOC_SWS_2d_CommunicationManagement`: "Specification of Communication Management"; Publisher: AUTOSAR

_`DOC_TPS_2d_SoftwareComponentTemplate`: "Software Component Template"; Publisher: AUTOSAR

_`DOC_SWS_2d_SecureOnboardCommunication`: "Specification of Secure Onboard Communication"; Publisher: AUTOSAR

_`DOC_TPS_2d_SystemTemplate`: "System Template"; Publisher: AUTOSAR

_`DOC_TPS_2d_GenericStructureTemplate`: "Generic Structure Template"; Publisher: AUTOSAR



ApplicationEndpoint
===================

.. sw_req:: Semantics of ApApplicationEndpoint
   :id: TPS_MANI_03280
   :status: rejected
   :reject_reason: Split in three requirements in order to make the requirements atomic
   :safety_level: QM
   :securityrelevant: False
   :tags:
      SPLIT,
      DELEGATED   

   The :ref:`ApApplicationEndpoint<ARMetaClass_ApApplicationEndpoint>` defines a UDP or TCP Port on a :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` and defines together with the :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` that is referenced by the same :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` in the role `EthernetCommunicationConnector.unicastNetworkEndpoint`_ a local endpoint of a network communication path, i.e. a Socket.
   
   (`RS_MANI_00014`_)
   
   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03280
      
      <Verification criteria text>
   
.. _`ApApplicationEndpoint definition`:

.. figure:: img/AR_MetaModel_DOC_APApplicationEndpoint.png
   
   ApApplicationEndpoint definition
   

.. _Table__AR_MetaModel_ApApplicationEndpoint:
   
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                 | **ApApplicationEndpoint**\ _`ARMetaClass_ApApplicationEndpoint`                                                                                                                     |
   +===========================================================+=====================================================================================================================================================================================+
   | **Package**                                               | M2::AUTOSARTemplates::AdaptivePlatform::ServiceInstanceManifest::APApplicationEndpoint                                                                                              |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                  | An application endpoint is the endpoint on an Ecu in terms of application addressing (e.g. UDP or TCP Port).                                                                        |
   |                                                           |                                                                                                                                                                                     |
   |                                                           | **Tags:**\ atp.Status=draft                                                                                                                                                         |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                  | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, :ref:`Referrable<ARMetaClass_Referrable>`                                                         |
   +-----------------------------------------------------------+-----------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                             | **Type**                                      | **Mult.** | **Kind** | **Note**                                                                                                     |
   +-----------------------------------------------------------+-----------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | priority\ _`ApApplicationEndpoint.priority`               | PositiveInteger                               | 0..1      | attr     | This attribute defines the VLAN frame priority where values from 0 (best effort) to 7 (highest) are allowed. |
   |                                                           |                                               |           |          |                                                                                                              |
   |                                                           |                                               |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +-----------------------------------------------------------+-----------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+
   | tpConfiguration\ _`ApApplicationEndpoint.tpConfiguration` | :ref:`TcpUdpConfig<ARMetaClass_TcpUdpConfig>` | 0..1      | aggr     | Configuration of the used transport protocol.                                                                |
   |                                                           |                                               |           |          |                                                                                                              |
   |                                                           |                                               |           |          | **Tags:**\ atp.Status=draft                                                                                  |
   +-----------------------------------------------------------+-----------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_TcpUdpConfig:
   
   +----------------+-------------------------------------------------------------------------------+
   | **Class**      | **TcpUdpConfig**\ _`ARMetaClass_TcpUdpConfig` (abstract)                      |
   +================+===============================================================================+
   | **Package**    | M2::AUTOSARTemplates::SystemTemplate::Fibex::Fibex4Ethernet::EthernetTopology |
   +----------------+-------------------------------------------------------------------------------+
   | **Note**       | Tcp or Udp Transport Protocol Configuration.                                  |
   +----------------+-------------------------------------------------------------------------------+
   | **Base**       | ARObject, TransportProtocolConfiguration                                      |
   +----------------+-------------------------------------------------------------------------------+
   | **Subclasses** | :ref:`TcpTp<ARMetaClass_TcpTp>`, :ref:`UdpTp<ARMetaClass_UdpTp>`              |
   +----------------+---------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                    | **Mult.** | **Kind** | **Note** |
   +----------------+---------------------------------------------+-----------+----------+----------+
   | --             | --                                          | --        | --       | --       |
   +----------------+---------------------------------------------+-----------+----------+----------+


.. _Table__AR_MetaModel_UdpTp:
   
   +-------------------------------+-----------------------------------------------------------------------------------------+
   | **Class**                     | **UdpTp**\ _`ARMetaClass_UdpTp`                                                         |
   +===============================+=========================================================================================+
   | **Package**                   | M2::AUTOSARTemplates::SystemTemplate::Fibex::Fibex4Ethernet::EthernetTopology           |
   +-------------------------------+-----------------------------------------------------------------------------------------+
   | **Note**                      | Content Model for UDP configuration.                                                    |
   +-------------------------------+-----------------------------------------------------------------------------------------+
   | **Base**                      | ARObject, :ref:`TcpUdpConfig<ARMetaClass_TcpUdpConfig>`, TransportProtocolConfiguration |
   +-------------------------------+----------------------------------------+-----------+----------+-------------------------+
   | **Attribute**                 | **Type**                               | **Mult.** | **Kind** | **Note**                |
   +-------------------------------+----------------------------------------+-----------+----------+-------------------------+
   | udpTpPort\ _`UdpTp.udpTpPort` | :ref:`TpPort<ARMetaClass_TpPort>`      | 1         | aggr     | Udp Port configuration. |
   +-------------------------------+----------------------------------------+-----------+----------+-------------------------+


.. _Table__AR_MetaModel_TcpTp:
   
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                   | **TcpTp**\ _`ARMetaClass_TcpTp`                                                                                                                                                                                                                        |
   +=============================================================+========================================================================================================================================================================================================================================================+
   | **Package**                                                 | M2::AUTOSARTemplates::SystemTemplate::Fibex::Fibex4Ethernet::EthernetTopology                                                                                                                                                                          |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                    | Content Model for TCP configuration.                                                                                                                                                                                                                   |
   +-------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                    | ARObject, :ref:`TcpUdpConfig<ARMetaClass_TcpUdpConfig>`, TransportProtocolConfiguration                                                                                                                                                                |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                               | **Type**                          | **Mult.** | **Kind** | **Note**                                                                                                                                                                                    |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | keepAliveInterval\ _`TcpTp.keepAliveInterval`               | TimeValue                         | 0..1      | attr     | Specifies the interval in seconds between subsequent keepalive probes.                                                                                                                      |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | keepAliveProbesMax\ _`TcpTp.keepAliveProbesMax`             | PositiveInteger                   | 0..1      | attr     | Maximum number of times that TCP retransmits an individual data segment before aborting the connection.                                                                                     |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | keepAlives\ _`TcpTp.keepAlives`                             | Boolean                           | 0..1      | attr     | Indicates if Keep-Alive messages are sent.                                                                                                                                                  |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | keepAliveTime\ _`TcpTp.keepAliveTime`                       | TimeValue                         | 0..1      | attr     | Specifies the time in seconds between the last data packet sent and the first keepalive probe.                                                                                              |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | naglesAlgorithm\ _`TcpTp.naglesAlgorithm`                   | Boolean                           | 0..1      | attr     | Indicates if Nagle's Algorithm is used.                                                                                                                                                     |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | receiveWindowMin\ _`TcpTp.receiveWindowMin`                 | PositiveInteger                   | 0..1      | attr     | Minimum size of the TCP receive window in bytes.                                                                                                                                            |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | tcpRetransmissionTimeout\ _`TcpTp.tcpRetransmissionTimeout` | TimeValue                         | 0..1      | attr     | Defines the timeout in seconds before an unacknowledged TCP segment is sent again. If the tcpRetransmissionTimeout is not defined or set to "INF", no TCP segments shall be re-transmitted. |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | tcpTpPort\ _`TcpTp.tcpTpPort`                               | :ref:`TpPort<ARMetaClass_TpPort>` | 1         | aggr     | TCP Port configuration.                                                                                                                                                                     |
   +-------------------------------------------------------------+-----------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

   .. sw_req:: TPS_MANI_03280__SOMEIP_00001
      :id: TPS_MANI_03280__SOMEIP_00001
      :status: verified
      :safety_level: QM
      :securityrelevant: True
      :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

      Support VLAN priority of ApApplicationEndpoint.
   
      .. verify:: Work correctly with each VLAN priority settings on each entries
         :id: VC_TPS_MANI_03280__SOMEIP_00001
      
         Work correctly with each VLAN priority settings on each entries.
  
   .. sw_req:: TPS_MANI_03280__SOMEIP_00002
      :id: TPS_MANI_03280__SOMEIP_00002
      :status: verified
      :safety_level: QM
      :securityrelevant: True
      :satisfied_by: SC_DSOMEIP_LIB, SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

      Support keepAlives of TcpTp.

      .. verify:: Work correctly with each keepAlives settings on each entries
         :id: VC_TPS_MANI_03280__SOMEIP_00002

         Work correctly with each keepAlives settings on each entries.




