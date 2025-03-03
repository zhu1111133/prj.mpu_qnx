######################
Function Group Manager
######################

.. sw_comp:: FunctionGroupManager
    :id: SC_STM_FGM
    :status: accepted
    :relates_to:  SC_STM_ECUCFG,
                  PUB_ARA_STM_PERSISTENCYHANDLER


        This component manages internal states of FunctionGroups. Interacts with ExecutionManager to process requests of FunctionGroup states.

        .. uml::

            component FunctionGroupManager
            interface StateClient
            FunctionGroupManager . StateClient : setState(FunctionGroup, state)

        **Detailed Design**

        * follow this :ref:`link<fgm_detailed_design-reference-label>`

.. des_dec:: FunctionGroupManager Interactions
    :id: DD_FGM_INTERACTION
    :status: accepted
    :relates_to:  SC_STM_FGM
   

    This is how :need:`SC_STM_FGM` and other StateManager components interact.

    Here is a static view:

    .. uml::

        package EXM {
            component ExecutionManager
            interface StateClient
        }
        package STM {
            component FunctionGroupManager
        }
        FunctionGroupManager . StateClient : setState(FunctionGroup, state)
        StateClient - ExecutionManager
    Here is a dynamic view:

    .. uml::

        box STM
            participant FunctionGroupManager
        end box
        box EXM
            participant StateClient
        end box

        FunctionGroupManager -> StateClient: setState(FunctionGroup, state)
        StateClient --> FunctionGroupManager: OK

    This is how :need:`SC_STM_FGM` interacts with other subcomponents in StateManager.

    Here is a static view:

    .. uml::

        package STM {
            component FunctionGroupManager as FGM
            component EventHandler as EH
            component OperationalStateManager as OSM
            component StartupManager as SM
            interface IEventHandler
        }
        package EXM {
            component ExecutionManager as ExM
            interface StateClient
        }

        EH .up.> IEventHandler : exports
        FGM .down.> IEventHandler : uses
        OSM .down.> IEventHandler : uses
        SM .down.> IEventHandler : uses
        FGM .right. StateClient : setState(FunctionGroup, state)
        StateClient -right- ExM

    Here is a dynamic view:

    .. uml:: fgm.puml

    Another two dynamic views about blocking external FG state change requests (FMEA findings):

    1) when the FG is under update:

    .. uml:: ../../SequenceDiagrams/external/13_FGM_fmea_block_set_FG_state_request_if_FG_is_under_update.puml

    2) when Machine State is unrecoverable

    .. uml:: ../../SequenceDiagrams/external/14_FGM_fmea_block_set_FG_state_request_if_machine_state_is_unrecoverable.puml

    .. verify:: FunctionGroupManager Interactions VC
        :id: VC_DD_FGM_INTERACTION
        :status: accepted

        ``setState`` changes state of a function group.
