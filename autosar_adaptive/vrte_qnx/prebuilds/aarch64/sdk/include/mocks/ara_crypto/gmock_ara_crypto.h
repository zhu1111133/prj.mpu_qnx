//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/mocks/ara_crypto/gmock_ara_crypto.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_GMOCK_ARA_CRYPTO_H_
#define UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_GMOCK_ARA_CRYPTO_H_

#include <ara/core/span.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

#include "ucm/lib/ara/ara_types.h"

#include "gmock/gmock.h"

namespace ara {
namespace core {

class InstanceSpecifier_Mock;
using InstanceSpecifier_NiceMock = ::testing::NiceMock<InstanceSpecifier_Mock>;
class InstanceSpecifier
{
public:
    InstanceSpecifier(StringView) {}
    ~InstanceSpecifier() = default;

    InstanceSpecifier(const InstanceSpecifier& ) = default;
    InstanceSpecifier(InstanceSpecifier&& ) noexcept = default;

    InstanceSpecifier& operator=(const InstanceSpecifier&)  = default;
    InstanceSpecifier& operator=(InstanceSpecifier&&) = default;

    static Result<InstanceSpecifier> Create(StringView metaModelIdentifier);


};

extern std::unique_ptr<InstanceSpecifier_NiceMock> instance_specifier_mock;

class InstanceSpecifier_Mock{
public:
    MOCK_METHOD(Result<InstanceSpecifier>, Create, (StringView metaModelIdentifier), ());
};

inline Result<InstanceSpecifier> InstanceSpecifier::Create(StringView metaModelIdentifier){
    return instance_specifier_mock->Create(metaModelIdentifier);
}

//std::unique_ptr<testing::NiceMock<InstanceSpecifier_Mock>> InstanceSpecifier::mock{std::make_unique<InstanceSpecifier_NiceMock>()};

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

class Serializable_Mock
{
public:
    virtual ~Serializable_Mock() noexcept          = default;
    using FormatId                            = std::uint32_t;
    static const FormatId kFormatDefault      = 0;
    static const FormatId kFormatRawValueOnly = 1;
    static const FormatId kFormatDerEncoded   = 2;
    static const FormatId kFormatPemEncoded   = 3;
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>, ExportPublicly, (FormatId id), (const, noexcept) );

    Serializable_Mock(){
        using ::testing::_;
        using ::testing::Return;
        ON_CALL(*this, ExportPublicly(_)).WillByDefault(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>{}));
    }
};
using Serializable = ::testing::NiceMock<Serializable_Mock>;


struct IOInterface
{
    using Uptr = std::unique_ptr<IOInterface>;

    virtual ~IOInterface() = default;
};

namespace cryp {

class CryptoPrimitiveId_Mock;
class Signature_Mock;
class DigestService_Mock;
class HashFunctionCtx_Mock;
//class PublicKey_Mock;
class VerifierPublicCtx_Mock;
class CryptoProvider_Mock;

using CryptoPrimitiveId = ::testing::NiceMock<CryptoPrimitiveId_Mock>;
using Signature = ::testing::NiceMock<Signature_Mock>;
using DigestService = ::testing::NiceMock<DigestService_Mock>;
using HashFunctionCtx = ::testing::NiceMock<HashFunctionCtx_Mock>;
//using PublicKey = ::testing::NiceMock<PublicKey_Mock>;
using VerifierPublicCtx = ::testing::NiceMock<VerifierPublicCtx_Mock>;
using CryptoProvider = ::testing::NiceMock<CryptoProvider_Mock>;

class RestrictedUseObject
{
public:
    using Uptrc = std::unique_ptr<RestrictedUseObject>;
};

class CryptoPrimitiveId_Mock
{
public:
    virtual ~CryptoPrimitiveId_Mock() noexcept = default;
    //CryptoPrimitiveId()                   = default;

    using AlgId = CryptoAlgId;
    using Uptr  = std::unique_ptr<CryptoPrimitiveId>;
    using Uptrc = std::unique_ptr<const CryptoPrimitiveId>;

    MOCK_METHOD((const ara::core::StringView), GetPrimitiveName, (), (const, noexcept));
    MOCK_METHOD(AlgId, GetPrimitiveId, (), (const, noexcept));

    CryptoPrimitiveId_Mock() {
        using ::testing::_;
        using ::testing::Return;
        ON_CALL(*this, GetPrimitiveName()).WillByDefault(Return(ara::core::StringView{}));
        ON_CALL(*this, GetPrimitiveId()).WillByDefault(Return(AlgId{}));
    }
};

class Signature_Mock
{
public:
    using Uptrc = std::unique_ptr<const Signature>;

    MOCK_METHOD(CryptoPrimitiveId::AlgId, GetHashAlgId, (), (const, noexcept));
    MOCK_METHOD(std::size_t, GetRequiredHashSize, (), (const, noexcept));

