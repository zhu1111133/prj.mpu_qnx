//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#ifndef _CRYPTO_API_IPC_INC_IPCCOMMONTYPES_HPP_
#define _CRYPTO_API_IPC_INC_IPCCOMMONTYPES_HPP_

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>

#include "CryptoProvidersIds.hpp"
#include "IpcErrorCode.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "ara/crypto/keys/key_slot_content_props.h"
#include "guid.hpp"
#include "ipcConfig.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
enum class CtxID : uint16_t
{
    Invalid = 0U,

    RngCtx,
    HashFuncCtx,
    SignerCtx,
    VerifierCtx,
    CryptoProvider,
    KeySlot,
    KeyDerivFuncCtx,
    KeyAgreeCtx,
    BlockCipherCtx,
    StreamCipherCtx,
    KeyWrapperCtx,
    EncryptorPublicCtx,
    DecryptorPrivateCtx,
    MacCtx,
    SigEncodeCtx,
    MsgRecoveryCtx,
    KeyEncapsulatorCtx,
    KeyDecapsulatorCtx,
    AuthCipherCtx,
    IoInterface,
    CryptoObject,
    KeyStorageProvider,
    X509Provider,
    X509CertProvider,
    CryptoProviderRegistry,

    Last,
};

// clang-format off
// RULECHECKER_comment(3, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// RULECHECKER_comment(2, 1, check_max_instructions, "Cannot reduce the number of instructions", true)
// clang-format on
inline const char* CtxIdToString(CtxID reqId)
{
    const char* str{};
    switch (reqId)
    {
    case CtxID::RngCtx:
    {
        str = "RngCtx";
    }
    break;
    case CtxID::HashFuncCtx:
    {
        str = "HashFuncCtx";
    }
    break;
    case CtxID::SignerCtx:
    {
        str = "SignerCtx";
    }
    break;
    case CtxID::VerifierCtx:
    {
        str = "VerifierCtx";
    }
    break;
    case CtxID::CryptoProvider:
    {
        str = "CryptoProvider";
    }
    break;
    case CtxID::KeySlot:
    {
        str = "KeySlot";
    }
    break;
    case CtxID::KeyDerivFuncCtx:
    {
        str = "KeyDerivFuncCtx";
    }
    break;
    case CtxID::KeyAgreeCtx:
    {
        str = "KeyAgreeCtx";
    }
    break;
    case CtxID::BlockCipherCtx:
    {
        str = "BlockCipherCtx";
    }
    break;
    case CtxID::StreamCipherCtx:
    {
        str = "StreamCipherCtx";
    }
    break;
    case CtxID::KeyWrapperCtx:
    {
        str = "KeyWrapperCtx";
    }
    break;
    case CtxID::EncryptorPublicCtx:
    {
        str = "EncryptorPublicCtx";
    }
    break;
    case CtxID::DecryptorPrivateCtx:
    {
        str = "DecryptorPrivateCtx";
    }
    break;
    case CtxID::MacCtx:
    {
        str = "MacCtx";
    }
    break;
    case CtxID::SigEncodeCtx:
    {
        str = "SigEncodeCtx";
    }
    break;
    case CtxID::MsgRecoveryCtx:
    {
        str = "MsgRecoveryCtx";
    }
    break;
    case CtxID::KeyEncapsulatorCtx:
    {
        str = "KeyEncapsulatorCtx";
    }
    break;
    case CtxID::KeyDecapsulatorCtx:
    {
        str = "KeyDecapsulatorCtx";
    }
    break;
    case CtxID::AuthCipherCtx:
    {
        str = "AuthCipherCtx";
    }
    break;
    case CtxID::IoInterface:
    {
        str = "IoInterface";
    }
    break;
    case CtxID::CryptoObject:
    {
        str = "CryptoObject";
    }
    break;
    case CtxID::KeyStorageProvider:
    {
        str = "KeyStorageProvider";
    }
    break;
    case CtxID::X509Provider:
    {
        str = "X509Provider";
    }
    break;
    case CtxID::X509CertProvider:
    {
        str = "X509CertProvider";
    }
    break;
    case CtxID::CryptoProviderRegistry:
    {
        str = "CryptoProviderRegistry";
    }
    break;
    default:
    {
        str = "unknown";
    }
    break;
    }
    return str;
}

