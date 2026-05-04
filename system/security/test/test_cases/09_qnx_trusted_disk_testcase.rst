.. _09_QNX_Trusted_Disk_test:

`System Security - QNX Trusted Disk Test Cases`
=================================================

This module contains the debugger_hol test cases pertaining to QNX Trusted Disk requirements.

Debugger_HoL
~~~

.. test-case:: QTD Signature Verification Key Stored in QNX IFS - Debugger_HoL
   :id: TEST_CASE_SYSTEM_SECURITY_QTD_DEBUGGER_HOL_01
   :testcase_name: TEST_CASE_SYSTEM_SECURITY_QTD_DEBUGGER_HOL_01
   :da_status: approved
   :tags: SYSTEM_SECURITY_QTD
   :da_feature_name: SRT_MPC4_SystemStartup_FNID_1304
   :verifies: REQ_SW_SYSTEM_SECURITY_QTD_08
   :da_safety_integrity: QM
   :da_safety_relevance: No
   :test_level: Software qualification test level
   :test_category: Debugger_HoL
   :da_test_platform: Debugger_HoL
   :test_env: Debugger_HoL
   :automation: Manual
   :test_regression: No regression
   :test_design_technique: Requirements-based testing
   :precondition: 1. The board is powered with a release build image.
                  2. A second ECDSA key pair (different from the key pair used to sign QTD
                     partitions) is available for generating a mismatched Boot.img.
                  3. The toolchain and mkqfs utility are available on the build host to generate a
                     new Boot.img with the alternate public key.
   :expected_result: PASS
   :test_input: 1. Standard release Boot.img (signed with the production ECDSA key pair).
                2. Modified Boot.img - IFS built with a different ECDSA public key
                   (``ec_public_key.pem`` or ``ec_public_key_kms.pem`` replaced with other key during build).
   :instruction: Verify in two scenarios that the public key used for QTD partition mounting is
                 stored in QNX IFS at ``/etc/init.d/ec_public_key.pem``. In Scenario A confirm the
                 key is present and partitions mount successfully. In Scenario B replace the IFS
                 public key with a different key and confirm that mount fails with a signature
                 verification error.
   :owner: BWW2KOR

   **Test Steps**:

   **Scenario A — Verify the public key is present inside QNX IFS (positive path):**

     1. Boot the system.
     2. Confirm that the public key file is accessible inside the QNX IFS by running::

           ls -la /etc/init.d/ec_public_key.pem
     3. Display the key content and verify it is a valid PEM-encoded ECDSA public key::

           cat /etc/init.d/ec_public_key.pem

     4. Observe the system boot logs using and confirm that all QTD-enabled
        partitions (system, basesystem, BSW, ASW, dataset) are mounted successfully with the
        following log pattern::

           qtd mount <partition_name> dev_name=<dev>
           Mounting key
           Mounting image

        Verify no signature verification error is present in the logs.

   **Scenario B — Modified Boot.img with mismatched public key (negative path):**

     5. Generate a new ECDSA key pair (different keys, not matching the QTD
        partition signing key)

     6. Rebuild Boot.img (QNX IFS) by replacing public key by in ``QTD_KEY_PATH`` so that the IFS build embeds the mismatched key at
        ``/etc/init.d/ec_public_key.pem``.
     7. Flash the modified container to the target system.
     8. Observe that during the startup ``mountall.sh`` execution, the QTD mount command fails with a signature verification error. 
     9. Confirm that the system triggers a reboot after exhausting the maximum retries for the QTD mount.
