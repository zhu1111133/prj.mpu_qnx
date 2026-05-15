.. _02_Memory_allocation:

02. Memory Allocation
=========================

The following chapter describes all requirements for `memory allocation`.

.. req-sw:: Reserved memory allocation
   :id: REQ_SW_QNXBSP_MEM_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_275210
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "cat /sys/kernel/debug/ion/heaps/all_heap_info"
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

	For 4GB DDR memory, the default configurations being used and for 2GB DDR memory, ion sizes are configured as below:

   ion_reserved: 255M

   ion_carveout: 184M

   ion_cma: 96M

	1b_b0 b2 ion ext:

   ion_reserved: 255M

   ion_carveout: 256M

   ion_cma: 256M

	2b_b b1 svc and 2b_b b2 svc:

   ion_reserved: 512M

   ion_carveout: 256M

   ion_cma: 256M

.. req-sw:: DDR memory allocation variant handling
   :id: REQ_SW_QNXBSP_MEM_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_823956, CB_823963, CB_823966
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "cat /sys/kernel/debug/ion/heaps/all_heap_info"
   :da_cfr_index: Low
   :da_test_platform: BSW_SoL
   :da_req_category: REQ

   There are two types of MPC4 MPU DDR memory: 2GB and 4GB.

   For 1box, all variants use 2GB type DDR.

   For 2box, only '2B_B B0' variant uses 2GB DDR, all other variants use 4GB DDR.

   DDR memory allocation implemented by kernel DTS(device tree) files, which located path: 'j6b_sdk/hbbin/qnxdts'.

   Kernel DTS files compiled to DTB files which can be used for board id variant selection during kernel boot stage.

   Refer to file: 'j6b_sdk/device/horizon/j6/extlinux/extlinux.conf' and 'j6b_sdk/uboot/arch/arm/dts/hobot-j6b-boardcfg.dtsi'.

   DDR memory allocation variant handling according to Board ID, the board ID 4bytes ADC0 definition as follow:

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

