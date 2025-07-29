************************
Raw Data Stream Manifest
************************


Raw Data Stream Deployment
==========================

.. stake_req:: Purpose of meta-class RawDataStreamDeployment
   :id: STK_TPS_MANI_01285
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Meta-class :ref:`RawDataStreamDeployment<ARMetaClass_RawDataStreamDeployment>` has the ability to further qualify an existing **AbstractRawDataStreamInterface** on deployment level.
   
   (**RS_MANI_00067**)

.. _`Modeling of the RawDataStreamDeployment`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamDeployment.png
   
   Modeling of the :ref:`RawDataStreamDeployment<ARMetaClass_RawDataStreamDeployment>`
   

.. _Table__AR_MetaModel_RawDataStreamDeployment:
   
   +---------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                 | **RawDataStreamDeployment**\ _`ARMetaClass_RawDataStreamDeployment`                                                                                                                                                                                                                                                        |
   +===========================================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                               | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                                                                                               |
   +---------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                  | This meta-class represents the ability to model deployment-level information for a raw data stream                                                                                                                                                                                                                         |
   |                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                           | **Tags:**                                                                                                                                                                                                                                                                                                                  |
   |                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                           | atp.Status=draft                                                                                                                                                                                                                                                                                                           |
   |                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                           | atp.recommendedPackage=RawDataStreamDeployments                                                                                                                                                                                                                                                                            |
   +---------------------------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                  | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                     |
   |                                                                           |                                                                                                                                                                                                                                                                                                                            |
   |                                                                           | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`, **UploadablePackageElement**                                                                                                       |
   +---------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+
   | **Attribute**                                                             | **Type**                                                                                                                                                                                                                      | **Mult.** | **Kind** | **Note**                                                            |
   +---------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+
   | rawDataStreamInterface\ _`RawDataStreamDeployment.rawDataStreamInterface` | AbstractRawDataStreamInterface                                                                                                                                                                                                | 0..1      | ref      | This reference identifies the corresponding RawDataStreamInterface, |
   |                                                                           |                                                                                                                                                                                                                               |           |          |                                                                     |
   |                                                                           |                                                                                                                                                                                                                               |           |          | **Tags:**\ atp.Status=draft                                         |
   +---------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------+


Raw Data Stream Mapping
=======================

.. stake_req:: Semantics of RawDataStreamMapping
   :id: STK_TPS_MANI_01287
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   On the deployment side, the access to a raw data stream requires the provision of actual transport for the raw data.
   
   In principle, it would be possible to implement the transport on top of various technologies.
   
   Therefore, abstract meta-class :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>` exists to provide the principle ability to map to an **RPortPrototype** and to a :ref:`Process<ARMetaClass_Process>`.
   
   The mapping to a concrete transport technology is left to sub-classes of :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>`.
   
   (**RS_MANI_00067**)

.. _`Modeling of the RawDataStreamMapping`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamMapping.png
   
   Modeling of the :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>`
   

.. _Table__AR_MetaModel_RawDataStreamMapping:
   
   +------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                            | **RawDataStreamMapping**\ _`ARMetaClass_RawDataStreamMapping` (abstract)                                                                                                                                                                                                                                                   |
   +======================================================+============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                          | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                                                                                               |
   +------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                             | This meta-class acts as an abstract base class for mapping raw data streams to the application software.                                                                                                                                                                                                                   |
   |                                                      |                                                                                                                                                                                                                                                                                                                            |
   |                                                      | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                                                |
   +------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                             | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                     |
   |                                                      |                                                                                                                                                                                                                                                                                                                            |
   |                                                      | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`, **UploadablePackageElement**                                                                                                       |
   +------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                       |                                                                                                                                                                                                                                                                                                                            |
   |                                                      |                                                                                                                                                                                                                                                                                                                            |
   |                                                      | :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`                                                                                                                                                                                                                                              |
   +------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                        | **Type**                                                                                                                                                     | **Mult.** | **Kind** | **Note**                                                                                                                             |
   +------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | deployment\ _`RawDataStreamMapping.deployment`       | :ref:`RawDataStreamDeployment<ARMetaClass_RawDataStreamDeployment>`                                                                                          | 0..1      | ref      | This reference identifies the applicable RawDataStreamDeployment.                                                                    |
   |                                                      |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                      |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | portPrototype\ _`RawDataStreamMapping.portPrototype` | **RPortPrototype**                                                                                                                                           | 0..1      | iref     | Reference to a specific PortPrototype that represents the raw data stream to the application.                                        |
   |                                                      |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                      |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   |                                                      |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                      |                                                                                                                                                              |           |          | \ **InstanceRef implemented by:**\ \ **RPortPrototypeInExecutableInstanceRef**                                                       |
   +------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+
   | process\ _`RawDataStreamMapping.process`             | :ref:`Process<ARMetaClass_Process>`                                                                                                                          | 0..1      | ref      | Reference to the Process in which the Executable that contains the SoftwareComponent and the referenced PortPrototype is executed.   |
   |                                                      |                                                                                                                                                              |           |          |                                                                                                                                      |
   |                                                      |                                                                                                                                                              |           |          | **Tags:**\ atp.Status=draft                                                                                                          |
   +------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------------+


Raw Data Streams over Ethernet
==============================

The configuration of raw data streams over Ethernet is done by means of the subclasses of meta-class :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>` as well as meta-class :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`.

