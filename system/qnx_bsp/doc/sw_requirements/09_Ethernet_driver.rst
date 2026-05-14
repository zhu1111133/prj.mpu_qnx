.. _09_Ethernet_driver:

09. Ethernet Driver
=========================

The following chapter describes all requirements for `ethernet driver`.

.. req-sw:: Ethernet Driver 01
   :id: REQ_SW_QNXBSP_ETHERNET_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The PHY shall be configured as an IEEE 100/1000BASE-T1 Technology, which means 100/1000Mbps throughput @PHY level, and in Full Duplex mode only.

.. req-sw:: Ethernet Driver 02
   :id: REQ_SW_QNXBSP_ETHERNET_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Each PHY of the ECU shall be configurable, in order to act as a Master or as a Slave on the  Ethernet link, independently.

   tja11xx_set_master_slave(set_mast_slave_sample.c)

.. req-sw:: Ethernet Driver 03
   :id: REQ_SW_QNXBSP_ETHERNET_03
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Each PHY of the ECU shall support Activation / Deactivation though higher layer request,  independently, and at any time.

   tja11xx_activate_deactivate_phy(activate_deactivate_phy_sample.c)

.. req-sw:: Ethernet Driver 04
   :id: REQ_SW_QNXBSP_ETHERNET_04
   :da_safety_integrity: QM
   :derives: CB_276824, CB_276830, CB_276838    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Each PHY of the ECU shall support software Reset through higher layer request, independently,  and at any time.

   tja11xx_reset(reset_phy_sample.c)

.. req-sw:: Ethernet Driver 05
   :id: REQ_SW_QNXBSP_ETHERNET_05
   :da_safety_integrity: QM    
   :derives: CB_276837
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   A Link Up status shall be signalized when the following conditions are reached:

   1. Remote Receiver Status = 1

   2. Local Receiver Status = 1

   3. Scrambler locked = 1

   4. Link status = 1

.. req-sw:: Ethernet Driver 06
   :id: REQ_SW_QNXBSP_ETHERNET_06
   :da_safety_integrity: QM
   :derives: CB_276822    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Test modes shall be enabled by setting a 3-bit control register, described as follows:

   Register value Mode

   0 0 0 Normal operation

   0 0 1 Test mode 1 - Transmit droop test mode

   0 1 0 Test mode 2 - Transmit jitter test in MASTER mode

   0 1 1 Test mode 3 - Transmit jitter test in SLAVE mode (reserved)

   1 0 0 Test mode 4 - Transmitter distortion test

   1 0 1 Test mode 5 - Normal operation at full power. This is for the PSD mask

   1 1 0 Reserved, operations not defined

   1 1 1 Reserved, operations not defined

.. req-sw:: Ethernet Driver 07
   :id: REQ_SW_QNXBSP_ETHERNET_07
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The Signal Quality Indicator and lowest SQI level of each PHY of the ECU shall be accessible, independently

   tja11xx_get_sqi(read_status_sqi_sample.c)

   tja11xx_get_sqi_worst(read_status_sqi_worst_sample.c)

.. req-sw:: Ethernet Driver 08
   :id: REQ_SW_QNXBSP_ETHERNET_08
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Each PHY of the ECU shall be capable of detecting the following three channel conditions, 
   
   independently:
   
   1. Error free channel
   
   2. Shorted lines
   
   3. Open lines

   tja11xx_get_cable_fault(read_cable_status_sample.c)

.. req-sw:: Ethernet Driver 09
   :id: REQ_SW_QNXBSP_ETHERNET_09
   :da_safety_integrity: QM  
   :derives: CB_276822
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The Ethernet controller embedded in the ECU shall be compliant with IEEE 802.3 standard

.. req-sw:: Ethernet Driver 10
   :id: REQ_SW_QNXBSP_ETHERNET_10
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall send / receive Ethernet II frames

.. req-sw:: Ethernet Driver 11
   :id: REQ_SW_QNXBSP_ETHERNET_11
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   In the case the ECU receives other type of frames than Ethernet II frames, these frames shall be dropped by MAC layer.

