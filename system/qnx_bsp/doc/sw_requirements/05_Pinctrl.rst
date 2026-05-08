.. _05_Pinctrl:

05. Pinctrl
=========================

The following chapter describes all requirements for `Pinctrl`.

.. req-sw:: Pinctrl overview
   :id: REQ_SW_QNXBSP_PINCTRL_01
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: Verification through code review
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   Pinctrl component include pin mux and pin conf configuration, which input from PinMultiplexing table.

   Latest Version of PinMultiplexing table: V1.24

   The system shall execute  /sbin/pinctrl

.. req-sw:: CAM_PINT
   :id: REQ_SW_QNXBSP_PINCTRL_02
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   CAM_PINT          MUX_Reg_Addr:0x25009060  Cfg_Reg_Addr:0x25008010  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x12

.. req-sw:: SENSOR4_ERR
   :id: REQ_SW_QNXBSP_PINCTRL_03
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SENSOR4_ERR          MUX_Reg_Addr:0x25009064  Cfg_Reg_Addr:0x25008014  1B_B0[B1] MUX:1 Cfg:0x14  1B_B0[B2] MUX:1 Cfg:0x12  2B_B[B0] MUX:1 Cfg:0x14  2B_B[B1] MUX:1 Cfg:0x14  2B_B[B2] MUX:1 Cfg:0x12

.. req-sw:: SENSOR5_ERR
   :id: REQ_SW_QNXBSP_PINCTRL_04
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SENSOR5_ERR          MUX_Reg_Addr:0x25009068  Cfg_Reg_Addr:0x25008018  1B_B0[B1] MUX:1 Cfg:0x14  1B_B0[B2] MUX:1 Cfg:0x12  2B_B[B0] MUX:1 Cfg:0x14  2B_B[B1] MUX:1 Cfg:0x14  2B_B[B2] MUX:1 Cfg:0x12

.. req-sw:: I2C0_SCL
   :id: REQ_SW_QNXBSP_PINCTRL_05
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   I2C0_SCL          MUX_Reg_Addr:0x2500906c  Cfg_Reg_Addr:0x2500801c  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x14  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: I2C0_SDA
   :id: REQ_SW_QNXBSP_PINCTRL_06
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   I2C0_SDA          MUX_Reg_Addr:0x25009070  Cfg_Reg_Addr:0x25008020  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x14  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: I2C1_SCL
   :id: REQ_SW_QNXBSP_PINCTRL_07
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   I2C1_SCL          MUX_Reg_Addr:0x25009074  Cfg_Reg_Addr:0x25008024  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x14  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: I2C1_SDA
   :id: REQ_SW_QNXBSP_PINCTRL_08
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   I2C1_SDA          MUX_Reg_Addr:0x25009078  Cfg_Reg_Addr:0x25008028  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x14  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: SPI0_CSN0
   :id: REQ_SW_QNXBSP_PINCTRL_09
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI0_CSN0          MUX_Reg_Addr:0x2500907c  Cfg_Reg_Addr:0x2500802c  1B_B0[B1] MUX:3 Cfg:0x32  1B_B0[B2] MUX:3 Cfg:0x32  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SPI0_CSN1
   :id: REQ_SW_QNXBSP_PINCTRL_10
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI0_CSN1          MUX_Reg_Addr:0x25009080  Cfg_Reg_Addr:0x25008030  1B_B0[B1] MUX:1 Cfg:0x14  1B_B0[B2] MUX:3 Cfg:0x32  2B_B[B0] MUX:3 Cfg:0x52  2B_B[B1] MUX:3 Cfg:0x52  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SPI0_SCLK
   :id: REQ_SW_QNXBSP_PINCTRL_11
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI0_SCLK          MUX_Reg_Addr:0x25009084  Cfg_Reg_Addr:0x25008034  1B_B0[B1] MUX:3 Cfg:0x52  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x52  2B_B[B1] MUX:3 Cfg:0x52  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SPI0_MOSI
   :id: REQ_SW_QNXBSP_PINCTRL_12
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI0_MOSI          MUX_Reg_Addr:0x25009088  Cfg_Reg_Addr:0x25008038  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x12

