###################################################################################
Additional Specification of State Management - AUTOSAR_SWS_Statemanagement_Extended
###################################################################################


Component Manager
=================


..
   :dng_id: 209625
.. sw_req:: [SWS_SM_EXT_00016]
   :id: SWS_SM_EXT_00016
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
      				PUB_ARA_DIA_MONITOR_INIT_MONITOR,
				      SC_STM_CM,      				
		      		SC_STM_EH,
				      SC_STM_PLUGINMANAGER
				   
   [SWS_SM_EXT_00016]
   State Management shall provide means to Components to register / un-register for receiving Component State.
   
   (`RS_SM_00002`)
   
   .. verify:: Verify that a component can register with StM.
      :id: VC_SWS_SM_EXT_00016
      
      Verify that a component can register with StM.
   

..
   :dng_id: 209624
.. sw_req:: [SWS_SM_EXT_00017]
   :id: SWS_SM_EXT_00017
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
                  SC_STM_SEH_RR,
                  PUB_ARA_STM_REQUESTRESET,
                  PUB_ARA_STM_EXECUTERESET,
				      SC_STM_CM,      				
		      		SC_STM_EH,
				      SC_STM_PLUGINMANAGER
   
   [SWS_SM_EXT_00017]
   State Management shall provide functionality to enable Component to implement means to execute specific reset types by using Component State.
   
   (RS_SM_00100,RS_SM_00002)
   
   .. verify:: Verify that Component states are changed when EcuReset is executed.
      :id: VC_SWS_SM_EXT_00017
      
      Verify that Component states are changed when EcuReset is executed.
   
..
   :dng_id: 209623
.. sw_req:: [SWS_SM_EXT_00018]
   :id: SWS_SM_EXT_00018
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:	SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
		      		PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
      				PUB_ARA_DIA_MONITOR_INIT_MONITOR,
		      		PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION,
				      SC_STM_CM,      				
		      		SC_STM_EH,
                  SC_STM_ECUCFG
   
   [SWS_SM_EXT_00018]
   State Management shall force to enter a Component State when the configured retry count and timeout values are exceeded.
   
   (RS_SM_00002)
   
   .. verify:: Verify that a blocked response from a test application leads to a forced state change request..
      :id: VC_SWS_SM_EXT_00018
      
      Verify that a blocked response from a test application leads to a forced state change request..
   

..
   :dng_id: 209622
.. sw_req:: [SWS_SM_EXT_00019]
   :id: SWS_SM_EXT_00019
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
		      		PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
      				PUB_ARA_DIA_MONITOR_INIT_MONITOR,
		      		PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION,
				      SC_STM_CM,      				
		      		SC_STM_EH
   
   [SWS_SM_EXT_00019]
   State Management shall enable Process to change their internal behavior without the need of being reloaded.
   
   (RS_SM_00002)
   
   .. verify:: Verify that a component state change is done without a process restart.
      :id: VC_SWS_SM_0010
      
      Verify that a component state change is done without a process restart.
   

..
   :dng_id: 209604
.. sw_req:: [SWS_SM_EXT_00020]
   :id: SWS_SM_EXT_00020
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_STM_CM,      				
		      		SC_STM_EH,
                  SC_STM_OSM
   
   [SWS_SM_EXT_00020]
   State Management shall calculate Component State from current Operational State and other project specific requirements and send the state to the registered Component.
   
   (RS_SM_00002)
   
   .. verify:: Verify that a registered component is informed about a new component state.
      :id: VC_SWS_SM_0011
      
      Verify that a registered component is informed about a new component state.
   

..
   :dng_id: 192511
.. sw_req:: ComponentState changes are supervised by a timer
   :id: SWS_SM_EXT_00021
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
		      		PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
      				PUB_ARA_DIA_MONITOR_INIT_MONITOR,
		      		PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION,
				      SC_STM_CM,      				
		      		SC_STM_EH
   
   ComponentState changes are supervised by a timer
   
   .. verify:: Verify that a supervised action is performed after timer with a given timeout value has elapsed.
      :id: VC_SWS_SM_EXT_00021
      
      Verify that a supervised action is performed after timer with a given timeout value has elapsed.
   

..
   :dng_id: 192509
.. sw_req:: Statemanagement shall allow dynamic Component registration and shall handle the added components
   :id: SWS_SM_EXT_00022
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_STM_CM,      				
		      		SC_STM_EH,
				      SC_STM_PLUGINMANAGER

   Statemanagement shall allow dynamic Component registration and shall handle the added components
   
   .. verify:: Verify that a new component is registered at Statemanagement during runtime using the implemented registration mechanism.
      :id: VC_SWS_SM_EXT_00022
      
      Verify that a new component is registered at Statemanagement during runtime using the implemented registration mechanism.
   

..
   :dng_id: 192510
.. sw_req:: Any Component can be added to the system and State Management will handle it
   :id: SWS_SM_EXT_00023
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
   :reject_reason:    Any Component can be added to the system and State Management will handle it. However STM cannot not be responsible for the implementation on application side. 
   
   Any Component can be added to the system and State Management will handle it. However STM cannot not be responsible for the implementation on application side. 
   Therefore this requirement is rejected. 
   Nevertheless some hints for verification are given below assuming the application side is properly implemented.

   .. verify:: add additional application to existing FG + matching component plugin and verify that Component State is changed
      :id: VC_SWS_SM_EXT_00023
      
      add additional application to existing FG + matching component plugin and verify that Component State is changed
   

