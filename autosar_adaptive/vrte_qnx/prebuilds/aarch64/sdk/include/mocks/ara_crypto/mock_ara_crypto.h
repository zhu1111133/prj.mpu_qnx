//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/mocks/ara_crypto/mock_ara_crypto.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_MOCK_ARA_CRYPTO_H_
#define UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_MOCK_ARA_CRYPTO_H_

#include <ara/core/span.h>
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/mock/sequence.h"

namespace ara {
namespace core {

class InstanceSpecifier
{
public:
    InstanceSpecifier(StringView) {}
    ~InstanceSpecifier() = default;

    InstanceSpecifier(const InstanceSpecifier& ) = default;

    InstanceSpecifier(InstanceSpecifier&& ) noexcept = default;

    InstanceSpecifier& operator=(const InstanceSpecifier&)  = default;
    InstanceSpecifier& operator=(InstanceSpecifier&&) = default;

    static Result<InstanceSpecifier> Create(StringView metaModelIdentifier) {

        return Result<InstanceSpecifier>::FromValue(
            InstanceSpecifier(metaModelIdentifier));
    }
};
}  // namespace core

namespace crypto {

using CryptoAlgId       = std::uint64_t;
using ReadOnlyMemRegion = ara::core::Span<const std::uint8_t>;

const CryptoAlgId kAlgIdUndefined = 0u;

enum class CryptoErrc : ara::core::ErrorDomain::CodeType
{
    kNoError          = 0x0000,
    kErrorClass       = 0x1000000,
    kErrorSubClass    = 0x10000,
    kErrorSubSubClass = 0x100,

    kResourceFault        = 1 * kErrorClass,
    kBusyResource         = kResourceFault + 1,
    kInsufficientResource = kResourceFault + 2,
    kUnreservedResource   = kResourceFault + 3,
    kModifiedResource     = kResourceFault + 4,

    kLogicFault            = 2 * kErrorClass,
    kInvalidArgument       = kLogicFault + 1 * kErrorSubClass,
    kUnknownIdentifier     = kInvalidArgument + 1,
    kInsufficientCapacity  = kInvalidArgument + 2,
    kInvalidInputSize      = kInvalidArgument + 3,
    kIncompatibleArguments = kInvalidArgument + 4,
    kInOutBuffersIntersect = kInvalidArgument + 5,
    kBelowBoundary         = kInvalidArgument + 6,
    kAboveBoundary         = kInvalidArgument + 7,
    kAuthTagNotValid       = kInvalidArgument + 8,

    kUnsupported = kInvalidArgument + 1 * kErrorSubSubClass,

    kInvalidUsageOrder     = kLogicFault + 2 * kErrorSubClass,
    kUninitializedContext  = kInvalidUsageOrder + 1,
    kProcessingNotStarted  = kInvalidUsageOrder + 2,
    kProcessingNotFinished = kInvalidUsageOrder + 3,

    kRuntimeFault        = 3 * kErrorClass,
    kUnsupportedFormat   = kRuntimeFault + 1,
    kBruteForceRisk      = kRuntimeFault + 2,
    kContentRestrictions = kRuntimeFault + 3,
    kBadObjectReference  = kRuntimeFault + 4,
    kContentDuplication  = kRuntimeFault + 6,

    kUnexpectedValue    = kRuntimeFault + 1 * kErrorSubClass,
    kIncompatibleObject = kUnexpectedValue + 1,
    kIncompleteArgState = kUnexpectedValue + 2,
    kEmptyContainer     = kUnexpectedValue + 3,
    kMissingArgument    = kUnexpectedValue + 4,

    kBadObjectType = kUnexpectedValue + 1 * kErrorSubSubClass,

    kUsageViolation = kRuntimeFault + 2 * kErrorSubClass,

    kAccessViolation = kRuntimeFault + 3 * kErrorSubClass,
};

class CryptoErrorDomain final : public ara::core::ErrorDomain
{
    constexpr static core::ErrorDomain::IdType kId = 0x8000000000000801;

public:
    using Errc = CryptoErrc;

    constexpr CryptoErrorDomain() noexcept : ara::core::ErrorDomain{kId} {}

    const char* Name() const noexcept override { return "Crypto"; }

    const char*
    Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const kCode = static_cast<Errc>(errorCode);

        const char* message = nullptr;

