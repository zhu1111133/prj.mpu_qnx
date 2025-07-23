########################################
ECU Reset Request Special Event Handler
########################################

.. sw_comp:: ECUResetSpecialEventHandler
    :id: SC_STM_SEH_RR
    :status: draft
   
    .. warning:: this SwComponent is not yet integrated in the StateMachine approach. The integration is planned for releases newer as r24-04.

        This component handles all events within StateManager and interacts with other StateManager components (OSM, FGM and the interface Plugin) and the external interfaces.
        STM shall receive reset requests and STM shall carry out the project specific actions for the specific reset type.
        * resetType : [kSoftReset; kHardReset; kKeyOffOnReset; kCustomReset]

    **RESET REQUEST**      
        Application sends different Reset Request types to STM and STM sends the reset request to OSM via Special Evenhandler(SEH) interface.
        OSM will change state to DIAGNOSTICRESET only when OSM is in RUN state. 
        If state change success then OSM notifies the Application that the Reset Request type request accepted, otherwise OSM will send reset request not accepted to applciation via SEH interface.
        
        !!! currently kCustomReset type not supported !!!

    **EXECUTE**
        Application sends Execute request after Reset Request accepted.
        If reset request type was kSoftReset then STM will set all FGs to `Off` during the Execute request.
        If reset request type was kHardReset then STM will set MachineFG to `Restart` during the Execute request.
        If reset request type was kKeyOffOnReset then STM will set MachineFG to `Restart` during the Execute request.
        The STM will change OSM state from `DIAGNOSTICRESET` to `RUN` state once Execute request succeeds.

       


.. des_dec:: ECUResetSpecialEventHandler Interactions
    :id: DD_STM_SEH_RR
    :status: draft
    :relates_to:  SC_STM_SEH_RR

    .. warning:: this DD is not yet integrated in the StateMachine approach. The integration is planned for releases newer as r24-04.

    This is how :need:`SC_STM_SEH_RR`, :need:`SC_STM_FGM` and ara::exm::StateClient interact.

     Waiting for 10000 milliseconds for the response of a ECUReset request sent to STM. If no response from STM then sending kRequestFailed response to Application.


        Here is a static view:

        .. uml::

            package STM{
            component EH
            component SEH_RR
            component OSM
            component FGM            
            }
            package EXM{           
            component ExecutionManager
            component [librb-stateclient]
            interface StateClient
            }

            EH - SEH_RR : handleEvent
            SEH_RR - FGM
            SEH_RR -- OSM : requestOSMState
            FGM -( StateClient : setState
            StateClient - [librb-stateclient]
            [librb-stateclient] - ExecutionManager

 
    Here are the dynamic views:


    .. uml:: ../../../DesignDecisions/ecureset/01_RequestReset.puml

    .. uml:: ../../../DesignDecisions/ecureset/02_ExecuteReset.puml