..
   :dng_id: 181193
.. sw_req:: State Management can have a list of Component that are mandatory. If a mandatory Client is not present an error is raised.
   :id: SWS_SM_EXT_00024
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_INTERNAL_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGERIN_INTERNAL_STATE_REQUEST,
		      		PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
      				PUB_ARA_DIA_MONITOR_INIT_MONITOR,
		      		PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION,
				      SC_STM_CM,      				
		      		SC_STM_EH,
				      SC_STM_PLUGINMANAGER,
                  SC_STM_ECUCFG
   
   State Management can have a list of Components that are mandatory. If a mandatory Client is not present an error is raised.
   
   .. verify:: Verify that configured processes in ECUCfg prevents MachineFG(RUN) when there are not deployed and an error is raised
      :id: VC_SWS_SM_EXT_00024
      
      Verify that configured processes in ECUCfg prevents MachineFG(RUN) when there are not deployed and an error is raised
   

..
   :dng_id: 181194
.. sw_req:: At Component registration, Components can pass on a StateChangeTimeout
   :id: SWS_SM_EXT_00025
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_STM_CM,      				
		      		SC_STM_EH
   
   At Component registration, Components can pass on a StateChangeTimeout
   
   .. verify:: verify that a changed timeout value will be considered after reload of component plugin in its registration process
      :id: VC_SWS_SM_EXT_00025
      
      verify that a changed timeout value will be considered after reload of component plugin in its registration process
   

..
   :dng_id: 181199
.. sw_req:: Component can be started independent of each other
   :id: SWS_SM_EXT_00026
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by:
   :reject_reason: In AUTOSAR Adaptive intentionally a component can't be started by Statemanagement. Statemanagement can only request states at the component.
   
   Component can be started independent of each other,
   In AUTOSAR Adaptive intentionally a component can't be started by Statemanagement. Statemanagement can only request states at the component. Therefore this requirement is rejected.
   
   .. verify:: Design inspection
      :id: VC_SWS_SM_EXT_00026
      
      Design inspection
   

..
   :dng_id: 181201
.. sw_req:: Components can be re-started independent of each other
   :id: SWS_SM_EXT_00027
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: In AUTOSAR Adaptive intentionally a component can't be re-started by Statemanagement. Statemanagement can only request states at the component.
   
   Components can be re-started independent of each other
   In AUTOSAR Adaptive intentionally a component can't be re-started by Statemanagement. Statemanagement can only request states at the component. Therefore this requirement is rejected.
   
   .. verify:: Design inspection
      :id: VC_SWS_SM_EXT_00027
      
      Design inspection
      verify that a component can be restarted without affecting other components
   

..
   :dng_id: 181202
.. sw_req:: Components can be stopped independent of each other
   :id: SWS_SM_EXT_00028
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: In AUTOSAR Adaptive intentionally a component can't be stopped by Statemanagement. Statemanagement can only request states at the component.
		      		
   Components can be stopped independent of each other
   In AUTOSAR Adaptive intentionally a component can't be stopped by Statemanagement. Statemanagement can only request states at the component. Therefore this requirement is rejected.
      
   .. verify:: Verify that a component is stopped without affecting other components
      :id: VC_SWS_SM_EXT_00028
      
      Design inspection
      Verify that a component can be stopped without affecting other components
   

..
   :dng_id: 181203
.. sw_req:: Components can define their own additional Client states
   :id: SWS_SM_EXT_00029
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: duplicates SWS_SM_EXT_00030. Therefore this requirement is rejected.
		      		
   Components can define their own additional Client states
   duplicates SWS_SM_EXT_00030. Therefore this requirement is rejected.
   
   .. verify:: verify that a component defines exclusive own states and theses states will be handled exclusively.
      :id: VC_SWS_SM_EXT_00029
      
      verify that a component defines exclusive own states and theses states will be handled exclusively.
   


..
   :dng_id: 181192
.. sw_req:: Allow Component specific states
   :id: SWS_SM_EXT_00030
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_STM_CM,      				
		      		SC_STM_EH

   Allow Component specific states which are different to component states of a neighbouring component. 
   
   .. verify:: Verify that two components have to different sets of "Component States" via Design Inspection that unique states are available in config.
      :id: VC_SWS_SM_EXT_00030
      
      Verify that two components have to different sets of "Component States" via Design Inspection that unique states are available in config=statemachine logic).
      


..
   :dng_id: 222129
.. sw_req:: Allow Component specific state logic" - for the possibility to have component specific state machines.
   :id: SWS_SM_EXT_00031
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_REQUEST,
				      SC_PLUGIN_INTERFACE_COMPONENT_STATE_REQUEST,
      				PUB_ARA_STM_TRIGGEROUT_COMPONENT_STATE_STATUS,
		      		SC_PLUGIN_INTERFACE_COMPONENT_STATE_STATUS,
				      SC_STM_CM,      				
		      		SC_STM_EH,
                  SC_STM_LOGGING
   
   
   Allow Component specific state logic" - for the possibility to have component specific state machines.
   
   .. verify:: verify by code inspection that the use of component specific state machines is possible
      :id: VC_SWS_SM_EXT_00031
      
      verify by design inspection of the statemachine logic that the use of component specific state machines is possible
   