The obvious requirement to the configuration of the Ethernet credentials is that both ends of the communication have to be configured sufficiently, such that a connection between the two ends can be established.

The modeling of the configuration of Ethernet credentials uses different concepts for the description of the **local** end vs. the description of the **remote** end, see [:need:`STK_TPS_MANI_01354`].

.. stake_req:: Rationale for the existence of meta-class AbstractRawDataStreamEthernetCredentials
   :id: STK_TPS_MANI_01354
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   On the *AUTOSAR adaptive platform*, the configuration of Ethernet credentials is typically modeled by means of the combination of :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>` and :ref:`ApApplicationEndpoint<ARMetaClass_ApApplicationEndpoint>`.
   
   This approach is also used for the unicast raw data stream communication, but only for the **local** configuration of unicast Ethernet credentials.
   
   The credentials of the **remote** end (unicast and multicast) are configured in a simplified way by means of sub-classes of meta-class :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>`.
   
   This approach also supports the configuration of credentials for a remote end that is not running an AUTOSAR stack and that is therefore not contributing it's credentials inside an AUTOSAR model in a more approachable way.
   
   (**RS_MANI_00067**)

Please note that, from the point of view of the application software and in the case of raw data stream communication both communication ends, i.e. the client side **and** the server side are implemented using an **RPortPrototype**.

This (from an AUTOSAR perspective) seemingly counter-intuitive aspect is also depicted in Figure `Modeling of the EthernetRawDataStreamMapping`_, i.e. :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>` does only define a reference to an **RPortPrototype**.

Meta-class :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>` and its subclasses (see Figure `Modeling of the AbstractRawDataStreamEthernetCredentials`_\ ) have the ability to define IP addresses (either V4 or V6) and transport protocol (UDP and/or TCP).

.. _`Modeling of the AbstractRawDataStreamEthernetCredentials`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamMappingEthernetCredentials.png
   
   Modeling of the :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>`
   
.. stake_req:: Existence of RawDataStreamEthernetUdpCredentials.AbstractRawDataStreamEthernetCredentials.udpPort
   :id: STK_CONSTR_10076
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In the context of :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>`, the attribute `AbstractRawDataStreamEthernetCredentials.udpPort`_ shall exists **at the time when the manifest is complete**.


.. _Table__AR_MetaModel_AbstractRawDataStreamEthernetCredentials:
   
   +----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                            | **AbstractRawDataStreamEthernetCredentials**\ _`ARMetaClass_AbstractRawDataStreamEthernetCredentials` (abstract)                                                                               |
   +======================================================================+================================================================================================================================================================================================+
   | **Package**                                                          | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                   |
   +----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                             | This meta-class serves as an abstract base class for the configuration of network credentials.                                                                                                 |
   |                                                                      |                                                                                                                                                                                                |
   |                                                                      | **Tags:**\ atp.Status=draft                                                                                                                                                                    |
   +----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                             | ARObject, Describable                                                                                                                                                                          |
   +----------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                       |                                                                                                                                                                                                |
   |                                                                      |                                                                                                                                                                                                |
   |                                                                      | :ref:`RawDataStreamEthernetTcpUdpCredentials<ARMetaClass_RawDataStreamEthernetTcpUdpCredentials>`, :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>` |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | **Attribute**                                                        | **Type**                                                                                            | **Mult.** | **Kind** | **Note**                                                          |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | ipV4Address\ _`AbstractRawDataStreamEthernetCredentials.ipV4Address` | Ip4AddressString                                                                                    | 0..1      | attr     | This attribute describes the IP V4 address of the remote server.  |
   |                                                                      |                                                                                                     |           |          |                                                                   |
   |                                                                      |                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                       |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | ipV6Address\ _`AbstractRawDataStreamEthernetCredentials.ipV6Address` | Ip6AddressString                                                                                    | 0..1      | attr     | This attribute describes the IP V6 address of the remote server.  |
   |                                                                      |                                                                                                     |           |          |                                                                   |
   |                                                                      |                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                       |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | udpPort\ _`AbstractRawDataStreamEthernetCredentials.udpPort`         | PositiveInteger                                                                                     | 0..1      | attr     | This attribute represents the configuration of a UDP port number. |
   |                                                                      |                                                                                                     |           |          |                                                                   |
   |                                                                      |                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                       |
   +----------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+


.. _Table__AR_MetaModel_RawDataStreamEthernetUdpCredentials:
   
   +---------------+------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**     | **RawDataStreamEthernetUdpCredentials**\ _`ARMetaClass_RawDataStreamEthernetUdpCredentials`                                        |
   +===============+====================================================================================================================================+
   | **Package**   | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                       |
   +---------------+------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**      | This-meta-class represents the ability to create a configuration of network credentials for a raw data stream connection over UDP. |
   |               |                                                                                                                                    |
   |               | **Tags:**\ atp.Status=draft                                                                                                        |
   +---------------+------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**      | ARObject, Describable                                                                                                              |
   |               |                                                                                                                                    |
   |               | ARObject, :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>`, Describable       |
   +---------------+--------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute** | **Type**                                                                                         | **Mult.** | **Kind** | **Note** |
   +---------------+--------------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --            | --                                                                                               | --        | --       | --       |
   +---------------+--------------------------------------------------------------------------------------------------+-----------+----------+----------+


