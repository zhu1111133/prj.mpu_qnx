.. _08_eMMC_driver:

08. eMMC Driver
=========================

The following chapter describes all requirements for `eMMC driver`.

.. req-sw:: EMMC shall be initialized successfully by using the devb-sdmmc-hobotj6x.
   :id: REQ_SW_QNXBSP_EMMC_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: High
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   1.EMMC  initialization can be verified by checking "devb-sdmmc-hobotj6x" from the process list (ps -A).

   2.EMMC initialization can be checked by the presence of "/dev/emmc0".

   3.Check for error/warning with slog2info  for  emmc driver.

   4.slog2info -S | grep -i devb-sdmmc-hobotj6x.

.. req-sw:: EMMC driver shall be enabled to control the driver's interface to the SD/MMC host controller.
            Info: Use "sdio" options control the driver's interface to the SD/MMC host controller.
   :id: REQ_SW_QNXBSP_EMMC_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: High
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   Emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg"

.. req-sw:: EMMC driver shall be initialized with adress <value> of the interface derived from TRM. Value = 0x2500e200.
            Hint : Use the "addr" option to set the interface address. Please be aware that the address option can only be applied by specifying the sdio keyword.
   :id: REQ_SW_QNXBSP_EMMC_03
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit,Software and Integration testing and of the component shall be set up for testing the requirement.
   :da_cfr_index: High
   :da_test_platform: BSW_HoL
   :da_req_category: REQ

   1.Emmc initialization parameter can be checked using the qnx command "pidin -p devb-sdmmc-hobotj6x arg".

   2.The command line option used shall include  "sdio addr= 0x2500e200"