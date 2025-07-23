Known Limitations
=================

This section provides information on known limitations which describe non intuitive behavior which should be made transparent to the User for SOME/IP protocols and SOME/IP-SD.

Known Defects
-------------



Incomplete Functionalities
--------------------------


IPv6 Communication is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related PRS: [:need:`PRS_SOMEIPSD_00498`][:need:`RS_SOMEIPSD_00025`][:need:`RS_SOMEIPSD_00007`]
- Status: known
- Detailed Description: IPv6 Communication is not supported.
- Problem Context: When user trying to use IPv6.
- Impact: Can't communicate with IPv6
- Possible Workarounds: Use IPv4 instead of IPv6
- Fix planned for: not planned

Option shown as following are not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements:

  - Configuration Option: [:need:`PRS_SOMEIPSD_00276`][:need:`PRS_SOMEIPSD_00277`][:need:`PRS_SOMEIPSD_00278`][:need:`PRS_SOMEIPSD_00279`][:need:`PRS_SOMEIPSD_00280`][:need:`PRS_SOMEIPSD_00281`][:need:`PRS_SOMEIPSD_00282`][:need:`PRS_SOMEIPSD_00283`][:need:`PRS_SOMEIPSD_00284`][:need:`PRS_SOMEIPSD_00285`][:need:`PRS_SOMEIPSD_00286`][:need:`PRS_SOMEIPSD_00287`][:need:`RS_SOMEIPSD_00006`]
  - Load Balancing Option: [:need:`PRS_SOMEIPSD_00542`][:need:`PRS_SOMEIPSD_00544`][:need:`PRS_SOMEIPSD_00711`][:need:`PRS_SOMEIPSD_00712`][:need:`PRS_SOMEIPSD_00713`][:need:`PRS_SOMEIPSD_00714`][:need:`RS_SOMEIPSD_00011`]
  - IPv6 Endpoint Option: [:need:`PRS_SOMEIPSD_00314`][:need:`PRS_SOMEIPSD_00315`][:need:`PRS_SOMEIPSD_00319`][:need:`PRS_SOMEIPSD_00320`][:need:`PRS_SOMEIPSD_00321`][:need:`PRS_SOMEIPSD_00359`][:need:`PRS_SOMEIPSD_00357`][:need:`PRS_SOMEIPSD_00387`][:need:`PRS_SOMEIPSD_00504`][:need:`RS_SOMEIPSD_00006`][:need:`RS_SOMEIPSD_00010`]
  - IPv6 Multicast Option: [:need:`PRS_SOMEIPSD_00331`][:need:`PRS_SOMEIPSD_00332`][:need:`PRS_SOMEIPSD_00333`][:need:`PRS_SOMEIPSD_00336`][:need:`PRS_SOMEIPSD_00392`][:need:`PRS_SOMEIPSD_00488`][:need:`RS_SOMEIPSD_00003`][:need:`RS_SOMEIPSD_00015`][:need:`RS_SOMEIPSD_00006`][:need:`RS_SOMEIPSD_00010`]
  - IPv4 SD Endpoint Option: [:need:`PRS_SOMEIPSD_00547`][:need:`PRS_SOMEIPSD_00650`][:need:`PRS_SOMEIPSD_00651`][:need:`PRS_SOMEIPSD_00548`][:need:`PRS_SOMEIPSD_00549`][:need:`PRS_SOMEIPSD_00550`][:need:`PRS_SOMEIPSD_00551`][:need:`PRS_SOMEIPSD_00552`][:need:`RS_SOMEIPSD_00006`][:need:`RS_SOMEIPSD_00010`]
  - IPv6 SD Endpoint Option: [:need:`PRS_SOMEIPSD_00554`][:need:`PRS_SOMEIPSD_00654`][:need:`PRS_SOMEIPSD_00555`][:need:`PRS_SOMEIPSD_00556`][:need:`PRS_SOMEIPSD_00557`][:need:`PRS_SOMEIPSD_00558`][:need:`PRS_SOMEIPSD_00559`][:need:`PRS_SOMEIPSD_00503`][:need:`RS_SOMEIPSD_00006`][:need:`RS_SOMEIPSD_00010`]

- Status: known
- Detailed Description: Option shown as following are not supported

  - Configuration Option.
  - Load Balancing Option.
  - IPv6 Endpoint Option.
  - IPv6 Multicast Option.
  - IPv4 SD Endpoint Option.
  - IPv6 SD Endpoint Option.

- Problem Context: When user trying to set configuration options which listed in limitation.
- Impact: Can not use following option
  
  - Configuration Optionk
  - Load Balancing Option
  - IPv6 Endpoint Option
  - IPv6 Multicast Option
  - IPv4 SD Endpoint Option
  - IPv6 SD Endpoint Option

- Possible Workarounds: Use IPv4 instead of IPv6 for Endpoint/Multicast options
- Fix planned for: not planned

