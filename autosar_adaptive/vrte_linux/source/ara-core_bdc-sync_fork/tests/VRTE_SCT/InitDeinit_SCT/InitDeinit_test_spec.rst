######################################
Initialize/Deinitialize Component Test
######################################

.. test_spec:: VRTE_SCT.InitDeinit_SCT.test_initdeinit
    :id: TS_CT_INITDEINIT_SCT
    :status: accepted
    :tags: CT
    :tests: SC_ARA_CORE_InitializationFramework

    **Test Design:**

        We create an application with two example function cluster libraries and simulate initialization for different scenarios

    **Test Case 'Good':**

      **Test Steps:**
        1. Invoke ara::core::Initialize

            **Expected Result:**
            The initialization framework is invoked without any error and the function cluster initialization functions are found

        2. lib1 initialization function is invoked

            **Expected Result:**
            The result is DEP_NEEDED

        3. lib2_good initialization function is invoked

            **Expected Result:**
            lib2 initialization is executed and "Done" is returned

        4. lib1 initialization function is invoked again

            **Expected Result:**
            lib1 initialization is executed and "Done" is returned, the initialization returns successfully

        5. Invoke ara::core::Deinitialize

            **Expected Result:**
            The de initialization framework is invoked without any error

        6. lib1 deinitialization function is invoked

            **Expected Result:**
            lib1 deinitialization is executed and no error is returned

        7. lib2 de initialization function is invoked

            **Expected Result:**
            lib2 deinitialization is executed and no error is returned, the deinitialization returns successfully

    **Test Case 'Bad':**

      **Test Steps:**
        1. Invoke ara::core::Initialize

            **Expected Result:**
            The initialization framework is invoked and the function cluster initialization functions are found

        2. lib1 initialization function is invoked

            **Expected Result:**
            The result is DEP_NEEDED

        3. lib2_bad initialization function is invoked

            **Expected Result:**
            lib2 initialization is executed and error is returned

        4. The result of ara::core::Initialize is checked

            **Expected Result:**
            lib1 initialization is executed and same error as was returned by lib2_bad is returned
