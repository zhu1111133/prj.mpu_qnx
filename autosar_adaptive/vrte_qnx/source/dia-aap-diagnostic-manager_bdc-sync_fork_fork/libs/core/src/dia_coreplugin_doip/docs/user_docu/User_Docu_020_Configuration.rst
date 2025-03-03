..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Plugin Configuration
====================

To adjust this plugin to your needs, you have to use our Configuration Manager.

Therefore, we have to add a :code:`ConfigurationItem` (tree based configuration structure) to
the :code:`ConfigurationManager` provided by :code:`uKernel`.

This Section clarifies which parameters are supported by this plugin during setup step.


High-Level Configuration Tree
-----------------------------

Here you can see a high-level view of the configuration tree for this plugin.

The identifier **name** used in normal tip brackets (`<name>`) **must** be used within the configuration.

The identifier **name** used in special tip brackets (`<!name!>`) can be freely selected.

.. code-block:: none

   <DoIP>
     +-- CHILDREN: <Server>[1]

This configuration tree is used by the `DoIP` Plugin. The configuration tree is retrieved from the
:code:`ConfigurationManager` and information provided by the configuration tree is used during `DoIP`
generation process.


Detailed Configuration Tree Nodes
---------------------------------


Node < *DoIP* >
~~~~~~~~~~~~~~~

.. code-block:: none

   Node < DoIP >
    Attributes:
     Name: "BusNumberEthernet"
      Description: "It specifies the number of the ethernet bus."
      Type: uint8_t
      Default: 0U
     Name: "EthernetName"
      Description: "Ethernet Name of the target ECU.
                    The name can be configured via ConfigTree entry and additionally a 
                    fallback value can be set via FeatureToggle (FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE)."
      Type: std::string (as ASCII format)
      Default: "lo"
     Name: "DoIpProtocolVersion"
      Description: "DoIP protocol version (applicable version: 0x02, 0x03.)"
      Type: uint8_t
      Default: 0x02U
     Name: "DoIpSaLocal"
      Description: "Address of the diagnostic server."
      Type: uint16_t
      Default: 0U
     Name: "Eid"
      Description: "Entity Identification, usually corresponds to the MAC address.
                    Its length is 6 bytes."
      Type: std::string, representation in Byte Nibbles (as Hex format)
      Default: "000000000000"
     Name: "RouteNumberLocal"
      Description: "Local routing number."
      Type: uint8_t
      Default: 2U
     Name: "AuthenticationRequired"
      Description: "Is authentication required."
      Type: bool
      Default: false
     Name: "Gid"
      Description: "Group Identification.
                    Its length is 6 bytes."
      Type: std::string, representation in Byte Nibbles (as BCD format)
      Default: "000000000000"
     Name: "Port"
      Description: "DoIP UDP port or TCP port for unsecure communication."
      Type: uint16_t
      Default: 13400U
     Name: "Vin"
      Description: "Vehicle Identification Number.
                    Its length is 17 bytes."
      Type: std::string (as ASCII format)
      Default: "00000000000000000"
     Name: "OemSpecificRoutingActivationResponseBytesUsed"
      Description: "We will use 13 bytes if this is true and 9 bytes otherwise for response
                    message of RoutingActivation."
      Type: bool
      Default: false
     Name: "GidVinStatusByteUsed"
      Description: "We will use 33 bytes if this is true and 32 bytes otherwise for vehicle
                    announcement message."
      Type: bool
      Default: false
     Name: "FactoryMethod"
      Description: "Method used for DoIP Cfg generation"
      Type: std::string
      Default: ""
     Name: "DynamicVinFactoryMethodName"
      Description: "Name/Identifier of the factory method, for providing the value of the VIN. It must be registered before the usage."
      Type: std::string
      Default: ""

    Children:
     < Server >[1]


************************************************************************************************************


Node < *Server* >
~~~~~~~~~~~~~~~~~

*Not yet finally defined.*

