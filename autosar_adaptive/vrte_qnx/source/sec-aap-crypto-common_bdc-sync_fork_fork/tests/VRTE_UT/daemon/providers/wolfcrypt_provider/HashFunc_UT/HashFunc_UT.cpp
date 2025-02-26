#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "MockKeyStorageProvider.hpp"
#include "MockWolfsslLib.hpp"

#include "AlgId.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "ksp/KeyStorageProviderFactory.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/HashFuncImpl.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;

std::shared_ptr<datastore::hashfunc::DataWrapper> GetDw()
{
    std::uint64_t hashId = 0;
    datastore::GetInstance().HashFunc.Add(hashId);
    return datastore::GetInstance().HashFunc.Get(hashId);
}

class DaemonWolfsslHashFunc : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
    NiceMock<MockKeyStorageProvider> mKsp;
};

TEST_F(DaemonWolfsslHashFunc, Start)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_256};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    auto res = hash.Start(data);
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.Start failed";
}

TEST_F(DaemonWolfsslHashFunc, StartInitFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::kCtxAlgIdEnd};

    EXPECT_CALL(mWolfssl, wc_HashInit).WillOnce(Return(-1));

    auto res = hash.Start({});

    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.StartInitFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, StartUpdateFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::kCtxAlgIdEnd};

    EXPECT_CALL(mWolfssl, wc_HashUpdate).WillOnce(Return(-1));

    byte data[] = "0123456789abcdef0123456789abcdef0123456";

    auto res = hash.Start(data);

    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.StartUpdateFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, StartWithKeyId)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_256};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillRepeatedly(
            Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromValue()));

    auto res = hash.Start(1);
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.StartWithKeyId failed";
}

TEST_F(DaemonWolfsslHashFunc, StartWithKeyIdFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_256};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto res = hash.Start(1);
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.StartWithKeyIdFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, Update)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    auto res = hash.Update(data);
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.Update failed";
}

TEST_F(DaemonWolfsslHashFunc, UpdateFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    EXPECT_CALL(mWolfssl, wc_HashUpdate).WillOnce(Return(-1));

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    auto res = hash.Update(data);
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.UpdateFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, UpdateWithKeyId)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    auto res = hash.Update(1);
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.UpdateWithKeyId failed";
}

TEST_F(DaemonWolfsslHashFunc, UpdateWithKeyIdFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    EXPECT_CALL(mKsp, GetCryptoObjectData)
        .WillOnce(Return(core::Result<const IKeyStorageProvider::CryptoMaterialDataType>::FromError(
            CryptoErrc::kUnreservedResource)));

    auto res = hash.Update(1);
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.UpdateWithKeyIdFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, Finish)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    auto res = hash.Finish();
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.Finish failed";
}

TEST_F(DaemonWolfsslHashFunc, FinishDigestSizeFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    EXPECT_CALL(mWolfssl, wc_HashGetDigestSize).WillOnce(Return(-1));

    auto res = hash.Finish();
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.FinishDigestSizeFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, FinishHashFinalFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    EXPECT_CALL(mWolfssl, wc_HashFinal).WillOnce(Return(-1));

    auto res = hash.Finish();
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.FinishHashFinalFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, FinishHashFreeFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    EXPECT_CALL(mWolfssl, wc_HashFree).WillOnce(Return(-1));

    auto res = hash.Finish();
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.FinishHashFreeFailed failed";
}

TEST_F(DaemonWolfsslHashFunc, GetDigest)
{
    std::uint64_t hashId = 0;
    datastore::GetInstance().HashFunc.Add(hashId);
    std::vector<std::uint8_t> digest{1, 2};
    datastore::GetInstance().HashFunc.Get(hashId)->SetDigest(digest);
    auto dw = datastore::GetInstance().HashFunc.Get(hashId);

    providers::wolfcrypt_provider::HashFuncImpl hash{dw, mKsp, CtxAlgId::SHA_1};

    std::vector<std::uint8_t> outData(10);
    size_t outSize = outData.size();
    auto res = hash.GetDigest(outData.data(), outSize);
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.GetDigest failed";
}

TEST_F(DaemonWolfsslHashFunc, GetDigestFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::SHA_1};

    std::vector<std::uint8_t> outData;
    size_t outSize{};
    auto res = hash.GetDigest(outData.data(), outSize);
    ASSERT_NE(res, CryptoErrc::kNoError) << "hash.GetDigest failed";
}

