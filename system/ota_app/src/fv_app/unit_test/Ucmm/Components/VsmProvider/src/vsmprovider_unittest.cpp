#include "gtest/gtest.h"

#include "vsmprovider.hpp"
#include "message_vsm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VsmProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<swupdate::log::Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        event = std::make_shared<swupdate::com::Event>();
        provider = std::make_unique<VsmProvider>(*paraRef, event,
            ara::com::InstanceIdentifier("1"),
            ara::com::MethodCallProcessingMode::kEvent);
    }

    swupdate::com::SeqId lastSeqId() const
    {
        return event->sentEvents.back().message->getSeqId();
    }

    swupdate::log::Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    swupdate::com::Event::Ptr event;
    std::unique_ptr<VsmProvider> provider;
};

// ---------------------------------------------------------------------------
// Construction / start / stop
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, CanConstructProvider)
{
    ASSERT_NE(provider, nullptr);
}

TEST_F(VsmProviderTest, StartStopDoesNotThrow)
{
    EXPECT_NO_THROW(provider->start());
    EXPECT_NO_THROW(provider->stop());
}

TEST_F(VsmProviderTest, StartThenStop)
{
    provider->start();
    provider->stop();
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Skeleton methods — each creates a promise and sends events
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, SafetyStateReturns)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->SafetyState(states);
    SUCCEED();
}

TEST_F(VsmProviderTest, SafetyStateNotSafe)
{
    SafetyStatesVectorType states{SafetyStatesType::NotSafe};
    auto f = provider->SafetyState(states);
    SUCCEED();
}

TEST_F(VsmProviderTest, SafetyStateNotSupported)
{
    SafetyStatesVectorType states{SafetyStatesType::NotSupported};
    auto f = provider->SafetyState(states);
    SUCCEED();
}

TEST_F(VsmProviderTest, SafetyStateMultiple)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe, SafetyStatesType::NotSafe, SafetyStatesType::NotSupported};
    auto f = provider->SafetyState(states);
    SUCCEED();
}

TEST_F(VsmProviderTest, SafetyStateEmpty)
{
    SafetyStatesVectorType states{};
    auto f = provider->SafetyState(states);
    SUCCEED();
}

TEST_F(VsmProviderTest, VehicleCheckTrue)
{
    auto f = provider->VehicleCheck(true);
    SUCCEED();
}

TEST_F(VsmProviderTest, VehicleCheckFalse)
{
    auto f = provider->VehicleCheck(false);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler callback tests — valid (non-error) path
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, ResSafetyStateValid)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->SafetyState(states);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, seqId);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res);
    SUCCEED();
}

TEST_F(VsmProviderTest, ResVehicleCheckValid)
{
    auto f = provider->VehicleCheck(true);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, seqId);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler callback tests — error path
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, ResSafetyStateError)
{
    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->SafetyState(states);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVsmSafetyState, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, msg);
    SUCCEED();
}

TEST_F(VsmProviderTest, ResVehicleCheckError)
{
    auto f = provider->VehicleCheck(false);
    auto seqId = lastSeqId();
    swupdate::com::Message msg(swupdate::com::MsgId::kVsmVehicleCheck, seqId);
    msg.setErrCode(swupdate::com::ErrorCode::OperationNotPermitted);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Response handler dispatched without prior skeleton call (no promise in map)
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, ResSafetyStateNoPromise)
{
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, 999U);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res);
    SUCCEED();
}

TEST_F(VsmProviderTest, ResVehicleCheckNoPromise)
{
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, 999U);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Field setter callback tests — setSafetyConditions via dispatch()
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, SetSafetyConditionsValid)
{
    ARATypes::SafetyConditionsVectorType conds{"cond1", "cond2"};
    VsmSafetyConditionsReq req(conds);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, req);
    SUCCEED();
}

TEST_F(VsmProviderTest, SetSafetyConditionsEmpty)
{
    VsmSafetyConditionsReq req;
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, req);
    SUCCEED();
}

