.. _diagnostics_generic:

DIAGNOSTICS Software Requirements
=================================

The following chapter describes all requirements for `system diag_app`.

.. req-sw:: Functionality of diag_app - Diagnostics will read hardcoded value from the Read DID.
   :id: REQ_SW_DIAG_GENERIC_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall provide an API framework for MPU application software components to trigger read operations , as defined by the diag_app deployment.
   
.. req-sw:: Functionality of diag_app - OTA mode handling via diagnostics
   :id: REQ_SW_DIAG_GENERIC_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with PPP6KOR and VMT2KOR-systemtest team
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Send Diagnostic Service ``0x22`` with DID ``0x0459`` and expect a positive response with data ``62 04 59 00``
                              b) Verify that a system reset is triggered
                              c) Verify that after reset, the MPU OTA processes are enabled after writing ``5C91`` in ``ota_mode_signature.txt`` file               
                              d) Verify the active session ``0x22`` with DID ``0xF186`` and expect a positive response with data ``62 F1 86 02`` which is the programming session. 
                              e) If the value ``FDE8`` is present, verify that it is overwritten with ``5C91`` after 10 02 or restart, if SW is on FOTA 
                                 SOFTWARE MODE
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   
   The software shall support OTA mode activation and acknowledgement through diagnostic services.

   During Diagnostic Session Control (0x10 02) handling the software shall write the value ``ABFC`` into the file ``ota_mode_signature.txt``
   and shall trigger a system reset, Once reboot then during diag_app initialization,
   the software shall read the value from the file ``ota_mode_signature.txt`` and shall
   check for the value ``FDE8``.

   If the value ``FDE8`` is detected, the software shall overwrite the value with ``5C91`` in
   the same file to acknowledge OTA process enabling and shall enable OTA-related processes
   as defined by the diag_app deployment.

   During handling of Diagnostic Identifier (0x22) with DID ``0x0459``,
   the software shall write the value ``ABFC`` into the file ``ota_mode_signature.txt``
   and shall trigger a system reset.

.. req-sw:: Functionality of diag_app - Enable/disable SSH and UART
   :id: REQ_SW_DIAG_GENERIC_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with FRN1KOR and VMT2KOR-systemtest team
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: a) Diagnostic Service request is sent over DoCAN 2F F1 EE 03 ControlStateInfo1 ControlStateInfo2
                                - ControlStateInfo1 byte: 0 for disable, 1 for enable SSH
                                - ControlStateInfo2 byte: 0 for disable, 1 for enable UART
                              b) Positive response with 2 bytes of response data is sent back to MCU fv_dia
 
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   
   Diag App shall receive the incoming message request from fv_dia MCU over hr_ipc.
   Diag App shall process the incoming message request based on Service Id and DID received.
   Diag App shall trigger SSH and UART scripts to enable/disable them based on the control state info bytes received from the incoming message request.
     - Received request message format from MCU fv_dia over hr_ipc:
       - Service Id: 0x2F
       - DID: 0xF1 0xEE
       - Control Parameter: 0x03
       - Control State Info: 2 bytes
          where byte 1 - state of SSH (0 - disable, 1 - enable)
                byte 2 - state of UART (0 - disable, 1 - enable)
   Diag App shall send the positive response with 2 bytes of response data back to MCU fv_dia over hr_ipc after processing the incoming message request.
     - Response message format that is sent back to MCU fv_dia over hr_ipc:
       - Service Id: 0x6F // positive response
       - DID: 0xF1 0xEE
       - Control Parameter: 0x03
       - Response Data: 2 bytes
          where byte 1 - state of SSH (0 - enable/disable is not okay, 1 - enable/disable is okay)
                byte 2 - state of UART (0 - enable/disable is not okay, 1 - enable/disable is okay) 

.. req-sw:: Supports FOTA diagnostic session for software update.
   :id: REQ_SW_DIAG_FOTA_SESSION_1
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: Configuration Review,Software Test,System Test,Integration Test.
   :da_cfr_index: low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall support a dedicated FOTA diagnostic session to enable software update operations. The FOTA session shall be entered via DiagnosticSessionControl and shall allow execution of software update related diagnostic services as defined by the diag_app deployment.

