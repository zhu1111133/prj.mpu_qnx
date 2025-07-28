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
#include "pipc/loan/AdjustStride.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Common config
#include "Configs.hpp"

#define private public
#define protected public
#include "binding_pipc/EventPublisher.hpp"
#undef private
#undef protected

#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;

namespace com
{
namespace binding_pipc
{
namespace testing
{
/// @defgroup EventPublisher_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: EventPublisher_UT
///     :id: TS_UT_EVENTPUBLISHER
///     :status: accepted
///     :tests: SWS_CM_EXT_90437_1, SWS_CM_EXT_90437_2, SWS_CM_EXT_90438_1
///     :tags: test_interface, test_req_based
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          EventPublisher class.
///
///      **Test Design**
///
///          Create an instance of EventPublisher with a 32 bit wide unsigned
///          integer sample type and an IPC context and call various member
///          functions on it.
///
///     .. doxygengroup:: EventPublisher_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class EventPublisher_UT : public ::testing::Test
{
public:
    using SampleType         = uint32_t;
    using SampleAllocateePtr = ara::com::SampleAllocateePtr<SampleType>;

    EventPublisher_UT()
    {
        // We cannot(?) call the expects before the test constructor (thus before testPublisher construction), so use Optional
        commonExpects();
        testPublisherOptional.emplace(contextIpc, eventCfgIpc);
    }

public:
    pipc::utils::Optional<EventPublisher<SampleType>> testPublisherOptional;
    EventPublisher<SampleType>& testPublisher = *testPublisherOptional;
    SampleType sampleBuffer[1]{0};
};

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create an EventPublisher with an IPC event.
///  2. Create an EventPublisher with an IMPLICIT event.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(EventPublisher_UT, Constructor)
{
    // IPC checked during UT creation

    testPublisherOptional.emplace(contextImplicit, eventCfgImplicit);
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init() and deinit()**
///
/// **Test Steps**
///
///  1. Call init().
///  2. Call deinit().
///
/// **Expected Result**
///
///  1. doRegistration() of the internal publisher was called during the
///     execution of init().
///  2. doUnregistration() of the internal publisher was called during the
///     execution of deinit().
///
/// @endverbatim
TEST_F(EventPublisher_UT, init_deinit)
{
    EXPECT_CALL(testPublisher.publisher_, doRegistration);
    testPublisher.init();

    EXPECT_CALL(testPublisher.publisher_, doUnregistration);
    testPublisher.deinit();
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value when successful**
///
/// **Test Steps**
///
///  1. Mock startOffer() of the internal publisher to return kOk.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. startOffer() of the internal publisher was called.
///  2. The returned result has a value.
///
/// @endverbatim
TEST_F(EventPublisher_UT, OfferOk)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));

    auto offer = testPublisher.Offer();
    EXPECT_TRUE(offer.HasValue());
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that offer returns correct value on failure**
///
/// **Test Steps**
///
///  1. Mock startOffer() of the internal publisher to return kGeneralError.
///  2. Call Offer().
///
/// **Expected Result**
///
///  1. startOffer() of the internal publisher was called.
///  2. The returned result indicates a kCommunicationStackError.
///
/// @endverbatim
TEST_F(EventPublisher_UT, OfferFailed)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto offer = testPublisher.Offer();
    EXPECT_FALSE(offer.HasValue());
    EXPECT_EQ(offer.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the behaviour of stopOffer**
///
/// **Test Steps**
///
///  1. Call StopOffer().
///
/// **Expected Result**
///
///  1. stopOffer() of the internal publisher was called.
///
/// @endverbatim
TEST_F(EventPublisher_UT, StopOffer)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher.Offer().HasValue());

    EXPECT_CALL(testPublisher.publisher_, stopOffer).Times(1);

    testPublisher.StopOffer();
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that allocate returns correct value when successful**
///
/// **Test Steps**
///
///  1. Mock allocate() of the internal publisher to return a valid sample
///     pointer.
///  2. Call Allocate().
///
/// **Expected Result**
///
///  1. allocate() of the internal publisher was called.
///  2. The returned result has a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90438_1]}
TEST_F(EventPublisher_UT, AllocateOk)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher.publisher_, allocate).WillOnce(Return(sample));

    auto comSample = testPublisher.Allocate();
    EXPECT_TRUE(comSample.HasValue());
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that allocate returns correct value on failure**
///
/// **Test Steps**
///
///  1. Mock allocate() of the internal publisher to return an empty sample
///     pointer.
///  2. Call Allocate().
///
/// **Expected Result**
///
///  1. allocate() of the internal publisher was called.
///  2. The returned result indicates a kSampleAllocationFailure.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90438_1]}
TEST_F(EventPublisher_UT, AllocateFailed)
{
    pipc::loan::mock::Mock_SamplePtr<SampleType> sample;
    EXPECT_CALL(testPublisher.publisher_, allocate).WillOnce(Return(sample));

    auto comSample = testPublisher.Allocate();
    EXPECT_FALSE(comSample.HasValue());
    EXPECT_EQ(comSample.Error(), ara::com::ComErrc::kSampleAllocationFailure);
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that send has correct behaviour for user types**
///
/// **Test Steps**
///
///  1. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. send() of the internal publisher was called.
///  2. The returned result has a value.
///
/// @endverbatim
TEST_F(EventPublisher_UT, SendType)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher.Offer().HasValue());

