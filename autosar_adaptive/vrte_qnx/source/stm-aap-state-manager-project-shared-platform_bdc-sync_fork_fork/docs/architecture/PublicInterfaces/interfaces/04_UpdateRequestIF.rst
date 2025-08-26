#################################
InterfacePlugin UpdateRequest 
#################################


.. sw_comp:: Interface_UpdateRequest
    :id: SC_PLUGIN_INTERFACE_UPDATE_REQUEST
    :status: accepted
   
                
    This component instantiates an interface towards UpdateAndConfigurationManagement (UCM). It forwards 
    requests of UCM to the :need:`SC_STM_SMM`, which processes the needed StateMachineState transitions based
    on the given project configuration.


    **Detailed Design**: :cpp:class:`bosch::vrte::stm::CUpdateRequestSkeletonImpl`


.. des_dec:: Interface_UpdateRequest Interactions
    :id: DD_PLUGIN_INTERFACE_UPDATE_REQUEST_INTERACTION
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    This is how :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST` and UCM interact via ara::com.

    Here is a static view:

        .. uml::

            component [PER]
            component [UCM]
            component [ara::com]
            
            package STM{
            component Interface_UpdateRequest
            component SMM
            }
            
            [UCM] . [ara::com] : [RequestUpdateSession, \nStopUpdateSession,\n PrepareUpdate,\nVerifyUpdate,\nPrepareRollback,\nResetMachine]
            [ara::com] .Interface_UpdateRequest : value
            Interface_UpdateRequest .. [PER] : getValue(UpdateSessionRunning)
            Interface_UpdateRequest . SMM : via EH\n [EV_EH_START_UPDATE,\nEV_EH_STOP_UPDATE,\nEV_EH_PREPARE_UPDATE,\nEV_EH_VERIFY_UPDATE,\nEV_EH_PREPARE_ROLLBACK,\netc.]


    Here are the dynamic views and detailed concept:

    :ref:`UpdateSession via StateMachines<state_machine_update_session>`

    :ref:`UpdateRequest short summary<sota-sequences-reference-label>`


.. des_dec:: Interface_UpdateRequest Timeout_handling
    :id: DD_PLUGIN_INTERFACE_UPDATE_REQUEST_TIMEOUT_HANDLING
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_UPDATE_REQUEST

    In order to avoid a dead-lock during an update session, StateManagement has implement an internal timeout-handling.

    **Option A**
    
    Support two timeout-handling levels.
    - At method call level (timeout for each *UpdateRequest* method)
    - At update session level (guarantee that an update session is not taking more time as the maximum expected)
    - Both timeouts are configurable via ARXML (AdminData) and controlled by the :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST`.

    Advantages:
    - The user can control the update session duration in a more granular manner.
    Disadvantages:
    - Calculating the correct timeout value for the method calls can be error prune.
    - More complexity in the configuration as well as in the implementation.
    
    **Option B**
    
    Support one single timeout for the complete UpdateSession.
    - The timeout shall start at the RequestUpdateSession() call and be stopped at the StopUpdateSession() call.
    - The timeout is configurable via ARXML (AdminData) and controlled by the :need:`SC_PLUGIN_INTERFACE_UPDATE_REQUEST`.
    
    Advantages:
    - Simpler to the user as well as for the implementation.
    - The StateManagement FMEA suggests that handling one single valid timeout is sufficient, simpler and less error prune.
    Disadvantage:
    - The StateManagement cannot stop an update session in a more granular manner, and has to wait until the global timeout elapses.
    - Recognizing that an update session is taking "too long" will take more time, in the meantime the impacted machines may be blocked, as well as any shutdown, restart or diagnostic request.

    **Final decision**
    Option B will be implemented following the KISS approach. Please note that in order that the timer survives an adaptive machine
    reset, its value has to be periodically persisted.

    Please refer to the timeout concept also :ref:`here<update_session_timeouts>`.





