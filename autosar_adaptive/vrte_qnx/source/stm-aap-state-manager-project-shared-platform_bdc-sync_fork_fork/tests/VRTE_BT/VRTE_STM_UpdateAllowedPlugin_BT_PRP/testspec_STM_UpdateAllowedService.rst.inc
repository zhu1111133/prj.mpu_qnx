.. test_spec:: validates_that_proxy_app_changes_update_allowed_flag
   :id: TS_BINARY_UPDATEALLOWED_UPDATE_FLAG
   :status: accepted
   :tags: test_req_based
   :tests: SWS_SM_91024,
           SWS_SM_91025,
           SWS_SM_91026,
           SB_LIB_STM_PROJECT_PLUGIN_INTERFACE_UPDATE_ALLOWED,
           PUB_ARA_STM_UPDATEALLOWED


   **Test Design**
      
      This test verifies that when the UPALLOWED proxy app requests for the value of the m_updateAllowed flag to be changed the value is indeed updated
      

   **Test Details**

      - Test setup

      .. literalinclude:: /tests/Readme.md

      .. uml:: diagrams/sequence/ucm_startupdatesession.puml