/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

// google tests
#include "utils/chrono_measurement.h"

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

///
/// @brief DB path for keys
///
static constexpr auto database_path = "KVS_01";

///
/// @brief factory short name for path for FS
///
static constexpr const char* factoryShortName = "FS_01";

///
/// @brief speed measurement test class
///
/// class to make some speed tests for KVS and FS read/write
/// should be compile with "ENABLE_CHRONO_MEASUREMENT" enabled in "CMakeLists.txt" of root directory
/// prints out the measurements to "stderr"
///

class SpeedMeasurementTest : public ::testing::Test
{
protected:
    ///
    /// @brief create name in "nameBuffer"
    ///
    /// create a name "Key%d" with %d will be replace by an index number.
    /// string memory of "nameBuffer" is used as return value
    ///
    /// @param[in] index : index value
    ///
    static std::string
    createKeyName(int index)
    {
        char nameBuffer[32];
        snprintf(nameBuffer, sizeof(nameBuffer), "Key%d", index);
        nameBuffer[sizeof(nameBuffer) - 1] = 0;  // terminate string unconditionally
        return std::string(nameBuffer);
    }

    ///
    /// @brief reset KVS
    ///
    void
    SpeedMeasurementTestKvsReset()
    {
        ara::core::InstanceSpecifier instSpec(database_path);
        auto result = ara::per::OpenKeyValueStorage(instSpec);
        ASSERT_TRUE(result) << "OpenKeyValueStorage failed " << result.Error().Message();
        ara::per::SharedHandle<ara::per::KeyValueStorage> kvsHandle = result.Value();
        ASSERT_TRUE(kvsHandle->RemoveAllKeys());
    }

    ///
    /// @brief create KVS key entries
    ///
    /// @param[in] number : number of keys used
    ///
    void
    SpeedMeasurementTestKvsCreate(const int number)
    {
        std::cerr << "************ SpeedMeasurementTestKvsCreate ****** " << number << "\n";
        CHRONO_MEASUREMENT_RESET;
        {
            CHRONO_MEASUREMENT;
            ara::core::InstanceSpecifier instSpec(database_path);
            auto result = ara::per::OpenKeyValueStorage(instSpec);
            ASSERT_TRUE(result) << "OpenKeyValueStorage failed " << result.Error().Message();

            auto kvsStorageHdl = result.Value();
            for (int i = 1; i <= number; ++i)
            {
                auto buffer = createKeyName(i);

                auto kvsAccessorRes = kvsStorageHdl->SetValue(buffer, static_cast<uint32_t>(i));
                ASSERT_TRUE(kvsAccessorRes);
            }
        }
        CHRONO_MEASUREMENT_PRINTOUT;
        CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(20);
    }

    ///
    /// @brief read KVS key entries
    ///
    /// @param[in] number : number of keys used
    ///
    void
    SpeedMeasurementTestKvsRead(const int number)
    {
        std::cerr << "************ SpeedMeasurementTestKvsRead ****** " << number << "\n";
        CHRONO_MEASUREMENT_RESET;
        {
            CHRONO_MEASUREMENT;
            ara::core::InstanceSpecifier instSpec(database_path);
            auto result = ara::per::OpenKeyValueStorage(instSpec);
            ASSERT_TRUE(result) << "OpenKeyValueStorage failed " << result.Error().Message();

            auto kvsStorageHdl = result.Value();
            auto kvsAccessorRes = kvsStorageHdl->GetAllKeys();
            ASSERT_EQ(kvsAccessorRes.Value().size(), number);
            for (int i = 1; i <= number; ++i)
            {
                auto buffer = createKeyName(i);

                ara::core::Result<uint32_t> kvsAccessorRes = kvsStorageHdl->GetValue<uint32_t>(buffer);
                ASSERT_TRUE(kvsAccessorRes);
            }
        }
        CHRONO_MEASUREMENT_PRINTOUT;
        CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(20);
    }

    ///
    /// @brief KVS overall test case
    ///
    /// @param[in] number : number of keys used
    ///
    void
    SpeedMeasurementTestKvsTotal(const int number)
    {
        SpeedMeasurementTestKvsReset();
        SpeedMeasurementTestKvsCreate(number);
        SpeedMeasurementTestKvsRead(number);
    }