enum class ReqID : uint16_t
{
    INVALID_REQ_ID = 0U,

    IncrementRefCount,
    DecrementRefCount,

    KeySlotLoad,
    KeySlotClear,
    KeySlotOpen,
    KeySlotSaveCopy,
    KeySlotIsEmpty,
    KeySlotPrototypeProps,
    KeySlotContentProps,

    Seek,
    ProcessBlock,
    ProcessBlocks,
    Encrypt,
    Decrypt,
    Start,
    StartWithSeed,
    Update,
    UpdateWithRestrictedObj,
    GetDigest,
    Compare,
    Finish,
    FinishWithSignature,

    RngInit,
    RngGlobalInit,
    RngGenerate,
    RngFree,
    RngSeedROM,
    RngSeed,
    RngAddEntropy,

    KDFInit,
    KDFAddSalt,
    KDFAddSecretSalt,
    KDFConfigIterations,
    KDFSetSourceKeyMaterial,
    KDFDerive,

    KeyWrap,
    KeyUnwrapSeed,
    KeyUnwrap,

    KEMEncapsulate,
    KEMAddKeyingData,
    KEMDecapsulateKey,
    KEMDecapsulateSeed,

    ImportPublicObject,
    ExportPublicObject,
    ExportPrivateCryptoObject,
    ExportPrivateIOInterface,
    ImportPrivateObject,
    SignatureGenerate,
    SignatureGetValue,
    CreateHashDigest,

    SigEncodePrivate,
    MsgRecoveryPublic,

    X509ParseCertificate,
    X509FindCertByDn,
    X509FindCertByKeyId,
    X509FindCertBySN,
    X509ProviderImport,
    X509ProviderImportVolatile,
    X509ProviderLoadCertificate,
    X509ProviderCleanupVolatileStorage,
    X509ProviderRemove,
    X509CloseCertInterface,
    X509VerifyCert,
    X509ParseCertificateExtension,

    CryptoProviderAllocateContainer,
    CryptoProviderLoadObject,
    IsDefaultRngSupported,
    IOInterfaceIsValid,

    SetKey,

    GenerateKey,
    CryptoObjectSave,
    AgreeKey,
    AgreeKeyWithKdf,
    AgreeSeed,

    SHELoadKey,

    Verify,
    VerifyPreHashedWithHashCtxAndSigObj,
    VerifyPreHashedWithHashValAndSigObj,
    VerifyPreHashedWithHashCtxAndSigVal,

    Sign,
    SignPreHashedWithHashCtx,
    SignPreHashedWithHashValue,

    ExportPublicly,

    GenerateSymmetricKey,
    GeneratePrivateKey,
    GenerateSeed,

    GetProviderId,

    ProcessSingleShotDec,
    ProcessSingleShotEnc,
    ProcessSingleShot,

    LAST_ID
};

