BT_E2E_Method
*************

.. doxygengroup:: BT_E2E_Method_tests
    :project: VRTE

.. test_spec:: Method E2E Code Review
    :id: TS_E2E_Method_Code_Review
    :status: accepted
    :tests: SWS_CM_10462, SWS_CM_90479, SWS_CM_10466, SWS_CM_10468, SWS_CM_90480, 
            SWS_CM_90461, SWS_CM_90462, SWS_CM_10470, SWS_CM_90468, SWS_CM_90469, 
            SWS_CM_90471, SWS_CM_90473, SWS_CM_90478, SWS_CM_90475, SWS_CM_90483

        * SWS_CM_10462 is implemented in MethodCallerBindingSerialized::operator().
        * SWS_CM_90479 is implemented in MethodCallerBindingSerialized::operator().
        * SWS_CM_90480 is implemented in MethodExecuterBindingSerialized::On_MethodCall().
        * SWS_CM_90461 is implemented in Checker::check().
        * SWS_CM_90462 is implemented in MethodExecuterBindingSerialized::On_MethodCall().
        * SWS_CM_10470 is implemented in generated Skeleton::E2EErrorHandler().
        * SWS_CM_90468 is implemented in MethodExecuterBindingSerialized::On_MethodCall().
        * SWS_CM_90469 is implemented in MethodExecuterBindingSerialized::On_MethodCall().
        * SWS_CM_90471 is implemented in MethodCallerBindingSerialized::On_Callback() and its caller.
        * SWS_CM_90473 is implemented in MethodCallerBindingSerialized::On_Callback().
        * SWS_CM_90478 is implemented in Checker::check().
        * SWS_CM_90475 is implemented in MethodCallerBindingSerialized::On_Callback().
        * SWS_CM_90483 is implemented in ProxyMethod::GetE2EStateMachineState() and MethodCallerBindingSerialized::GetE2EStateMachineState


Test Results
-------------

.. test-file:: BT_E2E_Method FS1_1 Results
    :file: _test_reports/_bt_reports/IT_E2E_Method_[IT_E2E_Method_app3_FS1_1_main_test_exe]_report.xml
    :id: BT_E2E_Method_FS1_1_RESULTS
    :auto_suites:
    :auto_cases:

.. test-file:: BT_E2E_Method FS1_2 Results
    :file: _test_reports/_bt_reports/IT_E2E_Method_[IT_E2E_Method_app3_FS1_2_main_test_exe]_report.xml
    :id: BT_E2E_Method_FS1_2_RESULTS
    :auto_suites:
    :auto_cases:

.. test-file:: BT_E2E_Method FS2_1 Results
    :file: _test_reports/_bt_reports/IT_E2E_Method_[IT_E2E_Method_app3_FS2_1_main_test_exe]_report.xml
    :id: BT_E2E_Method_FS2_1_RESULTS
    :auto_suites:
    :auto_cases:

.. test-file:: BT_E2E_Method FS2_2 Results
    :file: _test_reports/_bt_reports/IT_E2E_Method_[IT_E2E_Method_app3_FS2_2_main_test_exe]_report.xml
    :id: BT_E2E_Method_FS2_2_RESULTS
    :auto_suites:
    :auto_cases: