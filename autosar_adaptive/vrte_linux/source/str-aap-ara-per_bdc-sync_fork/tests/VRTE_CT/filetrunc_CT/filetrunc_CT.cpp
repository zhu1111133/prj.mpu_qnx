/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

// google tests
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sys/stat.h>

#include <cerrno>
#include <cstring>
#include <fstream>
#include <ios>

using ::testing::_;
using ::testing::Return;

constexpr auto database_path = "KVS_01";
constexpr auto kvsFilePath = "/opt/vrte/apps/file_truncation/per/kvs_01";

constexpr auto keyFloat = "testkeyfloat";
constexpr auto keyVectorFloat = "testkeyvector";
constexpr auto filestoragePhysicalPath = "/opt/vrte/apps/file_truncation/per/fs_01";

class FileTruncateTest : public ::testing::Test
{
protected:
    void
    SetUp() override
    { }

    void
    TearDown() override
    { }

    // obtain the file size
    long
    fileSize(const char* filename)
    {
        struct stat st;
        auto result = ::stat(filename, &st);
        if (result == -1)
        {
            std::cout << "ERROR: " << std::strerror(errno) << std::endl;
            return -1;
        }
        else
        {
            return st.st_size;
        }
    }

    const char* filename = "testfile";
    const std::ios_base::openmode filemode = std::ios_base::in | std::ios_base::out | std::ios_base::trunc;

    const char* quickfox = "The quick brown fox jumps over the lazy dog";
};

TEST_F(FileTruncateTest, StandardStream)
{
    auto f = std::fstream();

    for (auto i = 0; i < 10; i++)
    {
        f.open(filename, filemode);

        auto size = fileSize(filename);

        f << size << std::endl;
        ASSERT_EQ(size, 0U) << "File size should be zero.";

        f << quickfox << std::endl;
        f << quickfox << std::endl;
        f << quickfox << std::endl;
        f << quickfox << std::endl;
        f.close();
    }

    ASSERT_TRUE(true);
}

TEST_F(FileTruncateTest, KvsFloat)
{
    ara::core::InstanceSpecifier instSpec(database_path);
    auto kvsHdl = ara::per::OpenKeyValueStorage(instSpec);
    ASSERT_TRUE(kvsHdl) << "OpenKeyValueStorage failed " << kvsHdl.Error().Message();
    auto kvs = std::move(kvsHdl.Value());

    float value_r32 = 0.25F;

    auto resfloat = kvs->GetValue<float>(keyFloat);
    if (resfloat)
    {
        // if the KVS exist with saved value, use the same
        value_r32 = resfloat.Value();
    }
    auto result = kvs->SetValue(keyFloat, value_r32);
    ASSERT_TRUE(result);

    result = kvs->SyncToStorage();
    ASSERT_TRUE(result);

    // obtain initial filesize - file size should not grow
    long fileSizeBefore_l = fileSize(kvsFilePath);

    for (auto i = 0U; i < 10; i++)
    {
        auto result = kvs->SetValue(keyFloat, value_r32);
        ASSERT_TRUE(result);

        result = kvs->SyncToStorage();
        ASSERT_TRUE(result);

        // compare values after SyncToStorage
        float compare;
        auto resfloat = kvs->GetValue<float>(keyFloat);
        ASSERT_TRUE(resfloat);
        compare = resfloat.Value();

        ASSERT_FLOAT_EQ(compare, value_r32);
        value_r32 += 0.25F;
    }

    // check filesize after SyncToStorage
    long fileSizeAfter_l = fileSize(kvsFilePath);
    ASSERT_EQ(fileSizeBefore_l, fileSizeAfter_l);
}

TEST_F(FileTruncateTest, KvsVectorOfFloat)
{
    ara::core::InstanceSpecifier instSpec(database_path);
    auto kvsHdl = ara::per::OpenKeyValueStorage(instSpec);
    ASSERT_TRUE(kvsHdl) << "OpenKeyValueStorage failed " << kvsHdl.Error().Message();
    auto kvs = std::move(kvsHdl.Value());

    std::vector<float> vector = { 0.33F, 0.66F, 0.99F, 1.22F };

    auto resvector = kvs->GetValue<ara::core::Vector<float>>(keyVectorFloat);
    if (resvector)
    {
        // if the KVS exist with saved value, use the same
        vector = resvector.Value();
    }
    auto result = kvs->SetValue(keyVectorFloat, vector);

    ASSERT_TRUE(result);

    result = kvs->SyncToStorage();
    ASSERT_TRUE(result);

    // obtain initial filesize - file size should not grow
    long fileSizeBefore_l = fileSize(kvsFilePath);

    // obtain vector size
    auto vectorSizeBefore_l = vector.size();

    for (auto i = 0; i < 10; i++)
    {
        auto result = kvs->SetValue(keyVectorFloat, vector);
        ASSERT_TRUE(result);

        result = kvs->SyncToStorage();
        ASSERT_TRUE(result);

        // compare values after SyncToStorage
        std::vector<float> compare;
        auto resvector = kvs->GetValue<ara::core::Vector<float>>(keyVectorFloat);
        ASSERT_TRUE(resvector);
        compare = resvector.Value();

        ASSERT_FLOAT_EQ(compare[0], vector[0]);
        ASSERT_FLOAT_EQ(compare[1], vector[1]);
        ASSERT_FLOAT_EQ(compare[2], vector[2]);
        ASSERT_FLOAT_EQ(compare[3], vector[3]);

        ASSERT_EQ(vector.size(), vectorSizeBefore_l);

        // This causes the vector to grow
        resvector = kvs->GetValue<ara::core::Vector<float>>(keyVectorFloat);
        ASSERT_TRUE(resvector);
        vector = resvector.Value();

        for (auto i = 0U; i < vector.size(); i++)
        {
            vector[i] += 0.33F;
        }
    }

    // check filesize after SyncToStorage
    long fileSizeAfter_l = fileSize(kvsFilePath);
    ASSERT_EQ(fileSizeBefore_l, fileSizeAfter_l);
}

int
main(int argc, char** argv)
{
    Filesystem::DeleteFolder(filestoragePhysicalPath);

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    auto rt = ara::core::Initialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    testing::InitGoogleTest(&argc, argv);
    auto gt = RUN_ALL_TESTS();

    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return gt;
}