Start-up Controller
===================

..
   :dng_id: 181219
.. sw_req:: All times are saved during start-up
   :id: SWS_SM_EXT_00032
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
	      			

   All times are saved during start-up
   
   .. verify:: verify that startup times for subcomponents are measured and saved persistenty.
      :id: VC_SWS_SM_EXT_00032
      
      verify that startup times for subcomponents are measured and saved persistenty.
   

..
   :dng_id: 181220
.. sw_req:: If a process should be started or not can depend on an EOL Configuration item
   :id: SWS_SM_EXT_00033
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: If a process should be started or not can depend on an EOL Configuration item. STM is not responsible for configuration of processes
   
   If a process should be started or not can depend on an EOL Configuration item. STM is not responsible for configuration of processes -therefore rejected.
   

..
   :dng_id: 181221
.. sw_req:: Start-up order can be configured by configuration
   :id: SWS_SM_EXT_00034
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
	      			
   
   Start-up order can be configured by configuration
   
   .. verify:: verify that configured startup order is considered during startup
      :id: VC_SWS_SM_EXT_00034
      
      verify that configured startup order is considered during startup
   

..
   :dng_id: 181222
.. sw_req:: Start-up order can be defined per start
   :id: SWS_SM_EXT_00035
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
	      			
   
   Start-up order can be defined per start
   
   .. verify:: verify that a activated configured startup order is considered during startup and another activated startup order is considered during next startup
      :id: VC_SWS_SM_EXT_00035
      
      verify that a activated configured startup order is considered during startup and another activated startup order is considered during next startup
   

..
   :dng_id: 181223
.. sw_req:: Start-up order can depend on the HW configuration (e.g. number of µC Cores)
   :id: SWS_SM_EXT_00036
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: duplicate of SWS_SM_EXT_00034
	      			

   Start-up order can depend on the HW configuration (e.g. number of µC Cores)
   
   .. verify:: verify that startup order is considered during startup for a specific hardware configuration
      :id: VC_SWS_SM_EXT_00036
      
      verify that startup order is considered during startup for a specific hardware configuration
      As Statemanagement can't know about hardwareconfiguration it has to be projected to a configuration item. 
      Therefore this requirement is a duplicate of SWS_SM_EXT_00034 and so it is rejected.
   

..
   :dng_id: 181224
.. sw_req:: Start-up times can be traced out
   :id: SWS_SM_EXT_00037
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
		      		

   Start-up times can be traced out
   
   .. verify:: check that startup times are traced out
      :id: VC_SWS_SM_EXT_00037
      
      check that startup times are traced out
   

..
   :dng_id: 181425
.. sw_req:: Start-up order of components / domains should consider dependencies between them
   :id: SWS_SM_EXT_00038
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
	      			

				
   Start-up order of components / domains should consider dependencies between them
   
   .. verify:: Check that the state of a depending FG changes when dependent FG state is changed.
      :id: VC_SWS_SM_EXT_00038
      
      Check that the state of a depending FG changes when dependent FG state is changed.
   

Operational State Manager
=========================

..
   :dng_id: 192514
.. sw_req:: OperationalStateManager evaluates all WakeupEvents
   :id: SWS_SM_EXT_00039
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   	      		

   OperationalStateManager shall evaluate all Events related to global OperationalState.
   
   .. verify:: Check if the OperationalState changes if a event is received.
      :id: VC_SWS_SM_EXT_00039
      
      Check if the OperationalState changes if a event is received.
   

..
   :dng_id: 181226
.. sw_req:: OperationalStateManager shall determine the global system state
   :id: SWS_SM_EXT_00040
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_EH,
   			      SC_STM_OSM
   
   OperationalStateManager shall determine the global system state |

   
   .. verify:: Check trace that the SystemState has been entered.
      :id: VC_SWS_SM_EXT_00040
      
      Check trace that the SystemState has been entered e.g. based on the MachineFG State reported by ExM.
   

..
   :dng_id: 181227
.. sw_req:: OperationalStateManager informs ComponentManager about new SystemState
   :id: SWS_SM_EXT_00041
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_EH,
                  SC_STM_CM,
				      SC_STM_OSM

   OperationalStateManager informs ComponentManager about new SystemState
   
   .. verify:: design inspection
      :id: VC_SWS_SM_EXT_00041
      
      check on trace level that a SystemState change is reflected at Component Manager.
   

..
   :dng_id: 181229
.. sw_req:: OperationalStateManager provides all states via a message interface
   :id: SWS_SM_EXT_00042
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_OSM_STATE_NOTIFIER,
			      	PUB_ARA_STM_TRIGGEROUT_OSM_STATE_NOTIFIER,
      				SC_STM_ECUCFG,		      		
				      SC_STM_EH,
				      SC_STM_OSM
		
				
   OperationalStateManager provides all states via a message interface
   
   .. verify:: verify that all states are available via ara:com interface for registered components
      :id: VC_SWS_SM_EXT_00042
      
      verify that all states are available via ara:com OSM-State-interface for registered components
   

