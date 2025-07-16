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
    Invalid,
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
};

// Update kReqIdStrings array when adding new request ids
enum class ReqID : uint16_t
{
    INVALID_REQ_ID = 0,

    KeySlotLoad,
    KeySlotDecrementRefCount,
    KeySlotClear,
    KeySlotOpen,
    KeySlotSaveCopy,
    KeySlotIsEmpty,
    KeySlotPrototypeProps,
    KeySlotContentProps,

    AesCbcEncrypt,
    AesCbcDecrypt,
    AesCbcKeyEncrypt,
    AesCbcKeyDecrypt,
    AesCbcSetIV,
    AesCbcSetSeedIV,
    AesCtrEncrypt,
    AesCtrDecrypt,
    AesCtrKeyEncrypt,
    AesCtrKeyDecrypt,
    AesCtrSetIV,
    AesCtrSetSeedIV,
    AesCtrSeek,
    Encrypt,
    Decrypt,
    Start,
    StartWithSeed,
    Update,
    UpdateWithRestrictedObj,
    GetDigest,
    Compare,
    AesEcbEncrypt,
    AesEcbDecrypt,
    AesEcbEncryptBlock,
    AesEcbDecryptBlock,
    AesEcbKeyEncrypt,
    AesEcbKeyDecrypt,

    GmacSetKey,
    GmacSetIV,
    GmacSecretSeedSetIV,
    GmacUpdate,
    GmacUpdateMaterial,
    GmacDigest,
    GmacVerify,
    GmacCompare,
    GmacGetSignature,

    CmacSetKey,
    CmacUpdate,
    CmacUpdateMaterial,
    CmacFinish,
    CmacDigest,
    CmacVerify,
    CmacCompare,
    CmacFinishGetSignature,

    RngInit,
    RngGlobalInit,
    RngGenerate,
    RngFree,
    RngSeedROM,
    RngSeed,
    RngAddEntropy,

    HashInit,
    HashInitWithSeed,
    HashUpdate,
    HashUpdateWithKey,
    HashFinish,
    HashDigest,
    HashCompare,

    KDFInit,
    KDFAddSalt,
    KDFAddSecretSalt,
    KDFConfigIterations,
    KDFSetSourceKeyMaterial,
    KDFDerive,

    KeyWrapSetKey,
    KeyWrapAes,
    KeyUnwrapAesSeed,
    KeyUnwrapAes,

    RsaEncryptSetPublicKey,
    RsaEncryptor,
    RsaDecryptSetPrivateKey,
    RsaDecryptor,

    GenerateSeed,

    KeyEncapsulateSetKey,
    KeyEncapsulateWrapMaterial,
    KeyEncapsulateAddKeyingData,
    KeyDecapsulateSetKey,
    KeyDecapsulateKey,
    KeyDecapsulateSeed,

    ImportPublicObject,
    ExportPublicObject,
    ExportPrivateCryptoObject,
    ExportPrivateIOInterface,
    ImportPrivateObject,
    SignatureGenerate,
    SignatureGetValue,
    CreateHashDigest,

    SigEncodeSetPrivateKey,
    SigEncodePrivate,

    MsgRecoverySetPublicKey,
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

    CryptoProviderAllocateContainer,
    CryptoProviderLoadObject,
    IOInterfaceIsValid,
    IOIntefaceDecrementRefCount,

    SetKey,
    CryptoObjectDecrementRefCount,
    CryptoObjectIncrementRefCount,
    GenerateKey,
    CryptoObjectSave,
    AgreeKey,
    AgreeKeyWithKdf,
    AgreeSeed,

    SHE_LOAD_KEY,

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

    GetProviders,

    LAST_ID
};