.. _Table__AR_MetaModel_RawDataStreamEthernetTcpUdpCredentials:
   
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                  | **RawDataStreamEthernetTcpUdpCredentials**\ _`ARMetaClass_RawDataStreamEthernetTcpUdpCredentials`                                                                      |
   +============================================================+========================================================================================================================================================================+
   | **Package**                                                | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                           |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                   | This-meta-class represents the ability to create a configuration of network credentials for a raw data stream connection over TCP and UDP (inherited from base class). |
   |                                                            |                                                                                                                                                                        |
   |                                                            | **Tags:**\ atp.Status=draft                                                                                                                                            |
   +------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                   | ARObject, Describable                                                                                                                                                  |
   |                                                            |                                                                                                                                                                        |
   |                                                            | ARObject, :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>`, Describable                                           |
   +------------------------------------------------------------+-----------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | **Attribute**                                              | **Type**                                                                    | **Mult.** | **Kind** | **Note**                                                          |
   +------------------------------------------------------------+-----------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+
   | tcpPort\ _`RawDataStreamEthernetTcpUdpCredentials.tcpPort` | PositiveInteger                                                             | 0..1      | attr     | This attribute represents the configuration of a TCP port number. |
   |                                                            |                                                                             |           |          |                                                                   |
   |                                                            |                                                                             |           |          | **Tags:**\ atp.Status=draft                                       |
   +------------------------------------------------------------+-----------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------+

.. stake_req:: Existence of AbstractRawDataStreamEthernetCredentials.ipV4Address and AbstractRawDataStreamEthernetCredentials.ipV6Address within AbstractRawDataStreamEthernetCredentials
   :id: STK_CONSTR_10077
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   Within the context of a :ref:`AbstractRawDataStreamEthernetCredentials<ARMetaClass_AbstractRawDataStreamEthernetCredentials>`, either the attribute `AbstractRawDataStreamEthernetCredentials.ipV4Address`_ or the attribute `AbstractRawDataStreamEthernetCredentials.ipV6Address`_ shall exist **at the time when the manifest is complete**.

.. stake_req:: Existence of RawDataStreamEthernetTcpUdpCredentials.RawDataStreamEthernetTcpUdpCredentials.tcpPort and AbstractRawDataStreamEthernetCredentials.udpPort
   :id: STK_CONSTR_10078
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In the context of a :ref:`RawDataStreamEthernetTcpUdpCredentials<ARMetaClass_RawDataStreamEthernetTcpUdpCredentials>`, either the attribute `RawDataStreamEthernetTcpUdpCredentials.tcpPort`_ **or** `AbstractRawDataStreamEthernetCredentials.udpPort`_ shall exist **at the time when the manifest is complete**.

.. stake_req:: Definition of local Ethernet credentials
   :id: STK_TPS_MANI_01355
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The definition of the **local** Ethernet credentials is done by means of the aggregation of meta-class :ref:`EthernetRawDataStreamLocalEndpointConfig<ARMetaClass_EthernetRawDataStreamLocalEndpointConfig>` in the role `EthernetRawDataStreamMapping.localEndpointConfig`_.
   
   :ref:`EthernetRawDataStreamLocalEndpointConfig<ARMetaClass_EthernetRawDataStreamLocalEndpointConfig>`, in turn, defines the following aggregations for the configuration of local Ethernet credentials:
   
   - a reference to :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` in the role `EthernetRawDataStreamLocalEndpointConfig.localCommConnector`_, that in turn refers to :ref:`NetworkEndpoint<ARMetaClass_NetworkEndpoint>`.
   - references to :ref:`ApApplicationEndpoint<ARMetaClass_ApApplicationEndpoint>` in the roles

     - :ref:`EthernetRawDataStreamLocalEndpointConfig<ARMetaClass_EthernetRawDataStreamLocalEndpointConfig>`.\ `EthernetRawDataStreamLocalEndpointConfig.localUdpPort`_
     - :ref:`EthernetRawDataStreamLocalEndpointConfig<ARMetaClass_EthernetRawDataStreamLocalEndpointConfig>`.\ `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_


   (**RS_MANI_00067**)

.. _`Modeling of the EthernetRawDataStreamMapping`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamMappingEthernet.png
   
   Modeling of the :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`
   
Please note that the configuration of the corresponding remote end depends on the question whether the remote end represents a server (see [:need:`STK_TPS_MANI_01356`] in section `Ethernet Raw Data Stream Client Mapping`_\ ) or a client (see [:need:`STK_TPS_MANI_01357`] in section `Ethernet Raw Data Stream Server Mapping`_\ ).