.. req-sw:: SPI0_MISO
   :id: REQ_SW_QNXBSP_PINCTRL_13
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI0_MISO          MUX_Reg_Addr:0x2500908c  Cfg_Reg_Addr:0x2500803c  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x52  2B_B[B1] MUX:3 Cfg:0x52  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: I2C3_SCL
   :id: REQ_SW_QNXBSP_PINCTRL_14
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   I2C3_SCL          MUX_Reg_Addr:0x25009090  Cfg_Reg_Addr:0x25008040  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: I2C3_SDA
   :id: REQ_SW_QNXBSP_PINCTRL_15
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   I2C3_SDA          MUX_Reg_Addr:0x25009094  Cfg_Reg_Addr:0x25008044  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: SPI1_CSN0
   :id: REQ_SW_QNXBSP_PINCTRL_16
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI1_CSN0          MUX_Reg_Addr:0x25009098  Cfg_Reg_Addr:0x25008048  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: SPI1_CSN1
   :id: REQ_SW_QNXBSP_PINCTRL_17
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI1_CSN1          MUX_Reg_Addr:0x2500909c  Cfg_Reg_Addr:0x2500804c  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: SPI1_SCLK
   :id: REQ_SW_QNXBSP_PINCTRL_18
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI1_SCLK          MUX_Reg_Addr:0x250090a0  Cfg_Reg_Addr:0x25008050  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: SPI1_MOSI
   :id: REQ_SW_QNXBSP_PINCTRL_19
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI1_MOSI          MUX_Reg_Addr:0x250090a4  Cfg_Reg_Addr:0x25008054  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: SPI1_MISO
   :id: REQ_SW_QNXBSP_PINCTRL_20
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SPI1_MISO          MUX_Reg_Addr:0x250090a8  Cfg_Reg_Addr:0x25008058  1B_B0[B1] MUX:2 Cfg:0x12  1B_B0[B2] MUX:2 Cfg:0x12  2B_B[B0] MUX:2 Cfg:0x12  2B_B[B1] MUX:2 Cfg:0x12  2B_B[B2] MUX:2 Cfg:0x12

.. req-sw:: QSPI_HOLD_IO3
   :id: REQ_SW_QNXBSP_PINCTRL_21
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   QSPI_HOLD_IO3          MUX_Reg_Addr:0x250090ac  Cfg_Reg_Addr:0x2500805c  1B_B0[B1] MUX:2 Cfg:0x38  1B_B0[B2] MUX:2 Cfg:0x34  2B_B[B0] MUX:2 Cfg:0x38  2B_B[B1] MUX:2 Cfg:0x38  2B_B[B2] MUX:2 Cfg:0x34

.. req-sw:: QSPI_SCK
   :id: REQ_SW_QNXBSP_PINCTRL_22
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   QSPI_SCK          MUX_Reg_Addr:0x250090b0  Cfg_Reg_Addr:0x25008060  1B_B0[B1] MUX:2 Cfg:0x18  1B_B0[B2] MUX:2 Cfg:0x14  2B_B[B0] MUX:2 Cfg:0x18  2B_B[B1] MUX:2 Cfg:0x18  2B_B[B2] MUX:2 Cfg:0x14

.. req-sw:: QSPI_SO_IO1
   :id: REQ_SW_QNXBSP_PINCTRL_23
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   QSPI_SO_IO1          MUX_Reg_Addr:0x250090b4  Cfg_Reg_Addr:0x25008064  1B_B0[B1] MUX:2 Cfg:0x18  1B_B0[B2] MUX:2 Cfg:0x14  2B_B[B0] MUX:2 Cfg:0x18  2B_B[B1] MUX:2 Cfg:0x18  2B_B[B2] MUX:2 Cfg:0x14

.. req-sw:: QSPI_SI_IO0
   :id: REQ_SW_QNXBSP_PINCTRL_24
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   QSPI_SI_IO0          MUX_Reg_Addr:0x250090b8  Cfg_Reg_Addr:0x25008068  1B_B0[B1] MUX:2 Cfg:0x18  1B_B0[B2] MUX:2 Cfg:0x14  2B_B[B0] MUX:2 Cfg:0x18  2B_B[B1] MUX:2 Cfg:0x18  2B_B[B2] MUX:2 Cfg:0x14