    Signature_Mock() {
        using ::testing::_;
        using ::testing::Return;
        ON_CALL(*this, GetHashAlgId()).WillByDefault(Return(CryptoPrimitiveId::AlgId{}));
        ON_CALL(*this, GetRequiredHashSize()).WillByDefault(Return(std::size_t{}));
    }
};

class DigestService_Mock
{

public:
    using Uptr = std::unique_ptr<DigestService>;

    DigestService_Mock() {
        using ::testing::_;
        using ::testing::Return;
        ON_CALL(*this, GetDigestSize()).WillByDefault(Return(std::size_t{}));
    }

    virtual ~DigestService_Mock() = default;

    MOCK_METHOD(std::size_t, GetDigestSize, (), ());
};

class HashFunctionCtx_Mock
{
public:
    using Uptr = std::unique_ptr<HashFunctionCtx>;

    virtual ~HashFunctionCtx_Mock() = default;

    HashFunctionCtx_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        ON_CALL(*this, Start()).WillByDefault(Return(::ara::core::Result<void>{}));
        ON_CALL(*this, Update(_)).WillByDefault(Return(::ara::core::Result<void>{}));
        ON_CALL(*this, Process(_)).WillByDefault(Return(::ara::core::Result<void>{}));
        ON_CALL(*this, Finish()).WillByDefault(Return(::ara::core::Result<::ara::core::Vector<::ara::core::Byte>>{}));
        ON_CALL(*this, GetDigest()).WillByDefault(Return(::ara::core::Result<::ara::core::Vector<::ara::core::Byte>>{}));
        ON_CALL(*this, GetDigestService()).WillByDefault(Return(ByMove(DigestService::Uptr{})));
    }

    MOCK_METHOD(::ara::core::Result<void>, Start, (), ());
    MOCK_METHOD(::ara::core::Result<void>, Update, (ReadOnlyMemRegion m), ());
    MOCK_METHOD(::ara::core::Result<void>, Process, (ReadOnlyMemRegion m), ());
    MOCK_METHOD(::ara::core::Result<::ara::core::Vector<::ara::core::Byte>>,
                Finish, (), ());
    MOCK_METHOD(ara::core::Result<::ara::core::Vector<::ara::core::Byte>>,
                GetDigest, (), ());
    MOCK_METHOD(DigestService::Uptr, GetDigestService, (), ());
};

class PublicKey
{

public:
    using Uptrc = std::unique_ptr<PublicKey>;

    PublicKey()          = default;
    virtual ~PublicKey() = default;
};

class VerifierPublicCtx_Mock
{
public:
    using Uptr = std::unique_ptr<VerifierPublicCtx>;

    VerifierPublicCtx_Mock() {
        using ::testing::_;
        using ::testing::Return;
        ON_CALL(*this, SetKey(_)).WillByDefault(Return(::ara::core::Result<void>{}));
        ON_CALL(*this, Verify(_, _)).WillByDefault(Return(::ara::core::Result<bool>{}));
        ON_CALL(*this, VerifyPrehashed(_, _, _)).WillByDefault(Return(::ara::core::Result<bool>{}));
        ON_CALL(*this, VerifyPrehashed(_, _)).WillByDefault(Return(::ara::core::Result<bool>{}));
    }

    virtual ~VerifierPublicCtx_Mock() = default;

    MOCK_METHOD(ara::core::Result<void>, SetKey, (const PublicKey& pk), (noexcept));
    MOCK_METHOD(ara::core::Result<bool>, Verify, (ReadOnlyMemRegion m1, ReadOnlyMemRegion m2), (noexcept));
    MOCK_METHOD(ara::core::Result<bool>, VerifyPrehashed, (long unsigned int& a, ara::crypto::ReadOnlyMemRegion& ctx, const ara::crypto::cryp::Signature& sig), (const, noexcept));
    MOCK_METHOD(ara::core::Result<bool>, VerifyPrehashed, (const HashFunctionCtx& ctx, const std::vector<uint8_t> data), (const, noexcept));
};

class CryptoProvider_Mock
{
public:
    using AlgId = ::ara::core::StringView;
    using Uptr  = std::unique_ptr<CryptoProvider>;


    virtual ~CryptoProvider_Mock() = default;

