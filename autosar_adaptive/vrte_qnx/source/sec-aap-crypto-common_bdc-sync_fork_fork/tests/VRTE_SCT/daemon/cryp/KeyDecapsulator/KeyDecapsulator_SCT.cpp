#include "AlgIdFuncs.hpp"
#include "MockKeyStorageProvider.hpp"
#include "datastore/KeyWrapper.hpp"
#include "handlers/KeyDecapsulator.hpp"
#include "providers/wolfcrypt_provider/KeyDecapsulatorImpl.hpp"
#include "util/BytesUtil.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;

namespace
{
const std::vector<std::uint8_t> kPrivKeyDec{api::utils::bytes::fromHex(
    "308204a40201000282010100afc9331970a30c88e4d53af8d4093b005ed73c531731d5d007860f5af7fd0d81d6"
    "81629e60775f0d4133e950da112b7d4ae6256e2dffcefba817ea647e51d70da210769e5606d80245348f0970ee"
    "d67fac27b903452e056044d074d03514d5d85beb598348bcf01b65c21ca1319b273c29af93d8c146f0786d5ca3"
    "63c34a14ab0303fb74bd84e3c9b560e8f7d57e58406347f9662b674a234e22cafb3ba465ce240b00b180acfd9a"
    "18f0f3af408bff9a6c8cf5a5858c18731ece612efbb73ec3c8da916d7f68d16c85def455b015f3c75da9679ef7"
    "4b280e6d96b313875dec4119e4975f40e266c63b7a67937b5113288582b251e63e27df4d5ab7598e3034970203"
    "01000102820100035e297410859595183d4263946f973c97c7c57bb3a675f9d2be472dd5cb4559c7104dee3075"
    "59054063bf6b64bbc1e1250a9c8dc5d7d6d159144c381fdea25488ef8a363f2d4996f7f20fd6b0779c8ed66f87"
    "97800c34789018f31d9546c3b6e10f280ead0ce1a1918b861ce54ace7c6dcb3a28b6f4d960fbadcd7b929f75eb"
    "7a4e1bd9b8bc49995e66b9466b2dd8e19704e870dda29f223d06d4a4860a4f5ce4891ae0f71abe995139d81497"
    "82144ba8b22fb4e743e664baa696d0ece3e6f6cb7d917b14a9bc69dedadb6ad2009227fc64bbb0be59b4e1eb02"
    "810968fc5a05968907a981284a4f22cb1f35a544c28509ffd0cde82c3ec06ea35f751890ffc102818100dc5350"
    "b748c8e4ccb2ab88fe8630354e1d3004e2d8093a96da17f26606a82f2aaa6e5482636c15138382b7715ff13f47"
    "28bcc05dff027f9c4f159db825a672e1dd3ef35c2ea1bfc4f3c911feb44e97b17cb299b417e59234e6da6fd56c"
    "03980da53ffa90f3a75dfcd8b94175579b173eb0785927f4925aac5ea9c3603928e74702818100cc3fae9b92a9"
    "bdbbaf6c1f8eb4f31bf744d9ad09242b95b19c07e55b003666eb19c928609f10eedfd717081ef871d9d2dbdcd9"
    "3a08b2b047b6fc90054a5b5df7c40fb7615f743c0fc89428227fc6d68c6dbe6ed993220d28bce2183302c59ccc"
    "0327f4f06335ec70eb3970fdd3f307b2c230ada1240a760ac4cfd7bdf49c90310281803e3c0a80bb3e83e28e55"
    "85ccdf7a9e94020a9e56b54f660d566d8d3ae4867d4c3ff80a470a6e6d45a5d036a0ffc8d566f44adccbb04cb4"
    "5f22b7a8656bbd2896443893e56606aa74a7a8143d2e1145280d6125a989567f8611ef81c7774b4c980e259451"
    "7d81b93ac2bd119063be9b4249f6b4b8648d32af9dcdb63267f2f5e102818100a44b717bc8fceb170723f53a88"
    "c9a9ac3c60d0b4b2b8b0801edfa7198d51357655d69eb9221aafdbb49bdd377467b86cc9d89b8ff8212c757377"
    "33ae5dc2a312c34e5517697e093635052047a7fadce836fae115f92981e64c119e9fa1d22daf59b6916bb09256"
    "affa36c9721444c0e3851b3cff8b0b332ab467efc5e7f6ec7102818100b6eb827a8640a03c44c4ee29db057705"
    "29fa237912b01ea9979b17ecba60fefdb8a94839841959080f6ea48dbd8776522a1bbe79647bbfd0ee2f8966aa"
    "30a23d354ce0f302c39baa0d3e01b3bea715053bfe6850a43d2281c54da67228e4dd53775c8b4ff0aef01c2956"
    "4bb2252a4cd85b3800f4d2c4febd60781dca820b5b06")};

const std::vector<std::uint8_t> kEncapsulatedData{
    api::utils::bytes::fromHex("2de5373c640844d15efb112df329312118f1f9ed971e2c8b3f9aecb6fbbb7d0"
                               "b26992a2b7ef0b3f4fcd506cd1fe721"
                               "f021f88ae36380d5071c19c6da71dd75e8de40f3a40d52c19950ed1b605b84d"
                               "557daad804f833b508139fbc91f9d79"
                               "7ab782ba1eb7fc472d88ac33f7016f85a46b0f223aeb10395192b09180bff7d"
                               "45e890b6c145f490e0fa5cf8191e843"
                               "05f930691e25e1075fdca4b42656cec5a784dd6893460c15e8ba4560c177c69"
                               "d97c34c9d0c8e3892fa8418388c04af"
                               "ea5b4a3e1ed13b79e569dbd5c9032b10439d1c681bf204c8aba27b7285da151"
                               "0138dc934fa7dce6a98de870a354eda"
                               "65ed14fa00f9ee6bb6e6b29d886444abcba52261f0f93e9eb75d4f1370aac5a"
                               "e46e5097b8d273f70b052f7dc95")};
} // namespace

