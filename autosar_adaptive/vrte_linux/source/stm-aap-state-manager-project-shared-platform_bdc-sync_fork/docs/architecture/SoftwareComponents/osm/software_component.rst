#########################
Operational State Manager
#########################

.. sw_comp:: OperationalStateManager
    :id: SC_STM_OSM
    :status: accepted
    
        This component manages internal overall states of StateManager. FunctionGroupManager and ComponentManager use OSM as information source.

        .. uml::

            interface "\nCIOperationalStateManager" as CIOperationalStateManager
            component OperationalStateManager
            OperationalStateManager - CIOperationalStateManager

        **Detailed Design**

        * follow this :ref:`link<osm_detailed_design-reference-label>`

.. des_dec:: OperationalStateManager interactions
    :id: DD_STM_OSM
    :status: accepted
    :relates_to: SC_STM_OSM

    This is how :need:`SC_STM_OSM` , :need:`SC_STM_EH` and `ara::PER` interact.


            Here is the static view:

    .. uml::

      package STM{
              component OSM
              component EH
              component ECUResetRequestIF
              component UpdateRequestIF
              component TriggerOut_OSMStatusIF
              component DiagnosticConversationIF
              component TriggerIn_InternalStateIF
              component FGM
            }

            FGM ----> EH : acceptEvent[EV_FGM_SET_FG_STATE, \nEV_FGM_SET_FG_STATE_SUCCESS, \nEV_FGM_GET_FG_STATE_SUCCESS, \n EV_EH_RESET_MACHINE_SET_FG_STATE]
            TriggerIn_InternalStateIF ---> EH : acceptEvent[EV_EH_OSM_REQUEST_STATE_RUN,\nEV_EH_OSM_REQUEST_STATE_DIAGNOSTIC, \nEV_EH_OSM_REQUEST_STATE_CALIBRATE]
            ECUResetRequestIF --> EH : acceptEvent[EV_EH_ECURR_REQUEST]
            UpdateRequestIF --> EH : acceptEvent [EV_EH_START_UPDATE, \n EV_EH_STOP_UPDATE]
            DiagnosticConversationIF --> EH : acceptEvent[EV_EH_DIAG_ACTIVITY_ACTIVE, \nEV_EH_DIAG_ACTIVITY_INACTIVE]
            EH <-> OSM : handleEvent\acceptEventCallBack
            EH --> TriggerOut_OSMStatusIF : handleEvent
 
    Here are the dynamic views:

     .. uml:: ../../SequenceDiagrams/internal/10_21_01_Influence_Internal_States_OSM_detailed.puml
     
     .. uml:: ../../SequenceDiagrams/internal/04_02_OSM_Subscribe_Events.puml

.. des_dec:: Default Adaptive Machine shutdown behavior
    :id: DD_OSM_DEFAULT_MACHINEFG_SHUTDOWN
    :status: accepted
    :relates_to: SC_STM_OSM

    The default shutdown (restart) of the Adaptive Machine should consider an Afterrun-Timer, meaning that in a "normal" use case, 
    the MachineFG;Shutdown or MachineFG;Restart request towards EXM shall be delayed as much as the Afterrun-Timer value is set.

    A MachineFG;Restart or MachineFG;Shutdown can be requested by:
    
    - Any application using the TriggerInOut_MachineFG plugin
    - UCM during an update session via the UpdateRequest plugin
    - Diagnostic plugin via an ExecutionReset
    - Received SIGTERM
    - Sent by the OSM plugin

    The afterrun timer could be implemented in OSM or FGM.

    About OSM approach:

    - the OSM already orchestrates a shutdown procedure. 
    - Changing first to Prepare_shutdown state, then requesting all for all function groups the Off state.
    - Finally going to the Shutdown state and requesting the shutdown to FGM.
    - Therefore the Afterrun-timer could be added in the OSM and "delay" the final MachineFG::shutdown based on the Afterrun value.
    - If the OSM and FGM recieve simultaneously the shutdown request, FGM ignores it and waits until OSM sends the final request.


    About FGM approach:

    - At the end, it does not matter who triggers the shutdown/restart to the Machine, the last subcomponent is always FGM.
    - Therefore implementing the Afterrun behavior in the FGM could be also a simple solution.

    Final decision:

    -  Implementation in OSM, since the OSM is the responsible to orquestrate the shutdown/restart properly.

    .. uml:: diagrams/shutdown_request.puml

.. des_dec:: Afterrun-Timer for shutdown or restart of an Adaptive Machine
    :id: DD_FGM_AFTERRUN_TIMER_SHUTDOWN
    :status: accepted
    :relates_to: SC_STM_OSM

    A default timer for the shutdown/restart Afterrun needs to be configured. 
    Until AUTOSAR 22-11 the configuration is not standardized, therefore the value needs to be added as AdminData element.

    The Afterrun-timer value could be set at Machine level, or at MachineFG level, in both cases the afterrun would be considered
    only when the MachineFG::Shutdown or MachineFG::Restart are requested. 
    Defining specific Afterrun-timers per FunctionGroup is out of scope for this implementation.

    The unit for the TimeValue has to remain in seconds, since all other TimeValues defined in the AUTOSAR TPS Manifest are using the same measurement unit.

    Final decision:

    - Adding the Afterrun-Timer configuration at Machine level is chosen. The DSL adjustments are simpler and there is no need to affect the configuration for the FunctionGroups meta-data, just because of the MachineFG special behavior.

    .. code:: xml

        <MACHINE>
            <SHORT-NAME>machine_sample</SHORT-NAME>
            <ADMIN-DATA>
                <SDGS>
                    <SDG GID="Afterrun_Timer">
                        <SD GID="TimeValue">600</SD>
                    </SDG>
                </SDGS>
            </ADMIN-DATA>
        </MACHINE>

    .. 