.. req-sw:: QSPI_CSN
   :id: REQ_SW_QNXBSP_PINCTRL_25
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   QSPI_CSN          MUX_Reg_Addr:0x250090bc  Cfg_Reg_Addr:0x2500806c  1B_B0[B1] MUX:2 Cfg:0x18  1B_B0[B2] MUX:2 Cfg:0x14  2B_B[B0] MUX:2 Cfg:0x18  2B_B[B1] MUX:2 Cfg:0x18  2B_B[B2] MUX:2 Cfg:0x14

.. req-sw:: QSPI_WP_IO2
   :id: REQ_SW_QNXBSP_PINCTRL_26
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   QSPI_WP_IO2          MUX_Reg_Addr:0x250090c0  Cfg_Reg_Addr:0x25008070  1B_B0[B1] MUX:2 Cfg:0x18  1B_B0[B2] MUX:2 Cfg:0x14  2B_B[B0] MUX:2 Cfg:0x18  2B_B[B1] MUX:2 Cfg:0x18  2B_B[B2] MUX:2 Cfg:0x14

.. req-sw:: XTALO1_25M
   :id: REQ_SW_QNXBSP_PINCTRL_27
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   XTALO1_25M          MUX_Reg_Addr:0x250090c4  Cfg_Reg_Addr:0x25008074  1B_B0[B1] MUX:2 Cfg:0x18  1B_B0[B2] MUX:2 Cfg:0x14  2B_B[B0] MUX:2 Cfg:0x18  2B_B[B1] MUX:2 Cfg:0x18  2B_B[B2] MUX:2 Cfg:0x14

.. req-sw:: EMMC_DATA4
   :id: REQ_SW_QNXBSP_PINCTRL_28
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA4          MUX_Reg_Addr:0x250090c8  Cfg_Reg_Addr:0x25008078  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA5
   :id: REQ_SW_QNXBSP_PINCTRL_29
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA5          MUX_Reg_Addr:0x250090cc  Cfg_Reg_Addr:0x2500807c  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA6
   :id: REQ_SW_QNXBSP_PINCTRL_30
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA6          MUX_Reg_Addr:0x250090d0  Cfg_Reg_Addr:0x25008080  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA7
   :id: REQ_SW_QNXBSP_PINCTRL_31
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA7          MUX_Reg_Addr:0x250090d4  Cfg_Reg_Addr:0x25008084  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_STRB
   :id: REQ_SW_QNXBSP_PINCTRL_32
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_STRB          MUX_Reg_Addr:0x250090d8  Cfg_Reg_Addr:0x25008088  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_CLK
   :id: REQ_SW_QNXBSP_PINCTRL_33
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_CLK          MUX_Reg_Addr:0x250090dc  Cfg_Reg_Addr:0x2500808c  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_CMD
   :id: REQ_SW_QNXBSP_PINCTRL_34
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_CMD          MUX_Reg_Addr:0x250090e0  Cfg_Reg_Addr:0x25008090  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA0
   :id: REQ_SW_QNXBSP_PINCTRL_35
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA0          MUX_Reg_Addr:0x250090e4  Cfg_Reg_Addr:0x25008094  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA1
   :id: REQ_SW_QNXBSP_PINCTRL_36
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA1          MUX_Reg_Addr:0x250090e8  Cfg_Reg_Addr:0x25008098  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA2
   :id: REQ_SW_QNXBSP_PINCTRL_37
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA2          MUX_Reg_Addr:0x250090ec  Cfg_Reg_Addr:0x2500809c  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMMC_DATA3
   :id: REQ_SW_QNXBSP_PINCTRL_38
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMMC_DATA3          MUX_Reg_Addr:0x250090f0  Cfg_Reg_Addr:0x250080a0  1B_B0[B1] MUX:0 Cfg:0x14  1B_B0[B2] MUX:0 Cfg:0x15  2B_B[B0] MUX:0 Cfg:0x14  2B_B[B1] MUX:0 Cfg:0x15  2B_B[B2] MUX:0 Cfg:0x15