..
   :dng_id: 181230
.. sw_req:: OperationalStateManager supervises timeouts for SystemStateChanges
   :id: SWS_SM_EXT_00043
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,			      	
      				SC_STM_EH,
		      		SC_STM_FGM,
				      SC_STM_OSM
				
				
   OperationalStateManager supervises timeouts for SystemStateChanges
   
   .. verify:: verify that a timeout for SystemState Changes is configured and specified action is performed when timer expired
      :id: VC_SWS_SM_EXT_00043
      
      verify that a timeout for SystemState Changes is configured and specified action is performed when timer expired

.. sw_req:: Set operational state depending on diagnostic session
   :id: SWS_SM_EXT_00051
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_DIAGNOSTIC_CONVERSATION,
			      	PUB_ARA_DIA_CONVERSATION_ACTIVITY_STATUS,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
				      SC_STM_OSM
				
				
   It shall be reflected in the operational state that a diagnostic session is ongoing

   .. verify:: VC_SWS_SM_EXT_00051
      :id: VC_SWS_SM_EXT_00051
      
      Check that StateManagement changes its operational state when the status of a diagnostic session changes
   

Error Management
================

..
   :dng_id: 181259
.. sw_req:: Statemanagement shall trigger error reactions when it gets aware of errors by its own or reported by other entities
   :id: SWS_SM_EXT_00044
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: duplicate of SWS_SM_EXT_00052 and SWS_SM_EXT_00056
	      			

   Statemanagement shall trigger error reactions when it gets aware about errors by its own or reported by other entities.
   This requirement is covered by more detailed requirements SWS_SM_EXT_00052 and SWS_SM_EXT_00056. Therefore this requirement is rejected.
   
   .. verify:: verify that an injected or real erroneous behavior is detected and leads to a predefined error reaction
      :id: VC_SWS_SM_EXT_00044
      
      verify that an injected or real erroneous behavior is detected and leads to a predefined error reaction
   

..
   :dng_id: 181260
.. sw_req:: Statemanagement supports different levels of configurable error reactions triggerable from its own or other components
   :id: SWS_SM_EXT_00045
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 

   Statemanagement supports different levels of configurable error reactions triggerable from its own or other components
   
   .. verify:: verify that erroneous behavior on different hierarchy levels is detected and leads to a predefined reaction /reporting.
      :id: VC_SWS_SM_EXT_00045
      
      verify that erroneous behavior on different hierarchy levels is detected and leads to a predefined reaction /reporting.
   

..
   :dng_id: 181407
.. sw_req:: Statemanagement shall trigger a error-reaction / error-reporting when observing that startup and/or shutdown timings do not match the requirements
   :id: SWS_SM_EXT_00046
   :status: in clarification
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
	      			
				
   Statemanagement shall trigger a error-reaction / error-reporting when observing that startup and/or shutdown timings do not match the requirements
   
   .. verify:: verify that expired timer for startup/ shutdown leads to an error reaction/reporting
      :id: VC_SWS_SM_EXT_00046
      
      verify that expired timer for startup/ shutdown leads to an error reaction/reporting

.. sw_req:: Statemanagement shall use DiagnosticMonitor interface to inform DiagnosticManagement about failures in setting FunctionGroup or Component states
   :id: SWS_SM_EXT_00054
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_DIAGNOSTIC_MONITOR,
			      	PUB_ARA_DIA_MONITOR_INIT_MONITOR,
      				PUB_ARA_DIA_MONITOR_REPORT_MONITOR_ACTION,
		      		SC_STM_ECUCFG,
				      SC_STM_EH,
		      		SC_STM_FGM
				
				
   Statemanagement shall inform DiagnosticManagement when issues with setting of FunctionGroup or Component state happens
   
   .. verify:: VC_SWS_SM_EXT_00054
      :id: VC_SWS_SM_EXT_00054
      
      verify that the DiagnosticManagement is informed when a failure in setting FunctionGroup or Component state occurrs   

Security
========

..
   :dng_id: 181271
.. sw_req:: Statemanagement shall be implemented according to the security concept
   :id: SWS_SM_EXT_00047
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: The defined development process covers this requirement already
   
   Statemanagement shall be implemented according to the security concept.
   The defined development process covers this requirement already, so its not a special STM requirement and will be rejected.
   

Safety
======

..
   :dng_id: 181274
.. sw_req:: Statemanagement shall be implemented according to the safety concept
   :id: SWS_SM_EXT_00048
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: The defined development process covers this requirement already
   
   Statemanagement shall be implemented according to the safety concept
   The defined development process covers this requirement already, so its not a special STM requirement and will be rejected.

.. sw_req:: Statemanagement shall trigger an error-reaction when PlatformHealthManagement reports error
   :id: SWS_SM_EXT_00052
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_RECOVERY_ACTION,
			      	PUB_ARA_STM_RECOVERYHANDLER,
      				SC_STM_ECUCFG,		      		
				      SC_STM_EH,
				      SC_STM_FGM
				
				
   Statemanagement shall trigger an error-reaction when PlatformHealthManagement reports error via RecoveryAction::RecoveryHandler
   
   .. verify:: VC_SWS_SM_EXT_00052
      :id: VC_SWS_SM_EXT_00052
      
      verify that the configured error reaction will take place