        switch (kCode) {
            case Errc::kNoError:
                message = "No error!";
                break;
            case Errc::kErrorSubClass:
            case Errc::kErrorSubSubClass:
                message = "Reserved id!";
                break;
            case Errc::kResourceFault:
                message = "Generic resource fault!";
                break;
            case Errc::kBusyResource:
                message = "Specified resource is busy!";
                break;
            case Errc::kInsufficientResource:
                message = "Insufficient capacity of specified resource!";
                break;
            case Errc::kUnreservedResource:
                message = "Specified resource was not reserved!";
                break;
            case Errc::kModifiedResource:
                message = "Specified resource has been modified!";
                break;
            case Errc::kLogicFault:
                message = "Generic logic fault!";
                break;
            case Errc::kInvalidArgument:
                message = "An invalid argument value is provided!";
                break;
            case Errc::kUnknownIdentifier:
                message = "Unknown identifier is provided!";
                break;
            case Errc::kInsufficientCapacity:
                message = "Insufficient capacity of the output buffer!";
                break;
            case Errc::kInvalidInputSize:
                message = "Invalid size of an input buffer!";
                break;
            case Errc::kIncompatibleArguments:
                message = "Provided values of arguments are incompatible!";
                break;
            case Errc::kInOutBuffersIntersect:
                message = "Input and output buffers are intersect!";
                break;
            case Errc::kBelowBoundary:
                message = "Provided value is below the lower boundary!";
                break;
            case Errc::kAboveBoundary:
                message = "Provided value is above the upper boundary!";
                break;
            case Errc::kAuthTagNotValid:
                message = "Provided authentication-tag cannot be verified!";
                break;
            case Errc::kUnsupported:
                message =
                    "Unsupported request (due to limitations of the "
                    "implementation)!";
                break;
            case Errc::kInvalidUsageOrder:
                message = "Invalid usage order of the interface!";
                break;
            case Errc::kUninitializedContext:
                message = "Context of the interface was not initialized!";
                break;
            case Errc::kProcessingNotStarted:
                message = "Data processing was not started yet!";
                break;
            case Errc::kProcessingNotFinished:
                message = "Data processing was not finished yet!";
                break;
            case Errc::kRuntimeFault:
                message = "Generic runtime fault!";
                break;
            case Errc::kUnsupportedFormat:
                message =
                    "Unsupported serialization format for this object type!";
                break;
            case Errc::kBruteForceRisk:
                message =
                    "Operation is prohibitted due to a risk of a brute force "
                    "attack!";
                break;
            case Errc::kContentRestrictions:
                message =
                    "The operation violates content restrictions of the target "
                    "container!";
                break;
            case Errc::kBadObjectReference:
                message = "Incorrect reference between objects!";
                break;
            case Errc::kContentDuplication:
                message =
                    "Provided content already exists in the target storage!";
                break;
            case Errc::kUnexpectedValue:
                message = "Unexpected value of an argument is provided!";
                break;
            case Errc::kIncompatibleObject:
                message =
                    "The provided object is incompatible with requested "
                    "operation or its configuration!";
                break;
            case Errc::kIncompleteArgState:
                message = "Incomplete state of an argument!";
                break;
            case Errc::kEmptyContainer:
                message = "Specified container is empty!";
                break;
            case Errc::kMissingArgument:
                message = "Expected argument, but none provided!";
                break;
            case Errc::kBadObjectType:
                message = "Provided object has unexpected type!";
                break;
            case Errc::kUsageViolation:
                message = "Violation of allowed usage for the object!";
                break;
            case Errc::kAccessViolation:
                message = "Access rights violation!";
                break;
            default:
                message = "Unknown error!";
                break;
        }

        return message;
    }

    void ThrowAsException(const ara::core::ErrorCode&) const override {}
};

namespace internal {
constexpr CryptoErrorDomain g_cryptoErrorDomain;
}

inline constexpr const ara::core::ErrorDomain& GetCryptoErrorDomain() noexcept
{
    return internal::g_cryptoErrorDomain;
}

inline constexpr ara::core::ErrorCode
MakeErrorCode(CryptoErrorDomain::Errc code,
              ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<core::ErrorDomain::CodeType>(code),
                                GetCryptoErrorDomain(), data);
}

class Serializable : public ::bosch::vrte::ucm::mock::Sequence
{
public:
    virtual ~Serializable() noexcept             = default;
    Serializable& operator=(const Serializable&) = default;
    Serializable& operator=(Serializable&&)      = default;