.. req-sw:: EMAC0_TX_EN
   :id: REQ_SW_QNXBSP_PINCTRL_39
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_TX_EN          MUX_Reg_Addr:0x250090f4  Cfg_Reg_Addr:0x250080a4  1B_B0[B1] MUX:0 Cfg:0x18  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x18  2B_B[B1] MUX:0 Cfg:0x18  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_TX_D3
   :id: REQ_SW_QNXBSP_PINCTRL_40
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_TX_D3          MUX_Reg_Addr:0x250090f8  Cfg_Reg_Addr:0x250080a8  1B_B0[B1] MUX:0 Cfg:0x18  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x18  2B_B[B1] MUX:0 Cfg:0x18  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_TX_D2
   :id: REQ_SW_QNXBSP_PINCTRL_41
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_TX_D2          MUX_Reg_Addr:0x250090fc  Cfg_Reg_Addr:0x250080ac  1B_B0[B1] MUX:0 Cfg:0x18  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x18  2B_B[B1] MUX:0 Cfg:0x18  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_TX_CLK
   :id: REQ_SW_QNXBSP_PINCTRL_42
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_TX_CLK          MUX_Reg_Addr:0x25009100  Cfg_Reg_Addr:0x250080b0  1B_B0[B1] MUX:0 Cfg:0x18  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x18  2B_B[B1] MUX:0 Cfg:0x18  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_TX_D1
   :id: REQ_SW_QNXBSP_PINCTRL_43
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_TX_D1          MUX_Reg_Addr:0x25009104  Cfg_Reg_Addr:0x250080b4  1B_B0[B1] MUX:0 Cfg:0x18  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x18  2B_B[B1] MUX:0 Cfg:0x18  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_TX_D0
   :id: REQ_SW_QNXBSP_PINCTRL_44
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_TX_D0          MUX_Reg_Addr:0x25009108  Cfg_Reg_Addr:0x250080b8  1B_B0[B1] MUX:0 Cfg:0x18  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x18  2B_B[B1] MUX:0 Cfg:0x18  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_RX_CLK
   :id: REQ_SW_QNXBSP_PINCTRL_45
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_RX_CLK          MUX_Reg_Addr:0x2500910c  Cfg_Reg_Addr:0x250080bc  1B_B0[B1] MUX:0 Cfg:0x11  1B_B0[B2] MUX:0 Cfg:0x16  2B_B[B0] MUX:0 Cfg:0x11  2B_B[B1] MUX:0 Cfg:0x11  2B_B[B2] MUX:0 Cfg:0x16

.. req-sw:: EMAC0_RX_DV
   :id: REQ_SW_QNXBSP_PINCTRL_46
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_RX_DV          MUX_Reg_Addr:0x25009110  Cfg_Reg_Addr:0x250080c0  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: EMAC0_RX_D3
   :id: REQ_SW_QNXBSP_PINCTRL_47
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_RX_D3          MUX_Reg_Addr:0x25009114  Cfg_Reg_Addr:0x250080c4  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: EMAC0_RX_D2
   :id: REQ_SW_QNXBSP_PINCTRL_48
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_RX_D2          MUX_Reg_Addr:0x25009118  Cfg_Reg_Addr:0x250080c8  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: EMAC0_RX_D1
   :id: REQ_SW_QNXBSP_PINCTRL_49
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_RX_D1          MUX_Reg_Addr:0x2500911c  Cfg_Reg_Addr:0x250080cc  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: EMAC0_RX_D0
   :id: REQ_SW_QNXBSP_PINCTRL_50
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_RX_D0          MUX_Reg_Addr:0x25009120  Cfg_Reg_Addr:0x250080d0  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: EMAC0_MDC
   :id: REQ_SW_QNXBSP_PINCTRL_51
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_MDC          MUX_Reg_Addr:0x25009124  Cfg_Reg_Addr:0x250080d4  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: EMAC0_MDIO
   :id: REQ_SW_QNXBSP_PINCTRL_52
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   EMAC0_MDIO          MUX_Reg_Addr:0x25009128  Cfg_Reg_Addr:0x250080d8  1B_B0[B1] MUX:0 Cfg:0x52  1B_B0[B2] MUX:0 Cfg:0x52  2B_B[B0] MUX:0 Cfg:0x52  2B_B[B1] MUX:0 Cfg:0x52  2B_B[B2] MUX:0 Cfg:0x52