.. _Table__AR_MetaModel_EthernetRawDataStreamMapping:
   
   +--------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                | **EthernetRawDataStreamMapping**\ _`ARMetaClass_EthernetRawDataStreamMapping` (abstract)                                                                                                                                                                                                                                                                                                  |
   +==========================================================================+===========================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                              | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                                                                                                                                                              |
   +--------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                 | This meta-class serves as the abstract bases class for the ability to map a PortPrototype to a Ethernet-based communication channel.                                                                                                                                                                                                                                                      |
   |                                                                          |                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                          | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                 | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                    |
   |                                                                          |                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                          | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>`, :ref:`Referrable<ARMetaClass_Referrable>`, **UploadablePackageElement**                                                                                                       |
   +--------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                                                           |                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                          |                                                                                                                                                                                                                                                                                                                                                                                           |
   |                                                                          | :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`, :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`                                                                                                                                                                                                      |
   +--------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                            | **Type**                                                                                                                                   | **Mult.** | **Kind** | **Note**                                                                                                                                                                                                              |
   +--------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | localEndpointConfig\ _`EthernetRawDataStreamMapping.localEndpointConfig` | :ref:`EthernetRawDataStreamLocalEndpointConfig<ARMetaClass_EthernetRawDataStreamLocalEndpointConfig>`                                      | 0..1      | aggr     | This aggregation is used to configure the credentials of the endpoint.                                                                                                                                                |
   |                                                                          |                                                                                                                                            |           |          |                                                                                                                                                                                                                       |
   |                                                                          |                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                           |
   +--------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | socketOption\ _`EthernetRawDataStreamMapping.socketOption`               | String                                                                                                                                     | \*        | attr     | This attribute represents the ability to specify non-formal socket options that might only be valid for specific platforms. AUTOSAR does not define a standardized meaning for the possible values of this attribute. |
   |                                                                          |                                                                                                                                            |           |          |                                                                                                                                                                                                                       |
   |                                                                          |                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                           |
   +--------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | tlsSecureComProps\ _`EthernetRawDataStreamMapping.tlsSecureComProps`     | :ref:`TlsSecureComProps<ARMetaClass_TlsSecureComProps>`                                                                                    | 0..1      | ref      | This reference provides the ability to define TLS-related properties for the enclosing SocketRawDataStreamMapping.                                                                                                    |
   |                                                                          |                                                                                                                                            |           |          |                                                                                                                                                                                                                       |
   |                                                                          |                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                                                                                                                                                           |
   +--------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_EthernetRawDataStreamLocalEndpointConfig:
   
   +------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                          | **EthernetRawDataStreamLocalEndpointConfig**\ _`ARMetaClass_EthernetRawDataStreamLocalEndpointConfig`                                                                                                      |
   +====================================================================================+============================================================================================================================================================================================================+
   | **Package**                                                                        | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                               |
   +------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                           | This meta-class has the ability to act as a wrapper for the configuration of the remote endpoint in the context of a raw data stream mapping.                                                              |
   |                                                                                    |                                                                                                                                                                                                            |
   |                                                                                    | **Tags:**\ atp.Status=draft                                                                                                                                                                                |
   +------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                           | ARObject                                                                                                                                                                                                   |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                      | **Type**                                                                          | **Mult.** | **Kind** | **Note**                                                                                        |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | localCommConnector\ _`EthernetRawDataStreamLocalEndpointConfig.localCommConnector` | :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>` | 0..1      | ref      | This attribute represents the CommunicationConnector taken for socket-based data communication. |
   |                                                                                    |                                                                                   |           |          |                                                                                                 |
   |                                                                                    |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | localTcpPort\ _`EthernetRawDataStreamLocalEndpointConfig.localTcpPort`             | :ref:`ApApplicationEndpoint<ARMetaClass_ApApplicationEndpoint>`                   | 0..1      | ref      | This aggregation represents the configuration of a local TCP port number.                       |
   |                                                                                    |                                                                                   |           |          |                                                                                                 |
   |                                                                                    |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+
   | localUdpPort\ _`EthernetRawDataStreamLocalEndpointConfig.localUdpPort`             | :ref:`ApApplicationEndpoint<ARMetaClass_ApApplicationEndpoint>`                   | 0..1      | ref      | This aggregation represents the configuration of a local unicast UDP port number.               |
   |                                                                                    |                                                                                   |           |          |                                                                                                 |
   |                                                                                    |                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                     |
   +------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------+

.. stake_req:: Existence of EthernetRawDataStreamMapping.EthernetRawDataStreamLocalEndpointConfig.localTcpPort and EthernetRawDataStreamLocalEndpointConfig.localUdpPort
   :id: STK_CONSTR_10079
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In the context of a :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`.\ `EthernetRawDataStreamLocalEndpointConfig.localCommConnector`_, only **one** attribute out of
   
   - `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_
   - `EthernetRawDataStreamLocalEndpointConfig.localUdpPort`_

   shall exist **at the time when the manifest is complete**.


Ethernet Raw Data Stream Client Mapping
---------------------------------------

A raw data stream client may be prepared to receive data via unicast or multicast communication, but it shall only send requests via unicast to exactly one server.

.. stake_req:: Definition of remote server's Ethernet credentials
   :id: STK_TPS_MANI_01356
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The definition of the **remote** server's Ethernet credentials is done by means of attributes of meta-class :ref:`EthernetRawDataStreamRemoteServerConfig<ARMetaClass_EthernetRawDataStreamRemoteServerConfig>`:
   
   - **multicast** 
         If multicast configuration shall be supported, then the aggregation :ref:`EthernetRawDataStreamRemoteServerConfig<ARMetaClass_EthernetRawDataStreamRemoteServerConfig>`.\ `EthernetRawDataStreamRemoteClientConfig.multicastCredentials`_ shall exist and the attribute `AbstractRawDataStreamEthernetCredentials.udpPort`_ shall be configured.
         
   - **unicast** 
         If unicast configuration shall be supported, then the aggregation :ref:`EthernetRawDataStreamRemoteServerConfig<ARMetaClass_EthernetRawDataStreamRemoteServerConfig>`.\ `EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials`_ shall exist and either the attribute `AbstractRawDataStreamEthernetCredentials.udpPort`_ **or** attribute `RawDataStreamEthernetTcpUdpCredentials.tcpPort`_ shall be configured.
         

   (**RS_MANI_00067**)

