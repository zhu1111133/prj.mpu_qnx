#include "BytesUtil.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "datastore/HashFunc.hpp"
#include "datastore/Kdf.hpp"
#include "datastore/KeyWrapper.hpp"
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
using namespace ara::crypto;
using namespace svc::crypto::datastore;

TEST(DataStore, GetInstance_Kdf)
{
    std::uint64_t idKdf = 0;

    GetInstance().Kdf.Add(idKdf);
    EXPECT_NE(nullptr, GetInstance().Kdf.Get(0));

    GetInstance().Kdf.Remove(idKdf);
    EXPECT_EQ(nullptr, GetInstance().Kdf.Get(0));
}

TEST(DataStore, GetInstance_HashFunc)
{
    std::uint64_t idHashFunc = 1;

    GetInstance().HashFunc.Add(idHashFunc);
    EXPECT_NE(nullptr, GetInstance().HashFunc.Get(1));

    GetInstance().HashFunc.Remove(idHashFunc);
    EXPECT_EQ(nullptr, GetInstance().HashFunc.Get(1));
}

TEST(DataStore, GetInstance_KeyWrapper)
{
    std::uint64_t idKeyWrapper = 2;

    GetInstance().KeyWrapper.Add(idKeyWrapper);
    EXPECT_NE(nullptr, GetInstance().KeyWrapper.Get(2));

    GetInstance().KeyWrapper.Remove(idKeyWrapper);
    EXPECT_EQ(nullptr, GetInstance().KeyWrapper.Get(2));
}

TEST(HashFunc, Set_NotSetData)
{
    std::vector<std::uint8_t> digestOk{0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8};
    std::vector<std::uint8_t> digestEmpty{};

    hashfunc::Data data{};
    data.Digest = digestOk;

    hashfunc::DataWrapper dataWrapper{};

    EXPECT_EQ(digestEmpty, dataWrapper.Get().Digest);
}

TEST(HashFunc, GetDigestMemCopyFails)
{
    hashfunc::DataWrapper dataWrapper{};

    std::vector<uint8_t> digest;
    digest.resize(32);
    dataWrapper.SetDigest(digest);

    size_t outSize = 0;
    ASSERT_FALSE(dataWrapper.GetDigest(nullptr, outSize));
}

TEST(HashFunc, Set_SetData)
{
    std::vector<std::uint8_t> digestOk{0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8};
    std::vector<std::uint8_t> digestEmpty{};

    hashfunc::Data data{};
    data.Digest = digestOk;

    hashfunc::DataWrapper dataWrapper{};

    dataWrapper.Set(data);
    EXPECT_EQ(digestOk, dataWrapper.Get().Digest);
}

TEST(HashFunc, SetDigest_NotSet)
{
    size_t digestSize = 0;

    hashfunc::DataWrapper dataWrapper{};

    ASSERT_FALSE(dataWrapper.GetDigest(nullptr, digestSize));
    ASSERT_EQ(0, digestSize);
}

TEST(HashFunc, SetDigest_Set)
{
    std::vector<std::uint8_t> digestOk{0x92, 0xa0, 0x09, 0xa9, 0xf0, 0xd4, 0xca, 0xb8};
    std::vector<std::uint8_t> digestEmpty{};

    size_t digestSize{8};
    std::vector<uint8_t> digestResult{};
    digestResult.resize(digestSize);

    hashfunc::DataWrapper dataWrapper{};

    dataWrapper.SetDigest(digestOk);
    ASSERT_TRUE(dataWrapper.GetDigest(digestResult.data(), digestSize));
    ASSERT_EQ(8, digestSize);
    ASSERT_EQ(0, memcmp(digestOk.data(), digestResult.data(), digestSize));
}

TEST(Kdf, Set_Kdf_NotSet)
{
    std::vector<std::uint8_t> salt{0x92, 0xa0, 0x09, 0xa9};
    std::vector<std::uint8_t> saltDefault{0x11, 0x22, 0x33, 0x44};
    std::vector<std::uint8_t> saltEmpty{};

    std::uint32_t srcKmId{7};
    std::uint64_t algId{1};
    std::size_t keySize{128};
    std::uint32_t iterations{50};

    kdf::Data data{};

    data.salt = saltEmpty;
    data.srcKmId = srcKmId;
    data.targetAlgId = algId;
    data.targetKeySize = keySize;
    data.iterations = iterations;

    kdf::DataWrapper dataWrapper{};

    ASSERT_EQ(saltEmpty, dataWrapper.Get().salt);

    ASSERT_EQ(0, dataWrapper.Get().srcKmId);
    ASSERT_EQ(0, dataWrapper.Get().targetAlgId);
    ASSERT_EQ(0, dataWrapper.Get().targetKeySize);
    ASSERT_EQ(0, dataWrapper.Get().iterations);
}

TEST(Kdf, Set_Kdf_SetSaltEmpty)
{
    const kdf::Data data{};

    kdf::DataWrapper dataWrapper{};

    dataWrapper.Set(data);
    ASSERT_TRUE(dataWrapper.Get().salt.empty());
}

TEST(Kdf, Set_Kdf_SetData)
{
    std::vector<std::uint8_t> salt{0x92, 0xa0, 0x09, 0xa9};
    std::vector<std::uint8_t> saltDefault{0x11, 0x22, 0x33, 0x44};
    std::vector<std::uint8_t> saltEmpty{};

    std::uint32_t srcKmId{7};
    std::uint64_t algId{1};
    std::size_t keySize{128};
    std::uint32_t iterations{50};

    kdf::Data data{};

    data.salt = salt;
    data.srcKmId = srcKmId;
    data.targetAlgId = algId;
    data.targetKeySize = keySize;
    data.iterations = iterations;

    kdf::DataWrapper dataWrapper{};

    dataWrapper.Set(data);

    ASSERT_EQ(salt, dataWrapper.Get().salt);
    ASSERT_EQ(srcKmId, dataWrapper.Get().srcKmId);
    ASSERT_EQ(algId, dataWrapper.Get().targetAlgId);
    ASSERT_EQ(keySize, dataWrapper.Get().targetKeySize);
    ASSERT_EQ(iterations, dataWrapper.Get().iterations);
}