    Serializable(const Serializable&)         = default;
    Serializable(Serializable&&)              = default;
    Serializable()                            = default;
    using FormatId                            = std::uint32_t;
    static const FormatId kFormatDefault      = 0;
    static const FormatId kFormatRawValueOnly = 1;
    static const FormatId kFormatDerEncoded   = 2;
    static const FormatId kFormatPemEncoded   = 3;
    virtual ara::core::Result<ara::core::Vector<ara::core::Byte>>
    ExportPublicly(FormatId) const noexcept
    {
        return pop<ara::core::Result<ara::core::Vector<ara::core::Byte>>>();
    }
};

struct IOInterface
{
    using Uptr = std::unique_ptr<IOInterface>;

    virtual ~IOInterface() = default;
};

namespace cryp {

class RestrictedUseObject : protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    using Uptrc = std::unique_ptr<RestrictedUseObject>;
};

class CryptoPrimitiveId : protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    virtual ~CryptoPrimitiveId() noexcept = default;

    CryptoPrimitiveId& operator=(const CryptoPrimitiveId& other) = default;

    CryptoPrimitiveId& operator=(CryptoPrimitiveId&& other) = default;

    CryptoPrimitiveId(const CryptoPrimitiveId& other) = default;
    CryptoPrimitiveId(CryptoPrimitiveId&& other)      = default;
    CryptoPrimitiveId()                               = default;

    using AlgId = CryptoAlgId;

    using Uptr = std::unique_ptr<CryptoPrimitiveId>;

    using Uptrc = std::unique_ptr<const CryptoPrimitiveId>;

    const ara::core::StringView GetPrimitiveName() const noexcept
    {
        return pop<const ara::core::StringView>();
    }

    AlgId GetPrimitiveId() const noexcept { return pop<AlgId>(); }
};

class Signature : protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    using Uptrc = std::unique_ptr<const Signature>;

    CryptoPrimitiveId::AlgId GetHashAlgId() const noexcept
    {
        return pop<CryptoPrimitiveId::AlgId>();
    }

    std::size_t GetRequiredHashSize() const noexcept
    {
        return pop<std::size_t>();
    }
};

class DigestService : protected ::bosch::vrte::ucm::mock::Sequence
{

public:
    using Uptr = std::unique_ptr<DigestService>;

    DigestService()          = default;
    virtual ~DigestService() = default;

    virtual std::size_t GetDigestSize() { return pop<std::size_t>(); }
};

class HashFunctionCtx : protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    using Uptr = std::unique_ptr<HashFunctionCtx>;

    HashFunctionCtx() = default;

    virtual ~HashFunctionCtx() = default;

    virtual ::ara::core::Result<void> Start() noexcept(false)
    {
        bool return_val{pop<bool>()};
        if (return_val) {
            return ::ara::core::Result<void>();
        }
        return ::ara::core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kAccessViolation, 0U));
    }

    virtual ::ara::core::Result<void> Update(ReadOnlyMemRegion) noexcept(false)
    {
        bool return_val{pop<bool>()};
        if (return_val) {
            return ::ara::core::Result<void>();
        }
        return ::ara::core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kAccessViolation, 0U));
    }

    virtual ::ara::core::Result<void> Process(ReadOnlyMemRegion) noexcept(false)
    {
        bool return_val{pop<bool>()};
        if (return_val) {
            return ::ara::core::Result<void>();
        }
        return ::ara::core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kAccessViolation, 0U));
    }

    virtual ::ara::core::Result<::ara::core::Vector<::ara::core::Byte>> Finish()
    {
        bool return_val{pop<bool>()};
        if (return_val) {
            return pop<
                ::ara::core::Result<::ara::core::Vector<::ara::core::Byte>>>();
        }
        return ::ara::core::Result<::ara::core::Vector<::ara::core::Byte>>::
            FromError(
                MakeErrorCode(CryptoErrorDomain::Errc::kAccessViolation, 0U));
    }

    virtual ara::core::Result<::ara::core::Vector<::ara::core::Byte>>
    GetDigest()
    {
        return pop<ara::core::Result<::ara::core::Vector<::ara::core::Byte>>>();
    }

    virtual DigestService::Uptr GetDigestService()
    {
        return pop<DigestService::Uptr>();
    }
};

class PublicKey : protected ::bosch::vrte::ucm::mock::Sequence
{

public:
    using Uptrc = std::unique_ptr<PublicKey>;

