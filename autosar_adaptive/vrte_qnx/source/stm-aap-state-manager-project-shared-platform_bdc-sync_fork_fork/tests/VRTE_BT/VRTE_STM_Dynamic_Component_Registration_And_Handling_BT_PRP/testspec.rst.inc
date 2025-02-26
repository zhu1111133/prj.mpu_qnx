.. test_spec:: new_component_is_registered_during_runtime
   :id: TS_BINARY_COMPONENT_REGISTATION
   :status: accepted
   :tests: SWS_SM_EXT_00016, 
           SWS_SM_EXT_00017,
           SWS_SM_EXT_00022,
           SWS_SM_EXT_00024,
           SB_LIB_STM_PROJECT_PLUGIN_CM_EXAMPLECOMPONENT,
           SB_LIB_STM_PROJECT_PLUGIN_CM_LOOKUPDEFAULT,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_REQUEST,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_COMPSTATE_STATUS   
           
   

   =========
   Test case
   =========

   +---------------------------------------------------------------------------------------------------------------+
   | **TEST 001 DYNAMIC REGISTRATION AND DE-REGISTRATION OF COMPONENT**                                            |
   +===============================================================================================================+
   | **ACTOR:** Example Mock App                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                               |
   +---------------------------------------------------------------------------------------------------------------+
   | #. Start the Example Mock App (simulating a component).                                                       |
   | #. Check that the component registered.                                                                       |
   | #. Kill the Example Mock App                                                                                  |
   | #. Check that the component unregistered.                                                                     |
   +---------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                            |
   +---------------------------------------------------------------------------------------------------------------+
   | #. OSM state is in RUN state.                                                                                 |
   | #. StartupFinished Reached.                                                                                   |
   +---------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_Dynamic_Component_Registration_And_Handling**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

        .. literalinclude:: /tests/VRTE_BT/VRTE_STM_Dynamic_Component_Registration_And_Handling_BT_PRP/STM_Dynamic_Component_Registration_And_Handling_BT_PRP.py
