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
/// @file      tests/VRTE_UT/statemachineserviceinterfaceimpl_UT/statemachineserviceinterfaceimpl_UT.cpp
/// @brief     Unit test for StateMachineServiceInterfaceImpl
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the StateMachineServiceInterfaceImpl class.</ts_dd>

#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "utilities/mock_stm_make_shared.hpp"

#define protected public
#define stm_make_shared stmMakeSharedMock
#include "extras/plugins/external_interfaces/state_machine_service/state_machine_service_interface_impl.cpp"
#undef stm_make_shared
#undef protected

using ::testing::_;
using ::testing::AnyNumber;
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

///     
/// @defgroup StateMachineServiceInterfaceImpl_Test StateMachineServiceInterfaceImpl unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StateMachineServiceInterfaceImplTest
///     :id: TS_UNIT_StateMachineServiceInterfaceImplTest
///     :tags: test_interface 
///
///     Tests implementation of StateMachineServiceInterface for NOK and OK scenarios of offerService, setRequestState, and set/remove promises
///
///     .. doxygengroup:: StateMachineServiceInterfaceImpl_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class StateMachineServiceInterfaceImplTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }
};

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: offerServiceIsSuccessful**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class successfully
/// Expected Result:
///       StateMachieServiceSkelImp is instantiated and no errors are expected, OfferService works
/// successfully
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, offerServiceIsSuccessful)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: offerServiceIsNotSuccessful**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class successfully
/// Expected Result:
///       Errors are expected at the moment of instatiation, OfferService does not work
/// successfully
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, offerServiceIsNotSuccessful)
{
    ara::core::Result<void> startOfferServiceResult{
        ara::core::Result<void>::FromError(ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0))};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: setRequestStateStatusSuccessful**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class and test setRequestStateStatus method
/// Expected Result:
///       The method has successfully changed the value of the requestStatePromise field to the
/// given parameter
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, setRequestStateStatusSuccessful)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();

    auto promise = std::make_shared<ara::core::Promise<ara::sm::OutputRequestState>>();
    EXPECT_CALL(*g_MockStmMakeSharedPtr, stm_make_shared(sms.promiseAllocator_)).WillOnce(Return(promise));
    auto promiseReturned = sms.addPromise();
    sms.setRequestStateStatus(0U);
    auto promiseValue = promiseReturned->get_future().get();
    EXPECT_EQ(promiseValue.stmerror, 0U);
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: setRequestStateStatusFail**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class and test setRequestStateStatus method
/// Expected Result:
///       The method has failed to change the value of the requestStatePromise field to the
/// given parameter
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, setRequestStateStatusFail)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();

    auto promise = new (std::nothrow) ara::core::Promise<ara::sm::OutputRequestState>();
    sms.m_promises.emplace_back(promise, true);
    sms.setRequestStateStatus(0U);
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: testRequestStateMethod**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class and test RequestState method
/// Expected Result:
///       The method successfully returns the exact given value to be set for the
/// requestStatePromise field
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, testRequestStateMethod)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();

    auto promise = std::make_shared<ara::core::Promise<ara::sm::OutputRequestState>>();
    EXPECT_CALL(*g_MockStmMakeSharedPtr, stm_make_shared(sms.promiseAllocator_)).WillOnce(Return(promise));
    ara::core::Future<ara::sm::OutputRequestState> future_result = sms.RequestState(1U);
    sms.setRequestStateStatus(1U);
    auto promiseValue = future_result.get();
    EXPECT_EQ(promiseValue.stmerror, 1U);
}

TEST_F(StateMachineServiceInterfaceImplTest, testRequestStateMethod_BlockedForSota_STATUS_UPDATE_IN_PROGRESS)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();
    sms.blockForSota();

    ara::core::Future<ara::sm::OutputRequestState> future_result = sms.RequestState(1U);
    sms.setRequestStateStatus(1U);
    auto promiseValue = future_result.get();
    EXPECT_EQ(promiseValue.stmerror, StateMachineServiceSkelImpl::STATUS_UPDATE_IN_PROGRESS);
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: testRemoveSetPromises**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class and test removeSetPromises method
/// Expected Result:
///       The method successfully removes promises that have the flag set to true
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, testRemoveSetPromises)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();

    auto promise1 = std::make_shared<ara::core::Promise<ara::sm::OutputRequestState>>();
    EXPECT_CALL(*g_MockStmMakeSharedPtr, stm_make_shared(sms.promiseAllocator_)).WillOnce(Return(promise1));
    sms.addPromise();
    auto promise2 = std::make_shared<ara::core::Promise<ara::sm::OutputRequestState>>();
    EXPECT_CALL(*g_MockStmMakeSharedPtr, stm_make_shared(sms.promiseAllocator_)).WillOnce(Return(promise2));
    sms.addPromise();

    // Get an iterator to the first element and set the first promise to true
    sms.m_promises.begin()->second = true;

    EXPECT_EQ(sms.m_promises.size(), 2U);
    sms.removeSetPromises();
    EXPECT_EQ(sms.m_promises.size(), 1U);
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: addPromiseFails**
/// 
/// Description: 
///       Instantiate StateMachineServiceSkelImpl class and test addPromise method
/// Expected Result:
///       The method returns nullptr because stm_make_shared fails
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, addPromiseFails)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();

    EXPECT_CALL(*g_MockStmMakeSharedPtr, stm_make_shared(sms.promiseAllocator_)).WillOnce(Return(nullptr));
    auto promise = sms.addPromise();
    EXPECT_EQ(promise, nullptr);
}

/// @addtogroup StateMachineServiceInterfaceImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: stmMakeSharedPtrPromise**
/// 
/// Description: 
///       Creating a shared pointer of promise.
/// Expected Result:
///       Shared pointer is created succesfully.
///
/// @endverbatim
TEST_F(StateMachineServiceInterfaceImplTest, stmMakeSharedPtrPromise)
{
    ara::core::Result<void> startOfferServiceResult{};
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, OfferService())
        .WillOnce(Return(startOfferServiceResult));
    EXPECT_CALL(*ara::sm::skeleton::g_mockStateMachineServiceSkeleton, StopOfferService());

    StateMachineServiceSkelImpl sms("RPath", {"SM_0", 1}, [this](const String&, const uint32_t) {});
    sms.start();

    auto promise_ptr{stm_make_shared<PromisePtr::element_type>(sms.promiseAllocator_)};
    ASSERT_TRUE(promise_ptr != nullptr);
}
}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