The mutual existence of attributes `AbstractRawDataStreamEthernetCredentials.udpPort`_ and `RawDataStreamEthernetTcpUdpCredentials.tcpPort`_ is also addressed by [:need:`STK_CONSTR_10078`].

Note that it is also possible for the client to use ephemeral ports for the communication. In this case, the :ref:`EthernetRawDataStreamLocalEndpointConfig<ARMetaClass_EthernetRawDataStreamLocalEndpointConfig>`.\ `EthernetRawDataStreamLocalEndpointConfig.localTcpPort`_ -- by convention -- would be configured to value 0.

.. _`Modeling of the EthernetRawDataStreamClientMapping`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamMappingEthernet_Client.png
   
   Modeling of the :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`
   

.. _Table__AR_MetaModel_EthernetRawDataStreamClientMapping:
   
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                    | **EthernetRawDataStreamClientMapping**\ _`ARMetaClass_EthernetRawDataStreamClientMapping`                                                                                                                                                                                                                                                                                                                                                                                |
   +==============================================================================+==========================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                  | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                                                                                                                                                                                                                                             |
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                     | This meta-class represents the ability to map a client PortPrototype to a Ethernet-based communication channel.                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | **Tags:**                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | atp.recommendedPackage=RawDataStreamingMappings                                                                                                                                                                                                                                                                                                                                                                                                                          |
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                     | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                                                                                   |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | **ARElement**, ARObject, CollectableElement, :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>`, :ref:`Referrable<ARMetaClass_Referrable>`, **UploadablePackageElement**                                                                                                       |
   +------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | **Attribute**                                                                | **Type**                                                                                                                                                                                                                                                                                                                                                            | **Mult.** | **Kind** | **Note**                                                                    |
   +------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | remoteServerConfig\ _`EthernetRawDataStreamClientMapping.remoteServerConfig` | :ref:`EthernetRawDataStreamRemoteServerConfig<ARMetaClass_EthernetRawDataStreamRemoteServerConfig>`                                                                                                                                                                                                                                                                 | 0..1      | aggr     | This aggregation is used to configure the credentials of the remote server. |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                     |           |          |                                                                             |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                 |
   +------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+


.. _Table__AR_MetaModel_EthernetRawDataStreamRemoteServerConfig:
   
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                             | **EthernetRawDataStreamRemoteServerConfig**\ _`ARMetaClass_EthernetRawDataStreamRemoteServerConfig`                                                                                                                                                       |
   +=======================================================================================+===========================================================================================================================================================================================================================================================+
   | **Package**                                                                           | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                              |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                              | This meta-class has the ability to act as a wrapper for the configuration of the remote server in the context of a raw data stream client mapping.                                                                                                        |
   |                                                                                       |                                                                                                                                                                                                                                                           |
   |                                                                                       | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                               |
   +---------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                              | ARObject                                                                                                                                                                                                                                                  |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                         | **Type**                                                                                          | **Mult.** | **Kind** | **Note**                                                                                                                       |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+
   | multicastCredentials\ _`EthernetRawDataStreamRemoteServerConfig.multicastCredentials` | :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>`       | 0..1      | aggr     | This aggregation represents the configuration of multicast credentials for communication with a remote raw data stream server. |
   |                                                                                       |                                                                                                   |           |          |                                                                                                                                |
   |                                                                                       |                                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                                    |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+
   | unicastCredentials\ _`EthernetRawDataStreamRemoteServerConfig.unicastCredentials`     | :ref:`RawDataStreamEthernetTcpUdpCredentials<ARMetaClass_RawDataStreamEthernetTcpUdpCredentials>` | 0..1      | aggr     | This meta-class represents the ability to map a server PortPrototype to a Ethernet-based communication channel.                |
   |                                                                                       |                                                                                                   |           |          |                                                                                                                                |
   |                                                                                       |                                                                                                   |           |          | **Tags:**\ atp.Status=draft                                                                                                    |
   +---------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+


Ethernet Raw Data Stream Server Mapping
---------------------------------------

A raw data stream server shall *either* communicate via unicast *or* via multicast, as expressed in [:need:`STK_CONSTR_10086`]. A switch between the two approaches depending on the evaluation of conditions at runtime, as possible in the SOME/IP communication, is not supported for raw data streams.

.. stake_req:: Definition of remote client's Ethernet credentials
   :id: STK_TPS_MANI_01357
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   The definition of the **remote** client's Ethernet credentials is done by means of attributes of meta-class :ref:`EthernetRawDataStreamRemoteClientConfig<ARMetaClass_EthernetRawDataStreamRemoteClientConfig>`:
   
   - **multicast** 
         If multicast configuration shall be supported, then the aggregation :ref:`EthernetRawDataStreamRemoteClientConfig<ARMetaClass_EthernetRawDataStreamRemoteClientConfig>`.\ `EthernetRawDataStreamRemoteClientConfig.multicastCredentials`_ shall exist and the attribute `AbstractRawDataStreamEthernetCredentials.udpPort`_ shall be configured.
         
   - **unicast** 
         If unicast configuration shall be supported, then the aggregation :ref:`EthernetRawDataStreamRemoteClientConfig<ARMetaClass_EthernetRawDataStreamRemoteClientConfig>`.\ `EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials`_ shall exist and attribute `AbstractRawDataStreamEthernetCredentials.udpPort`_ shall be configured.
         

   (**RS_MANI_00067**)

Please note that a raw data stream server does not need to configure a TCP port of the client because the information about the TCP port of the client is conveyed as part of the TCP protocol.

.. stake_req:: Existence of EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials and EthernetRawDataStreamRemoteClientConfig.multicastCredentials in the context of a EthernetRawDataStreamServerMapping
   :id: STK_CONSTR_10086
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:
   
   In the context of a :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`, only one aggregation out of
   
   - `EthernetRawDataStreamServerMapping.remoteClientConfig`_.\ `EthernetRawDataStreamRemoteClientConfig.multicastCredentials`_
   - `EthernetRawDataStreamServerMapping.remoteClientConfig`_.\ `EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials`_

   shall exist **at the time when the manifest is complete**.

