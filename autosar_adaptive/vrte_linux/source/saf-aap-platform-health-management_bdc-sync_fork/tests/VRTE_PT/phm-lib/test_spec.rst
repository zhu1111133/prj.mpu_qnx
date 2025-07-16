############
phm-lib Test
############

.. test_spec:: phm-lib-test_PT
    :id: TS_PACKAGE_PHM-LIB
    :status: accepted
    :tests: BP_PHM-LIB

    **Test Scope**
        The scope of the test is validation of the build package under test, the following elements will be verified:
            - consumable cmake file
            - consumable header files
            - linkable shared library

    **Test Design**
        The test is using the conan test functionality to:
            - Fetch the package under test from conan cache
            - Build the exported package under test (:need:`BP_PHM-LIB`) with a consumer example
                - tests/VRTE_PT/phm-lib/conanfile.py
            - Additional package validation or dynamic test are out of scope

    **Test Steps**
        1. Building interface usage example for interface :need:`PUB_ARA_PHM_SUPERVISEDENTITY`
        2. Building unit test example with GMock for interface :need:`PUB_ARA_PHM_SUPERVISEDENTITY`


    **Expected Result:**
        - Successfull build