inline const std::array<const char*, 135>& ReqIdStrings()
{
    static const std::array<const char*, 135> kReqIdStrings{
        "INVALID_REQ_ID",

        "KeySlotLoad",
        "KeySlotDecrementRefCount",
        "KeySlotClear",
        "KeySlotOpen",
        "KeySlotSaveCopy",
        "KeySlotIsEmpty",
        "KeySlotPrototypeProps",
        "KeySlotContentProps",

        "AesCbcEncrypt",
        "AesCbcDecrypt",
        "AesCbcKeyEncrypt",
        "AesCbcKeyDecrypt",
        "AesCbcSetIV",
        "AesCbcSetSeedIV",
        "AesCtrEncrypt",
        "AesCtrDecrypt",
        "AesCtrKeyEncrypt",
        "AesCtrKeyDecrypt",
        "AesCtrSetIV",
        "AesCtrSetSeedIV",
        "AesCtrSeek",
        "Encrypt",
        "Decrypt",
        "Start",
        "StartWithSeed",
        "Update",
        "UpdateWithRestrictedObj",
        "GetDigest",
        "Compare",
        "AesEcbEncrypt",
        "AesEcbDecrypt",
        "AesEcbEncryptBlock",
        "AesEcbDecryptBlock",
        "AesEcbKeyEncrypt",
        "AesEcbKeyDecrypt",

        "GmacSetKey",
        "GmacSetIV",
        "GmacSecretSeedSetIV",
        "GmacUpdate",
        "GmacUpdateMaterial",
        "GmacDigest",
        "GmacVerify",
        "GmacCompare",
        "GmacGetSignature",

        "CmacSetKey",
        "CmacUpdate",
        "CmacUpdateMaterial",
        "CmacFinish",
        "CmacDigest",
        "CmacVerify",
        "CmacCompare",
        "CmacFinishGetSignature",

        "RngInit",
        "RngGlobalInit",
        "RngGenerate",
        "RngFree",
        "RngSeedROM",
        "RngSeed",
        "RngAddEntropy",

        "HashInit",
        "HashInitWithSeed",
        "HashUpdate",
        "HashUpdateWithKey",
        "HashFinish",
        "HashDigest",
        "HashCompare",

        "KDFInit",
        "KDFAddSalt",
        "KDFAddSecretSalt",
        "KDFConfigIterations",
        "KDFSetSourceKeyMaterial",
        "KDFDerive",

        "KeyWrapSetKey",
        "KeyWrapAes",
        "KeyUnwrapAesSeed",
        "KeyUnwrapAes",

        "RsaEncryptSetPublicKey",
        "RsaEncryptor",
        "RsaDecryptSetPrivateKey",
        "RsaDecryptor",

        "GenerateSeed",

        "KeyEncapsulateSetKey",
        "KeyEncapsulateWrapMaterial",
        "KeyEncapsulateAddKeyingData",
        "KeyDecapsulateSetKey",
        "KeyDecapsulateKey",
        "KeyDecapsulateSeed",

        "ImportPublicObject",
        "ExportPublicObject",
        "ExportPrivateCryptoObject",
        "ExportPrivateIOInterface",
        "ImportPrivateObject",
        "SignatureGenerate",
        "SignatureGetValue",
        "CreateHashDigest",

        "SigEncodeSetPrivateKey",
        "SigEncodePrivate",

        "MsgRecoverySetPublicKey",
        "MsgRecoveryPublic",

        "X509ParseCertificate",
        "X509FindCertByDn",
        "X509FindCertByKeyId",
        "X509FindCertBySN",
        "X509ProviderImport",
        "X509ProviderImportVolatile",
        "X509ProviderLoadCertificate",
        "X509ProviderCleanupVolatileStorage",
        "X509ProviderRemove",
        "X509CloseCertInterface",
        "X509VerifyCert",

        "CryptoProviderAllocateContainer",
        "CryptoProviderLoadObject",
        "IOInterfaceIsValid",
        "IOIntefaceDecrementRefCount",

        "SetKey",
        "CryptoObjectDecrementRefCount",
        "CryptoObjectIncrementRefCount",
        "GenerateKey",
        "CryptoObjectSave",
        "AgreeKey",
        "AgreeKeyWithKdf",
        "AgreeSeed",

        "SHE_LOAD_KEY",

        "Verify",
        "VerifyPreHashedWithHashCtxAndSigObj",
        "VerifyPreHashedWithHashValAndSigObj",
        "VerifyPreHashedWithHashCtxAndSigVal",

        "Sign",
        "SignPreHashedWithHashCtx",
        "SignPreHashedWithHashValue",

        "ExportPublicly",

        "GenerateSymmetricKey",
        "GeneratePrivateKey",

        "GetProviders",
    };
    static_assert(kReqIdStrings.size() == static_cast<size_t>(ReqID::LAST_ID),
                  "kReqIdStrings array doesn't match ReqID enum, "
                  "make sure there is a one-to-one match between ReqId and kReqIdStrings");
    return kReqIdStrings;
}

inline bool ReqIDStringsIsInRange(ReqID reqId)
{
    return ((reqId >= ReqID::INVALID_REQ_ID) &&
            (static_cast<size_t>(reqId) < ReqIdStrings().size()));
}

inline const char* ReqID_toString(ReqID reqId)
{
    if (!ReqIDStringsIsInRange(reqId))
    {
        return "reqId not valid";
    }
    return ReqIdStrings()[static_cast<std::size_t>(reqId)];
}

struct BuffInOut_t
{
    size_t inOutSz_1{0U};
    size_t inOutSz_2{0U};
    std::array<std::uint8_t, MAX_SHM_SIZE> inOut_1{};
    std::array<std::uint8_t, MAX_SHM_SIZE> inOut_2{};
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
