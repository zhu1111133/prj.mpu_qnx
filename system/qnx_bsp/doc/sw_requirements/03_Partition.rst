.. _03_Partition:

03. Partition
=========================

The following chapter describes all requirements for `partition`.

.. req-sw:: Partition overview
   :id: REQ_SW_QNXBSP_PARTITION_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

	Partition Summary:

	Partitions are areas of the POSIX system(QNX) where disk media is divided.

	For partitions of MPC4 product, specifically partitions (gpt partitions) of SD/MMC(eMMC) devices.

	According to platform requirements, the 8G-eMMC was partitioned as follows:

+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| Partition No | Name            | Description                                                                       | QTD Relevant |
+==============+=================+===================================================================================+==============+
|| 1           || veeprom        || Partition for storing system configuration (such as OTA flags, network settings, || No          |
||             ||                || etc.).                                                                           ||             |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 2            | ubootenv        | U-Boot environment variable configuration partition.                              | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 3            | acore_cfg       | Acore configuration.                                                              | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 4            | bl31            | Arm Trusted Environment Firmware.                                                 | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 5            | optee           | Open Portable Trusted Execution Environment.                                      | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 6            | uboot           | U-Boot.                                                                           | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 7            | vbmeta          | Signed image used for system AVB boot verification.                               | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 8            | boot            | Kernel image (image + dtb) and initramfs.                                         | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 9            | system          | Libraries, commands, and other components required for system operation (rootfs). | Yes          |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 10           | basesystem      | Partition for HOBOT tools and libraries, mounted at /usr/hobot.                   | Yes          |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 11           | asw             | Application software, mounted at /asw.                                            | Yes          |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 12           | bsw             | Basic software, mounted at /opt.                                                  | Yes          |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 13           | ota             | Stores OTA update cache packages.                                                 | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 14           | log             | Stores log files.                                                                 | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 15           | userdata        | Stores user data.                                                                 | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 16           | calib           | Stores calibration bin file.                                                      | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 17           | dataset         | Stores dataset bin file.                                                          | Yes          |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+
| 18           | userdata_custom | Reserved Partition.                                                               | No           |
+--------------+-----------------+-----------------------------------------------------------------------------------+--------------+

.. req-sw:: veeprom partition
   :id: REQ_SW_QNXBSP_PARTITION_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   veeprom partition:
   
   Partition for storing system configuration (such as OTA flags, network settings, etc.).
   
   1. 1Box/2Box support: Both
   
   2. Size: 1MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: not mount

.. req-sw:: ubootenv partition
   :id: REQ_SW_QNXBSP_PARTITION_03
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ
   :derives: CB_838346
   
   ubootenv partition:
   
   U-Boot environment variable configuration partition.
   
   1. 1Box/2Box support: Both
   
   2. Size: 1MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: not mount

.. req-sw:: acore_cfg partition
   :id: REQ_SW_QNXBSP_PARTITION_04
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   acore_cfg partition:
   
   Acore configuration.
   
   1. 1Box/2Box support: Both
   
   2. Size: 2MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: not mount

.. req-sw:: bl31 partition
   :id: REQ_SW_QNXBSP_PARTITION_05
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   bl31 partition:
   
   Arm Trusted Environment Firmware.
   
   1. 1Box/2Box support: Both
   
   2. Size: 2MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: not mount

.. req-sw:: optee partition
   :id: REQ_SW_QNXBSP_PARTITION_06
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   optee partition:
   
   Open Portable Trusted Execution Environment.
   
   1. 1Box/2Box support: Both
   
   2. Size: 8MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: not mount

.. req-sw:: uboot partition
   :id: REQ_SW_QNXBSP_PARTITION_07
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   uboot partition:
   
   U-Boot.
   
   1. 1Box/2Box support: Both
   
   2. Size: 8MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: not mount

.. req-sw:: vbmeta partition
   :id: REQ_SW_QNXBSP_PARTITION_08
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   vbmeta partition:
   
   Signed image used for system AVB boot verification.
   
   1. 1Box/2Box support: Both
   
   2. Size: 1MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: not mount

.. req-sw:: boot partition
   :id: REQ_SW_QNXBSP_PARTITION_09
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   boot partition:
   
   Kernel image (image + dtb) and initramfs.
   
   1. 1Box/2Box support: Both
   
   2. Size: 60MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: not mount

.. req-sw:: system partition
   :id: REQ_SW_QNXBSP_PARTITION_10
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   system partition:
   
   Libraries, commands, and other components required for system operation (rootfs).
   
   1. 1Box/2Box support: Both
   
   2. Size: 60MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: /system

.. req-sw:: basesystem partition
   :id: REQ_SW_QNXBSP_PARTITION_11
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   basesystem partition:
   
   Partition for HOBOT tools and libraries, mounted at /usr/hobot.
   
   1. 1Box/2Box support: Both
   
   2. Size: 20MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: /usr/hobot

.. req-sw:: asw partition
   :id: REQ_SW_QNXBSP_PARTITION_12
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   asw partition:
   
   Application software, mounted at /asw.
   
   1. 1Box/2Box support: Both
   
   2. Size: 1536MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: /asw

.. req-sw:: bsw partition
   :id: REQ_SW_QNXBSP_PARTITION_13
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   bsw partition:
   
   Basic software, mounted at /opt.
   
   1. 1Box/2Box support: Both
   
   2. Size: 512MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: /opt

.. req-sw:: ota partition
   :id: REQ_SW_QNXBSP_PARTITION_14
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   ota partition:
   
   Stores OTA update cache packages.
   
   1. 1Box/2Box support: Both
   
   2. Size: 1536MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: /ota

.. req-sw:: log partition
   :id: REQ_SW_QNXBSP_PARTITION_15
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :derives: CB_838346
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   log partition:
   
   Stores log files.
   
   1. 1Box/2Box support: Both
   
   2. Size: 512MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: /log

.. req-sw:: userdata partition
   :id: REQ_SW_QNXBSP_PARTITION_16
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   userdata partition:
   
   Stores user data.
   
   1. 1Box/2Box support: Both
   
   2. Size: 64MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: /userdata

.. req-sw:: calib partition
   :id: REQ_SW_QNXBSP_PARTITION_17
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   calib partition:
   
   Stores calibration and static config file.
   
   1. 1Box/2Box support: Both
   
   2. Size: 1MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: /calib

.. req-sw:: dataset partition
   :id: REQ_SW_QNXBSP_PARTITION_18
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   dataset partition:
   
   Stores dataset file:
   
   1. 1Box/2Box support: Both
   
   2. Size: 128MB
   
   3. Is ota update: true
   
   4. Part type: AB
   
   5. Mounted folder: /dataset

.. req-sw:: userdata_custom partition
   :id: REQ_SW_QNXBSP_PARTITION_19
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "df -h" check the emmc partition
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   userdata_custom partition:
   
   userdata_custom Partition.
   
   1. 1Box/2Box support: Both
   
   2. Size: 186MB
   
   3. Is ota update: false
   
   4. Part type: permanent
   
   5. Mounted folder: /userdata_custom
