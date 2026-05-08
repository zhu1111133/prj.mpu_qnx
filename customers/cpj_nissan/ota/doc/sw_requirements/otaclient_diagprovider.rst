.. _ota_otaclient_diagprovider:

DiagProvider Software Requirements
==================================

The following chapter describes all requirements for `diagprovider`.

.. req-sw:: Functionality of diagprovider - diagnostic service handing
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIAGPROVIDER_01
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: Unit testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   The software shall handle and give positive or negative response once ECU received the diagnostic service which defined by customer reprogramming requirement.

.. req-sw:: Functionality of diagprovider - diagnostic reprogramming sequence
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIAGPROVIDER_02
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: System testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   For the first release, the software shall support the reprogramming sequence defined by the FOTA team and customer. 
   The supported download sequence is as follows:

      1. Enter reprogram session
      2. Request download
      3. Request data transfer
      4. Request transfer exit
      5. Request software install
      6. Request read software install status
      7. Request ECU reset

   Only positive cases are considered in this release.

.. req-sw:: Functionality of diagprovider - startup FOTA status recovery via NissanStateMachine
   :id: REQ_SW_CPJ_NISSAN_OTA_OTACLIENT_DIAGPROVIDER_03
   :da_safety_integrity: QM
   :derives:
   :da_general_comment: No
   :da_safety_relevance: No
   :da_security_relevance: No
   :da_status: Submitted
   :da_verification_criteria: System testing of the component shall be set up for testing the requirement.
   :da_cfr_index: Low

   After power-on, the FOTA status reported by DiagProvider (DID F0A0) shall be determined
   by the NissanStateMachine (NSM), not by DiagProvider's own persistence.

   **Startup Order**

   The system starts components in the following order:

      1. ``ComponentsManager::start()`` starts all components: FunctionManager, DiagProvider, UCMMRequester, etc.
      2. ``DiagProvider::start()`` initialises diagnostic server with default FOTA status ``kIdle``.
         It does NOT read or write its own persistence for FOTA status.
      3. ``ComponentsManager::startNissan()`` creates and starts NissanStateMachine.
      4. ``NissanStateMachine::start()`` reads persisted NSM state and performs power-on state recovery (see below).
      5. ``DiagProvider::syncFromNissanState()`` sends ``GetNissanStateReq`` to NSM.
         NSM responds with current state via ``GetNissanStateRes``.
         ``DiagProvider::diagkNissanGetStateCallback()`` updates ``m_DiagProviderFOTAStatus`` to match NSM.

   **NSM Power-On State Recovery (Customer Requirement)**

   When ``NissanStateMachine::start()`` reads the persisted state, the following recovery rules apply:

   *Case 1: Persisted state = kActivationComplete*

      - Fires ``kBackToIdleRequest`` → transitions to ``kIdle``.
        The ``idleHandler`` performs cleanup and clears DTCs.

   *Case 2: Persisted state = kSwitchInProgress or kRebootInProgress*

      - Fires ``kStartupNewBank`` → transitions to ``kComponentVersionCheckInProgress``.
        The transition table entry ``{kSwitchInProgress, kRebootInProgress} + kStartupNewBank → kComponentVersionCheckInProgress``
        handles both source states uniformly.
        No ``isResetFromDiagTool`` / ``isStartupMgrUpdate`` flags are checked;
        the recovery always proceeds to component version check.
        Note: ``kStartupNewBank`` has no vehicle-condition guard because
        vehicle condition has not been checked yet at boot time.

   *All other persisted states*

      - The state is kept as-is. NSM is the single source of truth.
        DiagProvider will sync to this state via ``syncFromNissanState()``.

   **Implementation References**

      - ``NissanStateMachine::start()`` in ``NissanStateManager/src/nissanstatemanager.cpp``
      - ``DiagProvider::start()`` in ``DiagProvider/src/diagprovider.cpp``
      - ``DiagProvider::syncFromNissanState()`` in ``DiagProvider/src/diagprovider.cpp``
      - ``ComponentsManager::startNissan()`` in ``Executable/src/componentsmanager.cpp``
      - ``DiagProvider::diagkNissanGetStateCallback()`` in ``DiagProvider/src/diagprovider.cpp``

Diagprovider Requirement Details
--------------------------------------------------------
.. toctree::
   :maxdepth: 2

   otaclient_diagprovider_session_control_service.rst
   otaclient_diagprovider_read_data_by_identifier.rst
   otaclient_diagprovider_upload_download_service.rst
   otaclient_diagprovider_routine_control_service.rst

.. note::
   For first release, all diagnostic service only consider the positive case.