.. req-sw:: UART0_TXD
   :id: REQ_SW_QNXBSP_PINCTRL_53
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   UART0_TXD          MUX_Reg_Addr:0x2500912c  Cfg_Reg_Addr:0x250080dc  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: UART0_RXD
   :id: REQ_SW_QNXBSP_PINCTRL_54
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   UART0_RXD          MUX_Reg_Addr:0x25009130  Cfg_Reg_Addr:0x250080e0  1B_B0[B1] MUX:0 Cfg:0x32  1B_B0[B2] MUX:0 Cfg:0x32  2B_B[B0] MUX:0 Cfg:0x32  2B_B[B1] MUX:0 Cfg:0x32  2B_B[B2] MUX:0 Cfg:0x32

.. req-sw:: PERI_RSTO
   :id: REQ_SW_QNXBSP_PINCTRL_55
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   PERI_RSTO          MUX_Reg_Addr:0x25009134  Cfg_Reg_Addr:0x250080e4  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: GNSS_INT
   :id: REQ_SW_QNXBSP_PINCTRL_56
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   GNSS_INT          MUX_Reg_Addr:0x25009138  Cfg_Reg_Addr:0x250080e8  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x12

.. req-sw:: LPWM0_DOUT0
   :id: REQ_SW_QNXBSP_PINCTRL_57
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   LPWM0_DOUT0          MUX_Reg_Addr:0x24060060  Cfg_Reg_Addr:0x24061010  1B_B0[B1] MUX:0 Cfg:0x12  1B_B0[B2] MUX:0 Cfg:0x12  2B_B[B0] MUX:0 Cfg:0x12  2B_B[B1] MUX:0 Cfg:0x12  2B_B[B2] MUX:0 Cfg:0x12

.. req-sw:: LPWM0_DOUT1
   :id: REQ_SW_QNXBSP_PINCTRL_58
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   LPWM0_DOUT1          MUX_Reg_Addr:0x24060064  Cfg_Reg_Addr:0x24061014  1B_B0[B1] MUX:3 Cfg:0x52  1B_B0[B2] MUX:3 Cfg:0x52  2B_B[B0] MUX:3 Cfg:0x52  2B_B[B1] MUX:3 Cfg:0x52  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: LPWM0_DOUT2
   :id: REQ_SW_QNXBSP_PINCTRL_59
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   LPWM0_DOUT2          MUX_Reg_Addr:0x24060068  Cfg_Reg_Addr:0x24061018  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x12

.. req-sw:: LPWM0_DOUT3
   :id: REQ_SW_QNXBSP_PINCTRL_60
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   LPWM0_DOUT3          MUX_Reg_Addr:0x2406006c  Cfg_Reg_Addr:0x2406101c  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x52  2B_B[B1] MUX:3 Cfg:0x52  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SENSOR0_ERR
   :id: REQ_SW_QNXBSP_PINCTRL_61
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SENSOR0_ERR          MUX_Reg_Addr:0x24060070  Cfg_Reg_Addr:0x24061020  1B_B0[B1] MUX:3 Cfg:0x32  1B_B0[B2] MUX:3 Cfg:0x32  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SENSOR1_ERR
   :id: REQ_SW_QNXBSP_PINCTRL_62
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SENSOR1_ERR          MUX_Reg_Addr:0x24060074  Cfg_Reg_Addr:0x24061024  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SENSOR2_ERR
   :id: REQ_SW_QNXBSP_PINCTRL_63
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SENSOR2_ERR          MUX_Reg_Addr:0x24060078  Cfg_Reg_Addr:0x24061028  1B_B0[B1] MUX:3 Cfg:0x12  1B_B0[B2] MUX:3 Cfg:0x12  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x52