.. req-sw:: DoIP Configuration Parameters - The system shall support the following DoIP parameters as part of its configuration as per ISO 13400.
   :id: REQ_SW_DIAG_DOIP_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Configuration Review,Software Test,System Test,Integration Test
   :da_cfr_index: low

   The ECU shall support the following DoIP parameters as part of ISO 13400 compliant configuration and their required values shall be supported:

   - **DoIpProtocolVersion = 3**
   - **LogicalAddress = 1863**
   - **Port = 13400**
   - **EthernetName = dwceqos0**
   - **VIN = 12345700000000000**
   - **EID = 18451517470**
   - **GID = 6614300000000**
   - **TCP-InitialInactivityTime = 2.0s**
   - **TCP-GeneralInactivityTime = 300s**
   - **TCP-AliveCheckResponseTimeout = 0.5s**
   - **MaxInitialVehicleAnnouncementTime = 0.1s**
   - **VehicleAnnouncementInterval = 0.5s**
   - **VehicleAnnouncementCount = 3**
   - **GenericTpConnection_0 = SA: 1895, Echo: 6**
   - **GenericTpConnection_1 = SA: 1927, Priority: 1**
   - **GenericTpConnection_2 = SA: 1959, Priority: 0**
   - **PHYSICAL TargetAddress = 1863**
   - **FUNCTIONAL TargetAddresses = 57344 / 58368 / 61197**
   - **MaxRequestBytes = 1048588 bytes**
   - **TcpBufferSize = 131072 bytes**
   - **OemSpecificRoutingActivationResponseBytesUsed = FALSE**
   - **VehicleIdentificationSyncStatus = FALSE**
   - **DoIpServerThreadPriority = 27**
   - **DoIpServerThreadScheduler = 2**

.. req-sw:: Receives diagnostic requests from MCU via IPC channel.
   :id: REQ_SW_DIAG_RX_IPC_DIAGNOSTIC_CHANNEL_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall receive diagnostic requests from the MCU via the RX IPC Channel (cpu2mcu_ins4ch2) using the `hb_ipcfhal_recv` API.

.. req-sw:: Sends diagnostic responses to MCU via IPC channel.
   :id: REQ_SW_DIAG_TX_IPC_DIAGNOSTIC_CHANNEL_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall send diagnostic responses to the MCU via the TX IPC Channel (cpu2mcu_ins4ch3) using the `hb_ipcfhal_send` API.

.. req-sw:: Provides Ethernet driver operations such as Test Mode, Link Status, and SQI.
   :id: REQ_SW_DIAG_DWCEQOS_DRIVER_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall interface with the DWCEQOS Ethernet driver to perform operations including setting Test Mode, reading Link Status, and reading SQI Status via IOCTL commands.

.. req-sw:: Read diagnostic Data Identifiers via AUTOSAR service port.
   :id: REQ_SW_DIAG_AUTOSAR_DIAGNOSTIC_SERVICE_04
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall read diagnostic Data Identifiers (DIDs) via the AUTOSAR `MyReadWrite` service port, using the configured non-reentrant instance.

.. req-sw:: Provides runtime configuration for IPC channels, buffer sizes, and timeout values.
   :id: REQ_SW_DIAG_IPC_CONFIGURATION_05
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall load and apply runtime configuration for IPC channels, buffer sizes, and timeout values from a JSON configuration file using a `LoadConfig` function.

.. req-sw:: Manage RX and TX threads for IPC channels.
   :id: REQ_SW_DIAG_THREAD_MANAGEMENT_06
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall create and manage dedicated RX and TX threads for handling IPC communication using `pthread_create`.

.. req-sw:: Allocate buffers and manage memory for IPC communication.
   :id: REQ_SW_DIAG_MEMORY_MANAGEMENT_07
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall use statically allocated buffers (1KB/4KB) for IPC messages to manage memory efficiently and avoid dynamic allocation overhead.

.. req-sw:: Handle IPC, driver, and thread errors with retries and graceful recovery.
   :id: REQ_SW_DIAG_ERROR_HANDLING_08
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall implement error handling with retry logic for IPC operations, check IOCTL command returns for driver errors, and handle thread creation failures gracefully.

.. req-sw:: Ensure IPC and TX operations do not block beyond configured timeout.
   :id: REQ_SW_DIAG_TIMEOUTS_09
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall ensure that all IPC operations complete within the `SMP_TIMEOUT_VAL` and that the TX thread operations complete within 5000ms.

.. req-sw:: Ensure minimal latency for request/response and optimize resource usage.
   :id: REQ_SW_DIAG_PERFORMANCE_10
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: Reviewed with NJR5KOR
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   The software shall use atomic operations for synchronization, reuse static buffers to reduce overhead, and ensure RX/TX threads process messages with minimal latency through proper scheduling and timeout management.

.. _sw_requirements_diagnostics:

===============================
DIAGNOSTICS Detailed Requirements
===============================

.. contents:: Table of Contents
   :depth: 3
   :local:

REQ_SW_DIAG_RX_IPC_DIAGNOSTIC_CHANNEL_01
============================================
**Description:** Receives diagnostic requests from MCU via IPC channel.

**Interface Details:**

.. list-table:: RX Diagnostic Channel Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - RX Channel (cpu2mcu_ins4ch2)
     - IPC
     - Receives diagnostic requests from MCU
     - hb_ipcfhal_recv(channel_handle, buffer, length, timeout)