    ///
    /// @brief reset FS file
    ///
    void
    SpeedMeasurementTestFsReset()
    {
        auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(factoryShortName));
        ASSERT_TRUE(result) << "OpenKeyValueStorage failed " << result.Error().Message();
        ara::per::SharedHandle<ara::per::FileStorage> fileStorageHdl = result.Value();
        fileStorageHdl->DeleteFile("File1");
    }

    ///
    /// @brief write file with length
    ///
    /// @param[in] size : size of the file in bytes
    ///
    void
    SpeedMeasurementTestFsWrite(const uint64_t size)
    {
        std::cerr << "************ SpeedMeasurementTestFsWrite ****** " << size << "\n";
        CHRONO_MEASUREMENT_RESET;
        {
            CHRONO_MEASUREMENT;
            auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(factoryShortName));
            ASSERT_TRUE(result) << "OpenKeyValueStorage failed " << result.Error().Message();
            ara::per::SharedHandle<ara::per::FileStorage> fileStorageHdl = result.Value();

            {
                auto fileAccessorRes = fileStorageHdl->OpenFileWriteOnly("File1");
                ASSERT_TRUE(fileAccessorRes) << "OpenFileWriteOnly failed " << fileAccessorRes.Error().Message();
                char* buffer = new char[size + 1];
                memset(buffer, 'a', size);
                buffer[size] = 0;
                auto file_w = std::move(fileAccessorRes).Value();
                ASSERT_TRUE(file_w->WriteText(buffer)) << "WriteText failed";
                delete[] buffer;
            }
        }
        CHRONO_MEASUREMENT_PRINTOUT;
        CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(20);
    }

    ///
    /// @brief read file with length
    ///
    /// @param[in] size : size of the file in bytes
    ///
    void
    SpeedMeasurementTestFsRead(const uint64_t size)
    {
        std::cerr << "************ SpeedMeasurementTestFsRead ****** " << size << "\n";
        CHRONO_MEASUREMENT_RESET;
        {
            CHRONO_MEASUREMENT;
            auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(factoryShortName));
            ASSERT_TRUE(result) << "OpenKeyValueStorage failed " << result.Error().Message();
            ara::per::SharedHandle<ara::per::FileStorage> fileStorageHdl = result.Value();
            {
                auto fileAccessorRes = fileStorageHdl->OpenFileReadOnly("File1");
                ASSERT_TRUE(fileAccessorRes) << "OpenFileReadOnly failed " << fileAccessorRes.Error().Message();
                auto file_r = std::move(fileAccessorRes).Value();
                auto readRes = file_r->ReadText();
                ASSERT_TRUE(readRes) << "ReadText failed";
            }
        }
        CHRONO_MEASUREMENT_PRINTOUT;
        CHRONO_MEASUREMENT_PRINTCALLORDER_LIMIT(20);
    }

    ///
    /// @brief overall fs test
    ///
    /// @param[in] size : size of the file in bytes
    ///
    void
    SpeedMeasurementTestFsTotal(const uint64_t size)
    {
        SpeedMeasurementTestFsReset();
        SpeedMeasurementTestFsWrite(size);
        SpeedMeasurementTestFsRead(size);
    }
};

///
/// @brief KVS test with 1000 keys
///
TEST_F(SpeedMeasurementTest, kvs1000)
{
    SpeedMeasurementTestKvsTotal(1000);
}

///
/// @brief KVS test with 2000 keys
///
TEST_F(SpeedMeasurementTest, kvs2000)
{
    SpeedMeasurementTestKvsTotal(2000);
}

///
/// @brief KVS test with 4000 keys
///
TEST_F(SpeedMeasurementTest, kvs4000)
{
    SpeedMeasurementTestKvsTotal(4000);
}

///
/// @brief KVS test with 8000 keys
///
TEST_F(SpeedMeasurementTest, kvs8000)
{
    SpeedMeasurementTestKvsTotal(8000);
}

///
/// @brief KVS test with 16000 keys
///
TEST_F(SpeedMeasurementTest, kvs16000)
{
    SpeedMeasurementTestKvsTotal(16000);
}

///
/// @brief KVS test with 32000 keys
///
TEST_F(SpeedMeasurementTest, kvs32000)
{
    SpeedMeasurementTestKvsTotal(32000);
}

///
/// @brief KVS test with 64000 keys
///
TEST_F(SpeedMeasurementTest, kvs64000)
{
    SpeedMeasurementTestKvsTotal(64000);
}

///
/// @brief FS test with 1000 bytes
///
TEST_F(SpeedMeasurementTest, fs1000)
{
    SpeedMeasurementTestFsTotal(1000U);
}

///
/// @brief FS test with 2000 bytes
///
TEST_F(SpeedMeasurementTest, fs2000)
{
    SpeedMeasurementTestFsTotal(2000U);
}

///
/// @brief FS test with 4000 bytes
///
TEST_F(SpeedMeasurementTest, fs4000)
{
    SpeedMeasurementTestFsTotal(4000U);
}

///
/// @brief FS test with 8000 bytes
///
TEST_F(SpeedMeasurementTest, fs8000)
{
    SpeedMeasurementTestFsTotal(8000U);
}

///
/// @brief FS test with 16000 bytes
///
TEST_F(SpeedMeasurementTest, fs16000)
{
    SpeedMeasurementTestFsTotal(16000U);
}

///
/// @brief FS test with 32000 bytes
///
TEST_F(SpeedMeasurementTest, fs32000)
{
    SpeedMeasurementTestFsTotal(32000U);
}

///
/// @brief FS test with 64000 bytes
///
TEST_F(SpeedMeasurementTest, fs64000)
{
    SpeedMeasurementTestFsTotal(64000U);
}

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    // Set env variables for logging parameters
    setenv("LOGTRACEDEFAULTLOGLEVEL", "verbose", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "fs_functionality_QT", 1);
    setenv("LOGTRACEPROCESSID", "TEST", 1);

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
    CHRONO_MEASUREMENT_RESET;
    return gt;
}