TEST(Kdf, SetSalt_NotSet)
{
    std::vector<std::uint8_t> saltEmpty{};

    kdf::DataWrapper dataWrapper{};

    ASSERT_EQ(saltEmpty, dataWrapper.Get().salt);
}

TEST(Kdf, SetSalt_Set)
{
    const std::array<uint8_t, 4> salt{0x92, 0xa0, 0x09, 0xa9};
    std::vector<std::uint8_t> saltResult{0x92, 0xa0, 0x09, 0xa9};
    std::vector<std::uint8_t> saltEmpty{};

    kdf::DataWrapper dataWrapper{};

    dataWrapper.SetSalt(salt);
    ASSERT_EQ(saltResult, dataWrapper.Get().salt);
}

TEST(Kdf, SetSrcKMId_NotSet)
{
    kdf::DataWrapper dataWrapper{};

    ASSERT_EQ(0, dataWrapper.Get().srcKmId);
}

TEST(Kdf, SetSrcKMId_Set)
{
    kdf::DataWrapper dataWrapper{};

    std::uint32_t srcKmId{7};

    dataWrapper.SetSrcKMId(srcKmId);
    ASSERT_EQ(srcKmId, dataWrapper.Get().srcKmId);
}

TEST(Kdf, SetTargetAlgId_NotSet)
{
    kdf::DataWrapper dataWrapper{};

    ASSERT_EQ(0, dataWrapper.Get().targetAlgId);
}

TEST(Kdf, SetTargetAlgId_Set)
{
    kdf::DataWrapper dataWrapper{};

    std::uint64_t algId{1};

    dataWrapper.SetTargetAlgId(algId);
    ASSERT_EQ(algId, dataWrapper.Get().targetAlgId);
}

TEST(Kdf, SetAlgId)
{
    kdf::DataWrapper dataWrapper{};

    std::uint64_t algId{1};

    dataWrapper.SetAlgId(algId);
    ASSERT_EQ(algId, dataWrapper.Get().algId);
}

TEST(Kdf, SetKeySize_NotSet)
{
    kdf::DataWrapper dataWrapper{};

    ASSERT_EQ(0, dataWrapper.Get().targetKeySize);
}

TEST(Kdf, SetKeySize_Set)
{
    kdf::DataWrapper dataWrapper{};

    std::size_t keySize{128};

    dataWrapper.SetTargetKeySize(keySize);
    ASSERT_EQ(keySize, dataWrapper.Get().targetKeySize);
}

TEST(Kdf, SetIterations)
{
    kdf::DataWrapper dataWrapper{};

    std::uint32_t iterations{50};

    ASSERT_EQ(0, dataWrapper.Get().iterations);
    dataWrapper.SetIterations(iterations);
    ASSERT_EQ(iterations, dataWrapper.Get().iterations);
}

TEST(Kdf, SetTargetAllowedUsage)
{
    constexpr auto usage = kAllowDataEncryption;

    kdf::DataWrapper dataWrapper{};
    ASSERT_EQ(0, dataWrapper.Get().targetAllowedUsage);

    dataWrapper.SetTargetAllowedUsage(usage);
    ASSERT_EQ(usage, dataWrapper.Get().targetAllowedUsage);
}

TEST(Kdf, SetCtxLabel)
{
    constexpr std::array<uint8_t, 10> ctxLabel{};

    kdf::DataWrapper dataWrapper{};
    ASSERT_TRUE(dataWrapper.Get().ctxLabel.empty());

    dataWrapper.SetCtxLabel(ctxLabel);

    const auto ctxLabelSet = dataWrapper.Get().ctxLabel;
    ASSERT_TRUE(api::utils::bytes::eq(ctxLabelSet.data(),
                                      ctxLabelSet.size(),
                                      &ctxLabel[0],
                                      sizeof(ctxLabel)));
}

TEST(Kdf, SetEmptyCtxLabel)
{
    kdf::DataWrapper dataWrapper{};

    dataWrapper.SetCtxLabel({});

    const auto ctxLabelSet = dataWrapper.Get().ctxLabel;
    ASSERT_TRUE(ctxLabelSet.empty());
}

TEST(KeyWrapper, Set_KeyWrapper_NotSet)
{
    keywrapper::DataWrapper dataWrapper{};

    ASSERT_EQ(0, dataWrapper.Get().KeyId);
}

TEST(KeyWrapper, Set_KeyWrapper_Set)
{
    keywrapper::Data data{};
    data.KeyId = 2;

    keywrapper::DataWrapper dataWrapper{};

    dataWrapper.Set(data);
    ASSERT_EQ(data.KeyId, dataWrapper.Get().KeyId);
}

TEST(KeyWrapper, SetKey_NotSet)
{
    keywrapper::DataWrapper dataWrapper{};

    ASSERT_EQ(0, dataWrapper.Get().KeyId);
}

TEST(KeyWrapper, SetKey_Set)
{
    std::uint32_t id{5};

    keywrapper::DataWrapper dataWrapper{};

    dataWrapper.SetKey(id);
    ASSERT_EQ(id, dataWrapper.Get().KeyId);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