    MOCK_METHOD(ara::core::Result<HashFunctionCtx::Uptr>, CreateHashFunctionCtx,
                (CryptoAlgId caid), (noexcept));
    MOCK_METHOD(ara::core::Result<HashFunctionCtx::Uptr>, CreateHashFunctionCtx,
                (AlgId aid), (noexcept));
    MOCK_METHOD(ara::core::Result<VerifierPublicCtx::Uptr>,
                CreateVerifierPublicCtx, (AlgId aid), (noexcept));
    MOCK_METHOD(ara::core::Result<VerifierPublicCtx::Uptr>,
                CreateVerifierPublicCtx, (CryptoAlgId caid), (noexcept));
    MOCK_METHOD(ara::core::Result<PublicKey::Uptrc>, LoadPublicKey,
                (const IOInterface&), (noexcept));
    MOCK_METHOD(AlgId, ConvertToAlgId, (::ara::core::StringView));
    MOCK_METHOD(ara::core::Result<ara::crypto::cryp::Signature::Uptrc>,
                CreateSignature,
                (ara::crypto::CryptoAlgId&, std::vector<uint8_t>&,
                 ara::crypto::cryp::PublicKey&, long unsigned int&),
                (noexcept));

    CryptoProvider_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        using ::testing::An;
        ON_CALL(*this, CreateHashFunctionCtx(An<CryptoAlgId>())).WillByDefault(Return(ByMove(::ara::core::Result<HashFunctionCtx::Uptr>{})));
        ON_CALL(*this, CreateHashFunctionCtx(An<AlgId>())).WillByDefault(Return(ByMove(::ara::core::Result<HashFunctionCtx::Uptr>{})));
        ON_CALL(*this, CreateVerifierPublicCtx(An<CryptoAlgId>())).WillByDefault(Return(ByMove(::ara::core::Result<VerifierPublicCtx::Uptr>{})));
        ON_CALL(*this, CreateVerifierPublicCtx(An<AlgId>())).WillByDefault(Return(ByMove(::ara::core::Result<VerifierPublicCtx::Uptr>{})));
        ON_CALL(*this, LoadPublicKey(_)).WillByDefault(Return(ByMove(::ara::core::Result<PublicKey::Uptrc>{})));
        ON_CALL(*this, ConvertToAlgId(_)).WillByDefault(Return(AlgId{}));
        ON_CALL(*this, CreateSignature(_, _, _, _)).WillByDefault(Return(ByMove(::ara::core::Result<ara::crypto::cryp::Signature::Uptrc>{})));
    }
};
}// namespace cryp

namespace keys {

struct KeySlot_Mock;
struct KeyStorageProvider_Mock;

using KeySlot = ::testing::NiceMock<KeySlot_Mock>;
using KeyStorageProvider = ::testing::NiceMock<KeyStorageProvider_Mock>;

struct KeySlot_Mock
{
    using AlgId = ::ara::core::StringView;
    using Uptr  = std::unique_ptr<KeySlot>;

    KeySlot_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        ON_CALL(*this, Open(_, _)).WillByDefault(Return(ByMove(ara::core::Result<IOInterface::Uptr>{})));
    }

    virtual ~KeySlot_Mock() = default;

    MOCK_METHOD(ara::core::Result<IOInterface::Uptr>, Open, (bool, bool), (noexcept));
};

struct KeyStorageProvider_Mock
{
    using Uptr = std::unique_ptr<KeyStorageProvider>;

    KeyStorageProvider_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        ON_CALL(*this, LoadKeySlot(_)).WillByDefault(Return(ByMove(ara::core::Result<KeySlot::Uptr>{})));
    }

    virtual ~KeyStorageProvider_Mock() = default;

    MOCK_METHOD((ara::core::Result<KeySlot::Uptr>), LoadKeySlot, (ara::core::InstanceSpecifier&), (noexcept));
};

}  // namespace keys

namespace x509 {
class X509PublicKeyInfo_Mock;
class X509Provider_Mock;
class Certificate_Mock;

using X509PublicKeyInfo = ::testing::NiceMock<X509PublicKeyInfo_Mock>;
using Certificate = ::testing::NiceMock<Certificate_Mock>;
using X509Provider = ::testing::NiceMock<X509Provider_Mock>;

class X509PublicKeyInfo_Mock
{
public:
    using Uptrc = std::unique_ptr<const X509PublicKeyInfo>;

    X509PublicKeyInfo_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        ON_CALL(*this, GetAlgorithmId()).WillByDefault(Return(ByMove(ara::crypto::cryp::CryptoPrimitiveId::Uptrc{})));
        ON_CALL(*this, GetRequiredHashSize()).WillByDefault(Return(std::size_t{}));
        ON_CALL(*this, GetRequiredHashAlgId()).WillByDefault(Return(CryptoAlgId{}));
        ON_CALL(*this, GetSignatureSize()).WillByDefault(Return(std::size_t{}));
        ON_CALL(*this, GetPublicKey()).WillByDefault(Return(ByMove(ara::core::Result<ara::crypto::cryp::PublicKey::Uptrc>{})));
        ON_CALL(*this, IsSameKey(_)).WillByDefault(Return(bool{}));
    }