REQ_SW_DIAG_TX_IPC_DIAGNOSTIC_CHANNEL_02
============================================
**Description:** Sends diagnostic responses to MCU via IPC channel.

**Interface Details:**

.. list-table:: TX Diagnostic Channel Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - TX Channel (cpu2mcu_ins4ch3)
     - IPC
     - Sends diagnostic responses to MCU
     - hb_ipcfhal_send(channel_handle, buffer, length, timeout)

REQ_SW_DIAG_DWCEQOS_DRIVER_03
=========================================
**Description:** Provides Ethernet driver operations such as Test Mode, Link Status, and SQI.

**Interface Details:**

.. list-table:: DWCEQOS Driver Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - DWCEQOS Test Mode
     - IOCTL Driver
     - Set test mode for Ethernet driver
     - ioctl(fd, DWCEQOS_CMD_TESTMODE, value)
   * - DWCEQOS Link Status
     - IOCTL Driver
     - Read link status from Ethernet driver
     - ioctl(fd, DWCEQOS_CMD_LINKSTATUS, &status)
   * - DWCEQOS SQI Status
     - IOCTL Driver
     - Read SQI from Ethernet driver
     - ioctl(fd, DWCEQOS_CMD_SQI, &status)

REQ_SW_DIAG_AUTOSAR_DIAGNOSTIC_SERVICE_04
======================================================
**Description:** Read diagnostic Data Identifiers via AUTOSAR service port.

**Interface Details:**

.. list-table:: MyReadWrite Service Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - MyReadWrite Port
     - API
     - Read diagnostic DIDs from MPU
     - Read(meta_info, cancellation_handler) → Output
   * - Service Configuration
     - API
     - Instance: /Exe_Diag_App/.../pMyPort, Reentrancy: Non-reentrant
     - N/A

REQ_SW_DIAG_IPC_CONFIGURATION_05
============================================
**Description:** Provides runtime configuration for IPC channels, buffer sizes, and timeout values.

**Interface Details:**

.. list-table:: IPC Configuration Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - IPC Config File
     - JSON
     - Load IPC channel, buffer size, and timeout configurations
     - LoadConfig(file_path)

REQ_SW_DIAG_THREAD_MANAGEMENT_06
============================================
**Description:** Manage RX and TX threads for IPC channels.

**Interface Details:**

.. list-table:: Thread Management Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - RX Thread
     - Thread
     - Receives requests from RX IPC channel
     - pthread_create(&rx_thread, NULL, RxThreadFunc, &args)
   * - TX Thread
     - Thread
     - Sends responses via TX IPC channel
     - pthread_create(&tx_thread, NULL, TxThreadFunc, &args)

REQ_SW_DIAG_MEMORY_MANAGEMENT_07
==============================================
**Description:** Allocate buffers and manage memory for IPC communication.

**Interface Details:**

.. list-table:: Memory Management Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - Static Buffers
     - Memory
     - Fixed 1KB/4KB buffers for IPC messages
     - N/A

REQ_SW_DIAG_ERROR_HANDLING_08
========================================
**Description:** Handle IPC, driver, and thread errors with retries and graceful recovery.

**Interface Details:**

.. list-table:: Error Handling Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - IPC Error Handling
     - Retry Logic
     - Retry send(receive for IPC timeouts)
     - RetryLoop(hb_ipcfhal_send, max_retries)
   * - Driver Error Handling
     - IOCTL Response
     - Handle IOCTL failures
     - ioctl(fd, command, &status) + check return
   * - Thread Error Handling
     - Thread Management
     - Handle thread creation failure
     - pthread_create + error check

REQ_SW_DIAG_TIMEOUTS_09
====================================
**Description:** Ensure IPC and TX operations do not block beyond configured timeout.

**Interface Details:**

.. list-table:: Timeout Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - IPC Timeout
     - Configuration
     - IPC operations must complete within SMP_TIMEOUT_VAL
     - hb_ipcfhal_send/recv with timeout
   * - TX Thread Timeout
     - Configuration
     - TX thread completes operations within 5000ms
     - pthread_join + timeout check

REQ_SW_DIAG_PERFORMANCE_10
====================================
**Description:** Ensure minimal latency for request/response and optimize resource usage.

**Interface Details:**

.. list-table:: Performance Interface
   :header-rows: 1
   :widths: 20 20 30 25

   * - Interface Name
     - Type
     - Description
     - API / Methods
   * - Atomic Operations
     - Software
     - Synchronization for g_send_requested
     - std::atomic operations
   * - Buffer Reuse
     - Software
     - Reuse static buffers to reduce allocation overhead
     - N/A
   * - Thread Latency
     - Software
     - Ensure RX/TX threads process messages promptly
     - pthread scheduling & timeout management