.. _`Modeling of the EthernetRawDataStreamServerMapping`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamMappingEthernet_Server.png
   
   Modeling of the :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`
   

.. _Table__AR_MetaModel_EthernetRawDataStreamServerMapping:
   
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                    | **EthernetRawDataStreamServerMapping**\ _`ARMetaClass_EthernetRawDataStreamServerMapping`                                                                                                                                                                                                                                                                                                                                                                                |
   +==============================================================================+==========================================================================================================================================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                  | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                                                                                                                                                                                                                                             |
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                     | This meta-class represents the ability to map a server PortPrototype to a Ethernet-based communication channel.                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | **Tags:**                                                                                                                                                                                                                                                                                                                                                                                                                                                                |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | atp.Status=draft                                                                                                                                                                                                                                                                                                                                                                                                                                                         |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | atp.recommendedPackage=RawDataStreamingMappings                                                                                                                                                                                                                                                                                                                                                                                                                          |
   +------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                     | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                                                                                                                                                   |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                                                                                                                          |
   |                                                                              | **ARElement**, ARObject, CollectableElement, :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`RawDataStreamMapping<ARMetaClass_RawDataStreamMapping>`, :ref:`Referrable<ARMetaClass_Referrable>`, **UploadablePackageElement**                                                                                                       |
   +------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | **Attribute**                                                                | **Type**                                                                                                                                                                                                                                                                                                                                                            | **Mult.** | **Kind** | **Note**                                                                    |
   +------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+
   | remoteClientConfig\ _`EthernetRawDataStreamServerMapping.remoteClientConfig` | :ref:`EthernetRawDataStreamRemoteClientConfig<ARMetaClass_EthernetRawDataStreamRemoteClientConfig>`                                                                                                                                                                                                                                                                 | 0..1      | aggr     | This aggregation is used to configure the credentials of the remote client. |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                     |           |          |                                                                             |
   |                                                                              |                                                                                                                                                                                                                                                                                                                                                                     |           |          | **Tags:**\ atp.Status=draft                                                 |
   +------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------+


.. _Table__AR_MetaModel_EthernetRawDataStreamRemoteClientConfig:
   
   +-----------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                               | **EthernetRawDataStreamRemoteClientConfig**\ _`ARMetaClass_EthernetRawDataStreamRemoteClientConfig`                                                                                                                                                 |
   +=========================================================================================+=====================================================================================================================================================================================================================================================+
   | **Package**                                                                             | M2::AUTOSARTemplates::AdaptivePlatform::RawDataStreamMapping                                                                                                                                                                                        |
   +-----------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                | This meta-class has the ability to act as a wrapper for the configuration of the remote server in the context of a raw data stream client mapping.                                                                                                  |
   |                                                                                         |                                                                                                                                                                                                                                                     |
   |                                                                                         | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                         |
   +-----------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                | ARObject                                                                                                                                                                                                                                            |
   +-----------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                           | **Type**                                                                                    | **Mult.** | **Kind** | **Note**                                                                                                                       |
   +-----------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+
   | multicastCredentials\ _`EthernetRawDataStreamRemoteClientConfig.multicastCredentials`   | :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>` | 0..1      | aggr     | This aggregation represents the configuration of multicast credentials for communication with a remote raw data stream client. |
   |                                                                                         |                                                                                             |           |          |                                                                                                                                |
   |                                                                                         |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                    |
   +-----------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+
   | unicastUdpCredentials\ _`EthernetRawDataStreamRemoteClientConfig.unicastUdpCredentials` | :ref:`RawDataStreamEthernetUdpCredentials<ARMetaClass_RawDataStreamEthernetUdpCredentials>` | 0..1      | aggr     | This aggregation represents the configuration of a remote raw data stream client that communicates via unicast over UDP.       |
   |                                                                                         |                                                                                             |           |          |                                                                                                                                |
   |                                                                                         |                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                                    |
   +-----------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------------------+


Ethernet Raw Data Stream Configuration Examples
-----------------------------------------------


Preamble
^^^^^^^^

The examples discussed in this section of the document are based on the modeling of two :ref:`EthernetCommunicationConnector<ARMetaClass_EthernetCommunicationConnector>`\ s, one for the client (see Listing `Definition of \ARMetaClass{EthernetCommunicationConnector} for the client`_\ ) and one for the server (see Listing `Definition of \ARMetaClass{EthernetCommunicationConnector} for the server`_\ )

.. _`Definition of \ARMetaClass{EthernetCommunicationConnector} for the client`:


