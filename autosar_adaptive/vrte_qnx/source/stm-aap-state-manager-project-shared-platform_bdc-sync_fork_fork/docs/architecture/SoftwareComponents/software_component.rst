######################
StateManagement Daemon
######################

.. sw_comp:: StateManagement Daemon
    :id: SC_STM_DAEMON
    :status: accepted

        This component is the root component of StateManagement which interacts with all common components

        Calls ReportExecutionState of ara::exm::ExecutionClient in exm-executionclient-lib
        once when StateManagement initialization is done
        Parameters: status

        **Detailed Design**

        * follow this :ref:`link<eh_detailed_design-reference-label>`

.. des_dec:: StateManagement Daemon interactions
    :id: DD_STM_DEAMON
    :status: accepted
    :relates_to:  SC_STM_DAEMON
   

    This is how :need:`SC_STM_DAEMON` works internally