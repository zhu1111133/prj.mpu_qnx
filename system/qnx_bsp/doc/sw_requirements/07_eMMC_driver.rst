.. _08_eMMC_driver:

07. eMMC Driver
=========================

The following chapter describes all requirements for `eMMC driver`.

.. req-sw:: EMMC overview
   :id: REQ_SW_QNXBSP_EMMC_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "pidin ar"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   Driver name: devb-sdmmc-hobotj6x
   
   eMMC Driver for J6B From Horizon Robotics
   
   The system shall execute /sbin/devb-sdmmc-hobotj6x

.. req-sw:: Initialization
   :id: REQ_SW_QNXBSP_EMMC_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: EMMC initialization can be verified by checking "devb-sdmmc-hobotj6x" from the proccess list (ps -A). - emmc initialization can be checked by the presence of "/dev/emmc0". -Check for error/warning with slog2info for emmc driver. -slog2info -S | grep -i devb-sdmmc-hobotj6x
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   Emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg"

.. req-sw:: SD/MMC host controller
   :id: REQ_SW_QNXBSP_EMMC_03
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   The driver shall be enabled to control the driver's interface to the SD/MMC host controller.
   
   Info: Use "sdio" options control the driver's interface to the SD/MMC host controller.

.. req-sw:: Initialized adress 
   :id: REQ_SW_QNXBSP_EMMC_04
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg". -The command line option used shall include "sdio addr= 0x2500e200"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   The driver shall be initialized with adress <value> of the interface derived from TRM.
   
   Value = 0x2500e200
   
   Hint : Use the "addr" option to set the interface address. Please be aware that the address option can only be applied by specifying the sdio keyword.

.. req-sw:: Initialized interrupt 
   :id: REQ_SW_QNXBSP_EMMC_05
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg". -The command line option used shall include "sdio *,irq=132,*"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   The driver shall be initialized with interrupt <value> used by the controller derived from TRM.
   
   Value = 132
   
   Hint : Use the "irq" option to set the interrupt value.. Please be aware that the 'irq' option can only be applied by specifying the sdio keyword.

.. req-sw:: Connected states
   :id: REQ_SW_QNXBSP_EMMC_06
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg". -The command line options shall include "emmc,*"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   The driver shall provide the board specific option that states an eMMC device is connected to the interface.
   
   Hint: - Use the board specific "emmc" options to state the device connected to the interface is emmc..

.. req-sw:: Set the device/partition naming scheme
   :id: REQ_SW_QNXBSP_EMMC_07
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg". -The command line options shall include "naming=0#@,*"
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   The Driver shall set the device/partition naming scheme to user-defined name.
   
   Hint: 
   
   - All block specific options shall be specified by using the 'blk' keyword.
   
   - Use "naming" option to set the device/partition naming scheme.
   
   - Use "0#@" set is as user defined naming scheme.
   
   Example : 
   if 'blk naming=0#@' is specified  the entries for the GPT partitions might look like this,
   
   /dev/emmc0.qnx6.nvm
   
   /dev/emmc0.qnx6.rootfs
