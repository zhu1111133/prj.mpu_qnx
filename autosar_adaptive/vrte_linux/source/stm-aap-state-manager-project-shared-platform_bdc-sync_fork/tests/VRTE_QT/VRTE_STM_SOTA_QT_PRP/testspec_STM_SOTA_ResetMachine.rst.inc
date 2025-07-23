 .. test_spec:: reset_machine_while_update_is_running
   :id: TS_BINARY_SOTA_RESET_DURING_UPDATE
   :status: accepted
   :tests: SWS_SM_00202, SWS_SM_91017, SB_EXE_RB-STM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST, SWS_SM_EXT_00012


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **RESET MACHINE WHILE UPDATE IS RUNNING**                                                                                                            |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends the **ResetMachine** message.                                                                                                       |
   | #. The STM receives the **ResetMachine** message.                                                                                                    |
   | #. The STM sets all custom functions groups to function group state **Off**.                                                                         |
   | #. The STM sets the function group **MachineFG** to function group state **RestartOS**.                                                              |
   | #. The EXM performs a restart of the OS (caused by setting **MachineFG** to **RestartOS**).                                                          |
   | #. The STM comes up after an OS restart.                                                                                                             |
   | #. The STM sets the function group **MachineFG** to function group state **Startup**.                                                                |
   | #. The STM sets PlatformFG to function group state **On**.                                                                                           |
   | #. The STM marks the startup as finished.                                                                                                            |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. An update session is currently running (OSM state is **UPDATE**).                                                                                 |
   |                                                                                                                                                      |
   |    Means the STM received the **StartUpdateSession** message and has not yet received the **StopUpdateSession** message.                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **POST CONDITION:**                                                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The STM has performed a restart of the OS including a shutdown and restart of all applications and finally set the OSM state to **UPDATE** again. |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


 .. test_spec:: reset_machine_consecutively
   :id: TS_BINARY_SOTA_RESET_MACHINE_CONSECUTIVE
   :status: accepted
   :tests: SWS_SM_00202, SWS_SM_91017, SB_EXE_RB-STM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST, SWS_SM_EXT_00012


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **RESET MACHINE CONSECUTIVELY**                                                                                                                      |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends the **ResetMachine** message.                                                                                                       |
   | #. The STM receives the **ResetMachine** message.                                                                                                    |
   | #. The STM sets all custom functions groups to function group state **Off**.                                                                         |
   | #. The STM sets the function group **MachineFG** to function group state **RestartOS**.                                                              |
   | #. The EXM performs a restart of the OS (caused by setting **MachineFG** to **RestartOS**).                                                          |
   | #. The STM comes up after an OS restart.                                                                                                             |
   | #. The STM sets the function group **MachineFG** to function group state **Startup**.                                                                |
   | #. The STM sets PlatformFG to function group state **On**.                                                                                           |
   | #. The STM marks the startup as finished.                                                                                                            |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. A machine reset has just been successfully performed and the update session is not yet stopped (OSM state is **UPDATE**).                         |
   |                                                                                                                                                      |
   |    Means the STM has received the **StartUpdateSession** message followed by the **ResetMachine** message                                            |
   |    and the STM has not yet received the **StopUpdateSession** message.                                                                               |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **POST CONDITION:**                                                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The STM has performed a restart of the OS including a shutdown and restart of all applications and finally set the OSM state to **UPDATE** again. |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reset_machine_before_update_was_started
   :id: TS_BINARY_SOTA_RESET_MACHINE_BEFORE_UPDATE_STARTED
   :status: accepted
   :tests: SWS_SM_00202, SWS_SM_91017, SB_EXE_RB-STM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST, SWS_SM_EXT_00012


   =========
   Test case
   =========

   +-----------------------------------------------------------------------------------------------------------------+
   | **RESET MACHINE BEFORE UPDATE WAS STARTED**                                                                     |
   +=================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                |
   +-----------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                 |
   +-----------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends the **ResetMachine** message.                                                                  |
   | #. The STM receives the **ResetMachine** message.                                                               |
   | #. The STM replies to the **ResetMachine** message with result = 5.                                             |
   | #. The UCM receives result = 5 for the **ResetMachine** message.                                                |
   +-----------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                              |
   +-----------------------------------------------------------------------------------------------------------------+
   | #. There is no update session running (OSM state is not **UPDATE**) and it was not just stopped.                |
   |                                                                                                                 |
   |    Means the STM has neither received the **StartUpdateSession** message nor the **StopUpdateSession** message. |
   +-----------------------------------------------------------------------------------------------------------------+
   | **POST CONDITION:**                                                                                             |
   +-----------------------------------------------------------------------------------------------------------------+
   | #. The STM rejected the **MachineReset** message with result = 5 and didn't perform a restart of the OS.        |
   +-----------------------------------------------------------------------------------------------------------------+