TEST_F(VsmProviderTest, SetSafetyConditionsSingle)
{
    ARATypes::SafetyConditionsVectorType conds{"onlyCond"};
    VsmSafetyConditionsReq req(conds);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, req);
    SUCCEED();
}

TEST_F(VsmProviderTest, SetSafetyConditionsBadCast)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kVsmSafetyConditions);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, msg);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Multiple skeleton calls in sequence to exercise counter / map interactions
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, MultipleSafetyStateCalls)
{
    SafetyStatesVectorType states1{SafetyStatesType::Safe};
    auto f1 = provider->SafetyState(states1);
    auto seqId1 = lastSeqId();
    swupdate::com::Message res1(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, seqId1);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res1);

    SafetyStatesVectorType states2{SafetyStatesType::NotSafe};
    auto f2 = provider->SafetyState(states2);
    auto seqId2 = lastSeqId();
    swupdate::com::Message res2(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, seqId2);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res2);
    SUCCEED();
}

TEST_F(VsmProviderTest, MultipleVehicleCheckCalls)
{
    auto f1 = provider->VehicleCheck(true);
    auto seqId1 = lastSeqId();
    swupdate::com::Message res1(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, seqId1);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res1);

    auto f2 = provider->VehicleCheck(false);
    auto seqId2 = lastSeqId();
    swupdate::com::Message res2(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, seqId2);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res2);
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Start then exercise — realistic lifecycle
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, StartThenSafetyStateThenStop)
{
    provider->start();

    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->SafetyState(states);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, seqId);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res);

    provider->stop();
    SUCCEED();
}

TEST_F(VsmProviderTest, StartThenVehicleCheckThenStop)
{
    provider->start();

    auto f = provider->VehicleCheck(true);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, seqId);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res);

    provider->stop();
    SUCCEED();
}

TEST_F(VsmProviderTest, SetSafetyConditionsThenSafetyState)
{
    ARATypes::SafetyConditionsVectorType conds{"parkBrake"};
    VsmSafetyConditionsReq condReq(conds);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, condReq);

    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f = provider->SafetyState(states);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, seqId);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res);
    SUCCEED();
}

TEST_F(VsmProviderTest, SetSafetyConditionsThenVehicleCheck)
{
    ARATypes::SafetyConditionsVectorType conds{"engineOff", "parkBrake"};
    VsmSafetyConditionsReq condReq(conds);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, condReq);

    auto f = provider->VehicleCheck(true);
    auto seqId = lastSeqId();
    swupdate::com::Message res(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, seqId);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res);
    SUCCEED();
}

TEST_F(VsmProviderTest, FullLifecycle)
{
    provider->start();

    ARATypes::SafetyConditionsVectorType conds{"cond1"};
    VsmSafetyConditionsReq condReq(conds);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyConditions, condReq);

    SafetyStatesVectorType states{SafetyStatesType::Safe};
    auto f1 = provider->SafetyState(states);
    auto seqId1 = lastSeqId();
    swupdate::com::Message res1(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState, seqId1);
    provider->dispatch(swupdate::com::MsgId::kVsmSafetyState, res1);

    auto f2 = provider->VehicleCheck(true);
    auto seqId2 = lastSeqId();
    swupdate::com::Message res2(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck, seqId2);
    provider->dispatch(swupdate::com::MsgId::kVsmVehicleCheck, res2);

    provider->stop();
    SUCCEED();
}

// ---------------------------------------------------------------------------
// Destructor exception handling — exercise catch blocks
// ---------------------------------------------------------------------------

TEST_F(VsmProviderTest, DestructorHandlesStdException)
{
    auto p = std::make_unique<VsmProvider>(*paraRef, event,
        ara::com::InstanceIdentifier("1"),
        ara::com::MethodCallProcessingMode::kEvent);
    swupdate::log::g_logThrowMode() = 1;
    p.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

TEST_F(VsmProviderTest, DestructorHandlesUnknownException)
{
    auto p = std::make_unique<VsmProvider>(*paraRef, event,
        ara::com::InstanceIdentifier("1"),
        ara::com::MethodCallProcessingMode::kEvent);
    swupdate::log::g_logThrowMode() = 2;
    p.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