class SctDaemonCrypKeyDecapsulator : public ::testing::Test
{
protected:
    ipc::CryptoDataType shm;
    NiceMock<MockKeyStorageProvider> ksp;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType contentPropsFromKsp;

    handlers::KeyDecapsulator handler{
        ipc::crypto_providers::WOLFCRYPT_PROVIDER,
        &shm,
        std::make_unique<providers::wolfcrypt_provider::KeyDecapsulatorImpl>(ksp),
    };
};

TEST_F(SctDaemonCrypKeyDecapsulator, SCT1_UnsupportedRequest)
{
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::GenerateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}

TEST_F(SctDaemonCrypKeyDecapsulator, SCT2_DecapsulateKey_Kdf_Fails)
{
    auto const privKeyId = 1;
    shm.KeyHandleId = privKeyId;

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kEncapsulatedData.data(), kEncapsulatedData.size());
    shm.buffType.inOutSz_1 = kEncapsulatedData.size();

    const std::vector<std::uint8_t> salt{api::utils::bytes::fromHex(
        "81ff4d9275c517f1ce270c7485720e7d2185e2d5352c3923f01dbfc914cba9a3")};

    const std::uint64_t kdfId = 1;
    shm.Id_1 = kdfId;

    CryptoAlgId kekAlgId = CtxAlgId::KEYWRAP_AES_128;
    shm.Id_2 = kekAlgId;

    const auto keyingDataAlgId = KeyAlgId::kAes128;
    shm.Id_4 = keyingDataAlgId;

    std::unordered_map<uint32_t, std::vector<uint8_t>> kspMap;

    uint32_t kspCounter = 500;

    EXPECT_CALL(ksp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&kspMap, &kspCounter](
                       const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize = 0) -> core::Result<ResourceId> {
                std::vector<uint8_t> data;
                data.assign(keyData, keyData + keyDataSize);
                ++kspCounter;
                kspMap.insert({kspCounter, data});
                return {kspCounter};
            }));

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(Invoke([&kspMap](ResourceId resourceId)
                                   -> core::Result<
                                       const IKeyStorageProvider::CryptoMaterialDataType> {
            if (resourceId == privKeyId)
                return IKeyStorageProvider::CryptoMaterialDataType{kPrivKeyDec.data(),
                                                                   kPrivKeyDec.size()};
            auto it = kspMap.find(resourceId);
            if (it == kspMap.end())

            {
                return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    CryptoErrc::kRuntimeFault);
            }
            return IKeyStorageProvider::CryptoMaterialDataType{it->second.data(),
                                                               it->second.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KEMDecapsulateKey});
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kRuntimeFault)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypKeyDecapsulator, SCT3_SetKeyAndDecapsulateKey)
{
    auto const privKeyId = 1;
    shm.KeyHandleId = privKeyId;

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));

    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kEncapsulatedData.data(), kEncapsulatedData.size());
    shm.buffType.inOutSz_1 = kEncapsulatedData.size();

    const std::vector<std::uint8_t> salt{api::utils::bytes::fromHex(
        "81ff4d9275c517f1ce270c7485720e7d2185e2d5352c3923f01dbfc914cba9a3")};

    const std::uint64_t kdfId = 1;
    shm.Id_1 = kdfId;

    CryptoAlgId kekAlgId = CtxAlgId::KEYWRAP_AES_128;
    shm.Id_2 = kekAlgId;

    datastore::GetInstance().KeyWrapper.Add(kekAlgId);

    const auto keyingDataAlgId = KeyAlgId::kAes128;
    shm.Id_4 = keyingDataAlgId;

    datastore::GetInstance().Kdf.Add(kdfId);
    datastore::GetInstance().Kdf.Get(kdfId)->SetSalt(salt);
    datastore::GetInstance().Kdf.Get(kdfId)->SetAlgId(CtxAlgId::PBKDF2_SHA_256);
    datastore::GetInstance().Kdf.Get(kdfId)->SetIterations(1100);
    datastore::GetInstance().Kdf.Get(kdfId)->SetTargetKeySize(16);

    std::unordered_map<uint32_t, std::vector<uint8_t>> kspMap;

    uint32_t kspCounter = 500;

    EXPECT_CALL(ksp, InsertCryptoObject)
        .WillRepeatedly(
            Invoke([&kspMap, &kspCounter](
                       const IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
                       const std::uint8_t* keyData,
                       size_t keyDataSize = 0) -> core::Result<ResourceId> {
                std::vector<uint8_t> data;
                data.assign(keyData, keyData + keyDataSize);
                ++kspCounter;
                kspMap.insert({kspCounter, data});
                return {kspCounter};
            }));

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(Invoke([&kspMap](ResourceId resourceId)
                                   -> core::Result<
                                       const IKeyStorageProvider::CryptoMaterialDataType> {
            if (resourceId == privKeyId)
            {
                return IKeyStorageProvider::CryptoMaterialDataType{kPrivKeyDec.data(),
                                                                   kPrivKeyDec.size()};
            }
            auto it = kspMap.find(resourceId);
            if (it == kspMap.end())

            {
                return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    CryptoErrc::kRuntimeFault);
            }
            return IKeyStorageProvider::CryptoMaterialDataType{it->second.data(),
                                                               it->second.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KEMDecapsulateKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}

TEST_F(SctDaemonCrypKeyDecapsulator, SCT4_SetKeyAndDecapsulateSeed)
{
    auto const privKeyId = 1;
    shm.KeyHandleId = privKeyId;

    contentPropsFromKsp.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    EXPECT_CALL(ksp, GetCryptoObjectContentProps).WillRepeatedly(Return(contentPropsFromKsp));
    auto rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::SetKey});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError);

    memcpy(shm.buffType.inOut_1.data(), kEncapsulatedData.data(), kEncapsulatedData.size());
    shm.buffType.inOutSz_1 = kEncapsulatedData.size();

    std::unordered_map<uint32_t, std::vector<uint8_t>> kspMap;

    EXPECT_CALL(ksp, GetCryptoObjectData)
        .WillRepeatedly(Invoke([&kspMap](ResourceId resourceId)
                                   -> core::Result<
                                       const IKeyStorageProvider::CryptoMaterialDataType> {
            if (resourceId == privKeyId)
            {
                return IKeyStorageProvider::CryptoMaterialDataType{kPrivKeyDec.data(),
                                                                   kPrivKeyDec.size()};
            }
            auto it = kspMap.find(resourceId);
            if (it == kspMap.end())

            {
                return core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
                    CryptoErrc::kRuntimeFault);
            }
            return IKeyStorageProvider::CryptoMaterialDataType{it->second.data(),
                                                               it->second.size()};
        }));

    rc = handler.handleClientRequest(ipc::IPCRequest{ipc::ReqID::KEMDecapsulateSeed});
    ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(shm.ErrorCode, CryptoErrc::kNoError)
        << "Error : " << MakeErrorCode(shm.ErrorCode, 0).Message();
}
} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