TEST_F(DaemonWolfsslHashFunc, Compare)
{
    std::uint64_t hashId = 0;
    datastore::GetInstance().HashFunc.Add(hashId);
    std::vector<std::uint8_t> digest{1, 2};
    datastore::GetInstance().HashFunc.Get(hashId)->SetDigest(digest);
    auto dw = datastore::GetInstance().HashFunc.Get(hashId);

    providers::wolfcrypt_provider::HashFuncImpl hash{dw, mKsp, CtxAlgId::SHA_1};

    std::vector<std::uint8_t> outData{1, 2};
    bool compareResult{false};
    const size_t offset{0};
    auto res = hash.Compare(outData, offset, compareResult);
    ASSERT_TRUE(compareResult) << "hash.Compare compareResult should be true";
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.Compare failed";
}

TEST_F(DaemonWolfsslHashFunc, Compare__OffsetBiggerThanDataSize)
{
    std::uint64_t hashId = 0;
    datastore::GetInstance().HashFunc.Add(hashId);
    std::vector<std::uint8_t> digest{1, 2};
    datastore::GetInstance().HashFunc.Get(hashId)->SetDigest(digest);
    auto dw = datastore::GetInstance().HashFunc.Get(hashId);

    providers::wolfcrypt_provider::HashFuncImpl hash{dw, mKsp, CtxAlgId::SHA_1};

    std::vector<std::uint8_t> outData{1, 2};
    bool compareResult{false};
    const size_t offset{20};
    auto res = hash.Compare(outData, offset, compareResult);
    ASSERT_FALSE(compareResult) << "hash.Compare compareResult should be false";
    ASSERT_EQ(res, CryptoErrc::kAboveBoundary) << "hash.Compare failed";
}

TEST_F(DaemonWolfsslHashFunc, CompareResultFailed)
{
    std::uint64_t hashId = 0;
    datastore::GetInstance().HashFunc.Add(hashId);
    std::vector<std::uint8_t> digest{1, 2};
    datastore::GetInstance().HashFunc.Get(hashId)->SetDigest(digest);
    auto dw = datastore::GetInstance().HashFunc.Get(hashId);

    providers::wolfcrypt_provider::HashFuncImpl hash{dw, mKsp, CtxAlgId::SHA_1};

    std::vector<std::uint8_t> outData{1};
    bool compareResult{false};
    const size_t offset{0};
    auto res = hash.Compare(outData, offset, compareResult);
    ASSERT_FALSE(compareResult) << "hash.Compare compareResult should be false";
    ASSERT_EQ(res, CryptoErrc::kNoError) << "hash.Compare failed";
}

TEST_F(DaemonWolfsslHashFunc, Hash_StartFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::kCtxAlgIdEnd};

    EXPECT_CALL(mWolfssl, wc_HashInit).WillOnce(Return(-1));

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::vector<std::uint8_t> outData(10);

    auto res = hash.Hash(data, 32, outData, {});

    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslHashFunc, Hash_UpdateFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::kCtxAlgIdEnd};

    EXPECT_CALL(mWolfssl, wc_HashUpdate).WillOnce(Return(-1));

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::vector<std::uint8_t> outData(10);

    auto res = hash.Hash(data, 32, outData, {});

    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslHashFunc, Hash_FinishFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::kCtxAlgIdEnd};

    EXPECT_CALL(mWolfssl, wc_HashFinal).WillOnce(Return(-1));

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::vector<std::uint8_t> outData(10);

    auto res = hash.Hash(data, 32, outData, {});

    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslHashFunc, Hash_GetDigestFailed)
{
    providers::wolfcrypt_provider::HashFuncImpl hash{GetDw(), mKsp, CtxAlgId::kCtxAlgIdEnd};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::vector<std::uint8_t> outData;

    auto res = hash.Hash(data, 32, outData, {});

    ASSERT_FALSE(res);
}

TEST_F(DaemonWolfsslHashFunc, Hash)
{
    EXPECT_CALL(mWolfssl, wc_HashGetDigestSize).WillOnce(Return(2));

    std::uint64_t hashId = 0;
    datastore::GetInstance().HashFunc.Add(hashId);
    auto dw = datastore::GetInstance().HashFunc.Get(hashId);

    providers::wolfcrypt_provider::HashFuncImpl hash{dw, mKsp, CtxAlgId::SHA_1};

    byte data[] = "0123456789abcdef0123456789abcdef0123456";
    std::vector<std::uint8_t> outData(10);

    auto res = hash.Hash(data, 32, outData, {});
    ASSERT_FALSE(res);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
