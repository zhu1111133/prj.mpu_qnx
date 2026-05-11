.. _ota_generic:

Generic OTA Software Requirements
=================================

The following chapter describes all generic requirements for `ota`.

.. req-sw:: Functionality of ota - General requirement for otaclient
   :id: REQ_SW_FV_IF_OTA_GENERIC_01
   :da_safety_integrity: QM
   :derives: CB_276524, CB_276536, CB_276539, CB_276525
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: System test shall be performed by following test steps

   VRTE shall create Exe_OTAClient process which responsible to download OTA package from OTA Server Backend, prepare package for UCM Master.

   .. code-block:: text

      Example test steps:
      1. Flash the bsw image into the target board, then power on the ECU
      2. Trigger the Exe_OTAClient process by trigger the VRTE running in OTA mode
            - Temp solution for triggering OTA mode: Send a DoIP request with read DID 0x0459, then ECU will auto reboot and enter OTA mode. 
            - Note: This will be updated after the OTA mode trigger mechanism is finalized.
      3. Run command "pidin ar | grep "Exe_OTAClient" in target board
      4. Expected result: "xxxx Exe_OTAClient" while xxxx represents the process ID of Exe_OTAClient"

.. req-sw:: Functionality of ota - General requirement for UCM Master
   :id: REQ_SW_FV_IF_OTA_GENERIC_02
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: System test shall be performed by following test steps

   VRTE shall create Exe_VpkgManager process which responsible to transfer each software package to target device.

   .. code-block:: text

      Example test steps:
      1. Flash the bsw image into the target board, then power on the ECU
      2. Trigger the Exe_Vpkgmanager process by trigger the VRTE running in OTA mode
            - Temp solution for triggering OTA mode: Send a DoIP request with read DID 0x0459, then ECU will auto reboot and enter OTA mode. 
            - Note: This will be updated after the OTA mode trigger mechanism is finalized.
      3. Run command "pidin ar | grep "Exe_Vpkgmanager" in target board
      4. Expected result: "xxxx Exe_Vpkgmanager" while xxxx represents the process ID of Exe_Vpkgmanager

.. req-sw:: Functionality of ota - General requirement for UCM
   :id: REQ_SW_FV_IF_OTA_GENERIC_03
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: BSW_HoL
   :da_req_category: REQ
   :da_verification_criteria: System test shall be performed by following test steps

   VRTE shall create Exe_Pkgmanager process which responsible to process software package and invoke Horizon Api to perform programming.

   .. code-block:: text

      Example test steps:
      1. Flash the bsw image into the target board, then power on the ECU
      2. Trigger the Exe_Pkgmanager process by trigger the VRTE running in OTA mode
            - Temp solution for triggering OTA mode: Send a DoIP request with read DID 0x0459, then ECU will auto reboot and enter OTA mode. 
            - Note: This will be updated after the OTA mode trigger mechanism is finalized.
      3. Run command "pidin ar | grep "Exe_Pkgmanager" in target board
      4. Expected result: "xxxx Exe_Pkgmanager" while xxxx represents the process ID of Exe_Pkgmanager

.. req-sw:: Functionality of ota - General requirement for Version Check (Temporary)
   :id: REQ_SW_FV_IF_OTA_GENERIC_04
   :da_safety_integrity: QM
   :derives: CB_276524
   :da_general_comment: Reviewed with AEB2KOR
   :da_feature_name: PRG_MPC4_ECUProgramming_FNID_1673
   :da_safety_relevance: NO
   :da_security_relevance: No
   :da_status: Agreed
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ
   :da_verification_criteria: a)ECU power up and establish DoIP connection
                              b)Request system to enter OTA mode
                              c)Flash the OTA package with incorrect system software version format or lower software version than current version
                              d)Expected result is the OTA process can be triggered and executed without being blocked by the version check.

   The ota_process process shall not prevent the execution of new OTA, even if the system software version format is incorrect or the software version of OTA package is less than the current software version.
   Note: This is only a temporary requirement during initial develop stage, aimed at allowing the OTA process when system version was changed or flash of old software on debugging purpose.
   This requirement will be updated promptly after the system software version format is fixed and clear customer requirements regarding version management are obtained.