.. code-block:: none

   Node < Server >
    Attributes:
     Name: "AliveCheckResponseTimeout"
      Description: "This timeout specifies the maximum time that a DoIP entity waits for an alive
                    check response after having written an alive check request on the TCP DATA
                    socket. Thus, the timer elapses if the underlying TCP stack is unable to deliver
                    the alive check request message. (Unit: ms)."
      Type: uint32_t
      Default: 500U
     Name: "EntityStatusMaxByteFieldUse"
      Description: "CURRENTLY NOT USED --> replace DOIP_CFG_EntityStatusMaxByteFieldUse
                    Flag to set if the field max data size [MDS] is used in the DoIP entity status
                    response message."
      Type: bool
      Default:
     Name: "GidInvalidityPattern"
      Description: "CURRENTLY NOT USED --> replace DOIP_CFG_GIDInvalidityPattern
                    A group identification (GID) is a decentralized approach for identifying multiple
                    DoIP entities within one vehicle. This implies that there is a VIN/GID master
                    (e.g. the DoIP edge node) from which all other DoIP entities receive the VIN/GID
                    during a synchronization process. As this synchronization process usually requires
                    some time (e.g. after a new DoIP entity is added to the vehicle) invalidity values
                    are defined (see Table 1) for use by the DoIP entities until the VIN/GID
                    synchronization is finished."
      Type: uint32_t
      Default:
     Name: "GeneralInactivityTime"
      Description: "This timeout specifies the maximum time of inactivity on a TCP DATA socket (no data
                    received or sent) before it is closed by the DoIP entity. The value is in ms."
      Type: uint32_t
      Default: 300000U
     Name: "GenericHeaderIgnoreInvalidUdp"
      Description: "CURRENTLY NOT USED --> replace DEFINE DOIP_CFG_GenericHeaderIgnoreInvalidUDP by this
                    config entry"
      Type: bool
      Default:
     Name: "InitialInactivityTime"
      Description: "This timeout specifies the maximum time of inactivity directly after a TCP DATA
                    socket is established. After the specified time without routing activation, the
                    TCP DATA socket is closed by the DoIP entity. The value is in ms."
      Type: uint32_t
      Default: 2000U
     Name: "InitialVehicleAnnouncementTime"
      Description: "This timing parameter specifies the initial time that a DoIP entity waits until it
                    responds to a vehicle identification request and the time that a DoIP entity waits
                    until it transmits a vehicle announcement message after a valid IP address is
                    configured. The value of this timing parameter shall be determined randomly between
                    the minimum and the maximum value. Value range from 0 to 500 ms."
      Type: uint32_t
      Default: 100U
     Name: "MaxUdpRequestPerMessage"
      Description: "CURRENTLY NOT USED --> replace DEFINE DOIP_CFG_MaxUDPRequestPerMessage by this config entry"
      Type: uint8_t
     Name: "TcpBufferSize"
      Description: "It is maximum TCP buffer size of DoIP messages."
      Type: uint32_t
      Default: 131072U
     Name: "TcpMaxMessageSize"
      Description: "It is the maximum size of TCP DoIP messages, including header bytes, that can be accepted
                    by the diagnostic server. This maximum size is applied to both request and response messages.
                    The value is in byte with upper limit at 4294967296U (4GB)."
      Type: uint32_t
      Default: 1048596U
     Name: "UdpBufferSize"
      Description: "It is maximum UDP buffer size of DoIP messages."
      Type: uint32_t
      Default: 128U
     Name: "VehicleAnnouncementInterval"
      Description: "This timing parameter specifies the time between the vehicle announcement messages
                    that are sent by the DoIP entities after a valid IP address has been configured.
                    This value is in ms."
      Type: uint32_t
      Default: 500U
     Name: "VehicleAnnouncementRepetition"
      Description: "This parameter specifies the number of vehicle announcement messages, which are sent by
                    the DoIP entity, after the configuration of a valid IP address."
      Type: uint8_t
      Default: 3U
     Name: "VinInvalidityPattern"
      Description: "CURRENTLY NOT USED
                      --> replace DEFINE DOIP_CFG_VinInvalidityPattern by this config entry
                    Defines the invalidity pattern. If the vin is not in sync with gid then the invalidity
                    pattern specified here will be set"
      Type: uint8_t

    Children:
     < TargetSaToRoutingActivationTarget >[1]
     < RouteNumberToRouteTarget >[1]
     < TesterSaToTesterCfg >[1]
     < TesterSaToRouteNumber >[1]