    PublicKey()          = default;
    virtual ~PublicKey() = default;
};

class VerifierPublicCtx : protected ::bosch::vrte::ucm::mock::Sequence
{
public:
    using Uptr = std::unique_ptr<VerifierPublicCtx>;

    virtual ~VerifierPublicCtx() = default;

    virtual ara::core::Result<bool>
    Verify(ReadOnlyMemRegion, ReadOnlyMemRegion) noexcept
    {
        return pop<ara::core::Result<bool>>();
    }

    virtual ara::core::Result<void> SetKey(const PublicKey&) noexcept
    {
        bool return_val{pop<bool>()};
        if (return_val) {
            return ::ara::core::Result<void>();
        }
        return ::ara::core::Result<void>::FromError(
            MakeErrorCode(CryptoErrorDomain::Errc::kAccessViolation, 0U));
    }

    virtual ara::core::Result<bool>
    VerifyPrehashed(long unsigned int&, ara::crypto::ReadOnlyMemRegion&,
                    const ara::crypto::cryp::Signature&) const noexcept
    {
        return pop<ara::core::Result<bool>>();
    }

    virtual ara::core::Result<bool>
    VerifyPrehashed(const HashFunctionCtx&,
                    const std::vector<uint8_t>) const noexcept
    {
        return pop<ara::core::Result<bool>>();
    }
};

struct CryptoProvider : protected ::bosch::vrte::ucm::mock::Sequence
{
    using AlgId = ::ara::core::StringView;
    using Uptr  = std::unique_ptr<CryptoProvider>;

    virtual ~CryptoProvider() = default;

    virtual ara::core::Result<HashFunctionCtx::Uptr>
    CreateHashFunctionCtx(CryptoAlgId) noexcept
    {
        // work-around for pwi 24602
        return pop<ara::core::Result<HashFunctionCtx::Uptr>&&>();
    }

    virtual ara::core::Result<HashFunctionCtx::Uptr>
    CreateHashFunctionCtx(AlgId) noexcept
    {
        // work-around for pwi 24602
        return pop<ara::core::Result<HashFunctionCtx::Uptr>&&>();
    }

    virtual ara::core::Result<VerifierPublicCtx::Uptr>
    CreateVerifierPublicCtx(AlgId) noexcept
    {
        // work-around for pwi 24602
        return pop<ara::core::Result<VerifierPublicCtx::Uptr>&&>();
    }

    virtual ara::core::Result<VerifierPublicCtx::Uptr>
    CreateVerifierPublicCtx(CryptoAlgId) noexcept
    {
        // work-around for pwi 24602
        return pop<ara::core::Result<VerifierPublicCtx::Uptr>&&>();
    }

    virtual ara::core::Result<PublicKey::Uptrc>
    LoadPublicKey(const IOInterface&) noexcept
    {
        // work-around for pwi 24602
        return pop<ara::core::Result<PublicKey::Uptrc>&&>();
    }

    virtual AlgId ConvertToAlgId(::ara::core::StringView) { return "dummy"; }

    ara::core::Result<ara::crypto::cryp::Signature::Uptrc>
    CreateSignature(ara::crypto::CryptoAlgId&, std::vector<uint8_t>&,
                    ara::crypto::cryp::PublicKey&, long unsigned int&) noexcept
    {
        return pop<ara::core::Result<ara::crypto::cryp::Signature::Uptrc>&&>();
    }
};

}  // namespace cryp

namespace keys {

struct KeySlot : protected ::bosch::vrte::ucm::mock::Sequence
{
    using AlgId = ::ara::core::StringView;
    using Uptr  = std::unique_ptr<KeySlot>;

    virtual ~KeySlot() = default;

    virtual ara::core::Result<IOInterface::Uptr> Open(bool, bool) noexcept
    {
        return pop<ara::core::Result<IOInterface::Uptr>&&>();
    }
};

struct KeyStorageProvider : protected ::bosch::vrte::ucm::mock::Sequence
{
    using Uptr = std::unique_ptr<KeyStorageProvider>;

    virtual ~KeyStorageProvider() = default;

    virtual ara::core::Result<KeySlot::Uptr>
    LoadKeySlot(ara::core::InstanceSpecifier&) noexcept
    {
        return pop<ara::core::Result<KeySlot::Uptr>&&>();
    }
};

}  // namespace keys

