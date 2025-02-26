###############################################
Product Documentation
###############################################

*************
Introduction
*************

Network Management (NM) is a Functional Cluster within the Adaptive Platform architecture.

Network Management is intended to work independent of the communication stack used.
Its main purpose is to coordinate the transition between normal operation and bus-sleep mode of the underlying networks (physical and partial networks).

.. uml:: /docs/user_docs/product-doc/nm_introduction_nocom.pu
.. uml:: /docs/user_docs/product-doc/nm_introduction_fullcom.pu 
.. uml:: /docs/user_docs/product-doc/nm_nocom_fullcom_legend.pu

NM algotithm
""""""""""""
The AUTOSAR Adaptive NM algorithm is based on periodic NM packets, which are
received by all nodes in the cluster via multicast.
Reception of NM packets indicates that sending nodes want to keep the NM-cluster awake.

.. uml:: /docs/user_docs/product-doc/nm_algorithm_fullcom.pu
.. uml:: /docs/user_docs/product-doc/nm_nocom_fullcom_legend.pu

If any node is ready to go to sleep mode, it stops sending NM packets, but as long as NM packets from other nodes are received, it postpones transition to sleep mode.
Finally, if a dedicated timer elapses because no NM packets are received anymore, every node initiates transition to the sleep mode.

.. uml:: /docs/user_docs/product-doc/nm_algorithm_nocom.pu
.. uml:: /docs/user_docs/product-doc/nm_nocom_fullcom_legend.pu

************
Interaction
************

Network Management and State Management communicates with service interface provided by Network Management.

The service interfaces are not intended to be used by applications.
Instead, application can indirectly control Network Status by way of Function Groups implemented in State Management.

.. uml:: /docs/user_docs/product-doc/nm_interaction.pu

*******************************
Features / Main Functionalities
*******************************

VRTE Network Management offers functionality for

- Controlling channel bus status according to internal request.
- Notifying State Manegement of each current and requested network status.
- Sending UdpNm message to activate network state of ECUs connecting Ethernet bus.
- Receiving UdpNm message as external request to activate own network state.

********
API List
********

There is no public API. Applications can control network state by Function Group control interface of State Manegement.

*****************************
Configuration and Integration
*****************************

