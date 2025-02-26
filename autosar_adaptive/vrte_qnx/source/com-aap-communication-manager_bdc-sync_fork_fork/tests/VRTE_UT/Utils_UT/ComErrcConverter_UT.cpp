///  @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#include "utils/ComErrcConverter.hpp"

// Other includes
#include "ara/com/com_error_domain.h"
#include "pipc/ReturnCode.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace ::testing;
using namespace ::com::utils;

namespace com
{
namespace testing
{
struct ComErrcConverter_UT_Params
{
    ::pipc::ReturnCode returnCode;
    ::ara::com::ComErrc expectedComErrc;
};

/// @defgroup ComErrcConverter_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ComErrcConverter
///     :id: TS_UT_COMERRCCONVERTER
///     :status: accepted
///     :tests: SWS_CM_EXT_00302
///     :tags: test_req_based
///
///      **Test Scope**
///
///          These unit test cases verify the conversion of return codes to
///          error codes.
///
///      **Test Design**
///
///          These unit test cases call the functions under test with all
///          possible input values and verify that the outputs are as expected.
///
///     .. doxygengroup:: ComErrcConverter_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class ComErrcConverter_UT : public TestWithParam<ComErrcConverter_UT_Params>
{
};

/// @addtogroup ComErrcConverter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that fromPipcReturnCode() returns the correct ::ara::com::ComErrc value**
///
/// **Test Steps**
///
///  1. Call fromPipcReturnCode with different values
///
/// **Expected Result**
///
///  1. Expect that the following mapping applies:
///
///  ========================== ============================
///  ReturnCode                 Expected ::ara::com::ComErrc
///  ========================== ============================
///  kOk                          kOk
///  kMaxSamplesReached           kSampleAllocationFailure
///  kServiceNotOffered           kServiceNotOffered
///  kGeneralError                kCommunicationStackError
///  kInvalidInput                kCommunicationStackError
///  kNotInitialized              kCommunicationStackError
///  kBusy                        kCommunicationStackError
///  kPermissionDenied            kCommunicationStackError
///  kPermissionAlreadyAdded      kCommunicationStackError
///  kExists                      kCommunicationStackError
///  kNotAvailable                kCommunicationStackError
///  kAlreadyInUse                kCommunicationStackError
///  kBadFileDescriptor           kCommunicationStackError
///  kNoSuchProcess               kCommunicationStackError
///  kNoSuchFileOrDirectory       kCommunicationStackError
///  kTooManyOpenFiles            kCommunicationStackError
///  kCallbackAlreadyRegistered   kCommunicationStackError
///  kSampleIdOutOfRange          kCommunicationStackError
///  kSequenceCounterMismatch     kCommunicationStackError
///  kLoanAlreadyReclaimed        kCommunicationStackError
///  kLoanStillHasDebitors        kCommunicationStackError
///  kOutOfMemory                 kCommunicationStackError
///  kQueueEmpty                  kCommunicationStackError
///  kQueueFull                   kCommunicationStackError
///  kQueueStateCorrupt           kCommunicationStackError
///  kQueuePayloadCorrupt         kCommunicationStackError
///  kNetworkError                kCommunicationStackError
///  kTransportError              kCommunicationStackError
///  kPortInUse                   kCommunicationStackError
///  kPortOutOfBounds             kCommunicationStackError
///  kSessionError                kCommunicationStackError
///  kNotConnected                kCommunicationStackError
///  kAppError                    kCommunicationStackError
///  kInvalidSubscriptionMsg      kCommunicationStackError
///  kExecutorAlreadyRegistered   kCommunicationStackError
///  kNoExecutorRegistered        kCommunicationStackError
///  kSdInvalidInput              kCommunicationStackError
///  kSdIamGrantDenied            kCommunicationStackError
///  kSdRegistryFull              kCommunicationStackError
///  kSdAlreadyRegistered         kCommunicationStackError
///  kSdFailToAddPermission       kCommunicationStackError
///  kPermissionArrayOverflow     kCommunicationStackError
///  default                      kCommunicationStackError
///  ========================== ============================
///
/// @endverbatim
INSTANTIATE_TEST_CASE_P( // force line-break for better formatting
    ConvertfromPipcReturnCode,
    ComErrcConverter_UT,
    ::testing::Values(
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kOk, ::ara::com::ComErrc::kOk},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kMaxSamplesReached,
                                   ::ara::com::ComErrc::kSampleAllocationFailure},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kServiceNotOffered, ::ara::com::ComErrc::kServiceNotOffered},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kGeneralError, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kInvalidInput, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNotInitialized, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kBusy, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kPermissionDenied, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kPermissionAlreadyAdded,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kExists, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNotAvailable, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kAlreadyInUse, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kBadFileDescriptor,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNoSuchProcess, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNoSuchFileOrDirectory,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kTooManyOpenFiles, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kCallbackAlreadyRegistered,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSampleIdOutOfRange,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSequenceCounterMismatch,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kLoanAlreadyReclaimed,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kLoanStillHasDebitors,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kOutOfMemory, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kQueueEmpty, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kQueueFull, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kQueueStateCorrupt,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kQueuePayloadCorrupt,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNetworkError, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kTransportError, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kPortInUse, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kPortOutOfBounds, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSessionError, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNotConnected, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kAppError, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kInvalidSubscriptionMsg,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kExecutorAlreadyRegistered,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kNoExecutorRegistered,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSdInvalidInput, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSdIamGrantDenied, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSdRegistryFull, ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSdAlreadyRegistered,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kSdFailToAddPermission,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{::pipc::ReturnCode::kPermissionArrayOverflow,
                                   ::ara::com::ComErrc::kCommunicationStackError},
        ComErrcConverter_UT_Params{static_cast<::pipc::ReturnCode>(255),
                                   ::ara::com::ComErrc::kCommunicationStackError}));

TEST_P(ComErrcConverter_UT, ConvertfromPipcReturnCode)
{
    const auto& testParams = GetParam();

    EXPECT_EQ(ComErrcConverter::fromPipcReturnCode(testParams.returnCode), testParams.expectedComErrc);
}

} // namespace testing
} // namespace com
