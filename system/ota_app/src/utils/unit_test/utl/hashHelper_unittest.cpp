#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "hashHelper.hpp"
#include "poco/poco_hash_includes.hpp"
#include <fstream>

namespace {

using bosch::bsw::swupdate::utl::HashHelper;

TEST(HashHelperTest, ConstructorWithValidAlgorithm)
{
    // Create a temporary test file
    const std::string testFile = "/tmp/hash_test.txt";
    std::ofstream ofs(testFile);
    ofs << "test content";
    ofs.close();

    // Test constructor doesn't crash
    HashHelper hashHelper(testFile, HashHelper::Algorithm::SHA256);
    
    // Clean up
    remove(testFile.c_str());
    
    // If we reach here, constructor worked
    SUCCEED();
}

TEST(HashHelperTest, GetHashReturnsString)
{
    const std::string testFile = "/tmp/hash_test2.txt";
    std::ofstream ofs(testFile);
    ofs << "test";
    ofs.close();

    HashHelper hashHelper(testFile, HashHelper::Algorithm::SHA256);
    std::string hash = hashHelper.getHash();
    
    // Hash should not be empty
    EXPECT_FALSE(hash.empty());
    
    remove(testFile.c_str());
}

}  // namespace