.. sw_req:: Statemanagement shall trigger a error-reaction when ExecutionManagement reports error
   :id: SWS_SM_EXT_00056
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,
		      		SC_STM_EH,
				      SC_STM_FGM
				
				
   Statemanagement shall trigger a error-reaction when ExecutionManagement reports error via StateClient callback or GetExecutionState
   
   .. verify:: VC_SWS_SM_EXT_00056
      :id: VC_SWS_SM_EXT_00056
      
      verify that the configured error reaction will take place

.. sw_req:: Statemanagement shall report checkpoints according to configured alive supervision
   :id: SWS_SM_EXT_00053
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
      SC_PLUGIN_INTERFACE_PHMREPORTER,
      PUB_ARA_PHM_REPORT_CHECKPOINT,
      SC_STM_ECUCFG,      
      SC_STM_EH,
      SC_STM_SUPERVISION_HANDLER

   Statemanagement send checkpoints to PlatformHealthManagement cyclicly thus PlatformHealthManagement knows StateManagement is alive
   
   .. verify:: VC_SWS_SM_EXT_00053
      :id: VC_SWS_SM_EXT_00053
      
      verify that StateManagement sends an alive trigger signal cyclically to the supervising entity      

.. sw_req:: Statemanagement shall report checkpoints according to configured deadline supervision
   :id: SWS_SM_EXT_00055
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_PHMREPORTER,
			      	PUB_ARA_PHM_REPORT_CHECKPOINT,
      				SC_STM_ECUCFG,		      		
				      SC_STM_EH
				
				
   Statemanagement send checkpoints to PlatformHealthManagement when Statemanagement starts and after kRunning is reported, thus PlatformHealthManagement knows StateManagement is behaving correctly
   
   .. verify:: VC_SWS_SM_EXT_00055
      :id: VC_SWS_SM_EXT_00055
      
      verify that Statemanagement sends Deadline Supervision checkpoint trigger signals according to the defined Deadline supervision to the supervising entity 



UpdateRequest
=============

.. sw_req:: UpdateRequest:StartUpdate shall trigger an OSM State Update
   :id: SWS_SM_EXT_00001
   :status: verified 
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_REQUESTUPDATE,                  
		      		SC_STM_EH,
				      SC_STM_FGM,
   			      SC_STM_OSM

   RequestUpdateSession shall be rejected when OSM is already in state Update.

   .. verify:: VC_SWS_SM_EXT_00001
      :id: VC_SWS_SM_EXT_00001
      
      Trigger a StartUpdate and check OSM state.

.. sw_req:: When the StartUpdate Session is called, the UpdateSession flag has to be set to On using persistency.
   :id: SWS_SM_EXT_00002
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_REQUESTUPDATE,                  
		      		SC_STM_EH,
                  PUB_ARA_STM_PERSISTENCYHANDLER,
				      SC_STM_FGM,
   			      SC_STM_OSM,
                  SC_STM_PH

   When the RequestUpdateSession is called, the UpdateSession flag has to be set to "Active" using persistency.

   .. verify:: VC_SWS_SM_EXT_00002
      :id: VC_SWS_SM_EXT_00002
      
      Trigger a StartUpdate and check persisted UpdateSession flag set to "Active"

.. sw_req:: RequestUpdateSession shall be rejected when OSM is already in state Update
   :id: SWS_SM_EXT_00003
   :status: verified
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_REQUESTUPDATE,                  
		      		SC_STM_EH,
				      SC_STM_FGM,
   			      SC_STM_OSM,
                  SC_STM_PH

   RequestUpdateSession shall be rejected when OSM is already in state Update

   .. verify:: VC_SWS_SM_EXT_00003
      :id: VC_SWS_SM_EXT_00003
      
      Trigger a StartUpdate when OSM is already in Update state and check that the request is rejected

.. sw_req:: PrepareUpdate FunctionGroup list shall be persisted
   :id: SWS_SM_EXT_00004
   :status: rejected
   :safety_level:
   :securityrelevant:
   :satisfied_by: 
   :reject_reason: there is no need to persist any FGlist in a PrepareUpdate session step because they are only set to Off and no further processing of any of the contained FG will happen.

   .. verify:: VC_SWS_SM_EXT_00004
      :id: VC_SWS_SM_EXT_00004
      
      not tested because its rejected

.. sw_req:: As long as one FunctionGroup could no be set to the Off state, the PrepareUpdate shall be stopped and return an error to the UCM
   :id: SWS_SM_EXT_00005
   :status: rejected 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: As a Process can be terminated always(at least by being killed) the switch to FunctionGroup state off(no Process running) will always be successful.

   As long as one FunctionGroup could no be set to the Off state, the PrepareUpdate shall be stopped and return an error to the UCM.
   As a Process can be terminated always(at least by being killed) the switch to FunctionGroup state off(no Process running) will always be successful.
   Therefore this requirement is rejected.

   .. verify:: VC_SWS_SM_EXT_00005
      :id: VC_SWS_SM_EXT_00005
      
      Check that the result of PrepareUpdate with invalid FunctionGroups is kFailed