NM Configuration (JSON)
"""""""""""""""""""""""
NM Configuration file to be deployed on machine with binary rb-nm shall follow the JSON format described below. 
And each JSON parameter shall be manually edited to make refrect the corresponding value of ARXML. 
This configuration file is mandatory for executing rb-nm.

.. code-block:: json

    {
        "pncPrepareSleepTimer": 0.0,
        "pnResetTimer": 0.0,
        "NmInstantiation": [
            {
            "serviceInstanceId": 1,
            "partialNetwork": [],
            "vlan": [
                {
                "ipv4Address": "192.168.111.10"
                }
            ]
            }
        ],
        "UdpNmCluster": [
            {
            "nmPncParticipation": false,
            "networkConfiguration": {
                "ipv4MulticastIpAddress": "224.244.224.245",
                "udpPort": 7700
            },
            "nmCbvPosition": 0,
            "nmMsgCycleTime": 1.0,
            "nmNetworkTimeout": 2.0,
            "nmNidPosition": 1,
            "nmRepeatMessageTime": 1.0,
            "nmUserDataLength": 0,
            "nmUserDataOffset": 0,
            "nmWaitBusSleepTime": 1.0,
            "nmImmediateNmTransmissions": 0,
            "nmImmediateNmCycleTime": 0.0,
            "UdpNmNode": [
                {
                "nmNodeId": 1,
                "allNmMessagesKeepAwake": false,
                "communicationConnector": {
                    "ipv4Address": "192.168.111.10"
                },
                "nmMsgCycleOffset": 0.0,
                "nmPnHandleMultipleNetworkRequests": false
                }
            ]
            }
        ],
        "pncVectorLength": 0,
        "pncVectorOffset": 0,
        "PncMapping": [
        ]
    }

.. list-table::

    * - JSON key
      - ARXML Tag
      - Overview
    * - pnResetTimer
      - <PN-RESET-TIMER>
      - Not available. Set this item to 0.
    * - pncPrepareSleepTimer
      - <PNC-PREPARE-SLEEP-TIMER>
      - Not available. Set this item to 0.
    * - serviceInstanceId
      - <SD GID="NetworkHandle_Vlan">
      - Service instance id for corresponding network handler "NetworkHandle_Vlan".
    * - ipv4Address
      - <IPV-4-ADDRESS>
      - Source IP address when transmitting NM messages
    * - nmPncParticipation
      - <NM-PNC-PARTICIPATION>
      - | Defines whether this NmCluster contributes to the partial network mechanism.
        | Set to this item to FALSE.
    * - ipv4MulticastIpAddress
      - <IPV-4-MULTICAST-IP-ADDRESS>
      - Destination broadcast address for transmitting NM messages
    * - udpPort
      - <UDP-PORT>
      - Source port and destination port for transmitting NM messages
    * - nmCbvPosition
      - <NM-CBV-POSITION>
      - CBV(Control Bit Vector)'s byte position in NM messages
    * - nmMsgCycleTime
      - <NM-MSG-CYCLE-TIME>
      - Period of transmitting NM-message
    * - nmNetworkTimeout
      - <NM-NETWORK-TIMEOUT>
      - Delay time that transition to Prepare Bus Sleep Mode from Network Mode after network released.
    * - nmNidPosition
      - <NM-NID-POSITION>
      - Node ID's byte position in NM messages
    * - nmRepeatMessageTime
      - <NM-REPEAT-MESSAGE-TIME>
      - | Delay time that transition from Repeat Message State to other state in Network Mode
        | This is the time that wait for transition to Network Mode of other nm node.
    * - nmUserDataLength
      - <NM-USER-DATA-LENGTH>
      - Not available. Set this item to 0.
    * - nmUserDataOffset
      - <NM-USER-DATA-OFFSET>
      - Not available. Set this item to 0.
    * - nmWaitBusSleepTime
      - <NM-WAIT-BUS-SLEEP-TIME>
      - Delay time that transition to Bus Sleep Mode from Prepare Bus Sleep Mode
    * - nmImmediateNmCycleTime
      - <NM-IMMEDIATE-NM-CYCLE-TIME>
      - Defines the immediate NmPdu cycle time in seconds which is used for nmImmediateNmTransmissions NmPdu transmissions. 
    * - nmImmediateNmTransmissions
      - <NM-IMMEDIATE-NM-TRANSMISSIONS>
      - Defines the number of immediate NmPdus which shall be transmitted. If the value is zero no immediate NmPdus are transmitted.
    * - nmNodeId
      - <NM-NODE-ID>
      - | Node identifier of local NmNode. Shall be unique in the NmCluster. 
        | Set to this item to 1-255.
    * - allNmMessagesKeepAwake
      - <ALL-NM-MESSAGES-KEEP-AWAKE>
      - | If no relevant Partial Network is requested in the received NM Message and this item is TRUE
        | the Message shall not be filtered out from further Rx Indication handling.
        | Set to this item to FALSE.
    * - nmMsgCycleOffset
      - <NM-MSG-CYCLE-OFFSET>
      - Not available. Set this item to 0.
    * - nmPnHandleMultipleNetworkRequests
      - <NM-PN-HANDLE-MULTIPLE-NETWORK-REQUESTS>
      - | Specifies if NM performs an additional transition from Network Mode to Repeat Message State (TRUE) or not (FALSE).
        | Set to this item to TRUE or FALSE.
    * - pncVectorLength
      - <PNC-VECTOR-LENGTH>
      - Not available. Set this item to 0.
    * - pncVectorOffset
      - <PNC-VECTOR-OFFSET>
      - Not available. Set this item to 0.
    * - pncMapping
      - <PNC-MAPPINGS>
      - Not available. Set this item to empty.


*****************
Known Limitations
*****************

The known limitations of the VRTE NM implementation are summarized in the ``Known Limitations`` section
see :doc:`known_limitations`


******
HowTos
******

*Optional:
Description of the use cases, hints, best practices for the FC, i.e.
what the user has to do to configure and deploy the FC, for the typical
needs/expectations he can have. Make a sub-chapter for each how to.*


*************
Miscellaneous
*************

Not available yet.

*********
Glossary
*********

*Optional:
Add an alphabetically sorted list of component specific terms and abbreviations.
Use the sphinx ``.. glossary::`` directive for this purpose.*