// clang-format off
// RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// RULECHECKER_comment(3, 1, check_max_instructions, "Cannot reduce the number of instructions", true)
// RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Cannot reduce the number of lines any further", true)
// clang-format on
inline const char* ReqID_toString(ReqID reqId)
{
    const char* str{};
    switch (reqId)
    {
    case ReqID::IncrementRefCount:
    {
        str = "IncrementRefCount";
    }
    break;
    case ReqID::DecrementRefCount:
    {
        str = "DecrementRefCount";
    }
    break;
    case ReqID::KeySlotLoad:
    {
        str = "KeySlotLoad";
    }
    break;
    case ReqID::KeySlotClear:
    {
        str = "KeySlotClear";
    }
    break;
    case ReqID::KeySlotOpen:
    {
        str = "KeySlotOpen";
    }
    break;
    case ReqID::KeySlotSaveCopy:
    {
        str = "KeySlotSaveCopy";
    }
    break;
    case ReqID::KeySlotIsEmpty:
    {
        str = "KeySlotIsEmpty";
    }
    break;
    case ReqID::KeySlotPrototypeProps:
    {
        str = "KeySlotPrototypeProps";
    }
    break;
    case ReqID::KeySlotContentProps:
    {
        str = "KeySlotContentProps";
    }
    break;
    case ReqID::Seek:
    {
        str = "Seek";
    }
    break;
    case ReqID::ProcessBlock:
    {
        str = "ProcessBlock";
    }
    break;
    case ReqID::ProcessBlocks:
    {
        str = "ProcessBlocks";
    }
    break;
    case ReqID::Encrypt:
    {
        str = "Encrypt";
    }
    break;
    case ReqID::Decrypt:
    {
        str = "Decrypt";
    }
    break;
    case ReqID::Start:
    {
        str = "Start";
    }
    break;
    case ReqID::StartWithSeed:
    {
        str = "StartWithSeed";
    }
    break;
    case ReqID::Update:
    {
        str = "Update";
    }
    break;
    case ReqID::UpdateWithRestrictedObj:
    {
        str = "UpdateWithRestrictedObj";
    }
    break;
    case ReqID::GetDigest:
    {
        str = "GetDigest";
    }
    break;
    case ReqID::Compare:
    {
        str = "Compare";
    }
    break;
    case ReqID::Finish:
    {
        str = "Finish";
    }
    break;
    case ReqID::FinishWithSignature:
    {
        str = "FinishWithSignature";
    }
    break;
    case ReqID::RngInit:
    {
        str = "RngInit";
    }
    break;
    case ReqID::RngGlobalInit:
    {
        str = "RngGlobalInit";
    }
    break;
    case ReqID::RngGenerate:
    {
        str = "RngGenerate";
    }
    break;
    case ReqID::RngFree:
    {
        str = "RngFree";
    }
    break;
    case ReqID::RngSeedROM:
    {
        str = "RngSeedROM";
    }
    break;
    case ReqID::RngSeed:
    {
        str = "RngSeed";
    }
    break;
    case ReqID::RngAddEntropy:
    {
        str = "RngAddEntropy";
    }
    break;
    case ReqID::KDFInit:
    {
        str = "KDFInit";
    }
    break;
    case ReqID::KDFAddSalt:
    {
        str = "KDFAddSalt";
    }
    break;
    case ReqID::KDFAddSecretSalt:
    {
        str = "KDFAddSecretSalt";
    }
    break;
    case ReqID::KDFConfigIterations:
    {
        str = "KDFConfigIterations";
    }
    break;
    case ReqID::KDFSetSourceKeyMaterial:
    {
        str = "KDFSetSourceKeyMaterial";
    }
    break;
    case ReqID::KDFDerive:
    {
        str = "KDFDerive";
    }
    break;
    case ReqID::KeyWrap:
    {
        str = "KeyWrap";
    }
    break;
    case ReqID::KeyUnwrapSeed:
    {
        str = "KeyUnwrapSeed";
    }
    break;
    case ReqID::KeyUnwrap:
    {
        str = "KeyUnwrap";
    }
    break;
    case ReqID::KEMEncapsulate:
    {
        str = "KEMEncapsulate";
    }
    break;
    case ReqID::KEMAddKeyingData:
    {
        str = "KEMAddKeyingData";
    }
    break;
    case ReqID::KEMDecapsulateKey:
    {
        str = "KEMDecapsulateKey";
    }
    break;
    case ReqID::KEMDecapsulateSeed:
    {
        str = "KEMDecapsulateSeed";
    }
    break;
    case ReqID::ImportPublicObject:
    {
        str = "ImportPublicObject";
    }
    break;
    case ReqID::ExportPublicObject:
    {
        str = "ExportPublicObject";
    }
    break;
    case ReqID::ExportPrivateCryptoObject:
    {
        str = "ExportPrivateCryptoObject";
    }
    break;
    case ReqID::ExportPrivateIOInterface:
    {
        str = "ExportPrivateIOInterface";
    }
    break;
    case ReqID::ImportPrivateObject:
    {
        str = "ImportPrivateObject";
    }
    break;
    case ReqID::SignatureGenerate:
    {
        str = "SignatureGenerate";
    }
    break;
    case ReqID::SignatureGetValue:
    {
        str = "SignatureGetValue";
    }
    break;
    case ReqID::CreateHashDigest:
    {
        str = "CreateHashDigest";
    }
    break;
    case ReqID::SigEncodePrivate:
    {
        str = "SigEncodePrivate";
    }
    break;
    case ReqID::MsgRecoveryPublic:
    {
        str = "MsgRecoveryPublic";
    }
    break;
    case ReqID::X509ParseCertificate:
    {
        str = "X509ParseCertificate";
    }
    break;
    case ReqID::X509FindCertByDn:
    {
        str = "X509FindCertByDn";
    }
    break;
    case ReqID::X509FindCertByKeyId:
    {
        str = "X509FindCertByKeyId";
    }
    break;
    case ReqID::X509FindCertBySN:
    {
        str = "X509FindCertBySN";
    }
    break;
    case ReqID::X509ProviderImport:
    {
        str = "X509ProviderImport";
    }
    break;
    case ReqID::X509ProviderImportVolatile:
    {
        str = "X509ProviderImportVolatile";
    }
    break;
    case ReqID::X509ProviderLoadCertificate:
    {
        str = "X509ProviderLoadCertificate";
    }
    break;
    case ReqID::X509ProviderCleanupVolatileStorage:
    {
        str = "X509ProviderCleanupVolatileStorage";
    }
    break;
    case ReqID::X509ProviderRemove:
    {
        str = "X509ProviderRemove";
    }
    break;
    case ReqID::X509CloseCertInterface:
    {
        str = "X509CloseCertInterface";
    }
    break;
    case ReqID::X509VerifyCert:
    {
        str = "X509VerifyCert";
    }
    break;
    case ReqID::X509ParseCertificateExtension:
    {
        str = "X509ParseCertificateExtension";
    }
    break;
    case ReqID::CryptoProviderAllocateContainer:
    {
        str = "CryptoProviderAllocateContainer";
    }
    break;
    case ReqID::CryptoProviderLoadObject:
    {
        str = "CryptoProviderLoadObject";
    }
    break;
    case ReqID::IsDefaultRngSupported:
    {
        str = "IsDefaultRngSupported";
    }
    break;
    case ReqID::IOInterfaceIsValid:
    {
        str = "IOInterfaceIsValid";
    }
    break;
    case ReqID::SetKey:
    {
        str = "SetKey";
    }
    break;
    case ReqID::GenerateKey:
    {
        str = "GenerateKey";
    }
    break;
    case ReqID::CryptoObjectSave:
    {
        str = "CryptoObjectSave";
    }
    break;
    case ReqID::AgreeKey:
    {
        str = "AgreeKey";
    }
    break;
    case ReqID::AgreeKeyWithKdf:
    {
        str = "AgreeKeyWithKdf";
    }
    break;
    case ReqID::AgreeSeed:
    {
        str = "AgreeSeed";
    }
    break;
    case ReqID::SHELoadKey:
    {
        str = "SHELoadKey";
    }
    break;
    case ReqID::Verify:
    {
        str = "Verify";
    }
    break;
    case ReqID::VerifyPreHashedWithHashCtxAndSigObj:
    {
        str = "VerifyPreHashedWithHashCtxAndSigObj";
    }
    break;
    case ReqID::VerifyPreHashedWithHashValAndSigObj:
    {
        str = "VerifyPreHashedWithHashValAndSigObj";
    }
    break;
    case ReqID::VerifyPreHashedWithHashCtxAndSigVal:
    {
        str = "VerifyPreHashedWithHashCtxAndSigVal";
    }
    break;
    case ReqID::Sign:
    {
        str = "Sign";
    }
    break;
    case ReqID::SignPreHashedWithHashCtx:
    {
        str = "SignPreHashedWithHashCtx";
    };
    break;
    case ReqID::SignPreHashedWithHashValue:
    {
        str = "SignPreHashedWithHashValue";
    }
    break;
    case ReqID::ExportPublicly:
    {
        str = "ExportPublicly";
    }
    break;
    case ReqID::GenerateSymmetricKey:
    {
        str = "GenerateSymmetricKey";
    }
    break;
    case ReqID::GeneratePrivateKey:
    {
        str = "GeneratePrivateKey";
    }
    break;
    case ReqID::GenerateSeed:
    {
        str = "GenerateSeed";
    }
    break;
    case ReqID::GetProviderId:
    {
        str = "GetProviderId";
    }
    break;
    case ReqID::ProcessSingleShotDec:
    {
        str = "ProcessSingleShotDec";
    }
    break;
    case ReqID::ProcessSingleShotEnc:
    {
        str = "ProcessSingleShotEnc";
    }
    break;
    case ReqID::ProcessSingleShot:
    {
        str = "SingleShot";
    }
    break;
    default:
    {
        str = "unknown";
    }
    break;
    }
    return str;
}

