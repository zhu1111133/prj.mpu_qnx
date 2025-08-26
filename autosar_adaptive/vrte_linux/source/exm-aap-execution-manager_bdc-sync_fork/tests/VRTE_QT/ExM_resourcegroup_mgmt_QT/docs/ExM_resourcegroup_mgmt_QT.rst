ExM_resourcegroup_mgmt_QT
=================================================

.. test_spec:: ExM_resourcegroup_mgmt_QT
   :id: TS_QT_EXM_RESOURCEGROUP_MGMT
   :status: accepted
   :tests: SWS_EM_02106, SWS_EM_EXT_192444, SWS_EM_EXT_181280, SWS_EM_EXT_181281, SWS_EM_02103

    This test shall check that the resource group for the processes are set correctly by the Execution Manager based on the configuration

    **Test Case Design**

    The test shall use three applications for which the Execution Manager shall set the resource group

        1. Resource group AppPartition0

            * Create resource group “AppPartition0” using ResourceGroup_GetOrCreate()
            * The resource group Id shall be passed as arguments to the application instance
            * Use the QNX call SchedCtl with SCHED_APS_QUERY_PROCESS flag to fetch resource partition information inside the application.
            * Use the QNX call SchedCtl with SCHED_APS_QUERY_PARTITION using the resource partition Id got from the above step to fetch the resource group name.
            * Compare the respective resource group name passed as parameter to the application against the actual resource partition name of the application

        2. Resource group AppPartition1

            * Create resource group “AppPartition1” using ResourceGroup_GetOrCreate()
            * The resource group Id shall be passed as arguments to the application instance
            * Use the QNX call SchedCtl with SCHED_APS_QUERY_PROCESS flag to fetch the resource group Id of the process inside the application.
            * Use the QNX interface SchedCtl with SCHED_APS_QUERY_PARTITION using the resource group Id got from the above step to fetch the resource group name.
            * Compare the respective resource group name passed as parameter to the application against the actual resource partition name of the application

        3. Execution Manager resource group name should be “System”

        Fetch the execution manager resource partition name , it should be equal to “System”

        4. Default Resource group “System”

        Don’t configure any resource group for the application.

        Resource group name of the application should be same as the Execution Manager i.e “System”

        5. Create MAX_RESOURCE_GROUP using ResourceGroup_GetOrCreate() , creation of MAX_RESOURCE_GROUP +1 should fail.

   **Test Steps**

        1. The application shall use the POSIX command “getpid()” to get the actual pid of the application

        **Expected Result:**

            * PID of the application should not be zero

        2. Fill sched_aps_query_process_parms.pid field with the PID of application got from step 1.

        The application shall use the QNX call “SchedCtl()” with SCHED_APS_QUERY_PROCESS flag to get the sched_aps_query_process_parms structure to fetch resource partition Id for the specified PID

        **Expected Result:**

            * SchedCtl should return EOK

        3. The application shall use the QNX call “SchedCtl()” with SCHED_APS_QUERY_PARTITION flag to fetch the sched_aps_partition_info using the resource partition Id got from the step 2

        **Expected Result:**

            * SchedCtl should return EOK

        4. Fetch the resource group name from the sched_aps_partition_info structure

        **Expected Result:**

            * Match the resource group name with the one passed as parameter to the application as part of configurationCompare Minimum guarantee and Max budget with configuration information

        5. The application shall use the POSIX command “getpid()” to get the actual pid of the application

        **Expected Result:**

            * PID of the application should not be zero

        6. Fill sched_aps_query_process_parms.pid field with the PID of application got from step 1.

        The application shall use the QNX call “SchedCtl()” with SCHED_APS_QUERY_PROCESS flag to get the sched_aps_query_process_parms structure to fetch resource partition information for the specified PID

        **Expected Result:**

            * SchedCtl should return EOK

        7. The application shall use the QNX call “SchedCtl()” with SCHED_APS_QUERY_PARTITION flag to fetch the sched_aps_partition_info using the resource group Id got from the step 2

        **Expected Result:**

            * SchedCtl should return EOK

        8. Fetch the resource group name from the sched_aps_partition_info structure

        **Expected Result:**

            * Match the resource group name with the one passed as parameter to the application as part of configuration
            * Compare Minimum guarantee and Max budget with configuration information

        9. The application shall use the POSIX command “getppid()” to get the actual pid of the execution manager

        **Expected Result:**

        PID of the execution manager should not be zero

        10. Fill sched_aps_query_process_parms.pid field with the PID of application got from step 1.

        The application shall use the QNX call “SchedCtl()” with SCHED_APS_QUERY_PROCESS flag to get the sched_aps_query_process_parms structure to fetch resource group Id for the specified PID

        **Expected Result:**

            * SchedCtl should return EOK

        11. The application shall use the QNX call “SchedCtl()” with SCHED_APS_QUERY_PARTITION flag to fetch the sched_aps_partition_info using the resource group Id got from the step 2

        **Expected Result:**

        SchedCtl should return EOK

        12. Fetch the resource partition name from the sched_aps_partition_info structure

        **Expected Result:**

            * It should match with default resource group “Systen”

        13. The application shall use the POSIX command “getpid()” to get the actual pid of the application

        **Expected Result:**

            * PID of the application should not be zero

        14. Repeat the steps 2 to 4 get the resource group partition information of the application using the PID got from step 5

        **Expected Result:**

            * Match application resoure partition name  of the application with the execution manager partition name  i.e “System”

        15. Create 1 to MAX_RESOURCE_GROUP using ResourceGroup_GetOrCreate() in a loop

        **Expected Result:**

            * It should return valid ResourceGroupId.

        16. Creation of MAX_RESOURCE_GROUP+1 using ResourceGroup_GetOrCreate()

        **Expected Result:**

            * It should fail and return ResourceGroupId::INVALID

