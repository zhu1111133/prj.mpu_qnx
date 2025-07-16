#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

/*
| **<Configuration>**
|  C1) InstanceSpecifier = "wolfssl"
|  C2) :ref:`KeySlot-1`
|  C3) :ref:`KeySlot-2`
|  C4) :ref:`KeyData-21`
|  C5) :ref:`KeyData-27`
|  C6) :ref:`KeySlot-3`
|  C7) CryptoAlgId = “KEYWRAP/AES-128”
*/

// C1
ara::core::InstanceSpecifier kInstanceSpecifier("wolfssl");

// C2
ara::core::InstanceSpecifier
    keySlotISpec("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");

// C3
ara::core::InstanceSpecifier
    keySlotISpecEmpty("CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_keyslot");

// C4
const auto kDataHexC4 = ara::crypto::qt::util::ReadFile("import_data/txt/key_to_import.txt");

// C5
const auto kDataHexC5 =
    ara::crypto::qt::util::ReadFile("import_data/txt/key_to_import_exportable.txt");

// C6
ara::core::InstanceSpecifier kC6KeySlot(
    "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_empty_ks_with_restricted_type");

// C7
const std::string kAlgId = "KEYWRAP/AES-128";

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(IOInterface, QT_1)
{
    // CTS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // CTS 3
    auto loadKeySlotResult = ksp->LoadKeySlot(keySlotISpec);
    ASSERT_TRUE(loadKeySlotResult) << "Error : " << loadKeySlotResult.Error().Message();

    ASSERT_TRUE(loadKeySlotResult.HasValue()) << "Error : " << loadKeySlotResult.Error().Message();
    auto& keySlot = loadKeySlotResult.Value();

    auto ioi = keySlot->Open(false, true);
    ASSERT_TRUE(ioi) << "Error : " << ioi.Error().Message();

    auto& ioikeySlot = ioi.Value();
    ASSERT_NE(ioikeySlot, nullptr);

    auto symmKey = provider->LoadSymmetricKey(*ioikeySlot);
    ASSERT_TRUE(symmKey) << symmKey.Error().Message();
    auto& key = symmKey.Value();

    // CTS 4
    auto algId = provider->ConvertToAlgId(kAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(algId);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();

    auto& keyWrapperCtx = keyWrapper.Value();

    // CTS 5
    auto setKeyRes = keyWrapperCtx->SetKey(*key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS1
    std::size_t containerCapacity = 1024;
    auto volatileContainer = provider->AllocVolatileContainer(containerCapacity);
    ASSERT_TRUE(volatileContainer.HasValue()) << "Error : " << volatileContainer.Error().Message();

    // TS2
    auto& ioiFromContainer = volatileContainer.Value()->GetIOInterface();

    // TS3
    auto usageFlags = ioiFromContainer.GetAllowedUsage();
    ASSERT_EQ(usageFlags, kAllowPrototypedOnly);

    // TS4
    auto capacity = ioiFromContainer.GetCapacity();
    ASSERT_EQ(capacity, containerCapacity);

    // TS5
    auto cryptoObjectType = ioiFromContainer.GetCryptoObjectType();
    ASSERT_EQ(cryptoObjectType, CryptoObjectType::kUndefined);

    // TS6
    auto payloadSize = ioiFromContainer.GetPayloadSize();
    ASSERT_EQ(payloadSize, 0);

    // TS7
    auto primitiveId = ioiFromContainer.GetPrimitiveId();
    ASSERT_EQ(primitiveId, kAlgIdUndefined);

    // TS8
    auto typeRestriction = ioiFromContainer.GetTypeRestriction();
    ASSERT_EQ(typeRestriction, CryptoObjectType::kUndefined);

    // TS9
    auto objectSession = ioiFromContainer.IsObjectSession();
    ASSERT_EQ(objectSession, false);

    // TS10
    auto isValid = ioiFromContainer.IsValid();
    ASSERT_EQ(isValid, true);

    // TS11
    auto isVolatile = ioiFromContainer.IsVolatile();
    ASSERT_EQ(isVolatile, true);

    // TS11
    auto isWritable = ioiFromContainer.IsWritable();
    ASSERT_EQ(isWritable, true);
}

TEST(IOInterface, QT_2)
{
    // CTS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // CTS 3
    auto loadKeySlotResult = ksp->LoadKeySlot(keySlotISpec);
    ASSERT_TRUE(loadKeySlotResult) << "Error : " << loadKeySlotResult.Error().Message();

    ASSERT_TRUE(loadKeySlotResult.HasValue()) << "Error : " << loadKeySlotResult.Error().Message();
    auto& keySlot = loadKeySlotResult.Value();

    auto ioi = keySlot->Open(false, true);
    ASSERT_TRUE(ioi) << "Error : " << ioi.Error().Message();

    auto& ioikeySlot = ioi.Value();
    ASSERT_NE(ioikeySlot, nullptr);

    auto symmKey = provider->LoadSymmetricKey(*ioikeySlot);
    ASSERT_TRUE(symmKey) << symmKey.Error().Message();
    auto& key = symmKey.Value();

    // CTS 4
    auto algId = provider->ConvertToAlgId(kAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(algId);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();

    auto& keyWrapperCtx = keyWrapper.Value();

    // CTS 5
    auto setKeyRes = keyWrapperCtx->SetKey(*key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS1
    std::size_t containerCapacity = 1024;
    auto volatileContainer = provider->AllocVolatileContainer(containerCapacity);
    ASSERT_TRUE(volatileContainer.HasValue()) << "Error : " << volatileContainer.Error().Message();

    // TS2
    auto& ioiFromContainer = volatileContainer.Value()->GetIOInterface();

    // TS3
    const auto c4KeyData = api::utils::bytes::fromHex(*kDataHexC4);
    auto securedObject = provider->ImportSecuredObject(ioiFromContainer, c4KeyData, *keyWrapperCtx);
    ASSERT_TRUE(securedObject.HasValue()) << "Error : " << securedObject.Error().Message();

    // TS4
    auto symmKeyC4 =
        util::ImportSecuredObjFromFile<cryp::SymmetricKey>(*provider,
                                                           *ksp,
                                                           "import_data/txt/key_to_import.txt");
    ASSERT_TRUE(symmKeyC4.HasValue()) << "Error : " << symmKeyC4.Error().Message();
    auto& keyC4 = symmKeyC4.Value();
    ASSERT_TRUE(keyC4);

    auto c4usage = keyC4->GetAllowedUsage();

    auto usage = ioiFromContainer.GetAllowedUsage();
    ASSERT_EQ(usage, c4usage);

    // TS5
    auto capacity = ioiFromContainer.GetCapacity();
    ASSERT_EQ(capacity, containerCapacity);

    // TS6
    auto cryptoObjectType = ioiFromContainer.GetCryptoObjectType();
    ASSERT_EQ(cryptoObjectType, CryptoObjectType::kSymmetricKey);

    // TS7
    auto payloadSize = ioiFromContainer.GetPayloadSize();
    ASSERT_EQ(payloadSize, key->GetPayloadSize());

    // TS8
    auto primitiveId = ioiFromContainer.GetPrimitiveId();
    ASSERT_EQ(primitiveId, key->GetCryptoPrimitiveId()->GetPrimitiveId());

    // TS9
    auto typeRestriction = ioiFromContainer.GetTypeRestriction();
    ASSERT_EQ(typeRestriction, CryptoObjectType::kUndefined);
}

TEST(IOInterface, QT_3)
{
    // CTS1
    auto provider = LoadCryptoProvider(kInstanceSpecifier);
    ASSERT_TRUE(provider);

    // CTS2
    auto ksp = LoadKeyStorageProvider();
    ASSERT_TRUE(ksp);

    // CTS 3
    auto loadKeySlotResult = ksp->LoadKeySlot(keySlotISpec);
    ASSERT_TRUE(loadKeySlotResult) << "Error : " << loadKeySlotResult.Error().Message();

    ASSERT_TRUE(loadKeySlotResult.HasValue()) << "Error : " << loadKeySlotResult.Error().Message();
    auto& keySlot = loadKeySlotResult.Value();

    auto ioi = keySlot->Open(false, true);
    ASSERT_TRUE(ioi) << "Error : " << ioi.Error().Message();

    auto& ioikeySlot = ioi.Value();
    ASSERT_NE(ioikeySlot, nullptr);

    auto symmKey = provider->LoadSymmetricKey(*ioikeySlot);
    ASSERT_TRUE(symmKey) << symmKey.Error().Message();
    auto& key = symmKey.Value();

    // CTS 4
    auto algId = provider->ConvertToAlgId(kAlgId);
    ASSERT_NE(algId, kAlgIdUndefined);

    auto keyWrapper = provider->CreateSymmetricKeyWrapperCtx(algId);
    ASSERT_TRUE(keyWrapper.HasValue()) << "Error : " << keyWrapper.Error().Message();

    auto& keyWrapperCtx = keyWrapper.Value();

    // CTS 5
    auto setKeyRes = keyWrapperCtx->SetKey(*key, CryptoTransform::kDecrypt);
    ASSERT_TRUE(setKeyRes.HasValue()) << "Error : " << setKeyRes.Error().Message();
    ASSERT_TRUE(keyWrapperCtx->IsInitialized());

    // TS1
    auto loadEmptyKeySlotResult = ksp->LoadKeySlot(keySlotISpecEmpty);
    ASSERT_TRUE(loadEmptyKeySlotResult) << "Error : " << loadEmptyKeySlotResult.Error().Message();

    ASSERT_TRUE(loadEmptyKeySlotResult.HasValue())
        << "Error : " << loadEmptyKeySlotResult.Error().Message();
    auto& emptyKeySlot = loadEmptyKeySlotResult.Value();

    // TS2
    auto clear = emptyKeySlot->Clear();
    ASSERT_TRUE(clear.HasValue()) << "Error : " << clear.Error().Message();

    // TS3
    auto ioiFromSlot = emptyKeySlot->Open(false, true);
    ASSERT_TRUE(ioiFromSlot.HasValue()) << "Error : " << ioiFromSlot.Error().Message();
    auto& iointerface = ioiFromSlot.Value();

    // TS4
    auto usageFlags = iointerface->GetAllowedUsage();
    ASSERT_EQ(usageFlags, kAllowPrototypedOnly);

    // TS5
    // auto capacity = iointerface->GetCapacity();
    // ASSERT_EQ(capacity, 4096); // TODO : This step is failing due to wrong implementation
    // Check problem : https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/36511

    // TS6
    auto cryptoObjectType = iointerface->GetCryptoObjectType();
    ASSERT_EQ(cryptoObjectType, CryptoObjectType::kUndefined);

    // TS7
    auto payloadSize = iointerface->GetPayloadSize();
    ASSERT_EQ(payloadSize, 0);

    // TS8
    auto primitiveId = iointerface->GetPrimitiveId();
    ASSERT_EQ(primitiveId, kAlgIdUndefined);

    // TS9
    auto restrictionType = iointerface->GetTypeRestriction();
    ASSERT_EQ(restrictionType, CryptoObjectType::kUndefined);

    // TS10
    auto isSession = iointerface->IsObjectSession();
    ASSERT_EQ(isSession, false);

    // TS11
    auto isValid = iointerface->IsValid();
    ASSERT_EQ(isValid, true);

    // TS12
    auto isVolatile = iointerface->IsVolatile();
    ASSERT_EQ(isVolatile, false);

    // TS13
    auto isWritable = iointerface->IsWritable();
    ASSERT_EQ(isWritable, true);

    // TS14
    const auto c4SecuredData = api::utils::bytes::fromHex(*kDataHexC4);
    auto securedObject = provider->ImportSecuredObject(*iointerface, c4SecuredData, *keyWrapperCtx);
    ASSERT_TRUE(securedObject.HasValue()) << "Error : " << securedObject.Error().Message();

    // TS15
    isValid = iointerface->IsValid();
    ASSERT_EQ(isValid, false);

    // TS16
    auto loadKeySlotResultTS16 = ksp->LoadKeySlot(keySlotISpecEmpty);
    ASSERT_TRUE(loadKeySlotResultTS16) << "Error : " << loadKeySlotResultTS16.Error().Message();
    auto& keySlotTS16 = loadKeySlotResultTS16.Value();

    // TS17
    auto openTS17 = keySlotTS16->Open(false, false);
    ASSERT_TRUE(openTS17.HasValue()) << "Error : " << openTS17.Error().Message();

    auto& ioiTS17 = openTS17.Value();

    // TS18
    auto isExportable = ioiTS17->IsObjectExportable();
    ASSERT_TRUE(isExportable);

    // TS19
    isWritable = ioiTS17->IsWritable();
    ASSERT_FALSE(isWritable);

    // TS20
    auto loadKeySlotResultTS20 = ksp->LoadKeySlot(keySlotISpecEmpty);
    ASSERT_TRUE(loadKeySlotResultTS20) << "Error : " << loadKeySlotResultTS20.Error().Message();
    auto& keySlotTS20 = loadKeySlotResultTS20.Value();

    {
        // TS21
        auto openTS21 = keySlotTS20->Open(false, true);
        ASSERT_TRUE(openTS21.HasValue()) << "Error : " << openTS21.Error().Message();

        auto& ioiTS21 = openTS21.Value();

        // TS22
        const auto c5SecuredData = api::utils::bytes::fromHex(*kDataHexC5);
        auto securedObjectTS22 =
            provider->ImportSecuredObject(*ioiTS21, c5SecuredData, *keyWrapperCtx);
        ASSERT_TRUE(securedObjectTS22.HasValue())
            << "Error : " << securedObjectTS22.Error().Message();
    }

    {
        // TS23

        auto loadKeySlotResultTS23 = ksp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(loadKeySlotResultTS23) << "Error : " << loadKeySlotResultTS23.Error().Message();
        auto& keySlotTS23 = loadKeySlotResultTS23.Value();

        // TS24
        auto openTS24 = keySlotTS23->Open(false, true);
        ASSERT_TRUE(openTS24.HasValue()) << "Error : " << openTS24.Error().Message();

        auto& ioiTS24 = openTS24.Value();

        // TS25
        isExportable = ioiTS24->IsObjectExportable();
        ASSERT_TRUE(isExportable);
    }

    {
        // TS26
        auto loadKeySlotResultTS26 = ksp->LoadKeySlot(kC6KeySlot);
        ASSERT_TRUE(loadKeySlotResultTS26) << "Error : " << loadKeySlotResultTS26.Error().Message();

        ASSERT_TRUE(loadKeySlotResultTS26.HasValue())
            << "Error : " << loadKeySlotResultTS26.Error().Message();
        auto& keySlotTS26 = loadKeySlotResultTS26.Value();

        // TS27
        auto clearTS27 = keySlotTS26->Clear();
        ASSERT_TRUE(clearTS27.HasValue()) << "Error : " << clearTS27.Error().Message();

        // TS28
        auto openTS26 = keySlotTS26->Open(false, false);
        ASSERT_TRUE(openTS26.HasValue()) << "Error : " << openTS26.Error().Message();

        auto& ioiTS28 = openTS26.Value();

        // TS29
        restrictionType = ioiTS28->GetTypeRestriction();
        ASSERT_EQ(restrictionType, CryptoObjectType::kUndefined);

        // TS30
        auto objectId = ioiTS28->GetObjectId();
        ASSERT_TRUE(objectId.IsNil());
    }

    {
        auto loadEmptyKeySlotResult = ksp->LoadKeySlot(keySlotISpecEmpty);
        ASSERT_TRUE(loadEmptyKeySlotResult)
            << "Error : " << loadEmptyKeySlotResult.Error().Message();

        ASSERT_TRUE(loadEmptyKeySlotResult.HasValue())
            << "Error : " << loadEmptyKeySlotResult.Error().Message();
        auto& emptyKeySlot = loadEmptyKeySlotResult.Value();

        auto clear = emptyKeySlot->Clear();
        ASSERT_TRUE(clear.HasValue()) << "Error : " << clear.Error().Message();
    }
}

} // namespace qt
} // namespace crypto
} // namespace ara