.. req-sw:: SENSOR3_ERR
   :id: REQ_SW_QNXBSP_PINCTRL_64
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Obsolete
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   SENSOR3_ERR          MUX_Reg_Addr:0x2406007c  Cfg_Reg_Addr:0x2406102c  1B_B0[B1] MUX:3 Cfg:0x32  1B_B0[B2] MUX:3 Cfg:0x32  2B_B[B0] MUX:3 Cfg:0x12  2B_B[B1] MUX:3 Cfg:0x12  2B_B[B2] MUX:3 Cfg:0x12

.. req-sw:: MPU Pinmux Implementation
   :id: REQ_SW_QNXBSP_PINCTRL_65
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_276633
   :da_status: Agreed
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
                              4)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   The software shall initialize all port pins to a defined value during the power up of SoC, as described in the Pin Multiplex document. 

   Note: The latest pinmux document from the folder below is used for implementation.

   Link: https://sites.inside-share5.bosch.com/sites/187820/Documents/Forms/Revision%20Set/docsethomepage.aspx?ID=4667&FolderCTID=0x0120D52000910A0D1DAA2C7E41AFCA7DD00CBB50F90033310E7D1B62D840931B11D0FA78527D&List=7e1cc777-f424-46a8-b7de-3d921af68f2e&RootFolder=%2Fsites%2F187820%2FDocuments%2F04%5FHW%2FC03a%5FIMP%5FElectronics%2F01%5FModules%2FSOC%5FJ6B%2F01%2Edesign%2FPinMultiplexing%2FFVG4%5F1Box%5FHR%5FJ6B%5FBase%5FPinMultiplexing%5FAll%5FVariants%5FActual%2Exlsx%281%29&RecSrc=%2Fsites%2F187820%2FDocuments%2F04%5FHW%2FC03a%5FIMP%5FElectronics%2F01%5FModules%2FSOC%5FJ6B%2F01%2Edesign%2FPinMultiplexing%2FFVG4%5F1Box%5FHR%5FJ6B%5FBase%5FPinMultiplexing%5FAll%5FVariants%5FActual%2Exlsx%281%29&SortField=Created&SortDir=Desc

.. req-sw:: MPU Pinctrl variant handling
   :id: REQ_SW_QNXBSP_PINCTRL_66
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_276633, CB_823956, CB_823963, CB_823966
   :da_status: Agreed
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start.
                              2)Connect QNX console by UART serial port or ethernet SSH port.
                              3)Using command "cat /sys/kernel/debug/pinctrl@24060000-cam/pinconf-pins"
                              4)Using command "cat /sys/kernel/debug/pinctrl@25009000-peri/pinconf-pins"
   :da_cfr_index: Low
   :da_test_platform: ADAS_HiL
   :da_req_category: REQ

   MPU Pinctrl implemented by kernel DTS(device tree) files, which located path: 'j6b_sdk/hbbin/qnxdts' and 'j6b_sdk/uboot/arch/arm/dts'.

   Kernel DTS files compiled to DTB files which can be used for board id variant selection during kernel boot stage.

   Refer to file: 'j6b_sdk/device/horizon/j6/extlinux/extlinux.conf' and 'j6b_sdk/uboot/arch/arm/dts/hobot-j6b-boardcfg.dtsi'.

   Pinctrl variant handling according to Board ID, the board ID 4bytes ADC0 definition as follow:

   Reserved(3): Byte0 bit0-2

   ION(1): Byte0 bit3

   SVC(1): Byte0 bit4

   MPU Veh Eth(2): Byte0 bit5-6

   eMMC Size(2): Byte0 bit7, Byte1 bit0

   DDR Size(2): Byte1 bit1-2

   SOC(4): Byte1 bit3-6

   Sample(6): Byte1 bit7, Byte2 bit0-4

   Variant(4): Byte2 bit5-7, Byte3 bit0

   Project(7): Byte3 bit1-7

   Note: The latest FVG4_Static_Configuration version v1.8

   Link: https://sites.inside-share5.bosch.com/sites/187820/Documents/Forms/All%20Documents%20without%20Revision%20Sets.aspx?RootFolder=%2Fsites%2F187820%2FDocuments%2F02%5FSYS%2F02%5FARC%2FStatic%20Configuration