.. sw_req:: The MachineFG FunctionGroup shall not be considered for PrepareUpdate in the update session
   :id: SWS_SM_EXT_00006
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_PREPAREUPDATE,                  
		      		SC_STM_EH,
				      SC_STM_FGM,
   			      SC_STM_OSM

   The MachineFG FunctionGroup shall not be considered for PrepareUpdate in the update session

   .. verify:: VC_SWS_SM_EXT_00006
      :id: VC_SWS_SM_EXT_00006
      
      Check result of PrepareUpdate with PrepareUpdate MachineFG

.. sw_req:: VerifyUpdate FunctionGroup list shall be persisted
   :id: SWS_SM_EXT_00007
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_PREPAREROLLBACK,
                  SC_STM_ECUCFG,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
   			      SC_STM_OSM

   The list of FunctionGroups sent as argument to VerifyUpdate shall be stored using persistency in order to recover the information after a reboot/shutdown

   .. verify:: VC_SWS_SM_EXT_00007
      :id: VC_SWS_SM_EXT_00007
      
      Check FunctionGroup list after reboot

.. sw_req:: As long as one FunctionGroup could no be set to the Verify state, the VerifyUpdate shall be stopped and return an error to the UCM
   :id: SWS_SM_EXT_00008
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_VERIFYUPDATE,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
   			      SC_STM_OSM

   As long as one FunctionGroup could no be set to the Verify state, the VerifyUpdate shall be stopped and return an error to the UCM

   .. verify:: VC_SWS_SM_EXT_00008
      :id: VC_SWS_SM_EXT_00008
      
      Check VerifyUpdate with non-registered FunctionGroup

.. sw_req:: The MachineFG FunctionGroup shall not be considered for VerifyUpdate in the update session
   :id: SWS_SM_EXT_00009
   :status: verified
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_VERIFYUPDATE,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
   			      SC_STM_OSM

   The MachineFG FunctionGroup shall not be considered for VerifyUpdate in the update session

   .. verify:: VC_SWS_SM_EXT_00009
      :id: VC_SWS_SM_EXT_00009
      
      Check VerifyUpdate with MachineFG FunctionGroup


.. sw_req:: As long as one FunctionGroup could not be set to the Off state, the PrepareRollback shall be stopped and return an error to the UCM.
   :id: SWS_SM_EXT_00010
   :status: rejected 
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: As a Process can be terminated always(at least by being killed) the switch to FunctionGroup state off(no Process running) will always be successful.	      			
				
				
   As long as one FunctionGroup could no be set to the Off state, the PrepareRollback shall be stopped and return an error to the UCM.

   As a Process can be terminated always(at least by being killed) the switch to FunctionGroup state off(no Process running) will always be successful.
   Therefore this requirement is rejected

   .. verify:: VC_SWS_SM_EXT_00010
      :id: VC_SWS_SM_EXT_00010
      
      Check PrepareRollback with non-registered FunctionGroup


.. sw_req:: The MachineFG FunctionGroup shall not be considered for PrepareRollback in the update session.
   :id: SWS_SM_EXT_00011
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_PREPAREROLLBACK,      				
		      		SC_STM_EH,
				      SC_STM_FGM,
      				SC_STM_OSM
				
				
   The MachineFG FunctionGroup shall not be considered for PrepareRollback in the update session.

   .. verify:: VC_SWS_SM_EXT_00011
      :id: VC_SWS_SM_EXT_00011
      
      Check PrepareRollback with MachineFG FunctionGroup   

.. sw_req:: When the ResetMachine is called, the MachineFG FunctionGroup shall be set to Restart. Once the Restart state is reached, the StateManager shall request the transition to Restart_OS.
   :id: SWS_SM_EXT_00012
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_RESETMACHINE,      				
		      		SC_STM_EH,
				      SC_STM_PLUGINMANAGER,
      				SC_STM_FGM,
		      		SC_STM_OSM
				
				
   When the ResetMachine is called, the MachineFG FunctionGroup shall be set to Restart. Once the Restart state is reached, the StateManager shall request the transition to Restart_OS.

   .. verify:: VC_SWS_SM_EXT_00012
      :id: VC_SWS_SM_EXT_00012
      
      verify that a MachineFG-> Restart has been triggered after UpdateRequest:MachineReset has been called from UCM/Mockapp

.. sw_req:: When the StopUpdateSession is called, all FunctionGroups stored from the VerifyUpdate calls shall be set to the Default state.
   :id: SWS_SM_EXT_00013
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_STOPUPDATE,
      				SC_STM_ECUCFG,		      		
				      SC_STM_EH,
      				SC_STM_PLUGINMANAGER,
		      		SC_STM_FGM
				
				
   When the StopUpdateSession is called, all FunctionGroups stored from the VerifyUpdate calls shall be set to the Default state (AfterUpdate).

   .. verify:: VC_SWS_SM_EXT_00013
      :id: VC_SWS_SM_EXT_00013
      
      Check FunctionGroups state after StopUpdateSession is requested to AfterUpdate which is configurable FG specific but usually On.

