#######################
ErrorDomain Binary Test
#######################

.. test_spec:: VRTE_BT.TestErrorDomain_BT.test_errordomain
    :id: TS_BINARY_TESTERRORDOMAIN
    :status: accepted
    :tags: BT
    :tests: SWS_CORE_00110, SB_CORE-TYPES-LIB

    **Test Scope**

     | A TestErrorDomain subclass to ErrorDomain is created to provide example for
     | ara-core clients on "How to create ErrorDomain for an Adatptive platform Application".

    **Test Design**

     | Used the custom TestErrorDomain class and perform basic operations on it.

    **Expected Result**

     | All test-cases must pass successfully, without any errors reported.
     | The regular expression assertions against the control test set of regex patterns mentioned
     | in the test_errordomain.py file must succeed, after being captured on console.

    Test cases
    ==========

    **Test case: TestErrorDomain Usage**

    Verifies:
        - [:need:`SWS_CORE_00110`] Logging of Explicit Operation Abortion

    example::testing::TestErrorDomain derives from ara::core::ErrorDomain, which constitutes the errors
    that can possibly occur in Test Adaptive Application.


    ========= ===================================================================== ============================================================
    Test Step         Description                                                   Expected Result
    ========= ===================================================================== ============================================================
        1     PyTest framework is used to implement tests.                           All test-cases must pass successfully, without any errors
              Run command "pytest -rP"                                               reported
    ========= ===================================================================== ============================================================
