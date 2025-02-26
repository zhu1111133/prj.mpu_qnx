ExM_supplementary_groups_QT
=======================================

.. test_spec:: ExM_supplementary_groups_QT
   :id: TS_QT_EXM_SUPPLEMENTARY_GROUPS
   :status: accepted
   :tests: SWS_EM_EXT_184461, SWS_EM_EXT_184460, SWS_EM_EXT_184462

   **Test Case Design**
      The test shall use multiple Processes for which the Execution Manager shall set the uid, gid and supplementary group in different ways. Each spawned Process shall check for the correctness of the provided values. The uid/gid and supplementary groups are configured in different manner (/etc/xyz and numerical). The execution manager has also a defined set of supplementary groups that can be inherited, if the credentials info are omitted in the config.

   **Test Steps**

        1. Configure and start T_SUPPL_GROUP_UID_GID_BOB with the credentials of “bob” in /etc/xyz

        **Expected Result:** 
        
        The retrieved credentials (uid/gid/suppl groups) match with the configured values in /etc/xyz for “bob”

        2. Configure and start T_SUPPL_GROUP_UID_GID_EVE with the credentials of “eve” in /etc/xyz

        **Expected Result:** 
        
        The retrieved credentials (uid/gid/suppl groups) match with the configured values in /etc/xyz for “eve”

        3. Configure and start T_SUPPL_GROUP_UID_GID_TED with the credentials of “ted” in /etc/xyz

        **Expected Result:** 
        
        The retrieved credentials (uid/gid/suppl groups) match with the configured values in /etc/xyz for “ted”

        4. Configure and start T_SUPPL_GROUP_UID_GID_ALICE with the credentials of “alice” in /etc/xyz

        **Expected Result:** 
        
        The retrieved credentials (uid/gid/suppl groups) match with the configured values in /etc/xyz for “alice”

        5. Configure and start T_SUPPL_GROUP_UID_GID with numerical uid/gid only

        **Expected Result:** 
        
        The retrieved:

            * uid/gid correspond to the numerical values configured
            * suppl groups are exactly the same than the one provided to the exm process

        6. Configure and start T_SUPPL_GROUP_NO_UID_GID_NUMERICAL_SGID without uid/gid and numerical supplementary groups

        **Expected Result:** 
        
        The retrieved:

            * uid/gid correspond to the values inherited from exm
            * suppl groups correspond to the numerical values configured

        7. Configure and start T_SUPPL_GROUP_NUMERICAL_UID_GID_SGID with numerical uid/gid and numerical supplementary groups.

        **Expected Result:** 
        
        The retrieved:

            * uid/gid correspond to the numerical values configured
            * suppl groups correspond to the numerical values configured

        8. Configure and start T_SUPPL_GROUP_NO_UID_GID without any credentials info

        **Expected Result:** The retrieved:

            uid/gid are exactly the same than the one provided to the exm process

            suppl groups are exactly the same than the one provided to the exm process

