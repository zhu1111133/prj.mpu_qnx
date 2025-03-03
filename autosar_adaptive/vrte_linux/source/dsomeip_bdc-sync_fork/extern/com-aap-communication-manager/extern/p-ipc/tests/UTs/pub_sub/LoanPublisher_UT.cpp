/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/loan/SamplePool.hpp"
#include "mockins/pipc/pub_sub/LoanPublisherPtmpLayer.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/LoanPublisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"
#include <gmock/gmock.h>

using namespace pipc;
using namespace pub_sub;
using namespace ::testing;
using namespace loan;

static session::ProviderId providerId{1, 2, 3};
using Deleter = loan::SamplePtr<uint32_t>::deleter_type;

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for a LoanPublisher.
 */
class LoanPublisher_UT : public ::testing::Test
{
public:
    static ReturnCode SampleDeleter(LoanPublisher_UT*, loan::SampleId)
    {
        return ReturnCode::kOk;
    }

    /**
     * @brief Unit under test.
     */
    pub_sub::LoanPublisher<uint32_t, 1, 12> loanPublisher{providerId};
};

/**
 * @test allocate.
 */
TEST_F(LoanPublisher_UT, allocate)
{
    SamplePtr<uint32_t> sample;
    EXPECT_CALL(loanPublisher.samplePool_, allocate).WillOnce([&]() { return std::move(sample); });
    loanPublisher.allocate();
}

/**
 * @test Initialization of the publisher in standalone mode.
 */
TEST_F(LoanPublisher_UT, init_standalone)
{
    EXPECT_CALL(loanPublisher.getAppLayer(), onNotification_).Times(1);

    EXPECT_CALL(loanPublisher.samplePool_, create).Times(1);
    loanPublisher.init(true);
}

/**
 * @test Initialization of the publisher in sd mode.
 */
TEST_F(LoanPublisher_UT, init_sd)
{
    EXPECT_CALL(loanPublisher.getAppLayer(), onNotification_).Times(1);

    EXPECT_CALL(loanPublisher.samplePool_, open).Times(1);
    loanPublisher.init(false);
}

/**
 * @test send sample data owned by the user.
 */
TEST_F(LoanPublisher_UT, send_payload)
{
    uint32_t value = 0;
    SampleId sampleId = 0;
    Deleter deleter{&LoanPublisher_UT::SampleDeleter, this, sampleId};

    SamplePtr<uint32_t> samplePtr{&value, deleter};

    loanPublisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_);
    EXPECT_CALL(loanPublisher.samplePool_, allocate).Times(1).WillOnce([&]() { return std::move(samplePtr); });
    loanPublisher.send(12);
    EXPECT_EQ(value, 12);
}

/**
 * @test send sample data owned by the middleware.
 */
TEST_F(LoanPublisher_UT, send_sampleptr)
{
    loanPublisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_);
    loanPublisher.send(SamplePtr<uint32_t>());
}

/**
 * @test Send while not offering.
 */
TEST_F(LoanPublisher_UT, send_not_offering)
{
    // Due to the field update AppLayer's sendData is called even if not offering. This is checked by the App Layer now.
    EXPECT_CALL(loanPublisher.getAppLayer(), sendData_).Times(1);
    loanPublisher.send(SamplePtr<uint32_t>());
}

/**
 * @test getSegmentSize.
 */
TEST_F(LoanPublisher_UT, getSegmentSize)
{
    EXPECT_CALL(loanPublisher.samplePool_, capacity).WillOnce(Return(64));
    EXPECT_EQ(loanPublisher.getSegmentSize(), 64);

    // Value larger than uint32_t
    EXPECT_CALL(loanPublisher.samplePool_, capacity).WillOnce(Return(0x1FFFFFFFFUL));
    EXPECT_EQ(loanPublisher.getSegmentSize(), 0x1FFFFFFFFUL);
}

/**
 * @test hasFreeSamples.
 */
TEST_F(LoanPublisher_UT, hasFreeSamples)
{
    // The SamplePool has space
    EXPECT_CALL(loanPublisher.samplePool_, size).WillOnce(Return(12));
    EXPECT_EQ(loanPublisher.hasFreeSamples(), true);

    // The SamplePool has no space
    EXPECT_CALL(loanPublisher.samplePool_, size).WillOnce(Return(0));
    EXPECT_EQ(loanPublisher.hasFreeSamples(), false);
}

} // namespace pub_sub_ut
} // namespace test