.. test_spec:: reset_machine_after_update_was_finished
   :id: TS_BINARY_SOTA_RESET_MACHINE_AFTER_UPDATE_FINISHED
   :status: accepted
   :tests: SWS_SM_00202, SWS_SM_91017, SB_EXE_RB-STM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST, SWS_SM_EXT_00012


   =========
   Test case
   =========

   +----------------------------------------------------------------------------------------------------------------------+
   | **RESET MACHINE AFTER UPDATE WAS FINISHED**                                                                          |
   +======================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                     |
   +----------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                      |
   +----------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends the **ResetMachine** message.                                                                       |
   | #. The STM receives the **ResetMachine** message.                                                                    |
   | #. The STM replies to the **ResetMachine** message with result = 5.                                                  |
   | #. The UCM receives result = 5 for the **ResetMachine** message.                                                     |
   +----------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                   |
   +----------------------------------------------------------------------------------------------------------------------+
   | #. An update session has just been finished and stopped (OSM state is not **UPDATE**).                               |
   |                                                                                                                      |
   |    Means the STM has just received the **StartUpdateSession** message followed by the **StopUpdateSession** message. |
   +----------------------------------------------------------------------------------------------------------------------+
   | **POST CONDITION:**                                                                                                  |
   +----------------------------------------------------------------------------------------------------------------------+
   | #. The STM rejected the **MachineReset** message with result = 5 and didn't perform a restart of the OS.             |
   +----------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reset_machine_after_a_prepare_update
   :id: TS_BINARY_SOTA_RESET_MACHINE_AFTER_PREPARE_UPDATE
   :status: accepted
   :tests: SWS_SM_00202, SWS_SM_91017, SB_EXE_RB-STM, SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_REQUEST, SWS_SM_EXT_00012


   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **RESET MACHINE AFTER A PREPARE UPDATE**                                                                                                             |
   +======================================================================================================================================================+
   | **ACTOR:** UCM (Update Configuration Management)                                                                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The UCM sends the **ResetMachine** message.                                                                                                       |
   | #. The STM receives the **ResetMachine** message.                                                                                                    |
   | #. The STM sets all custom functions groups to function group state **Off**.                                                                         |
   | #. The STM sets the function group **MachineFG** to function group state **RestartOS**.                                                              |
   | #. The EXM performs a restart of the OS (caused by setting **MachineFG** to **RestartOS**).                                                          |
   | #. The STM comes up after an OS restart.                                                                                                             |
   | #. The STM sets the function group **MachineFG** to function group state **Startup**.                                                                |
   | #. The STM sets PlatformFG to function group state **On**.                                                                                           |
   | #. The STM marks the startup as finished.                                                                                                            |
   | #. The STM sets the OSM state to **UPDATE**.                                                                                                         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. An update session is currently running (OSM state is **UPDATE**) and a prepare update was already issued.                                         |
   |                                                                                                                                                      |
   |    Means the STM has already received the **StartUpdateSession** and **PrepareUpdate** messages.                                                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **POST CONDITION:**                                                                                                                                  |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The STM has performed a restart of the OS including a shutdown and restart of all applications and finally set the OSM state to **UPDATE** again. |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ==========
   Test setup
   ==========

      **Test case name : STM_SOTA_ResetMachine_QT_PRP**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      .. literalinclude:: /tests/VRTE_QT/VRTE_STM_SOTA_QT_PRP/STM_SOTA_ResetMachine.py
