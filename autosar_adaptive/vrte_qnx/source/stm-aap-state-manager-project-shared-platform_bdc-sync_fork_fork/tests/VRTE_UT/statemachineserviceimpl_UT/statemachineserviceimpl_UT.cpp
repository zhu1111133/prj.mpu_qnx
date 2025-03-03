//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/statemachineserviceimpl_UT/statemachineserviceimpl_UT.cpp
/// @brief     Unit test for StateMachineServiceImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#include "bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

#define protected public
#include "bosch/vrte/stm/smm/mock_statemachineserviceskeletonimpl.h"
#include "extras/plugins/external_interfaces/state_machine_service/state_machine_service_impl.cpp"
#undef protected

using ::testing::_;
using ::testing::HasSubstr;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

static constexpr uint8_t STATUS_SUCCESS = 0;

/// @defgroup StateMachineServiceImpl_Test StateMachineServiceImpl unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StateMachineServiceImplTest
///     :id: TS_UNIT_StateMachineServiceImplTest
///     :tags: test_equi_class, test_req_based
///
///     Tests instantiation of StateMachineServiceImpl and handling of requests
///
///     .. doxygengroup:: StateMachineServiceImpl_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class StateMachineServiceImplTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
        EXPECT_CALL(*eh::g_mockCIEventHandler, getEventInfo(_, _)).WillRepeatedly(Return(""));

        EXPECT_CALL(*g_mockCEventLoop, start());
        EXPECT_CALL(*g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        m_sms = std::make_shared<StateMachineServiceImpl>(m_eh, m_ecucfg);
    }

    void TearDown() override
    {
        EXPECT_CALL(*g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(*g_mockCEventLoop, stop());
        m_sms.reset();

        StateManagementTest::TearDown();
    }

protected:
    CIEventHandlerMockDelegate               m_eh;
    ecucfg::CIConfigManagerMockDelegate      m_ecucfg;
    std::shared_ptr<StateMachineServiceImpl> m_sms{nullptr};
    Vector<ecucfg::ServiceInstanceSpecifier> m_defaultConfig = {{"TestContext", "PPort_path",112, 112, "TestSM"}};
};

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: offerStateMachineServicesWithResults**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check event registration success
/// Expected Result:
///       StateMachineServiceImpl has successfully registered to EH and has one skeleton
/// instance
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, offerStateMachineServicesWithResults)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");

    ASSERT_EQ(m_sms->m_skeletons.size(), 1U);

    // call m_sms->m_skeletons
    auto ptr = m_sms->m_skeletons[String("TestSM")].get();

    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE, _));
    ptr->m_callback(String(), 0U);
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: offerStateMachineServicesWithResultsFailed**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check event registration failure
/// Expected Result:
///       StateMachineServiceImpl has successfully registered to EH but has no skeleton
/// instances
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, offerStateMachineServicesWithResultsFailed)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    m_sms->offerStateMachineService("SM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: constructorEventRegisterFail**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check event registration failure
/// Expected Result:
///       StateMachineServiceImpl has failed registering to EH
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, constructorEventRegisterFail)
{
    EXPECT_CALL(*g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("StateMachineServiceImpl failed to register at EH")));
    EXPECT_CALL(*g_mockCEventLoop, start());
    StateMachineServiceImpl smm(m_eh, m_ecucfg);
    EXPECT_CALL(*g_mockCEventLoop, stop());
    EXPECT_CALL(*g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: skelRequestStateCall**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and test skelRequestState method
/// Expected Result:
///       The method has successfully called acceptEvent from EH with the given parameters
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, skelRequestStateCall)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE, String("SM_0;54321")));
    m_sms->skelRequestState("SM_0", 54321);
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseSuccess**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case success
/// Expected Result:
///       StateMachineServiceImpl has successfully called setRequestStateStatus from the skeleton
/// for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseSuccess)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));

    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(STATUS_SUCCESS));
    m_sms->handleEvent(EV_EH_SET_SM_STATE_SUCCESS, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventNoOfferedService**
///
/// Description:
///      Instantiate StateMachineServiceImpl class but the service is not offered
/// Expected Result:
///       StateMachineServiceImpl did not find the offered service
/// for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventNoOfferedService)
{
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);
    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(_)).Times(0);
    m_sms->handleEvent(EV_EH_SET_SM_STATE_SUCCESS, "SM_0;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseSuccessElseCases**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case success with the else
/// cases
/// Expected Result:
///       StateMachineServiceImpl has failed calling setRequestStateStatus from the
/// skeleton due to the else cases
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseSuccessElseCases)
{
    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(STATUS_SUCCESS)).Times(0);
    m_sms->handleEvent(EV_EH_SET_SM_STATE_SUCCESS, "SM_1;54321;fail");

    EXPECT_CALL(*g_mockCEventLoop, push(EV_EH_SET_SM_STATE_SUCCESS, String("SM_1;54321")));
    m_sms->acceptEventFromEh(EV_EH_SET_SM_STATE_SUCCESS, "SM_1;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedInvalid**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case invalid
/// Expected Result:
///       StateMachineServiceImpl has successfully called setRequestStateStatus with the invalid
/// error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedInvalid)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(10U));
    m_sms->handleEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedTransitionNotAllowed**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case transition not
/// allowed
/// Expected Result:
///       StateMachineServiceImpl has successfully called setRequestStateStatus with
/// the transition not allowed error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedTransitionNotAllowed)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(11U));
    m_sms->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedRecoveryTransition**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case recovery
/// transition
/// Expected Result:
///       StateMachineServiceImpl has successfully called setRequestStateStatus
/// with the recovery transition error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedRecoveryTransition)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(12U));
    m_sms->handleEvent(EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedTransitionFailed**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case transition failed
/// Expected Result:
///      StateMachineServiceImpl has successfully called setRequestStateStatus with the
/// transition failed error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedTransitionFailed)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(13U));
    m_sms->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedCanceled**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case canceled
/// Expected Result:
///      StateMachineServiceImpl has successfully called setRequestStateStatus with the canceled
/// error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedCanceled)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(14U));
    m_sms->handleEvent(EV_EH_SET_SM_STATE_CANCELED, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedInProgress**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case in progress
/// Expected Result:
///      StateMachineServiceImpl has successfully called setRequestStateStatus with the in
/// progress error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedInProgress)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(15U));
    m_sms->handleEvent(EV_EH_SET_SM_UPDATE_IN_PROGRESS, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedSessionActiveAndInactive**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case session active
/// Expected Result:
///      StateMachineServiceImpl has successfully called setRequestStateStatus with the session
/// active error from the skeleton for the state machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedSessionActiveAndInactive)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");

    // Case were skeleton does not exist
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No skeleton found for \"DoesNotExistSM\"")));
    m_sms->handleEvent(EV_SMM_UPDATE_SESSION_ACTIVE, "DoesNotExistSM");

    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(true));
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, String("TestSM")));
    m_sms->handleEvent(EV_SMM_UPDATE_SESSION_ACTIVE, "TestSM");

    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->handleEvent(EV_SMM_UPDATE_SESSION_INACTIVE, String());

    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->handleEvent(EV_EH_UPDATE_TIMEOUT, String());
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseStartStopStateMachine**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event cases start and stop
/// statemachine
/// Expected Result:
///      StateMachineServiceImpl has successfully called handleEvent with the
/// events received from eh, starting and stopping the given statemachine successfully
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseStartStopStateMachine)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));

    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;") + ecucfg::START));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::START);
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    // retry when already offered
    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;") + ecucfg::START));
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::START);
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;") + ecucfg::STOP));
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::STOP);
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);

    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;") + ecucfg::START_AND_BLOCK));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(true));
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::START_AND_BLOCK);
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    // retry when already offered
    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;") + ecucfg::START_AND_BLOCK));
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::START_AND_BLOCK);
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, "TestSM;illegal");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseStartStopStateMachineInvalidData**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event start and stop statemachine
/// with invalid data
/// Expected Result:
///      StateMachineServiceImpl has successfully called handleEvent with
/// the events received from eh in an invalid format
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseStartStopStateMachineInvalidData)
{
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;start")))
        .Times(0);
    EXPECT_CALL(*g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("TestSM;stop")))
        .Times(0);
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, "TestSM");
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, "TestSM");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseStopStateMachineNoSkeletonFound**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event stop statemachine on
/// non-existent machine
/// Expected Result:
///      StateMachineServiceImpl has successfully called handleEvent
/// with the event received from eh containing a non-existent machine
///
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseStopStateMachineNoSkeletonFound)
{
    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, String("TestSM;") + ecucfg::STOP));
    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, String("TestSM;") + ecucfg::START));
    EXPECT_CALL(*g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, String("TestSM;") + ecucfg::START_AND_BLOCK));
    EXPECT_EQ(m_sms->m_skeletons.size(), 0U);
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::STOP);
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::START);
    m_sms->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("TestSM;") + ecucfg::START_AND_BLOCK);
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseFailedElseCases**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check the failure of handle event for the
/// error cases
/// Expected Result:
///      StateMachineServiceImpl has failed calling setRequestStateStatus
/// because of the else cases
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseFailedElseCases)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(_)).Times(0);
    m_sms->handleEvent(EV_EH_SET_SM_STATE_CANCELED, "SM_1;54321;fail");
    m_sms->handleEvent(EV_EH_SET_SM_STATE_CANCELED, "SM_1;54321");

    m_sms->m_responseErrorCodes.clear();
    EXPECT_EQ(m_sms->m_responseErrorCodes.size(), 0U);
    m_sms->handleEvent(EV_EH_SET_SM_STATE_CANCELED, "TestSM;54321");
}

/// @addtogroup StateMachineServiceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleEventCaseDefault**
///
/// Description:
///      Instantiate StateMachineServiceImpl class and check handle event case default
/// Expected Result:
///      StateMachineServiceImpl has successfully called handle event for the default case
/// @endverbatim
TEST_F(StateMachineServiceImplTest, handleEventCaseDefault)
{
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineServiceInstanceSpecifiers()).WillOnce(Return(m_defaultConfig));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, start()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachineServiceSkelImpl, blockForSota(false));
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);

    EXPECT_CALL(*eh::g_mockStateMachineServiceSkelImpl, setRequestStateStatus(_)).Times(0);
    m_sms->handleEvent(0, "TestSM;54321");

    // check if the service cannot be added twice
    m_sms->offerStateMachineService("TestSM");
    EXPECT_EQ(m_sms->m_skeletons.size(), 1U);
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
