#####################
phm-recovery-lib Test
#####################

.. test_spec:: phm-recovery-lib-test_PT
    :id: TS_PACKAGE_PHM-RECOVERY-LIB
    :status: accepted
    :tests: BP_PHM-RECOVERY-LIB

    **Test Scope**
        The scope of the test is validation of the build package under test, the following elements will be verified:
            - consumable cmake file
            - consumable header files
            - linkable shared library

    **Test Design**
        The test is using the conan test functionality to:
            - Fetch the package under test from conan cache
            - Build the exported package under test (:need:`BP_PHM-RECOVERY-LIB`) with a consumer example
                - tests/VRTE_PT/phm-recovery-lib/conanfile.py
            - Additional package validation or dynamic test are out of scope

    **Test Steps**
        1. Building interface usage example for interface :need:`PUB_ARA_PHM_RECOVERYACTION`
        2. Building unit test example with GMock for interface :need:`PUB_ARA_PHM_RECOVERYACTION`


    **Expected Result:**
        - Successfull build
