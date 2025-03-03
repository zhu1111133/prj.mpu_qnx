#####################
Component Tests (SCT)
#####################

.. toctree::
    :maxdepth: 1

    component-test-results.rst


*********************
Daemon
*********************

.. doxygenpage:: DaemonCompTest
    :project: Platform_Health_Management

*********************
Logging
*********************

.. doxygenpage:: LoggingCompTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::componenttests::logging_sct
    :project: Platform_Health_Management
    :content-only:

*********************
Factory
*********************

.. doxygenpage:: FactoryFlatCfgCompTest
    :project: Platform_Health_Management

.. test_spec:: FactoryFlatCfgCompTest_SCT
    :id: TS_COMPONENT_FACTORY_FLATCFG_REVIEW
    :status: accepted
    :tests:
        SWS_PHM_01136,
        SWS_PHM_01137,
        SC_ARA_PHM_LIB

    **Test Scope**
        Verification of the requirements by code review.

    **Test Design**
        The following requirements are reviewed against implementation.

        **Verification**
                - [:need:`SWS_PHM_01136`] Enumeration of local supervision status. Scoped Enumeration of uint32_t
                - [:need:`SWS_PHM_01137`] Enumeration of global supervision status. Scoped Enumeration of uint32_t


    **Test Case: Pull Request ID in which the requirements are verified: PullRequest 12937:** https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management/pullrequest/12937


*********************
Interface Application
*********************

.. doxygenpage:: IfApplCompTest
    :project: Platform_Health_Management

*********************
Interface EXM
*********************

.. doxygenpage:: InterfaceEXMCompTest
    :project: Platform_Health_Management

*********************
Supervision
*********************

.. doxygenpage:: SupervisionCompTest
    :project: Platform_Health_Management

.. test_spec:: SupervisionCompTest_SCT
    :id: TS_COMPONENT_SUPERVISION_REVIEW
    :status: accepted
    :tests:
        SWS_PHM_01211,
        SWS_PHM_01212,
        SWS_PHM_01213,
        SC_ARA_PHM_LIB


    **Test Scope**
        Verification of the requirements by code review.

    **Test Design**
        The following requirements are reviewed against implementation.

        **Verification**
                - [:need:`SWS_PHM_01211`] Destructor of a SupervisedEntity
                - [:need:`SWS_PHM_01212`] The copy constructor for SupervisedEntity shall not be used
                - [:need:`SWS_PHM_01213`] Destructor for RecoveryAction

    **Test Case: Pull Request ID in which the requirements are verified:**
    https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management/pullrequest/2387

*********************
Common
*********************

- The Common component consists of utility classes - TimeSortingBuffer, Observer and Observable. 
- The unit tests cover the testing of these utilites, hence there are no separate components tests for
  these utilities.

*********************
PHM Library
*********************

.. doxygenpage:: PhmLibCompTest
   :project: Platform_Health_Management

*****************************
Recovery Notification Library
*****************************

.. doxygenpage:: RecoveryNotificationCompTest
   :project: Platform_Health_Management

.. test_spec:: RecoveryNotificationCompTest_SCT
    :id: TS_COMPONENT_RECOVERY-NOTIFICATION_REVIEW
    :status: accepted
    :tests:
        SWS_PHM_01138,
        SWS_PHM_01142,
        SWS_PHM_01145,
        SWS_PHM_01150,
        SWS_PHM_01152,
        SC_ARA_PHM_RECOVERY-NOTIFICATION

    **Test Scope**
        Verification of the requirements by code review.

    **Test Design**
        The following requirements are reviewed against implementation.

        **Verification**
                - [:need:`SWS_PHM_01138`] Enumeration of type of supervision. Scoped Enumeration of uint32_t
                - [:need:`SWS_PHM_01142`] RecoveryHandler to be invoked by PHM.
                  The handler invocation needs to be enabled before by a call of RecoveryAction::Offer
                - [:need:`SWS_PHM_01145`] Destructor for RecoveryAction
                - [:need:`SWS_PHM_01150`] The copy constructor for RecoveryAction shall not be used
                - [:need:`SWS_PHM_01152`] The copy assignment operator for RecoveryAction shall not be used

    **Test Case: Pull Request ID in which the requirements are verified:**
    https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management/pullrequest/2387

*****************************
Recovery
*****************************

.. doxygenpage:: RecoveryCompTest
    :project: Platform_Health_Management

*********************
Timer
*********************
The timer component would be identical to OsClock_UT and TimeConversion_UT unit tests. Hence the unit test will be 
reused as component test. Since the unit test is already automated in the pipeline it will use UT naming conventions (OsClock_UT, TimeConversion_UT).

.. doxygenpage:: TimerCompTest
    :project: Platform_Health_Management

.. doxygennamespace:: tests::unittests::osclock_ut
    :project: Platform_Health_Management
    :content-only:

.. doxygennamespace:: tests::unittests::timeconversion_ut
    :project: Platform_Health_Management
    :content-only:

.. toctree::
    :maxdepth: 1

    ../timer/README.md

*********************
Watchdog
*********************

.. doxygenpage:: WatchdogCompTest
    :project: Platform_Health_Management
