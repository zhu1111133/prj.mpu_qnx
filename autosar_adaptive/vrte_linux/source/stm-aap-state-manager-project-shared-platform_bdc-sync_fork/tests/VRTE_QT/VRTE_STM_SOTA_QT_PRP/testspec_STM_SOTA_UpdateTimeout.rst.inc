.. test_spec:: verify_that_in_a_non_terminated_update_session_a_osm_state_change_back_from_update_to_run_will_be_performed_according_to_the_configured_timeout_value
   :id: TS_BINARY_DYNAMIC_SOTA_UPDATE_TIMEOUT_001
   :status: accepted
   :tests: SC_STM_OSM, SWS_SM_EXT_00073, SWS_SM_EXT_00043, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **UPDATE SESSION TIMEOUT**                                                                                                                           |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE**  OSM timeout happens after 20s when update session is running. OSM state change back from Update to Run                                 |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends **StartUpdate** request to STM.                                                                                                     |
   | #. The STM receives the **StartUpdate** message.                                                                                                     |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   | #. After 20 seconds, timeout happens                                                                                                                 |
   | #. The OSM state changes from **UPDATE** to **RUN**.                                                                                                 |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. StartupFinished Reached and OSM state is **RUN**                                                                                                  |
   |                                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_UpdateTimeout**

      .. literalinclude:: /tests/Readme.md
      

      User could configure the update timeout value of test case by changing value of **shutdownPreventionTimeout** in the below file

      - For QNX variant:   ``tests/VRTE_QT/config/VRTEonQNX/arxml_class1_qemu_qnx_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml``

      - For Linux variant: ``tests/VRTE_QT/config/VRTEonLinux/arxml_class1_qemu_linux_ar-21-11/MachineManifest/prp_type1_MachineManifest.arxml``

   ==============
   Test execution
   ==============

      **STM_SOTA_UpdateTimeout_QT.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SOTA_QT_PRP/STM_SOTA_UpdateTimeout.py
