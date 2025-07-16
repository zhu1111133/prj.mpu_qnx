=================
Known Limitations
=================


This section provides information on known limitations which describe non intuitive behavior which should be made transparent to the User for SOME/IP protocols and SOME/IP-SD.


-------------
Known Defects
-------------


--------------------------
Incomplete Functionalities
--------------------------


StartFindService from Stopped state after link_down-link_up does not work for services with ANY_INSTANCE and/or ANY_MINOR
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: When a link disconnection and link-up occur in the "Stopped" state, StartFindService is sent only for a specific instance and minor. If there is any services configured with ANY_INSTANCE and/or ANY_MINOR, after link_down-link_up FindService won't be sent.
- Problem Context: Same as limitation.
- Impact: Same as limitation.
- Possible Workarounds: For tests that have link_down-link_up scenarios, do not use services with ANY_INSTANCE and/or ANY_MINOR
- Fix planned for: Possible PI 3 2024

After TTL of OfferService has expired, server can still send notifications
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related requirements: [No SWS Req]
- Status: known
- Detailed Description: SWS_CM_10287/SWS_CM_10319 states that Send/Update does not send a Message, but PRS_SOMEIPSD_00434 does not state about the state transition when TTL of OfferService has expired, so the implementation can send notifications.
- Problem Context: Same as limitation.
- Impact: Same as limitation.
- Possible Workarounds: To prevent that TTL of OfferService has expired, set the serviceOfferTimeToLive to a value greater than the offerCyclicDelay. Please refer to https://jira.autosar.org/browse/AR-117772. Dsomeip currently supports only configurations where the TTL is greater than than the cyclic offer delay.
- Fix planned for: not planned

offerCyclicDelay must be less than serviceOfferTimeToLive
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: SWS_CM_10381 is currently not supported by dsomeip. See also TPS_MANI_03014 and TPS_MANI_03015
- Problem Context: Same as limitation.
- Impact: Same as limitation.
- Possible Workarounds: Use a configuration where the cyclic delay is smaller than the TTL
- Fix planned for: not planned

Multiple SomeipServiceInstanceToMachineMapping_s of the same [Provided/Required]SomeipServiceInstance are not allowed
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Related PRS: No direct PRS link, [TPS_MANI_03001] allows this configuration.
- Status: known
- Detailed Description: Functionality of multiple SomeipServiceInstanceToMachineMapping_s for the same Provided/RequiredSomeipServiceInstance is not fully implemented and currently only the configuration part including tool is supported. So users shall not create multiple SomeipServiceInstanceToMachineMapping_s for the same Provided or RequiredSomeipServiceInstance.
- Problem Context: When user tries to create multiple SomeipServiceInstanceToMachineMapping_s for the same Provided/RequiredSomeipServiceInstance, the tool may not fail to generate.
- Impact: The user may consider that this feature is fully supported, when actually only the configuration format support is included.
- Possible Workarounds: Don't configure multiple SomeipServiceInstanceToMachineMapping_s for the same Provided/RequiredSomeipServiceInstance.
- Fix planned for: not planned

Example forbidden configuration:

.. uml:: known_limitations_img/multiple_someipserviceinstancetomachinemapping_of_same_someipserviceinstance.puml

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
- Related requirements: [:need:`PRS_SOMEIPSD_00323`][:need:`PRS_SOMEIPSD_00847`][:need:`PRS_SOMEIPSD_00848`][:need:`PRS_SOMEIPSD_00851`]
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

Network communication for colocated consumers of the same ProvidedSomeipServiceInstance
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
- ID: (No ID)
- Status: known
- Detailed Description: If RequiredSomeipServiceInstance elements mapped via SomeipServiceInstanceToMachineMapping elements to the same EthernetCommunicationConnector and consuming the same ProvidedSomeipServiceInstance, reference different ApApplicationEndpoint elements via their tcpPort or udpPort attributes, then only one of the ports for each protocol shall be used for network communication. See: [:need:`TPS_MANI_03237`]
- Problem Context: Using different ports for one or both protocols when configuring colocated consumers of the same ProvidedSomeipServiceInstance.
- Impact: Only one of the ports for each protocol is used for network communication.
- Possible Workarounds: \-
- Fix planned for: not planned

Example configuration affected by limitation, e.g. only tcpPort 6001 and udpPort 5001 are used for network communication:

.. uml:: known_limitations_img/network_communication_for_consumers_of_same_providedsomeipserviceinstance.puml

