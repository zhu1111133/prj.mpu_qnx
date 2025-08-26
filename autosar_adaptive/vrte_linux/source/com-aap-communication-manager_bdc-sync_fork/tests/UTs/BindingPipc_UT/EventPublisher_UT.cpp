//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

// PIPC Mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
#include "mockins/pipc/pub_sub/LoanPublisher.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

#define private public
#define protected public
#include "binding_pipc/EventPublisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace ::testing;

namespace com
{
namespace binding_pipc
{
namespace testing
{
class EventPublisher_UT : public ::testing::Test
{
public:
    using SampleType         = uint32_t;
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;

    EventPublisher_UT()
    {
    }

    ~EventPublisher_UT()
    {
    }

public:
    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    com::config::ipc::Event eventCfg{"event1", 1, false, 1024};
    EventPublisher<SampleType> testPublisher{contextIpc, eventCfg};
    SampleType sampleBuffer[1]{0};
};

/** @test Call init and deinit. */
TEST_F(EventPublisher_UT, init_deinit)
{
    EXPECT_CALL(testPublisher.publisher_, doRegistration);
    testPublisher.init();

    EXPECT_CALL(testPublisher.publisher_, doUnregistration);
    testPublisher.deinit();
}

/**
 * @test Check that offer returns correct value when successful.
 *
 */
TEST_F(EventPublisher_UT, OfferOk)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testPublisher.Offer();
    EXPECT_TRUE(offer.HasValue());
}

/**
 * @test Check that offer returns correct value when fails.
 *
 */
TEST_F(EventPublisher_UT, OfferFailed)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testPublisher.Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check the behaviour of stopOffer.
 *
 */
TEST_F(EventPublisher_UT, StopOffer)
{
    EXPECT_CALL(testPublisher.publisher_, stopOffer).Times(1);

    testPublisher.StopOffer();
}

/**
 * @test Check that allocate returns correct value when successful.
 *
 */
TEST_F(EventPublisher_UT, AllocateOk)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher.publisher_, allocate).WillOnce(Return(sample));

    auto comSample = testPublisher.Allocate();
    EXPECT_TRUE(comSample.HasValue());
}

/**
 * @test Check that allocate returns correct value when fails.
 *
 */
TEST_F(EventPublisher_UT, AllocateFailed)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample;
    EXPECT_CALL(testPublisher.publisher_, allocate).WillOnce(Return(sample));

    auto comSample = testPublisher.Allocate();
    EXPECT_FALSE(comSample.HasValue());
    EXPECT_EQ(comSample.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/**
 * @test Check that send has correct behaviour for user types.
 *
 */
TEST_F(EventPublisher_UT, SendType)
{
    EXPECT_CALL(testPublisher.publisher_, send(Matcher<const SampleType&>(_))).Times(1);

    auto send = testPublisher.Send(99);
    EXPECT_TRUE(send.HasValue());
}

/**
 * @test Check that send has correct behaviour for empty sample ptr.
 *
 */
TEST_F(EventPublisher_UT, SendEmptySamplePtr)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> emptyPtr;
    EXPECT_CALL(testPublisher.publisher_, send(Matcher<pipc::loan::mock::Mock_SamplePtr<SampleType>&&>(_))).Times(0);

    auto send = testPublisher.Send(std::move(emptyPtr));
    EXPECT_TRUE(send.HasValue());
}

/**
 * @test Check that send has correct behaviour for a sample ptr with value.
 *
 */
TEST_F(EventPublisher_UT, SendSamplePtrWithValue)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher.publisher_, send(Matcher<pipc::loan::mock::Mock_SamplePtr<SampleType>&&>(_))).Times(1);

    auto send = testPublisher.Send(std::move(sample));
    EXPECT_TRUE(send.HasValue());
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