.. code-block:: 
   
   <ETHERNET-COMMUNICATION-CONNECTOR>
     <SHORT-NAME>ClientConn</SHORT-NAME>
     <AP-APPLICATION-ENDPOINTS>
       <AP-APPLICATION-ENDPOINT>
         <SHORT-NAME>ClientUnicastAEP</SHORT-NAME>
         <TP-CONFIGURATION>
           <UDP-TP>
             <UDP-TP-PORT>
               <PORT-NUMBER>3333</PORT-NUMBER>
             </UDP-TP-PORT>
           </UDP-TP>
         </TP-CONFIGURATION>
       </AP-APPLICATION-ENDPOINT>
       <AP-APPLICATION-ENDPOINT>
         <SHORT-NAME>ClientMulticastAEP</SHORT-NAME>
         <TP-CONFIGURATION>
           <UDP-TP>
             <UDP-TP-PORT>
               <PORT-NUMBER>7654</PORT-NUMBER>
             </UDP-TP-PORT>
           </UDP-TP>
         </TP-CONFIGURATION>
       </AP-APPLICATION-ENDPOINT>
     </AP-APPLICATION-ENDPOINTS>
     <UNICAST-NETWORK-ENDPOINT-REF DEST="NETWORK-ENDPOINT">/CommunicationClusters/Ether/VLAN1/ClientEP</UNICAST-NETWORK-ENDPOINT-REF>
   </ETHERNET-COMMUNICATION-CONNECTOR>
   
   
   Definition of \ARMetaClass{EthernetCommunicationConnector} for the client
   
.. _`Definition of \ARMetaClass{EthernetCommunicationConnector} for the server`:


.. code-block:: 
   
   <ETHERNET-COMMUNICATION-CONNECTOR>
     <SHORT-NAME>ServerConn</SHORT-NAME>
     <AP-APPLICATION-ENDPOINTS>
       <AP-APPLICATION-ENDPOINT>
         <SHORT-NAME>ServerUnicastAEP</SHORT-NAME>
         <TP-CONFIGURATION>
           <UDP-TP>
             <UDP-TP-PORT>
               <PORT-NUMBER>7777</PORT-NUMBER>
             </UDP-TP-PORT>
           </UDP-TP>
         </TP-CONFIGURATION>
       </AP-APPLICATION-ENDPOINT>
       <AP-APPLICATION-ENDPOINT>
         <SHORT-NAME>ServerMulticastAEP</SHORT-NAME>
         <TP-CONFIGURATION>
           <UDP-TP>
             <UDP-TP-PORT>
               <PORT-NUMBER>7654</PORT-NUMBER>
             </UDP-TP-PORT>
           </UDP-TP>
         </TP-CONFIGURATION>
       </AP-APPLICATION-ENDPOINT>
     </AP-APPLICATION-ENDPOINTS>
     <UNICAST-NETWORK-ENDPOINT-REF DEST="NETWORK-ENDPOINT">/CommunicationClusters/Ether/VLAN1/ServerEP</UNICAST-NETWORK-ENDPOINT-REF>
   </ETHERNET-COMMUNICATION-CONNECTOR>
   
   
   Definition of \ARMetaClass{EthernetCommunicationConnector} for the server
   
On top of that, the definition of a **EthernetPhysicalChannel** is also considered, see Listing `Definition of \ARMetaClass{EthernetPhysicalChannel} for connection between client and server`_.

.. _`Definition of \ARMetaClass{EthernetPhysicalChannel} for connection between client and server`:


.. code-block:: 
   
   <ETHERNET-PHYSICAL-CHANNEL>
     <SHORT-NAME>VLAN1</SHORT-NAME>
     <NETWORK-ENDPOINTS>
       <NETWORK-ENDPOINT>
         <SHORT-NAME>ClientEP</SHORT-NAME>
         <NETWORK-ENDPOINT-ADDRESSES>
           <IPV-4-CONFIGURATION>
             <IPV-4-ADDRESS>192.168.2.240</IPV-4-ADDRESS>
           </IPV-4-CONFIGURATION>
         </NETWORK-ENDPOINT-ADDRESSES>
       </NETWORK-ENDPOINT>
       <NETWORK-ENDPOINT>
         <SHORT-NAME>ServerEP</SHORT-NAME>
         <NETWORK-ENDPOINT-ADDRESSES>
           <IPV-4-CONFIGURATION>
             <IPV-4-ADDRESS>192.168.2.223</IPV-4-ADDRESS>
           </IPV-4-CONFIGURATION>
         </NETWORK-ENDPOINT-ADDRESSES>
       </NETWORK-ENDPOINT>
     </NETWORK-ENDPOINTS>
   </ETHERNET-PHYSICAL-CHANNEL>
   
   
   Definition of \ARMetaClass{EthernetPhysicalChannel} for connection between client and server
   

Fully formalized Model Example
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

A scenario where both the raw data stream client and raw data stream server are fully formalized inside an AUTOSAR model is depicted in Figure `Scenario where both the raw data stream client and raw data stream server are fully formalized inside an AUTOSAR model`_.

In the case of a fully formalized model it may be possible to derive the client configuration (that also consists of the credentials of the remote server) from the server's model if the server model is accessible.

.. _`Scenario where both the raw data stream client and raw data stream server are fully formalized inside an AUTOSAR model`:

.. figure:: img/RawDataStreamMappingAllAUTOSAR.png
   
   Scenario where both the raw data stream client and raw data stream server are fully formalized inside an AUTOSAR model
   
The AUTOSAR meta-model foresees the specification of the server credentials in the client's configuration by means of the aggregation :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamClientMapping.remoteServerConfig`_.