************************************************************************************************************


Node < *TesterSaToRouteNumber* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < TesterSaToRouteNumber >
    Attributes: None

    Children:
     < !TesterSaToRouteNumber_List! >[1...N]

************************************************************************************************************


Node < *TesterSaToRouteNumber_List* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < !TesterSaToRouteNumber_List! >
    Attributes:
     Name: "TesterSa"
      Description: "Several simultaneously connected clients to one server can be differentiated
                    by an individual source address"
      Type: uint16_t
      Default: 0U
     Name: "RouteNumber"
      Description: "Defines the route a message is forwarded from a DoIP-Edge-Node (gateway-node) e.g. to a CAN-network."
      Type: uint8_t
      Default: 2U

    Children: None

************************************************************************************************************


Node < *TesterSaToTesterCfg* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < TesterSaToTesterCfg >
    Attributes: None

    Children:
     < !TesterSaToTesterCfg_List! >[1...N]

************************************************************************************************************


Node < *TesterSaToTesterCfg_List* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < !TesterSaToTesterCfg_List! >
    Attributes:
     Name: "TesterSa"
      Description: "Several simultaneously connected clients to one server can be differentiated by
                    an individual source address"
      Type: uint16_t
      Default: 0U
     Name: "Priority"
      Description: "The priority of this tester (lower numeric values represents higher priority)"
      Type: uint16_t
      Default: 0U
     Name: "NumEchoBytesDiagAckNack"
      Description: "Minimum number of bytes which are sent back to the tester from the original
                    diagnostic message which is currently being ACK / NACK."
      Type: uint16_t
      Default: 20U

    Children: None

************************************************************************************************************


Node < *RouteNumberToRouteTarget* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < RouteNumberToRouteTarget >
    Attributes: None

    Children:
     < !RouteNumberToRouteTarget_List! >[1...N]

************************************************************************************************************


Node < *RouteNumberToRouteTarget_List* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < !RouteNumberToRouteTarget_List! >
    Attributes:
     Name: "RouteNumber"
      Description: Route number
      Type: uint8_t
      Default: 0U
     Name: "TargetSa"
      Description: Source Address of Target
      Type: uint16_t
      Default: 0U

    Children: None

************************************************************************************************************


Node < *TargetSaToRoutingActivationTarget* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < TargetSaToRoutingActivationTarget >
    Attributes: None

    Children:
     < !TargetSaToRoutingActivationTarget_List! >[1...N]

************************************************************************************************************


Node < *TargetSaToRoutingActivationTarget_List* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

*Not yet finally defined.*

.. code-block:: none

   Node < !TargetSaToRoutingActivationTarget_List! >
    Attributes:
     Name: "TargetSa"
      Description: Target source address
      Type: uint16_t
      Default: 0U
     Name: "Type"
      Description: "Type of channel used to reach the target. Defined in DoIP_Types.h. (0 == DOIP_LOCAL)"
      Type: uint8_t
      Default: 0U
     Name: "TargetRouting"
      Description: "Address of the target"
      Type: uint16_t
      Default: 0U
     Name: "TargetBaseAddr"
      Description: "NOT USED"
      Type: uint32_t
      Default: 0U
     Name: "TargetAddrExt"
      Description: "NOT USED"
      Type: uint16_t
      Default: 0U
     Name: "BusNumber"
      Description: "Bus number to reach the target"
      Type: uint8_t
      Default: 0U

    Children: None