    MOCK_METHOD(ara::crypto::cryp::CryptoPrimitiveId::Uptrc, GetAlgorithmId, (), (const, noexcept));
    MOCK_METHOD(std::size_t, GetRequiredHashSize, (), (const, noexcept));
    MOCK_METHOD(CryptoAlgId, GetRequiredHashAlgId, (), (const, noexcept));
    MOCK_METHOD(std::size_t, GetSignatureSize, (), (const, noexcept));
    MOCK_METHOD(ara::core::Result<ara::crypto::cryp::PublicKey::Uptrc>, GetPublicKey, (), (const, noexcept));
    MOCK_METHOD(bool, IsSameKey, (const ara::crypto::cryp::PublicKey&), (const, noexcept));
};

class Certificate_Mock
{
private :
    const X509PublicKeyInfo x509PublicKeyInfo_{};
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

    Certificate_Mock() {
        using ::testing::_;
        using ::testing::Return;
        ON_CALL(*this, SubjectPubKey(_)).WillByDefault(Return(ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>{x509PublicKeyInfo_}));
        ON_CALL(*this, SubjectKeyId()).WillByDefault(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>{}));
        ON_CALL(*this, AuthorityKeyId()).WillByDefault(Return(ara::core::Result<ara::core::Vector<ara::core::Byte>>{}));
    }

    MOCK_METHOD((ara::core::Result<std::reference_wrapper<const X509PublicKeyInfo>>), SubjectPubKey, (cryp::CryptoProvider::Uptr), (const, noexcept));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::Byte>>), SubjectKeyId, (), (const, noexcept));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::Byte>>), AuthorityKeyId, (), (const, noexcept));
};

class X509Provider_Mock
{
public:
    using Uptr = std::unique_ptr<X509Provider>;

    using StorageIndex = std::size_t;

    static const StorageIndex kInvalidIndex = static_cast<std::size_t>(-1LL);

    virtual ~X509Provider_Mock() noexcept = default;

    X509Provider_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        ON_CALL(*this, ParseCert(_, _)).WillByDefault(Return(ByMove(ara::core::Result<Certificate::Uptr>{})));
        ON_CALL(*this, VerifyCertChain(_, _)).WillByDefault(Return(Certificate::Status::kUnknown));
        ON_CALL(*this, LoadCertificate(_)).WillByDefault(Return(ByMove(ara::core::Result<Certificate::Uptr>{})));
    }

    MOCK_METHOD((ara::core::Result<Certificate::Uptr>), ParseCert, (ReadOnlyMemRegion, Serializable::FormatId), (noexcept));
    MOCK_METHOD(Certificate::Status, VerifyCertChain, (ara::core::Span<const Certificate::Uptr>, Certificate::Uptr), (const, noexcept));
    MOCK_METHOD((ara::core::Result<Certificate::Uptr>), LoadCertificate, (ara::core::InstanceSpecifier&), (noexcept));
};

}  // namespace x509


struct Crypto_Mock{
    MOCK_METHOD(cryp::CryptoProvider::Uptr, LoadCryptoProvider, (const ara::core::InstanceSpecifier&), (noexcept));
    MOCK_METHOD(keys::KeyStorageProvider::Uptr, LoadKeyStorageProvider, (), (noexcept));
    MOCK_METHOD(ara::crypto::x509::X509Provider::Uptr, LoadX509Provider, (), (noexcept));

    Crypto_Mock() {
        using ::testing::_;
        using ::testing::Return;
        using ::testing::ByMove;
        ON_CALL(*this, LoadCryptoProvider(_)).WillByDefault(Return(ByMove(cryp::CryptoProvider::Uptr{})));
        ON_CALL(*this, LoadKeyStorageProvider()).WillByDefault(Return(ByMove(keys::KeyStorageProvider::Uptr{})));
        ON_CALL(*this, LoadX509Provider()).WillByDefault(Return(ByMove(ara::crypto::x509::X509Provider::Uptr{})));
    }
};

using Crypto_NiceMock = ::testing::NiceMock<Crypto_Mock>;

extern std::unique_ptr<Crypto_NiceMock> crypto_mock;

inline cryp::CryptoProvider::Uptr
LoadCryptoProvider(const ara::core::InstanceSpecifier& is) noexcept
{
    return crypto_mock->LoadCryptoProvider(is);
}

inline keys::KeyStorageProvider::Uptr LoadKeyStorageProvider() noexcept
{
    return crypto_mock->LoadKeyStorageProvider();
}

inline ara::crypto::x509::X509Provider::Uptr LoadX509Provider() noexcept
{
    return crypto_mock->LoadX509Provider();
}

}  // namespace crypto
}  // namespace ara

#endif  // UCM_AAP_PROCESSING_VRTE_TESTS_VRTE_UT_MOCKS_ARA_CRYPTO_GMOCK_ARA_CRYPTO_H_