.. req-sw:: Ethernet Driver 12
   :id: REQ_SW_QNXBSP_ETHERNET_12
   :da_safety_integrity: QM    
   :derives: CB_276822
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall be able to transmit preamble and SFD according to IEEE 802.3 standard

.. req-sw:: Ethernet Driver 13
   :id: REQ_SW_QNXBSP_ETHERNET_13
   :da_safety_integrity: QM   
   :derives: CB_276822 
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall be able to transmit/receive frames with the minimum InterPacketGap according to (IEEE 802.3)

.. req-sw:: Ethernet Driver 14
   :id: REQ_SW_QNXBSP_ETHERNET_14
   :da_safety_integrity: QM  
   :derives: CB_276822  
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall be able to compute and transmit CRC properly, according to IEEE 802.3 standard

.. req-sw:: Ethernet Driver 15
   :id: REQ_SW_QNXBSP_ETHERNET_15
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall be able to receive frames with variable preamble sizes, including the case of zero-length preamble

.. req-sw:: Ethernet Driver 16
   :id: REQ_SW_QNXBSP_ETHERNET_16
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   It shall be possible to configure the MAC Address of the interface as a universally administered address or as a locally administered address

.. req-sw:: Ethernet Driver 17
   :id: REQ_SW_QNXBSP_ETHERNET_17
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall be able to receive/send VLAN tagged frames, whatever the value of TCI and VLAN identifier fields

.. req-sw:: Ethernet Driver 18
   :id: REQ_SW_QNXBSP_ETHERNET_18
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

	The ECU shall drop all Unicast frames whose Destination Address is different from ECU MAC address, at MAC layer

.. req-sw:: Ethernet Driver 19
   :id: REQ_SW_QNXBSP_ETHERNET_19
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall accept only pre-defined Multicast frames, and drop the others

.. req-sw:: Ethernet Driver 20
   :id: REQ_SW_QNXBSP_ETHERNET_20
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall accept all Broadcast frames

.. req-sw:: Ethernet Driver 21
   :id: REQ_SW_QNXBSP_ETHERNET_21
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall be able to establish a DoIP communication over the VLANs

.. req-sw:: Ethernet Driver 22
   :id: REQ_SW_QNXBSP_ETHERNET_22
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   When the ECU receives a DoIP message with a specific VLAN tag, it shall send the response using the same VLAN tag

.. req-sw:: Ethernet Driver 23
   :id: REQ_SW_QNXBSP_ETHERNET_23
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall implement an Internet Protocol version IPv4

.. req-sw:: Ethernet Driver 24
   :id: REQ_SW_QNXBSP_ETHERNET_24
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall implement a User Datagram Protocol (UDP)

.. req-sw:: Ethernet Driver 25
   :id: REQ_SW_QNXBSP_ETHERNET_25
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall implement a Transmission Control Protocol (TCP)

.. req-sw:: Ethernet Driver 26
   :id: REQ_SW_QNXBSP_ETHERNET_26
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall not implement DHCP client

.. req-sw:: Ethernet Driver 27
   :id: REQ_SW_QNXBSP_ETHERNET_27
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   It shall be possible to statically define the “Source HW MAC filtering list"

.. req-sw:: Ethernet Driver 28
   :id: REQ_SW_QNXBSP_ETHERNET_28
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The “Destination HW MAC filtering list” of the MAC controller shall be filled with the local unicast, multicast and broadcast addresses of the local host.

.. req-sw:: Ethernet Driver 29
   :id: REQ_SW_QNXBSP_ETHERNET_29
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   When source MAC HW filtering is activated, only received frames with source MAC address included in the “Source HW MAC filtering list” shall be accept

.. req-sw:: Ethernet Driver 30
   :id: REQ_SW_QNXBSP_ETHERNET_30
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   When destination MAC HW filtering is activated, only received frames with destination MAC address included in the “Destination HW MAC filtering list” shall be accept

.. req-sw:: Ethernet Driver 31
   :id: REQ_SW_QNXBSP_ETHERNET_31
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   ECU output frames shall be assigned with VLAN-IDs and PCPs per protocol defined in specification requirements document provided separately for each system

