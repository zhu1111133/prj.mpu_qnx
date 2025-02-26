#################################################
InterfacePlugin TriggerOut  OSM Status
#################################################

.. sw_comp:: Interface_TriggerOut_OSMStatus
    :id: SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER
    :status: accepted
    :relates_to: SC_STM_OSM

    This component instantiates an interface towards Adaptive Application. It forwards 
    internal state of OSM to applications which subscribe to this interface.

    **Detailed Design**: :cpp:class:`bosch::vrte::stm::Interface_TriggerOutOSMStatus`

.. des_dec:: Interface_OSM_Status Interactions
    :id: DD_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER
    :status: accepted
    :relates_to: SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER

    This is how :need:`SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER` and :need:`SC_STM_OSM` interact.


        .. uml::

                       
            
            package STM{
            component OSM
            component EH
            component Interface_TriggerOut_OSMStatus
            }
            component [ara::com]
            component [Application]     


            OSM . EH : acceptEvent 
            EH . Interface_TriggerOut_OSMStatus : handleEvent
            Interface_TriggerOut_OSMStatus . [ara::com] : OSM_State
            [ara::com] . [Application] : OSM_State     

            legend
                currently implemented OSM_State values
                |kOsmInit |
                |kOsmRunEntered|
                |kOsmRunReached|
                |kOsmPrepareShutdownEntered|
                |kOsmPrepareShutdownReached|
                |kOsmUpdateEntered|
                |kOsmUpdateReached|
                |kOsmShutdownEntered|
                |kOsmShutdownReached|
                |kOsmPointOfNoReturnReached|
                |kOsmShutdownReachedTrue|
                |kOsmDiagnosticEntered|
                |kOsmDiagnosticReached|
                |kOsmCalibrateEntered|
                |kOsmCalibrateReached|
            end legend

     more detailed views can be found here:

        .. uml:: ../../SequenceDiagrams/internal/10_21_01_Influence_Internal_States_OSM_detailed.puml

        .. uml:: ../../SequenceDiagrams/external/07_21_01_TriggerOut_OsmState.puml            