Non-SOME/IP protocols with SOME/IP-SD
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00437`][:need:`PRS_SOMEIPSD_00438`][:need:`PRS_SOMEIPSD_00439`][:need:`PRS_SOMEIPSD_00440`][:need:`RS_SOMEIPSD_00004`]
- Status: known
- Detailed Description: Non-SOME/IP protocols with SOME/IP-SD.
- Problem Context: When user trying to use non-SOME/IP protocols with SOME/IP-SD.
- Impact: Can not use Non-SOME/IP protocols with SOME/IP-SD
- Possible Workarounds: \-
- Fix planned for: not planned

Following part of [PRS_SOMEIPSD_00423] is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00423`]
- Status: known
- Detailed Description: Following part of [:need:`PRS_SOMEIPSD_00423`] is not supported. (only sent with unicast)
  
  - 'Find messages received with the Unicast Flag set to 1 in main phase, shall be answered with a multicast RESPONSE if the latest offer was sent 1/2 CYCLIC_OFFER_DELAY or longer ago.'

- Problem Context: Same as limitation.
- Impact: There is no effect on communication because it is replaced by the unicast.
- Possible Workarounds: \-
- Fix planned for: not planned

Ephemeral port is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`TPS_MANI_03227`]
- Status: known
- Detailed Description: Ephemeral port is not supported.
- Problem Context: When user trying to use Ephemeral port.
- Impact: Can't communicate with someip without configured the port
- Possible Workarounds: Set port numbers by user configuration
- Fix planned for: not planned

When using SOMEIP for inter-process communication within the ECU, the SRC and DST Port numbers cannot be set to the same value
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [No SWS Req]
- Status: known
- Detailed Description: When using SOMEIP for inter-process communication within the ECU, the SRC and DST Port numbers cannot be set to the same value.[No req id]
- Problem Context: Same as limitation.
- Impact: Can not communicate if both server and client use same port numbers within the ECU
- Possible Workarounds: Set separate ports by user configuration
- Fix planned for: not planned

UTF-16 Strings are not available
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIP_00372`][:need:`PRS_SOMEIP_00084`][:need:`PRS_SOMEIP_00085`][:need:`PRS_SOMEIP_00086`][:need:`RS_SOMEIP_00038`]
- Status: known
- Detailed Description: UTF-16 Strings are not available.
- Problem Context: When user trying to use UTF-16 Strings.
- Impact: Same as limitation.
- Possible Workarounds: \-
- Fix planned for: not planned

When a ServiceInterface does not contain any events, methods, or fields, the server still binds UDP/TCP sockets to the configured address
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`SWS_CM_10458`]
- Status: known
- Detailed Description: When a ServiceInterface does not contain any events, methods, or fields, the server still binds UDP/TCP sockets to the configured address ([:need:`SWS_CM_10458`] is not fully supported).
- Problem Context: When user trying to set ServiceInterface does not contain any events, methods, or fields.
- Impact: The socket resource is bound even if it is not used
- Possible Workaround: \-
- Fix planned for: not planned

Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`RS_CM_00204`]
- Status: known
- Detailed Description: Serialization configuration against DataPrototype of ServiceInterface element(Event, Method, Field) by SomeipDataPrototypeTransformationProps is not supported.
- Problem Context: Same as limitation.
- Impact: Serialization configuration(SomeipDataPrototypeTransformationProps) for each service elementes can't be set.
- Possible Workarounds: Set serializtion configuration per service interfaces.
- Fix planned for: not planned

Reassembly of received SOME/IP-TP message in descending order is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIP_00747`][:need:`RS_SOMEIP_00010`][:need:`RS_SOMEIP_00051`]
- Status: known
- Detailed Description: Reassembly of received SOME/IP-TP message in descending order is not supported.
- Problem Context: When user trying to use other someip (from another vendor) which supporting descending order.
- Impact: No impact for user because SOME/IP-TP transmission message in descending order has not defined in AUTOSAR specification.
- Possible Workarounds: Please use ascending order for sending SOME/IP-TP message.
- Fix planned for: not planned

Setting the number of reassembly buffers which are used to process multiple SOME/IP-TP messages with same message id in parallel is not yet supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIP_00740`][:need:`RS_SOMEIP_00010`][:need:`RS_SOMEIP_00051`]
- Status: known
- Detailed Description: Setting the number of reassembly buffers which are used to process multiple SOME/IP-TP messages with same message id in parallel is not yet supported.
- Problem Context: Send TP messages with the same message id from multiple clients to single server at the same time.
- Impact: Since there is no upper limit, receiving many segment messages in parallel can use a lot of memory.
- Possible Workarounds: Reduce following use cases.
  
  - Send TP messages with the same message id from multiple clients to single server at the same time.

- Fix planned for: not planned

Use of same random value for ClientServiceTimer and ServerServiceTimer is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00804`][:need:`RS_SOMEIPSD_00025`]
- Status: known
- Detailed Description: Use of same random value for ClientServiceTimer and ServerServiceTimer is not supported.
- Problem Context: When user expecting several OfferService/FindService messages to be sent at the same timing.
- Impact:
  
  - Several OfferService messages cannot be sent at the same timing.
  - Several FindService messages cannot be sent at the same timing.

