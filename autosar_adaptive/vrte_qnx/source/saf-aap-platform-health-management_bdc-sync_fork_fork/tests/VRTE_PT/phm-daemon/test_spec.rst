############
phm-lib Test
############

.. test_spec:: phm-daemon-test_PT
    :id: TS_PACKAGE_PHM-DAEMON
    :status: accepted
    :tests:

    **Test Scope**
        The scope of the test is validation of the build package under test, the following elements will be verified:
            - consumable cmake file
            - consumable static ARXML files
            - consumable M2M java file

    **Test Design**
        The test is using the conan test functionality to:
            - Fetch the package under test from conan cache
            - Build the exported package under test (phm-daemon) with a consumer example
                - tests/VRTE_PT/phm-daemon/conanfile.py
            - Additional package validation or dynamic test are out of scope

    **Test Steps**
        1. Include static ARXML files from conan package via packaged CMake config file
        2. Execute M2M transformation, by referring to the packaged M2M java via the CMake config file

    **Expected Result:**
        - The M2M transformation executes successfully
