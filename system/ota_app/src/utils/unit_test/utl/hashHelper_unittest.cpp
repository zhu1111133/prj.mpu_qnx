#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "hashHelper.hpp"
#include "poco/poco_hash_includes.hpp"
#include <array>
#include <cstdio>
#include <fstream>

namespace {

using bosch::bsw::swupdate::utl::HashHelper;

class HashHelperTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        Poco::StubControl::reset();
    }

    void TearDown() override
    {
        Poco::StubControl::reset();
    }
};

TEST_F(HashHelperTest, GetHashReturnsDigestForSupportedAlgorithms)
{
    const std::string testFile = "/tmp/hash_test.txt";
    std::ofstream(testFile) << "test content";

    const std::array<HashHelper::Algorithm, 5> algorithms{
        HashHelper::Algorithm::MD5,
        HashHelper::Algorithm::SHA1,
        HashHelper::Algorithm::SHA256,
        HashHelper::Algorithm::SHA384,
        HashHelper::Algorithm::SHA512,
    };

    for (const auto algorithm : algorithms) {
        HashHelper hashHelper(testFile, algorithm);
        EXPECT_EQ(hashHelper.getHash(), "FAKE_HASH");
    }

    std::remove(testFile.c_str());
}

TEST_F(HashHelperTest, GetHashReturnsEmptyWhenAlgorithmIsInvalid)
{
    const std::string testFile = "/tmp/hash_test_invalid_algo.txt";
    std::ofstream(testFile) << "test content";

    const auto invalidAlgorithm = static_cast<HashHelper::Algorithm>(0xFFU);
    HashHelper hashHelper(testFile, invalidAlgorithm);
    EXPECT_TRUE(hashHelper.getHash().empty());

    std::remove(testFile.c_str());
}

TEST_F(HashHelperTest, GetHashReturnsEmptyWhenFileStreamThrows)
{
    Poco::StubControl::throwOnFileOpen = true;

    HashHelper hashHelper("/tmp/hash_test_file_throw.txt", HashHelper::Algorithm::SHA256);
    EXPECT_TRUE(hashHelper.getHash().empty());
}

TEST_F(HashHelperTest, GetHashReturnsEmptyWhenDigestStreamThrows)
{
    const std::string testFile = "/tmp/hash_test_ignore_throw.txt";
    std::ofstream(testFile) << "test content";
    Poco::StubControl::throwOnIgnore = true;

    HashHelper hashHelper(testFile, HashHelper::Algorithm::SHA256);
    EXPECT_TRUE(hashHelper.getHash().empty());

    std::remove(testFile.c_str());
}

}  // namespace