Size of options array is not minimal in all cases when sending UDP datagrams with SD entries
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: When sending multiple SD entries with common options, the options array does not have minimum size in all cases, because only a single option run for each entry is used when sending. The minimum size could be obtained by implementing the optimization hinted at in the explanation of the rationale for having two option runs given after the text of [:need:`PRS_SOMEIPSD_00833`]. That is: the optimization would group common options as a contiguous range that can be referenced via one of the option runs of all entries, and the other entry-specific options would be referenced via the other option run of the entries; this would result in a shorter option array and therefore potentially enable sending of more SD entries per UDP datagram in certain cases.
- Problem Context: Sending multiple SD entries with associated options.  
- Impact: In some specific cases, when sd_collect_timeout is configured (enabling sending of multiple SD entries in a single UDP datagram), the system will send fewer SD entries per UDP datagram because of suboptimal packing of options (option array size is not minimum).
- Possible Workarounds: \-
- Fix planned for: not planned. Recommendation is to consider planning this when more option types than IPv4 Endpoint Option (type 0x04) and IPv4 Multicast Option (type 0x14) will be supported, or based on specific request from customer.

TTL of OfferService would not be reset if it is not equal with the previous ones
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: After receiving an OfferService with different TTL than the valid(TTL did not expired) previous one, the gateway would not reset the TTL timer as specify in the PRS_SOMEIPSD_EXT_0000217. TTL is an unique value that is configured in the arxml once.
- Problem Context: If the last valid OfferService has different TTL than the previous one, TTL timer would not be reset, so after the expiration of previous TTL, OfferService would not be valid. 
- Impact: The received OfferService with different TTL than the last valid OfferService one would be ignored.
- Possible Workarounds: Do not send an OfferService with different TTL than the previous one if the TTL of previous OfferService did not expire or StopOfferService was received.
- Fix planned for: not planned. Probably it would never be planned because as TTL is configured once in arxmls, in the real scenarios it is impossible to receive an Offerservice with different TTL apart of reboot where the behavior of application is different.

IP_MULTICAST_LOOP option is always enabled on QNX even if the value is, by default, set to 0 (disable)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

- ID: (No ID)
- Status: known
- Detailed Description: The IP_MULTICAST_LOOP socket option on QNX does not disable loopback as expected.
- Problem Context: Limitation occurrs when running the someip-domain-gateway under QNX.
- Impact: The someip-domain-gateway will receive and process its own OfferService and FindService SOMEIP/SD messages.
- Possible Workarounds: \-
- Fix planned for: not planned

Example of suboptimal options packing when sending
""""""""""""""""""""""""""""""""""""""""""""""""""

Consider the case when 3 SD entries of type 0x01 (OfferService) with deployment on both TCP and UDP have to be sent.

The UDP endpoint (192.168.110.10:22345) is common for all entries and the TCP endpoint is different for each entry:

- SD Entry-A: OfferService entry with IPv4 Endpoint Options: 192.168.110.10:22345 (UDP), 192.168.110.10:12346 (TCP)
- SD Entry-B: OfferService entry with IPv4 Endpoint Options: 192.168.110.10:22345 (UDP), 192.168.110.10:12345 (TCP)
- SD Entry-C: OfferService entry with IPv4 Endpoint Options: 192.168.110.10:22345 (UDP), 192.168.110.10:12347 (TCP)

Current layout of SOMEIP-SD layer of the datagram (unoptimized):

----

Entries array (only option references represented):

- SD Entry-A: index1 = 0, num_opts1 = 2, index2 = 0, num_opts2 = 0
- SD Entry-B: index1 = 2, num_opts1 = 2, index2 = 0, num_opts2 = 0
- SD Entry-C: index1 = 4, num_opts1 = 2, index2 = 0, num_opts2 = 0

Options array:

0. 192.168.110.10:22345 (UDP)
1. 192.168.110.10:12346 (TCP)
2. 192.168.110.10:22345 (UDP)
3. 192.168.110.10:12345 (TCP)
4. 192.168.110.10:22345 (UDP)
5. 192.168.110.10:12347 (TCP)

Wireshark trace for the current implementation in this case:

.. image:: known_limitations_img/multiple_entries_options.png

----

Possible optimized layout of SOMEIP-SD layer of the datagram:

----

Entries array (only option references represented):

- SD Entry-A: index1 = 0, num_opts1 = 1, index2 = 3, num_opts2 = 1
- SD Entry-B: index1 = 1, num_opts1 = 1, index2 = 3, num_opts2 = 1
- SD Entry-C: index1 = 2, num_opts1 = 1, index2 = 3, num_opts2 = 1

Options array:

0. 192.168.110.10:12346 (TCP)
1. 192.168.110.10:12345 (TCP)
2. 192.168.110.10:12347 (TCP)
3. 192.168.110.10:22345 (UDP)

----

---------------------
Permanent Limitations
---------------------

.. toctree::
   :maxdepth: 1

   detailed_limitations.rst