    EXPECT_CALL(testPublisher.publisher_, send(Matcher<const SampleType&>(_))).Times(1);

    auto send = testPublisher.Send(99);
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the Send behaviour for user types when an error occurs in the internal publisher**
///
/// **Test Steps**
///
///  1. Call Send() with the value 99.
///
/// **Expected Result**
///
///  1. send() of the internal publisher was called and returns an error.
///  2. The returned result contains an error.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_1]}
TEST_F(EventPublisher_UT, SendType_Fail)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher.Offer().HasValue());

    EXPECT_CALL(testPublisher.publisher_, send(Matcher<const SampleType&>(_)))
        .WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto send = testPublisher.Send(99);
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that send has correct behaviour for empty sample ptr**
///
/// **Test Steps**
///
///  1. Call Send() with an empty pointer.
///
/// **Expected Result**
///
///  1. send() of the internal publisher was not called.
///  2. The returned result has a value.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_2]}
TEST_F(EventPublisher_UT, SendEmptySamplePtr)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher.Offer().HasValue());

    pipc::loan::mock::Mock_SamplePtr<SampleType> emptyPtr;
    EXPECT_CALL(testPublisher.publisher_, send(Matcher<pipc::loan::mock::Mock_SamplePtr<SampleType>&&>(_))).Times(0);

    auto send = testPublisher.Send(std::move(emptyPtr));
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that send has correct behaviour for a sample ptr with
/// value**
///
/// **Test Steps**
///
///  1. Call Send() with a pointer to a value.
///
/// **Expected Result**
///
///  1. send() of the internal publisher was called.
///  2. The returned result has a value.
///
/// @endverbatim
TEST_F(EventPublisher_UT, SendSamplePtrWithValue)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher.Offer().HasValue());

    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher.publisher_, send(Matcher<pipc::loan::mock::Mock_SamplePtr<SampleType>&&>(_))).Times(1);

    auto send = testPublisher.Send(std::move(sample));
    EXPECT_TRUE(send.HasValue());
}

/// @addtogroup EventPublisher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the Send behaviour for sample ptr with value when an error occurs in the internal publisher**
///
/// **Test Steps**
///
///  1. Call Send() with a pointer to a value.
///
/// **Expected Result**
///
///  1. send() of the internal publisher was called and returns an error.
///  2. The returned result contains an error.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90437_1]}
TEST_F(EventPublisher_UT, SendSamplePtrWithValue_Fail)
{
    EXPECT_CALL(testPublisher.publisher_, startOffer).WillOnce(Return(pipc::ReturnCode::kOk));
    ASSERT_TRUE(testPublisher.Offer().HasValue());

    pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);
    EXPECT_CALL(testPublisher.publisher_, send(Matcher<pipc::loan::mock::Mock_SamplePtr<SampleType>&&>(_)))
        .WillOnce(Return(pipc::ReturnCode::kGeneralError));

    auto send = testPublisher.Send(std::move(sample));
    EXPECT_FALSE(send.HasValue());
    EXPECT_EQ(send.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/**
 * @test Check that ``Send`` with a sample returns the error ``kServiceNotOffered`` if no offering
 *
 */
// TEST_F(EventPublisher_UT, SendType_ErrorNotOffering)
// {
//     ASSERT_FALSE(testPublisher.isEventOfferedAtLeastOnce_);

//     auto send = testPublisher.Send(99);
//     ASSERT_FALSE(send.HasValue());
//     EXPECT_EQ(send.Error(), ara::com::ComErrc::kServiceNotOffered);
// }

/**
 * @test Check that ``Send`` with a sample returns the error ``kServiceNotOffered`` if no offering
 *
 */
// TEST_F(EventPublisher_UT, SendSamplePtrWithValue_ErrorNotOffering)
// {
//     ASSERT_FALSE(testPublisher.isEventOfferedAtLeastOnce_);

//     pipc::loan::mock::Mock_SamplePtr<SampleType> sample(sampleBuffer);

//     auto send = testPublisher.Send(std::move(sample));
//     ASSERT_FALSE(send.HasValue());
//     EXPECT_EQ(send.Error(), ara::com::ComErrc::kServiceNotOffered);
// }

} // namespace testing
} // namespace binding_pipc
} // namespace com