.. req-sw:: Ethernet Driver 32
   :id: REQ_SW_QNXBSP_ETHERNET_32
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The ECU shall support the configuration of a VLAN Identifier (VLAN-ID) and a Priority Code Point (PCP) for each protocol and/or application type usage

.. req-sw:: Ethernet Driver 33
   :id: REQ_SW_QNXBSP_ETHERNET_33
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Following communication monitoring mechanisms shall be activated:

   1. Link-Down Detection by MAC /PHY

   2. Code Error Detection by MAC /PHY

   3. FCS Error Detection by MAC /PHY

   tja11xx_get_link_status(read_link_up_status_sapmle.c)
   
   tja11xx_get_code_error_count(read_code_error_count_sample.c)
   
   tja11xx_get_crc_error_count(read_crc_error_count_sample.c)

.. req-sw:: Ethernet Driver 34
   :id: REQ_SW_QNXBSP_ETHERNET_34
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to activate/deactivate an Ethernet Port

   tja11xx_activate_deactivate_port(activate_deactivate_port_sample.c)

.. req-sw:: Ethernet Driver 35
   :id: REQ_SW_QNXBSP_ETHERNET_35
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to get link down counters

   tja11xx_get_link_losses_counter(read_link_losses_count_sample.c)

.. req-sw:: Ethernet Driver 36
   :id: REQ_SW_QNXBSP_ETHERNET_36
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to get received packet counters

   read_ipackets_count_sample.c

.. req-sw:: Ethernet Driver 37
   :id: REQ_SW_QNXBSP_ETHERNET_37
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to get dropped packet counters

   read_dropped_ipackets_count_sample.c

.. req-sw:: Ethernet Driver 38
   :id: REQ_SW_QNXBSP_ETHERNET_38
   :da_safety_integrity: QM
   :derives: CB_276822
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to read test mode

   tja11xx_read_test_mode(test_mode_sample.c)

.. req-sw:: Ethernet Driver 39
   :id: REQ_SW_QNXBSP_ETHERNET_39
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to read slave master mode

   tja11xx_read_master_slave(read_master_slave_sample.c)

.. req-sw:: Ethernet Driver 40
   :id: REQ_SW_QNXBSP_ETHERNET_40
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to read polarity detection status

   tja11xx_read_polarity_detection(read_polarity_detection_sample.c)

.. req-sw:: Ethernet Driver 41
   :id: REQ_SW_QNXBSP_ETHERNET_41
   :da_safety_integrity: QM  
   :derives: CB_276830, CB_276838, CB_276843, CB_737640, CB_748736, CB_507509
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   Support to monitor core voltage error with 100ms period

   If there is any error, sw will write 0x1 with 32bits to address 0x41B00000, and then reset the phy with reset pin, otherwise sw will write 0x0 with 32bits to address 0x41B00000.

.. req-sw:: Ethernet Driver 42
   :id: REQ_SW_QNXBSP_ETHERNET_42
   :da_safety_integrity: QM    
   :derives: CB_276827
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   MDC clock signal frequency is configured between 1-25MHz through DTS

.. req-sw:: Ethernet Driver 43
   :id: REQ_SW_QNXBSP_ETHERNET_43
   :da_safety_integrity: QM    
   :derives: CB_276834
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   RGMII mode is configured through DTS to send and receive data over the PHY

.. req-sw:: Ethernet Driver 44
   :id: REQ_SW_QNXBSP_ETHERNET_44
   :da_safety_integrity: QM    
   :derives: CB_276835
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ
   
   SMI interface is configured to access the PHY registers when dwceqos initializes

.. req-sw:: Ethernet Driver 45
   :id: REQ_SW_QNXBSP_ETHERNET_45
   :da_safety_integrity: QM    
   :derives: CB_276828, CB_276832
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins" and "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ
   
   The RGMII TX pins driver strength shall be set to value 4: XTALO1_25M, QSPI_SCK, QSPI_CSN, QSPI_SI_IO0, QSPI_SO_IO1, QSPI_WP_IO2, QSPI_HOLD_IO3