struct BuffInOut_t
{
    size_t inOutSz_1{0U};
    size_t inOutSz_2{0U};
    size_t inOutSz_3{0U};
    size_t inOutSz_4{0U};
    std::array<std::uint8_t, MAX_SHM_SIZE> inOut_1{};
    std::array<std::uint8_t, MAX_SHM_SIZE> inOut_2{};
    std::array<std::uint8_t, 256U> inOut_3{};
    std::array<std::uint8_t, 256U> inOut_4{};
};

struct certificateAttributes
{
    std::uint32_t certFormat{0U};
    std::uint32_t x509Version{0U};
    time_t startTime{};
    time_t endTime{};
    std::size_t subjectDnSize{0U};
    std::size_t issuerDnSize{0U};
    std::size_t subjectKeyIdSize{0U};
    std::size_t authorityKeyIdSize{0U};
    std::size_t serialNumberSize{0U};
    std::size_t rawKeySize{0U};
    std::array<std::uint8_t, kMaxNameSize> subjectDn{};
    std::array<std::uint8_t, kMaxNameSize> issuerDn{};
    std::array<std::uint8_t, kMaxKeyIdSize> subjectKeyId{};
    std::array<std::uint8_t, kMaxKeyIdSize> authorityKeyId{};
    std::array<std::uint8_t, kMaxSerialSize> serialNumber{};
    std::array<std::uint8_t, kMaxRawKeySize> rawKey{};
    std::uint64_t algId{0U};
    std::uint64_t hashAlgId{0U};
    std::uint64_t signatureAlgId{0U};
    std::size_t hashSize{0U};
    std::size_t signatureSize{0U};
    std::uint8_t certStatus{};
    bool isCA{false};
};