.. sw_req:: When the StopUpdateSession is called, all FunctionGroups stored from the VerifyUpdate shall be removed from the internal storage and persistent storage.
   :id: SWS_SM_EXT_00014
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_STOPUPDATE,
      				PUB_ARA_STM_PERSISTENCYHANDLER,		                        		
				      SC_STM_EH,
      				SC_STM_PLUGINMANAGER,
		      		SC_STM_FGM
				
				
				
   When the StopUpdateSession is called, all FunctionGroups stored from the VerifyUpdate and PrepareUpdate shall be removed from the internal storage and persistent storage.

   .. verify:: VC_SWS_SM_EXT_00014
      :id: VC_SWS_SM_EXT_00014
      
      Check persisted FunctionGroup lists for VerifyUpdate that they are cleaned up after StopUpdateSession.

.. sw_req:: StopUpdateSession shall trigger an OSM State "Run".
   :id: SWS_SM_EXT_00015
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_STOPUPDATE,      				
		      		SC_STM_EH,
				      SC_STM_OSM
								
				
   When the StopUpdateSession is called, the OSM has to be set back to the Run state.

   .. verify:: VC_SWS_SM_EXT_00015
      :id: VC_SWS_SM_EXT_00015
      
      Check that OSM state is going to Run after StopUpdateSession

.. sw_req:: Update session duration shall be supervised by a timeout check
   :id: SWS_SM_EXT_00073
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: SC_PLUGIN_INTERFACE_UPDATE_REQUEST,
			      	PUB_ARA_STM_STOPUPDATE,      				
		      		SC_STM_EH,
				      SC_STM_OSM
								
				
   When update session is running longer than a configurable timeout value StateManagement shall end the update session(leave OSM update state)

   .. verify:: VC_SWS_SM_EXT_00073
      :id: VC_SWS_SM_EXT_00073
      
      Check that update session ends (OSM no longer in update state) when timeout has expired

Network Management Component
============================

.. sw_req:: NetworkHandle to InstanceID mapping
   :id: SWS_SM_EXT_00049
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_STM_ECUCFG,
			      	SC_STM_NM
			
				   
   - The mappings from NetworkHandle to InstanceID are collected in their respective NmInstantiation elements.
   - This configuration is not part of the AUTOSAR specifications and therefore shall be added via ADMIN-DATA under the NmInstantiation elements.

   Example:

   .. code-block:: xml

      <NM-INSTANTIATION>
         <SHORT-NAME>NmInstantiation_PN1</SHORT-NAME>
         <ADMIN-DATA>
            <SDGS>
               <SDG GID="NM-Config">
                  <SDG GID="SERVICE-INSTANCE-ID-TO-NM-NETWORK-HANDLE-MAPPING">
                        <SD GID="InstanceID">60000</SD>
                        <SDX-REF DEST="NM-NETWORK-HANDLE">/RB/VRTE/Machines/FlexibleSafety/NM_Instantiation_PN1/NetworkHandle_PN1</SDX-REF>
                  </SDG>
               </SDG>
            </SDGS>
         </ADMIN-DATA>
         <NETWORK-HANDLES>
            <NM-NETWORK-HANDLE>
            <SHORT-NAME>NetworkHandle_PN1</SHORT-NAME>
            <PARTIAL-NETWORK-REFS>
               <PARTIAL-NETWORK-REF DEST="PNC-MAPPING-IDENT">{path to partcial network}/PN1</PARTIAL-NETWORK-REF>
            </PARTIAL-NETWORK-REFS>
            </NM-NETWORK-HANDLE>
         </NETWORK-HANDLES>
      </NM-INSTANTIATION>
   
   ..
   
   .. verify:: VC_SWS_SM_EXT_00049
      :id: VC_SWS_SM_EXT_00049
      
      The parsed configuration shall matched with the ARXML modelled configuration.


ExecutionManagement
============================

.. sw_req:: Use ExecutionClient ReportExecutionState method to report kRunning
   :id: SWS_SM_EXT_00050
   :status: verified 
   :safety_level: QM 
   :securityrelevant: False
   :satisfied_by: PUB_ARA_STM_REPORTEXECUTIONSTATE,
			      	SC_STM_FGM
				
				
   When initialization of StateManagement is done it shall report kRunning to ExecutionManagement

   .. verify:: VC_SWS_SM_EXT_00050
      :id: VC_SWS_SM_EXT_00050
      
      Check that StateManagement reports kRunning to ExecutionManagement when initialisation is finished

Protection Domain Management
============================


..
   :dng_id: 217365
.. sw_req:: Statemanagement on Protection Domain Level shall be implemented in a similar (but not code identical) way as in Housekeeping Domain in order to use the same mechanisms for Startup, Shutdown, Prevention, dependencies
   :id: SWS_SM_EXT_00060
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Statemanagement on Protection Domain Level shall be implemented in a similar (but not code identical)way as in Housekeeping Domain in order to use the same mechanisms for Startup, Shutdown, Prevention, dependencies
   
   .. verify:: VC_SWS_SM_EXT_00060
      :id: VC_SWS_SM_EXT_00060
      
      Design Inspection
   


..
   :dng_id: 217363
