ExM_process_limits_QT
=================================================

.. test_spec:: ExM_process_limits_QT
   :id: TS_QT_EXM_PROCESS_LIMITS
   :status: accepted
   :tests: SWS_EM_02108, SWS_EM_EXT_181290, SWS_EM_02106, SWS_EM_02107, SWS_EM_02103

   This test shall check that the process limits for an application are set correctly by the Execution Manager.

    **Test Case Design**

    The test shall use multiple Processes for which the supported types of process limits shall be set by the Execution Manager. Each spawned Process shall check for the correctness of its configured process limits.

    Configuration of the process limits shall be tested via the following interfaces:

        * Manifest / ARXML
        * libExMConfig

    The following process limit types shall be considered:

        * CPU limit (only via libExMConfig)
        * Address Space limit
        * Heap memory limit

    The test should contain one Process, for which all the process limit types are configured and tested for correctness.

   **Test Steps**

        1. All the processes are configured as per the Test Case Design.

        **Expected Result:**

            * Configurations are set without any error.
            * Only for libExMConfig

        2. Start Process LimitTypeCPU with a well-defined CPU process limit.

        **Expected Result:**

            * Process LimitTypeCPU reads out its CPU process limit and verifies that the retrieved value is identical to the configured value.

        3. Start Process LimitTypeAdrSpace with a well-defined Address Space process limit.

        **Expected Result:**

            * Process LimitTypeAdrSpace reads out its Address Space process limit and verifies that the retrieved value is identical to the configured value.

        4. Start Process LimitTypeHeap with a well-defined Heap memory process limit.

        **Expected Result:**

            * Process LimitTypeHeap reads out its Heap memory process limit and verifies that the retrieved value is identical to the configured value.

        5. Start Process LimitTypeAll with a well-defined CPU (applicable only libExMconfig) , Address Space and Heap memory process limit.

        **Expected Result:**

            * Process LimitTypeAll reads out its CPU, Address Space and Heap memory process limit and verifies that the retrieved value is identical to the configured value.