- Possible Workarounds: Set same timer value of initialDelayMax and initialDelayMin for different ClientService and ServerService.
- Fix planned for: not planned

Sending Magic Cookie Messages into SOME/IP messages over TCP message stream at regular distances is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIP_00154`][:need:`RS_SOMEIP_00010`]
- Status: known
- Detailed Description: Sending Magic Cookie Messages into SOME/IP messages over TCP message stream at regular distances is not supported.
- Problem Context: Same as limitation.
- Impact: This is a function for the test tool to identify boundaries and does not affect basic communication.
- Possible Workarounds: \-
- Fix planned for: not planned

Subscribe Eventgroup and StopSubscribe Eventgroup entries with 0 Endpoint options is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00583`][:need:`RS_SOMEIPSD_00015`]
- Status: known
- Detailed Description: Subscribe Eventgroup and StopSubscribe Eventgroup entries with 0 Endpoint options is not supported.
- Problem Context: Same as limitation.
- Impact: Even if user wants to communicate only by multicast, they can not communicate without setting UDP port.
- Possible Workarounds: Set any port by user configuration
- Fix planned for: not planned

Following condition of [PRS_SOMEIPSD_00810] is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00810`]
- Status: known
- Detailed Description: Following condition of [:need:`PRS_SOMEIPSD_00810`] is not supported.

  - So the SubscribeNack always to be sent when 'the server receives a Subscribe Eventgroup entry without a UDP Endpoint Option'. 
  - 'and the MULTICAST_THRESHOLD for the Eventgroup is not configured with value 1'[:need:`RS_SOMEIPSD_00015`][:need:`RS_SOMEIPSD_00025`]

- Problem Context: Same as expected user impact.
- Impact: Multicast event sending is not supported for following conditions.

  - 'the server receives a Subscribe Eventgroup entry without a UDP Endpoint Option'
  - 'and the MULTICAST_THRESHOLD for the Eventgroup is configured with value 1'

- Possible Workarounds: set udp port even if MulticastThreshold is configured to 1 by user configuration
- Fix planned for: not planned

Overwriting of IP Addresses and Port Numbers if Endpoint and Multicast Option is different from statically configured values is not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00476`][:need:`RS_SOMEIPSD_00025`]
- Status: known
- Detailed Description: Overwriting of IP Addresses and Port Numbers if Endpoint and Multicast Option is different from statically configured values is not supported.
- Problem Context: Same as limitation.
- Impact: No impact for user because SOME/IP always sets Multicast Option in SubscribeAck when Multicast is used for Event transmission and statically setting of Multicast Option has not defined yet in TPS manifest.
- Possible Workarounds: Set Multicast Option in SubscribeAck when multicast is used for Event transmission.
- Fix planned for: not planned

The Server answer a Find Service in the Repetition Phase
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00500`]
- Status: known
- Detailed Description: The Server answer a Find Service in the Repetition Phase.
- Problem Context: SOMEIPSD internal behavior in repetition phase of offerservice.
- Impact:
  
  - No impact to user.
  - Additional few SD msg (OfferService) will be sent from server but no affect for SD states for both sever and client.

- Possible Workarounds: \-
- Fix planned for: not planned

Client can not set Multicast Option to SubscribeEventgroup or StopSubscribeEventgroup
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIPSD_00323`]
- Status: known
- Detailed Description: Client can not set Multicast Option to SubscribeEventgroup or StopSubscribeEventgroup.
- Problem Context: When client user app trying to set Multicast options. (specification added from R21-11)
- Impact: Client use app can't set multicast option.
- Possible Workarounds: Use multicast option transferred from server.
- Fix planned for: not planned

String type with fixed length not supported
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [:need:`PRS_SOMEIP_00373`][:need:`PRS_SOMEIP_00374`][:need:`PRS_SOMEIP_00911`][:need:`PRS_SOMEIP_00912`][:need:`PRS_SOMEIP_00913`][:need:`RS_SOMEIP_00038`]
- Status: known
- Detailed Description: String type with fixed length not supported.
- Problem Context: When user trying to use string type with fixed length.
- Impact: SOMEIP Communication with CP which using fixed string length is not possible.
- Possible Workarounds: Use string type with dynamic length described in COM SWS
- Fix planned for: not planned

Multiple network interface is supported only with 1 (service instance) : 1 (network interface)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: \-
- Status: known
- Detailed Description: Multiple network interface should allow for any number of network interfaces to one service instance. At this moment only one network interface is supported per service instance.
- Problem Context: Using service instances on multiple network interfaces
- Impact: Only one network interface is used per service instance defined
- Possible Workarounds: \-
- Fix planned for: PI II

Permanent Limitations
---------------------