If multicast communication from server to client is foreseen, then the aggregation in the role :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`.\ `EthernetRawDataStreamClientMapping.remoteServerConfig`_.\ `EthernetRawDataStreamRemoteServerConfig.multicastCredentials`_ also needs to exist.

For the sake of simplicity, this example has been created to communicate the general idea of the configuration approach rather than to demonstrate a true-to-the-meta-model representation.

Please note that this example utilizes UDP communication only. If the unicast communication were based on TCP, the server's configuration would (as mentioned in section `Ethernet Raw Data Stream Server Mapping`_\ ) not need the client's TCP credentials, i.e. :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`.\ `EthernetRawDataStreamServerMapping.remoteClientConfig`_ (the \`\`Remote Client Credentials'' in Figure `Scenario where both the raw data stream client and raw data stream server are fully formalized inside an AUTOSAR model`_\ ) would not exist.

In a fully formalized model, the configuration of the multicast credentials shall be identical for all affected communication ends.

The simplified (the focus is on the Ethernet configuration, based on the modeling described in section `Preamble`_\ ) modeling of the client mapping is sketched in Listing `Modeling of the client mapping`_.

.. _`Modeling of the client mapping`:


.. code-block:: 
   
   <ETHERNET-RAW-DATA-STREAM-CLIENT-MAPPING>
     <SHORT-NAME>ClientMap</SHORT-NAME>
     <LOCAL-ENDPOINT-CONFIG>
       <LOCAL-COMM-CONNECTOR-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">/MachineDesigns/Mach/ClientConn</LOCAL-COMM-CONNECTOR-REF>
       <LOCAL-UDP-PORT-REF DEST="AP-APPLICATION-ENDPOINT">/MachineDesigns/Mach/ClientConn/ClientUnicastAEP</LOCAL-UDP-PORT-REF>
     </LOCAL-ENDPOINT-CONFIG>
     <REMOTE-SERVER-CONFIG>
       <MULTICAST-CREDENTIALS>
         <IP-V-4-ADDRESS>224.224.1.2</IP-V-4-ADDRESS>
         <UDP-PORT>7654</UDP-PORT>
       </MULTICAST-CREDENTIALS>
       <UNICAST-CREDENTIALS>
         <IP-V-4-ADDRESS>192.168.2.223</IP-V-4-ADDRESS>
         <UDP-PORT>7777</UDP-PORT>
       </UNICAST-CREDENTIALS>
     </REMOTE-SERVER-CONFIG>
   </ETHERNET-RAW-DATA-STREAM-CLIENT-MAPPING>
   
   
   Modeling of the client mapping
   
The simplified (the focus is on the Ethernet configuration, based on the modeling described in section `Preamble`_\ ) modeling of the server mapping is sketched in Listing `Modeling of the server mapping`_.

.. _`Modeling of the server mapping`:


.. code-block:: 
   
   <ETHERNET-RAW-DATA-STREAM-SERVER-MAPPING>
     <SHORT-NAME>ServerMap</SHORT-NAME>
     <LOCAL-ENDPOINT-CONFIG>
       <LOCAL-COMM-CONNECTOR-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">/MachineDesigns/Mach/ServerConn</LOCAL-COMM-CONNECTOR-REF>
       <LOCAL-UDP-PORT-REF DEST="AP-APPLICATION-ENDPOINT">/MachineDesigns/Mach/ServerConn/ServerUnicastAEP</LOCAL-UDP-PORT-REF>
     </LOCAL-ENDPOINT-CONFIG>
     <REMOTE-CLIENT-CONFIG>
       <UNICAST-UDP-CREDENTIALS>
         <IP-V-4-ADDRESS>192.168.2.240</IP-V-4-ADDRESS>
         <UDP-PORT>3333</UDP-PORT>
       </UNICAST-UDP-CREDENTIALS>
     </REMOTE-CLIENT-CONFIG>
   </ETHERNET-RAW-DATA-STREAM-SERVER-MAPPING>
   
   
   Modeling of the server mapping
   

Only Client is formalized
^^^^^^^^^^^^^^^^^^^^^^^^^

The case that **only** the client is formalized (and the server does not appear in the form of an :ref:`EthernetRawDataStreamServerMapping<ARMetaClass_EthernetRawDataStreamServerMapping>`\ ) can be represented by a subset of the modeling described in section `Fully formalized Model Example`_ as well as the model sketched in Listing `Modeling of the client mapping`_.

.. _`Scenario where only the raw data stream client is fully formalized inside an AUTOSAR model`:

.. figure:: img/RawDataStreamMappingServerLegacy.png
   
   Scenario where only the raw data stream client is fully formalized inside an AUTOSAR model
   

Only Server is formalized
^^^^^^^^^^^^^^^^^^^^^^^^^

The case that **only** the server is formalized (and the client does not appear in the form of an :ref:`EthernetRawDataStreamClientMapping<ARMetaClass_EthernetRawDataStreamClientMapping>`\ ) can be represented by a subset of the modeling described in section `Fully formalized Model Example`_ as well as the model sketched in Listing `Modeling of the server mapping`_.

.. _`Scenario where only the raw data stream server is fully formalized inside an AUTOSAR model`:

.. figure:: img/RawDataStreamMappingClientLegacy.png
   
   Scenario where only the raw data stream server is fully formalized inside an AUTOSAR model
   