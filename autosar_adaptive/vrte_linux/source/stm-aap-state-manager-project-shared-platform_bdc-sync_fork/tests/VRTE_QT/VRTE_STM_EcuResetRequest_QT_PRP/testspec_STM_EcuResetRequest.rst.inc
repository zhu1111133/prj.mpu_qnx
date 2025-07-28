.. test_spec:: reset_request_and_execute_soft
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_SOFT
   :status: accepted
   :tests: SWS_SM_00101, 
           SWS_SM_91013, 
           SWS_SM_91014, 
           SWS_SM_EXT_00051,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST,
           PUB_ARA_STM_REQUESTRESET,
           PUB_ARA_STM_EXECUTERESET,
           PUB_ARA_STM_ENABLERAPIDSHUTDOWN


   

   =========
   Test case
   =========
   
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **ECU RESET REQUEST AND EXECUTE**                                                                                                                    |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application, ECU reset                                                                                                           |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends Reset Request type Soft to STM. Application sends Execute request after Reset Request accepted                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests RESET REQUEST type **Soft**                                                                                              |
   | #. The STM receives the RESET REQUEST type **Soft** request.                                                                                         |
   | #. The STM sends the reset request to OSM via Special Evenhandler(SEH) interface.                                                                    |
   | #. The STM accept reset request and responds its new OSM state as **DIAGNOSTICRESET**.                                                               |
   | #. The STM notifies the Application that the RESET REQUEST **Soft** request accepted.                                                                |
   | #. The Application requests **Execute** after RESET REQUEST accepted.                                                                                |
   | #. The STM receives the **Execute** request for setting all FGs to **Off**.                                                                          |
   | #. The STM sets the all function groups state to **Off** successfully                                                                                |
   | #. The STM notifies the Application that the all FGs State **Off** request succeeds.                                                                 |
   | #. The STM will change OSM state from **DIAGNOSTICRESET** to **RUN** state once Execute request succeeds.                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   

.. test_spec:: reset_request_and_execute_hard
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_HARD
   :status: accepted
   :tests: SWS_SM_00101, 
           SWS_SM_91013, 
           SWS_SM_91014, 
           SWS_SM_EXT_00051,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST
   

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **ECU RESET REQUEST AND EXECUTE**                                                                                                                    |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application, ECU reset                                                                                                           |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends Reset Request type Hard to STM. Application sends Execute request after Reset Request accepted                       |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests RESET REQUEST type **Hard**                                                                                              |
   | #. The STM receives the RESET REQUEST type **Hard** request.                                                                                         |
   | #. The STM sends the reset request to OSM via Special Evenhandler(SEH) interface.                                                                    |
   | #. The STM accept reset request and responds its new OSM state as **DIAGNOSTICRESET**.                                                               |
   | #. The STM notifies the Application that the RESET REQUEST **Hard** request accepted.                                                                |
   | #. The Application requests **Execute** after RESET REQUEST accepted.                                                                                |
   | #. The STM receives the **Execute** request for setting MachineFG to **Restart**.                                                                    |
   | #. The STM sets the MachineFG state to **Restart** successfully                                                                                      |
   | #. The STM notifies the Application that the MachineFG State **RestartOS** request succeeds.                                                         |
   | #. The STM will change OSM state from **DIAGNOSTICRESET** to **RUN** state once Execute request succeeds.                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reset_request_and_execute_keyoffon
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_KEYOFF_ON
   :status: accepted
   :tests: SWS_SM_00101, 
           SWS_SM_91013, 
           SWS_SM_91014, 
           SWS_SM_EXT_00051,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST
   

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **ECU RESET REQUEST AND EXECUTE**                                                                                                                    |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application, ECU reset                                                                                                           |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends Reset Request type KeyOffOn to STM. Application sends Execute request after Reset Request accepted                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests RESET REQUEST type **KeyOffOn**                                                                                          |
   | #. The STM receives the RESET REQUEST type **KeyOffOn** request.                                                                                     |
   | #. The STM sends the reset request to OSM via Special Evenhandler(SEH) interface.                                                                    |
   | #. The STM accept reset request and responds its new OSM state as **DIAGNOSTICRESET**.                                                               |
   | #. The STM notifies the Application that the RESET REQUEST **KeyOffOn** request accepted.                                                            |
   | #. The Application requests **Execute** after RESET REQUEST accepted.                                                                                |
   | #. The STM receives the **Execute** request for setting MachineFG to **Restart**.                                                                    |
   | #. The STM sets the MachineFG state to **Restart** successfully                                                                                      |
   | #. The STM notifies the Application that the MachineFG State **Restart** request succeeds.                                                           |
   | #. The STM will change OSM state from **DIAGNOSTICRESET** to **RUN** state once Execute request succeeds.                                            |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+


.. test_spec:: reset_request_and_execute_custom
   :id: TS_BINARY_ECU_RESETREQUEST_EXECUTE_CUSTOM
   :status: accepted
   :tests: SWS_SM_00101, 
           SWS_SM_91013, 
           SWS_SM_91014, 
           SWS_SM_EXT_00051,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_ECURESET_REQUEST
   

   =========
   Test case
   =========

   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **ECU RESET REQUEST AND EXECUTE**                                                                                                                    |
   +======================================================================================================================================================+
   | **ACTOR:** Adaptive Application, ECU reset                                                                                                           |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **USE CASE:** Application sends Reset Request type Custom to STM. Application sends Execute request after Reset Request accepted                     |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **BASIC FLOW:**                                                                                                                                      |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. The Application requests RESET REQUEST type **Custom**                                                                                            |
   | #. The STM receives the RESET REQUEST type **Custom** request.                                                                                       |
   | #. The STM will not support Custom Reset Type.                                                                                                       |
   | #. The STM notifies the Application that the RESET REQUEST **Custom** request Not Supported.                                                         |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **PRE CONDITION:**                                                                                                                                   |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+
   | #. OSM state is **RUN**.                                                                                                                             |
   +------------------------------------------------------------------------------------------------------------------------------------------------------+

   ============
   Test Design
   ============

      Validate that a Reset Request type Soft call triggers an action at STM. STM will change state to DIAGNOSTICRESET and
      STM will respond with Reset Request ACCEPTED 

      Validate that a Execute Reset call triggers an action at STM when the reset request is accepted
      by STM.

      Used Methods to determine the test content:

      - Requirement based Test

   ==========
   Test setup
   ==========

      **Test case name : STM_EcuResetRequest_QT_PRP**

      .. literalinclude:: /tests/Readme.md

   ==============
   Test execution
   ==============

      **STM_EcuResetRequest_QT_PRP.py :**

        .. literalinclude:: /tests/VRTE_QT/VRTE_STM_EcuResetRequest_QT_PRP/STM_EcuResetRequest_QT_PRP.py