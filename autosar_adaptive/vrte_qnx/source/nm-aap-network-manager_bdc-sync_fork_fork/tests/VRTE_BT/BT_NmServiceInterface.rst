BT_NmServiceInterface
************************

.. test_spec:: BT_NmServiceInterface
    :id: TS_BT_NmServiceInterface_Code_Review
    :status: accepted
    :tests: SWS_ANM_00093, SWS_ANM_91000, SWS_ANM_91001,
            SC_NM_NETWORK_MANAGEMENT,
            PUB_NM_NETWORK_CURRENT_STATE, PUB_NM_NETWORK_REQUESTED_STATE,
            SB_EXE_RB_NM

    | This test is covered by code review. 
    | This is because requirements define a service interface and cannot be directly verified by Binary, Component, or Unit tests.

    - SWS_ANM_00093 is implemented in "config/ar_21_11/nm-aap-network-manager-network_state.hadl".

        - NetworkStateType is defined as uint8.
        - NetworkStateType is defined as "kNoCom" and "kFullCom".
 
    - SWS_ANM_91000 is implemented in "config/ar_21_11/nm-aap-network-manager-network_state.hadl".

        - Define "hasGetter" and "hasNotifier" to true and "hasSetter" to false for the field "NetworkCurrentState".
        - Define "hasGetter", "hasNotifier" and "hasSetter" to true for the field "NetworkRequestedState".

    - SWS_ANM_91001 is implemented in "source/network_management/src/NmMain.cpp".

        - Implemented in "CNmMain::mainLoop()".
        - Generate a Skeleton instance for each instanceId. In other words, a Skeleton instance is generated per handle for State Management.

Test Results
------------

.. test-file:: BT_NmServiceInterface Results
   :file: data/BT_NmServiceInterface_BT_test_result.xml
   :id: BT_NmServiceInterface_RESULTS
   :auto_suites:
   :auto_cases:
