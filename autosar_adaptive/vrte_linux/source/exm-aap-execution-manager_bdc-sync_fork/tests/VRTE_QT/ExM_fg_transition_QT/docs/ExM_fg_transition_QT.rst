ExM_fg_transition_QT
=================================================

.. test_spec:: ExM_fg_transition_QT
   :id: TS_QT_EXM_FG_TRANSITION
   :status: accepted
   :tests: SWS_EM_01066, SWS_EM_01060, SWS_EM_01067

    The test verifies that the function group state transitions and the resulting start/stop of processes is being handled correctly by the Execution Manager
    
    **Test Case Design**

    The test relies on an ExMConfig.so configuration which provides a number of Processes with configurations of function groups and the mapping of applications with specific function group states.

    There are 2 sets of Apps :

        * FG MachineState :

            * AppA

                Configured for MachineState::Startup

            * AppB

                Configured for MachineState::Running

        * FG CruiseControl:

            * AppC

                Configured for CruiseControl::HighWay

            * AppD

                Configured for CruiseControl::City

    Scenarios under test:

        As and when the processes report running/terminating, correspondingly named files are created/removed and checked for correctness of the functionality ,i.e. the state transition.

            * State transition from MachineState::Off to MachineState::Startup

                    * AppA_started.txt is created when AppA reports RUNNING
                    * No files exist except for AppA_started.txt

            * State transition from MachineState::Startup to MachineState::Running

                    * AppA_started.txt is removed and AppA_terminated.txt is created when AppA reports TERMINATING
                    * AppB_started.txt is created when AppB reports RUNNING

            * State transition from MachineState::Running to MachineState::Startup

                    * AppB_started.txt is removed and AppB_terminated.txt is created when AppB reports TERMINATING
                    * AppA_terminated.txt is removed and AppA_started.txt is created when AppA reports RUNNING

            * State transition from MachineState::Startup to MachineState::Shutdown

                    * AppA_started.txt is removed and AppA_terminated.txt is created when AppA reports TERMINATING
                    * AppB_terminated.txt exists

            * State transition from CruiseControl::Off to CruiseControl::HighWay

                    * AppC_started.txt is created when AppC reports RUNNING

            * State transition from CruiseControl::HighWay to CruiseControl::City

                    * AppC_started.txt is removed and AppC_terminated.txt is created when AppC reports TERMINATING
                    * AppD_started.txt is created when AppD reports RUNNING

            * State transition from CruiseControl::City to CruiseControl::HighWay

                    * AppD_started.txt is removed and AppD_terminated.txt is created when AppD reports TERMINATING
                    * AppC_terminated.txt is removed and AppC_started.txt is created when AppC reports RUNNING

            * State transition from CruiseControl::HighWay to CruiseControl::Off

                    * AppC_started.txt is removed and AppC_terminated.txt is created when AppC reports TERMINATING
                    * AppD_terminated.txt exists


   **Test Steps**

        

        1. Configure the applications as per the test case design

        **Expected Result:**

            All the applications are configured successfully without errors.

        2. Trigger a state transition for the function group FG1(MachineState) from State:Off to State:STartup

        **Expected Result:**

            TEST_PASSED, if:

            AppA is started

            => App_A_started.txt exists

            => no other file (created/terminated) exists

            else TEST_FAILED

        3. Trigger a state transition for the function group FG1 (MachineState) from State:Startup to State: Running

        **Expected Result:**

            TEST_PASSED, if:

            AppA is terminated and AppB is started

            => App_A_terminated.txt exists & App_A_started.txt doesnt exist

            => App_B_started.txt exists & App_B_terminated.txt doesnt exist

            else TEST_FAILED

        4. Trigger a state transition for the function groups FG1(MachineState) back to State:Startup

        **Expected Result:**

            TEST_PASSED, if:

            AppB is terminated and AppA is started

            => App_B_terminated.txt exists & App_B_started.txt doesnt exist

            => App_A_started.txt exists & App_A_terminated.txt doesnt exist

            else TEST_FAILED

        5. Trigger a state transition for the function group FG1(MachineState) from State:Startup to State:Shutdown

        **Expected Result:**

            TEST_PASSED if:

            Apps A and B are in Shutdown state

            => App_B_terminated.txt exists & App_B_started.txt doesnt exist

            => App_A_terminated.txt exists & App_A_started.txt doesnt exist

            else TEST_FAILED

        6. Triger a state transition for the function group FG2(CruiseControl) from State:Off to State:Highway

        **Expected Result:**

            TEST_PASSED, if:

            AppC is started

            => App_C_started.txt exists and App_C_terminated.txt doesnt exist

            else TEST_FAILED

        7. Trigger a state transition for the function group FG2 (CruiseControl) from State:Highway to State:City

        **Expected Result:**

            TEST_PASSED, if:

            AppC is terminated and AppD is started

            => App_C_terminated.txt exists and App_C_started.txt doesnt exist

            => App_D_started.txt exists and App_D_terminated.txt doesnt exist

            else TEST_FAILED

        8. Trigger a state transition for the function group FG2(CruiseControl) back from State:City to State: Highway

        **Expected Result:**

            TEST_PASSED, if:

            AppD is terminated and AppC is started

            => App_D_terminated.txt exists and App_D_started.txt doesnt exist

            => App_C_started.txt exists and App_C_terminated.txt doesnt exist

            else TEST_FAILED

        9. Trigger a state transition to FG2(CruiseControl) from State:Highway to State:Off

        **Expected Result:**

            TEST_PASSED, if:

            Apps C and D are in Off state

            => App_C_terminated.txt exists and App_C_started.txt doesnt exist

            => App_D_terminated.txt exists and App_D_started.txt doesnt exist

            else TEST_FAILED

