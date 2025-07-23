/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "gtest/gtest.h"

#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{
namespace ut
{

TEST(CryptoErrorDomain, Name)
{
    ASSERT_STREQ(GetCryptoErrorDomain().Name(), "Crypto");
}

TEST(CryptoErrorDomain, Message)
{
    const auto& domain = GetCryptoErrorDomain();

    const std::vector<CryptoErrc> errors{
        CryptoErrc::kNoError,
        CryptoErrc::kErrorSubClass,
        CryptoErrc::kErrorSubSubClass,
        CryptoErrc::kResourceFault,
        CryptoErrc::kBusyResource,
        CryptoErrc::kInsufficientResource,
        CryptoErrc::kUnreservedResource,
        CryptoErrc::kModifiedResource,
        CryptoErrc::kLogicFault,
        CryptoErrc::kInvalidArgument,
        CryptoErrc::kUnknownIdentifier,
        CryptoErrc::kInsufficientCapacity,
        CryptoErrc::kInvalidInputSize,
        CryptoErrc::kIncompatibleArguments,
        CryptoErrc::kInOutBuffersIntersect,
        CryptoErrc::kBelowBoundary,
        CryptoErrc::kAboveBoundary,
        CryptoErrc::kAuthTagNotValid,
        CryptoErrc::kUnsupported,
        CryptoErrc::kInvalidUsageOrder,
        CryptoErrc::kUninitializedContext,
        CryptoErrc::kProcessingNotStarted,
        CryptoErrc::kProcessingNotFinished,
        CryptoErrc::kRuntimeFault,
        CryptoErrc::kUnsupportedFormat,
        CryptoErrc::kBruteForceRisk,
        CryptoErrc::kContentRestrictions,
        CryptoErrc::kBadObjectReference,
        CryptoErrc::kContentDuplication,
        CryptoErrc::kUnexpectedValue,
        CryptoErrc::kIncompatibleObject,
        CryptoErrc::kIncompleteArgState,
        CryptoErrc::kEmptyContainer,
        CryptoErrc::kMissingArgument,
        CryptoErrc::kBadObjectType,
        CryptoErrc::kUsageViolation,
        CryptoErrc::kAccessViolation,
    };

    for (auto err: errors)
    {
        ASSERT_STRNE(domain.Message(static_cast<core::ErrorDomain::CodeType>(err)),
                     "Unknown error!");
    }

    // assume that the max for the error type is not used
    ASSERT_STREQ(domain.Message(static_cast<core::ErrorDomain::CodeType>(
                     std::numeric_limits<core::ErrorDomain::CodeType>::max())),
                 "Unknown error!");
}

TEST(CryptoErrorDomain, ThrowAsException)
{
    const auto err = MakeErrorCode(CryptoErrc::kAboveBoundary, 0);
    ASSERT_THROW(GetCryptoErrorDomain().ThrowAsException(err), CryptoException);
}

} // namespace ut
} // namespace crypto
} // namespace ara