struct CryptoDataType
{
    std::uint32_t offset{0U};
    std::uint32_t KeyHandleId{0U};
    std::uint32_t RefKeyHandleId{0U};
    std::uint64_t Id_1{0UL};
    std::uint64_t Id_2{0UL};
    std::uint32_t Id_3{0U};
    std::uint64_t Id_4{0UL};
    Guid Guid_1{};
    Guid Guid_2{};
    Guid Guid_3{};
    std::size_t KeySz_1{0U};
    std::size_t KeySz_2{0U};
    std::uint8_t KeyType_1{static_cast<uint8_t>(0)};
    std::uint64_t algId{0UL};
    std::uint32_t iterations{0U};
    std::uint32_t AllowedUsage{0U};
    std::uint16_t u16_1{0U};

    CryptoErrc ErrorCode{CryptoErrc::kNoError};

    std::int64_t i64_1{0};

    bool flag_1{false};
    bool flag_2{false};
    bool flag_3{false};

    BuffInOut_t buffType{};

    time_t time_1{};
    time_t time_2{};

    certificateAttributes certAttr{};

    cryp::CryptoObject::COIdentifier Coid{};

    keys::KeySlotContentProps ContentProps1{};
    keys::KeySlotContentProps ContentProps2{};
};

struct IPCHandshakeRequest
{
    CtxID ctxId{CtxID::Invalid};
    crypto_providers::CryptoProviderId serviceProvider{crypto_providers::PROVIDER_NOT_DEFINED};
    CryptoAlgId algId{kAlgIdUndefined};
};

struct IPCHandshakeResponse
{
    IPCReturnCode returnCode{IPCReturnCode::NO_ERROR};
    CryptoErrc error{CryptoErrc::kNoError};
    std::uint64_t connectionId{0UL};
};

struct IPCRequest
{
    ReqID reqId{};
};

struct IPCResponse
{
    IPCReturnCode returnCode{IPCReturnCode::NO_ERROR};
};

enum class ListenerType : uint8_t
{
    E_INVALID_LISTENER = 0,
    E_UDS_SHM = 1,
    E_ARA_COM = 2
};

} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
