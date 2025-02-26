BT_ChangeConfig
***************

.. doxygengroup:: BT_ChangeConfig_tests
    :project: VRTE

.. test_spec:: BT_ChangeConfig
    :id: TS_Change_Config_Code_Review
    :status: accepted
    :tests: SWS_CM_10386

    Test Design
    -----------

    Code review to ensure that COM code generators (FTL files) are free of any network configuration access.

    Review Steps
    ----------
    
    1. Check that no ftl helper function is using STUDIO functions to access network configuration.
        - https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_wiki/wikis/VRTE-AdaptiveTooling.wiki/5740/Variables-used-in-com-api-generator
    
    2. Ensure that all code generators (FTL files) are not containing any parameters that belong to ServiceInstanceToMachineMapping (SomeipServiceInstanceToMachineMapping, DdsServiceInstanceToMachineMapping & UserDefinedServiceInstanceToMachineMapping).
        1- search for .getattributename ex: ".getSomeipServiceInstanceToMachineMapping"
        2- search for .attributename ex: ".SomeipServiceInstanceToMachineMapping"



Test Results
-------------

.. test-file:: BT_ChangeConfig_FS1 Results
     :file: _test_reports/_bt_reports/BT_ChangeConfig_[BT_ChangeConfig_fs1_main_test_exe]_report.xml
     :id: BT_ChangeConfig_FS1_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: BT_ChangeConfig_Scapy_FS2 Results
     :file: _test_reports/_bt_reports/BT_ChangeConfig_FS2_scapy_report.xml
     :id: BT_ChangeConfig_FS2_scapy_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: BT_ChangeConfig_FS2 Results
     :file: _test_reports/_bt_reports/BT_ChangeConfig_[BT_ChangeConfig_fs2_main_test_exe]_report.xml
     :id: BT_ChangeConfig_FS2_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: BT_ChangeConfig_Scapy_FS1 Results
     :file: _test_reports/_bt_reports/BT_ChangeConfig_FS1_scapy_report.xml
     :id: BT_ChangeConfig_Scapy_FS1_RESULTS
     :auto_suites:
     :auto_cases:

.. test-file:: BT_ChangeConfig.xml
     :file: data/BT_ChangeConfig.xml
     :id: NETWORK_CHANGE_CONFIG_CODE_REVIEW
     :auto_suites:
     :auto_cases:
