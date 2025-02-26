#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_TYPEUTIL_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_TYPEUTIL_HPP

#include "IpcCommonTypes.hpp"
#include "ara/crypto/common/base_id_types.h"
#include "ksp/IKeyStorageProvider.hpp"
#include "seccfg_config_schema_generated.h"
#include "util/CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
inline ipc::crypto_providers::CryptoProviderId ConvertCryptoProvider(uint16_t v)
{
    const auto vv = static_cast<ipc::crypto_providers::CryptoProviderId>(v);
    if ((vv > ipc::crypto_providers::PROVIDER_NOT_DEFINED) && (vv < ipc::crypto_providers::PROVIDER_END))
    {
        return vv;
    }
    // RULECHECKER_comment(2, 1, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
    CLOG_ERROR("unknown crypto provider: %hu", v);
    return ipc::crypto_providers::PROVIDER_NOT_DEFINED;
}

constexpr seccfg::CryptoObjectType ConvertObjectType(ara::crypto::CryptoObjectType e)
{
    seccfg::CryptoObjectType objType{seccfg::CryptoObjectType::kUndefined};
    switch (e)
    {
    case ara::crypto::CryptoObjectType::kPrivateKey:
        objType = seccfg::CryptoObjectType::kPrivateKey;
        break;
    case ara::crypto::CryptoObjectType::kPublicKey:
        objType = seccfg::CryptoObjectType::kPublicKey;
        break;
    case ara::crypto::CryptoObjectType::kSymmetricKey:
        objType = seccfg::CryptoObjectType::kSymmetricKey;
        break;
    case ara::crypto::CryptoObjectType::kSecretSeed:
        objType = seccfg::CryptoObjectType::kSecretSeed;
        break;
    case ara::crypto::CryptoObjectType::kSignature:
        objType = seccfg::CryptoObjectType::kSignature;
        break;
    default:
        objType = seccfg::CryptoObjectType::kUndefined;
        break;
    }
    return objType;
}

constexpr ara::crypto::CryptoObjectType ConvertObjectType(seccfg::CryptoObjectType e)
{
    ara::crypto::CryptoObjectType objType{ara::crypto::CryptoObjectType::kUndefined};
    switch (e)
    {
    case seccfg::CryptoObjectType::kPrivateKey:
        objType = ara::crypto::CryptoObjectType::kPrivateKey;
        break;
    case seccfg::CryptoObjectType::kPublicKey:
        objType = ara::crypto::CryptoObjectType::kPublicKey;
        break;
    case seccfg::CryptoObjectType::kSymmetricKey:
        objType = ara::crypto::CryptoObjectType::kSymmetricKey;
        break;
    case seccfg::CryptoObjectType::kSecretSeed:
        objType = ara::crypto::CryptoObjectType::kSecretSeed;
        break;
    case seccfg::CryptoObjectType::kSignature:
        objType = ara::crypto::CryptoObjectType::kSignature;
        break;
    default:
        objType = ara::crypto::CryptoObjectType::kUndefined;
        break;
    }
    return objType;
}

constexpr ara::crypto::KeySlotType ConvertKeySlotType(seccfg::KeySlotType e)
{
    ara::crypto::KeySlotType slotType = static_cast<ara::crypto::KeySlotType>(0);
    switch (e)
    {
    case seccfg::KeySlotType::kApplication:
        slotType = ara::crypto::KeySlotType::kApplication;
        break;
    case seccfg::KeySlotType::kMachine:
        slotType = ara::crypto::KeySlotType::kMachine;
        break;
    default:
        CLOG_ERROR("unknown key slot type: %d", static_cast<int>(e));
        slotType = static_cast<ara::crypto::KeySlotType>(0);
        break;
    }
    return slotType;
}

constexpr seccfg::KeySlotType ConvertKeySlotType(ara::crypto::KeySlotType e)
{
    seccfg::KeySlotType slotType = seccfg::KeySlotType::kUnknown;
    switch (e)
    {
    case ara::crypto::KeySlotType::kApplication:
        slotType = seccfg::KeySlotType::kApplication;
        break;
    case ara::crypto::KeySlotType::kMachine:
        slotType = seccfg::KeySlotType::kMachine;
        break;
    default:
        CLOG_ERROR("unknown key slot type: %d", static_cast<int>(e));
        slotType = seccfg::KeySlotType::kUnknown;
        break;
    }
    return slotType;
}

inline svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType
ConvertContentProps(const seccfg::KeySlotContentPropsT& v)
{
    svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType r;
    r.mObjectUid = ara::crypto::CryptoObjectUid{
        ara::crypto::Uuid{
            v.object_uid->generator_uid->qword_ms,
            v.object_uid->generator_uid->qword_ls,
        },
        v.object_uid->version_stamp,
    };
    r.mAlgId = v.alg_id;
    r.mObjectSize = v.object_size;
    r.mContentAllowedUsage = v.content_allowed_usage;
    r.mObjectType = ConvertObjectType(v.object_type);
    return r;
}

inline void ConvertContentProps(
    seccfg::KeySlotContentPropsT& l,
    const svc::crypto::keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& r)
{
    l.object_uid->generator_uid->qword_ms = r.mObjectUid.mGeneratorUid.mQwordMs;
    l.object_uid->generator_uid->qword_ls = r.mObjectUid.mGeneratorUid.mQwordLs;
    l.object_uid->version_stamp = r.mObjectUid.mVersionStamp;
    l.alg_id = r.mAlgId;
    l.object_size = static_cast<std::uint32_t>(r.mObjectSize);
    l.content_allowed_usage = r.mContentAllowedUsage;
    l.object_type = ConvertObjectType(r.mObjectType);
}

inline keys::KeySlotPrototypeProps ConvertPrototypeProps(const seccfg::KeySlotPrototypePropsT& v)
{
    keys::KeySlotPrototypeProps r;
    r.mSlotType = ConvertKeySlotType(v.slot_type);
    r.mAlgId = v.alg_id;
    r.mSlotCapacity = v.slot_capacity;
    r.mObjectType = ConvertObjectType(v.object_type);
    r.mAllocateSpareSlot = v.allocate_spare_slot;
    r.mAllowContentTypeChange = v.allow_content_type_change;
    r.mMaxUpdateAllowed = v.max_update_allowed;
    r.mExportAllowed = v.export_allowed;
    r.mContentAllowedUsage = v.content_allowed_usage;
    return r;
}

inline void ConvertPrototypeProps(seccfg::KeySlotPrototypePropsT& l, keys::KeySlotPrototypeProps r)
{
    l.slot_type = ConvertKeySlotType(r.mSlotType);
    l.alg_id = r.mAlgId;
    l.slot_capacity = static_cast<std::uint32_t>(r.mSlotCapacity);
    l.object_type = ConvertObjectType(r.mObjectType);
    l.allocate_spare_slot = r.mAllocateSpareSlot;
    l.allow_content_type_change = r.mAllowContentTypeChange;
    l.max_update_allowed = r.mMaxUpdateAllowed;
    l.export_allowed = r.mExportAllowed;
    l.content_allowed_usage = r.mContentAllowedUsage;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