.. sw_req:: Protection Domains shall be considered as Components(in terms of State-Management) from Housekeeping perspective
   :id: SWS_SM_EXT_00061
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Protection Domains shall be considered as Components(in terms of State-Management) from Housekeeping perspective
   
   .. verify:: VC_SWS_SM_EXT_00061
      :id: VC_SWS_SM_EXT_00061
      
      verify that domain handling is managed via component manager.
      Check that a component state change is reflected in the Protection domain status.



..
   :dng_id: 129779
.. sw_req:: Abstract the specific single domain handling by providing a generic component interface to the State-Management.
   :id: SWS_SM_EXT_00062
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Abstract the specific single domain handling by providing a generic component interface to the State-Management.
   
   .. verify:: VC_SWS_SM_EXT_00062
      :id: VC_SWS_SM_EXT_00062
      
      design inspection
   


..
   :dng_id: 129780
.. sw_req:: Control the start-up of a single domain
   :id: SWS_SM_EXT_00063
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Control the start-up of a single domain
   
   .. verify:: VC_SWS_SM_EXT_00063
      :id: VC_SWS_SM_EXT_00063
      
      verify on trace level that startup of a protection domain is triggered and controlled by Statemangement.
      Design inspection
   


..
   :dng_id: 129781
.. sw_req:: Control the shutdown of a single domain
   :id: SWS_SM_EXT_00064
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   Control the shutdown of a single domain
   
   .. verify:: VC_SWS_SM_EXT_00064
      :id: VC_SWS_SM_EXT_00064
      
      Verify that a Shutdown Request from either HK Domain or Flexdomain internally is performed
   


..
   :dng_id: 129782
.. sw_req:: Handle component mode changes and control the single domain accordingly
   :id: SWS_SM_EXT_00065
   :status: rejected
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: 
   :reject_reason: already covered by SWS_SM_EXT_00062
   
   Handle component mode changes and control the single domain accordingly
   


..
   :dng_id: 221996
.. sw_req:: As separation-technology for freedom from interference the PDM shall execute the protection domains on a Hypervisor.
   :id: SWS_SM_EXT_00066
   :status: accepted
   :safety_level: QM
   :securityrelevant: True
   
   As separation-technology for freedom from interference the PDM shall execute the protection domains on a Hypervisor.
   
   .. verify:: VC_SWS_SM_EXT_00066
      :id: VC_SWS_SM_EXT_00066
      
      Code inspection
   


..
   :dng_id: 221997
.. sw_req:: To instantiate the protection domains on a Hypervisor and control their lifecycle the PDM shall use a generic VMM (virtual machine manager) interface.
   :id: SWS_SM_EXT_00067
   :status: in clarification
   :safety_level: QM
   :securityrelevant: True

   To instantiate the protection domains on a Hypervisor and control their lifecycle the PDM shall use a generic VMM (virtual machine manager) interface.
   
   .. verify:: VC_SWS_SM_EXT_00067
      :id: VC_SWS_SM_EXT_00067
      
      Code inspection
   


..
   :dng_id: 221998
.. sw_req:: Each by the PDM started protection domain shall be able to communicate with the PDM via a generic IDC interface to be able to perform a controlled start, shutdown and restart of the protection domain.
   :id: SWS_SM_EXT_00068
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   Each by the PDM started protection domain shall be able to communicate with the PDM via a generic IDC interface to be able to perform a controlled start, shutdown and restart of the protection domain.
   
   .. verify:: VC_SWS_SM_EXT_00068
      :id: VC_SWS_SM_EXT_00068
      
      Check if interface related traces for each domain is received.




..
   :dng_id: 221999
.. sw_req:: The PDM shall offer an IDC interface via which a protection domain can request for a restart.
   :id: SWS_SM_EXT_00069
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The PDM shall offer an IDC interface via which a protection domain can request for a restart.
   
   .. verify:: VC_SWS_SM_EXT_00069
      :id: VC_SWS_SM_EXT_00069
      
      Generate restart request internally in Protection Domain and check if this domain is restarted.
   


..
   :dng_id: 222000
.. sw_req:: The PDM shall provide a mechanism via which a Protection Domain can request for a shutdown prevention.
   :id: SWS_SM_EXT_00070
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   The PDM shall provide a mechanism via which a Protection Domain can request for a shutdown prevention.
   
    
   
   .. verify:: VC_SWS_SM_EXT_00070
      :id: VC_SWS_SM_EXT_00070
      
      Set ShutdownPrevention in a domain and check that Domain is not shut down.
   


..
   :dng_id: 222001
.. sw_req:: The PDM shall implement the extended component state interface.
   :id: SWS_SM_EXT_00071
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   The PDM shall implement the extended component state interface.
   
   .. verify:: VC_SWS_SM_EXT_00071
      :id: VC_SWS_SM_EXT_00071
      
      Trigger PDM state changes before previous one is acknowledged, check that the new state is entered.
   

..
   :dng_id: 222985
.. sw_req:: All PDM related executables shall report their execution state to an execution management.-
   :id: SWS_SM_EXT_00072
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   
   All PDM related executables shall report their execution state to an execution management.-
   
   .. verify:: VC_SWS_SM_EXT_00072
      :id: VC_SWS_SM_EXT_00072
      
      Check that a PDM related executable (pdmcc, pdmco) reports its execution state to ExM via a ExM trace log.
   