namespace x509 {
class X509PublicKeyInfo;

class Certificate : public ::bosch::vrte::ucm::mock::Sequence
{
public:
    using Uptr = std::unique_ptr<Certificate>;

    using Uptrc = std::unique_ptr<const Certificate>;

    enum class Status : std::uint32_t
    {
        /// The certificate is valid
        kValid = 0,
        /// The certificate is invalid
        kInvalid = 1,
        /// Status of the certificate is unknown yet
        kUnknown = 2,
        /// The certificate has correct signature,
        /// 	but the ECU has no a root of trust for this certificate
        kNoTrust = 3,
        /// The certificate has correct signature,
        ///		but it is already expired (its validity period has ended)
        kExpired = 4,
        /// The certificate has correct signature,
        ///		but its validity period is not started yet
        kFuture = 5
    };

    Certificate() = default;

    const ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>
    SubjectPubKey(cryp::CryptoProvider::Uptr) const noexcept
    {
        return pop<ara::core::Result<
            std::reference_wrapper<const X509PublicKeyInfo>>>();
    }

    ara::core::Result<ara::core::Vector<ara::core::Byte>> SubjectKeyId(){
        return pop<ara::core::Result<ara::core::Vector<ara::core::Byte>>>();
    }
    ara::core::Result<ara::core::Vector<ara::core::Byte>> AuthorityKeyId(){
        return pop<ara::core::Result<ara::core::Vector<ara::core::Byte>>>();
    }
};

class X509Provider : public ::bosch::vrte::ucm::mock::Sequence
{
public:
    using Uptr = std::unique_ptr<X509Provider>;

    using StorageIndex = std::size_t;

    static const StorageIndex kInvalidIndex = static_cast<std::size_t>(-1LL);

    virtual ~X509Provider() noexcept = default;

    X509Provider& operator=(const X509Provider&) = default;

    X509Provider& operator=(X509Provider&&) = default;

    virtual ara::core::Result<Certificate::Uptr>
    ParseCert(ReadOnlyMemRegion, Serializable::FormatId) noexcept
    {
        return pop<ara::core::Result<Certificate::Uptr>&&>();
    }

    virtual Certificate::Status
    VerifyCertChain(ara::core::Span<const Certificate::Uptr>,
                    Certificate::Uptr) const noexcept
    {
        return pop<Certificate::Status>();
    }

    virtual ara::core::Result<Certificate::Uptr>
    LoadCertificate(ara::core::InstanceSpecifier&) noexcept
    {
        return pop<ara::core::Result<Certificate::Uptr>&&>();
    }
};

class X509PublicKeyInfo : public ::bosch::vrte::ucm::mock::Sequence
{

public:
    using Uptrc = std::unique_ptr<const X509PublicKeyInfo>;

    ara::crypto::cryp::CryptoPrimitiveId::Uptrc GetAlgorithmId()
    {
        return pop<ara::crypto::cryp::CryptoPrimitiveId::Uptrc>();
    }

    std::size_t GetRequiredHashSize() const noexcept
    {
        return pop<std::size_t>();
    }

    CryptoAlgId GetRequiredHashAlgId() const noexcept
    {
        return pop<CryptoAlgId>();
    }

    std::size_t GetSignatureSize() const noexcept { return pop<std::size_t>(); }

    ara::core::Result<ara::crypto::cryp::PublicKey::Uptrc>
    GetPublicKey() const noexcept
    {
        return pop<ara::core::Result<cryp::PublicKey::Uptrc>&&>();
    }

    bool IsSameKey(const ara::crypto::cryp::PublicKey&) const noexcept
    {
        return pop<bool>();
    }
};

}  // namespace x509

inline cryp::CryptoProvider::Uptr
LoadCryptoProvider(const ara::core::InstanceSpecifier&) noexcept
{
    return ::bosch::vrte::ucm::mock::Sequence::pop<
        cryp::CryptoProvider::Uptr>();
}

inline keys::KeyStorageProvider::Uptr LoadKeyStorageProvider() noexcept
{
    return ::bosch::vrte::ucm::mock::Sequence::pop<
        keys::KeyStorageProvider::Uptr>();
}

inline ara::crypto::x509::X509Provider::Uptr LoadX509Provider() noexcept
{
    return ::bosch::vrte::ucm::mock::Sequence::pop<
        ara::crypto::x509::X509Provider::Uptr>();
}

}  // namespace crypto
}  // namespace ara

#endif  // UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_MOCK_ARA_CRYPTO_H_
