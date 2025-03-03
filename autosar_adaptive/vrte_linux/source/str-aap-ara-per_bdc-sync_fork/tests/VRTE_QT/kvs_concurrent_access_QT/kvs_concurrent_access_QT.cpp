/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "source/utils/file_system_helper.h"

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <limits>

#include "../common/TestThreadHelper.h"

using utils::FileSystemHelper;

///
/// @brief test time
///
/// The default is 60 seconds. This may be overwritten by "main"
///
static uint64_t testTime = 60U;

///
/// @brief base class for all tests
///
/// this class is derived from "TestThread", but implements some generic stuff that is used by all
/// test thread classes of this QT
///
class TestKVSThread : public TestThread
{
protected:
    ///
    /// @brief open KvsStorageHandle
    ///
    /// true -> success, "kvsStorageHdl" holds a valid handle
    ///
    bool
    openKvsStorageHandle()
    {
        if (!kvsStorageHdl)
        {
            static constexpr const char* factoryShortName = "DB1_R_PORT";
            auto result = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier(factoryShortName));
            if (!result)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "ara::per::OpenKvsStorage failed\n";
                return false;
            }
            kvsStorageHdl = result.Value();
        }
        return true;
    }

    ///
    /// @brief get number in range
    ///
    /// get random number between 1 and <limit>. The value <limit> can also be returned
    ///
    /// @param[in] limit : limit value for random
    ///
    static int
    getRandom(int limit)
    {
        return (rand() % limit + 1);
    }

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
    /// @brief kvs storage handle
    ///
    ara::per::SharedHandle<ara::per::KeyValueStorage> kvsStorageHdl;

    ///
    /// @brief error domain for error logs
    ///
    ara::per::PerErrorDomain errorDomain;
};

class FinishThread : public TestKVSThread
{
public:
    void
    clearAllData()
    {
        if (openKvsStorageHandle())
        {
            kvsStorageHdl->RemoveAllKeys();
            kvsStorageHdl->SyncToStorage();
        }
    }

private:
    virtual bool
    testIteration() override
    {
        return false;
    }
};

///
/// @brief Test class for unit test framework
///
class kvsConcurrentAccessQT : public testing::Test
{
public:
    static void
    SetUpTestCase()
    { }

    static void
    TearDownTestCase()
    { }

    void
    SetUp() override
    {
        FileSystemHelper::removeRecursive("/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent");
        EXPECT_TRUE(FileSystemHelper::createRecursive("/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1/master",
                                                      FileSystemHelper::FileType::E_IS_FILE,
                                                      false));
    }

    void
    TearDown() override
    {
        FinishThread thread;
        thread.clearAllData();
    }
};

class TestRandom10Creator : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to create one random key with the form "KeyX = X", 1 <= X
    /// <= 10
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto index = getRandom(10);
        auto buffer = createKeyName(index);
        auto kvsAccessorRes = kvsStorageHdl->SetValue(buffer, static_cast<uint32_t>(index));
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in TestRandom10Creator (creation) "
                      << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
            return false;
        }
        return true;
    }
};

class TestRandom10Destroyer : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to remove one random key with the form "KeyX = X", 1 <= X
    /// <= 10
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto index = getRandom(10);
        auto buffer = createKeyName(index);
        auto kvsExistRes = kvsStorageHdl->KeyExists(buffer);
        if ((kvsExistRes) && (kvsExistRes.Value() == true))
        {
            // the key is present, proceeding with its removal
            auto kvsRemoveRes = kvsStorageHdl->RemoveKey(buffer);
            if ((!kvsRemoveRes) && (kvsRemoveRes.Error() != ara::per::PerErrc::kKeyNotFound))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestRandom10Destroyer (creation) "
                          << errorDomain.Message(kvsRemoveRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestReadRandom10KvsValue : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to call only "DiscardPendingChanges"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto index = getRandom(10);
        auto buffer = createKeyName(index);
        ara::core::Result<uint32_t> kvsAccessorRes = kvsStorageHdl->GetValue<uint32_t>(buffer);
        if (!kvsAccessorRes)
        {
            if (kvsAccessorRes.Error() != ara::per::PerErrc::kKeyNotFound)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestReadRandom10KvsValue (GetValue) "
                          << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        else
        {
            if (kvsAccessorRes.Value() != static_cast<uint32_t>(index))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong value in TestReadRandom10KvsValue (GetValue) " << kvsAccessorRes.Value()
                          << " , should be " << index << "\n";
                return false;
            }
        }
        return true;
    }
};

///
/// @brief test case "QT_UC1"
///
/// This tests create a thread pool with the test threads above and run all this tests in parallel
///
TEST_F(kvsConcurrentAccessQT, KeyValueStorageConcurrentAccess_QT_UC1_TS)
{
    TestThreadPool pool;
    pool.appendTestThread(std::move(std::make_unique<TestRandom10Creator>()));
    pool.appendTestThread(std::move(std::make_unique<TestRandom10Creator>()));
    pool.appendTestThread(std::move(std::make_unique<TestRandom10Destroyer>()));
    pool.appendTestThread(std::move(std::make_unique<TestRandom10Destroyer>()));
    pool.appendTestThread(std::move(std::make_unique<TestReadRandom10KvsValue>()));
    pool.appendTestThread(std::move(std::make_unique<TestReadRandom10KvsValue>()));
    pool.start();
    for (auto time = testTime; time > 0; --time)
    {
        std::cout << "time to run : " << time << " seconds\n" << std::flush;
        pool.sleepMs(1000U);
        if (!pool.checkAllRunning())
        {
            break;
        }
    }
    EXPECT_TRUE(pool.stop());
}

class Test100Creator : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to create 100 keys with the scheme "KeyX = X"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        for (int i = 1; i <= 100; ++i)
        {
            auto buffer = createKeyName(i);

            auto kvsAccessorRes = kvsStorageHdl->SetValue(buffer, static_cast<uint32_t>(i));
            if (!kvsAccessorRes)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in Test100Creator (creation) "
                          << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestGetAllKeys : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to get the list of all keys and check if there are no
    /// more than 100
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto kvsAccessorRes = kvsStorageHdl->GetAllKeys();
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in TestGetAllKeys" << errorDomain.Message(kvsAccessorRes.Error().Value())
                      << "\n";
            return false;
        }
        else
        {
            if (kvsAccessorRes.Value().size() > 100U)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong value from TestGetAllKeys " << kvsAccessorRes.Value().size() << "\n";
                int index = 1;
                for (auto it : kvsAccessorRes.Value())
                {
                    std::cerr << index << ") " << it << "\n";
                }
                return false;
            }
        }
        return true;
    }
};

class TestSleepRemoveAllKeys : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to create 1000 keys with the scheme "KeyX = X"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        TestThreadPool::sleepMs(2000U);
        auto kvsAccessorRes = kvsStorageHdl->RemoveAllKeys();
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in TestGetAllKeys" << errorDomain.Message(kvsAccessorRes.Error().Value())
                      << "\n";
            return false;
        }
        return true;
    }
};

class TestReadRandom100KvsValue : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to read one the 100 possible keys
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto index = getRandom(100);
        auto buffer = createKeyName(index);
        ara::core::Result<uint32_t> kvsAccessorRes = kvsStorageHdl->GetValue<uint32_t>(buffer);
        if (!kvsAccessorRes)
        {
            if (kvsAccessorRes.Error() != ara::per::PerErrc::kKeyNotFound)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestReadRandom100KvsValue (GetValue) "
                          << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        else
        {
            if (kvsAccessorRes.Value() != static_cast<uint32_t>(index))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong value in TestReadRandom100KvsValue (GetValue) " << kvsAccessorRes.Value()
                          << " , should be " << index << "\n";
                return false;
            }
        }

        return true;
    }
};

///
/// @brief test case "QT_UC2"
///
/// This tests create a thread pool with the test threads above and run all this tests in parallel
///
TEST_F(kvsConcurrentAccessQT, FileStorageConcurrentAccess_QT_UC2_TS)
{
    TestThreadPool pool;
    pool.appendTestThread(std::move(std::make_unique<Test100Creator>()));
    pool.appendTestThread(std::move(std::make_unique<Test100Creator>()));
    pool.appendTestThread(std::move(std::make_unique<TestGetAllKeys>()));
    pool.appendTestThread(std::move(std::make_unique<TestGetAllKeys>()));
    pool.appendTestThread(std::move(std::make_unique<TestSleepRemoveAllKeys>()));
    pool.appendTestThread(std::move(std::make_unique<TestSleepRemoveAllKeys>()));
    pool.appendTestThread(std::move(std::make_unique<TestReadRandom100KvsValue>()));
    pool.appendTestThread(std::move(std::make_unique<TestReadRandom100KvsValue>()));
    pool.start();
    for (auto time = testTime; time > 0; --time)
    {
        std::cout << "time to run : " << time << " seconds\n" << std::flush;
        pool.sleepMs(1000U);
        if (!pool.checkAllRunning())
        {
            break;
        }
    }
    EXPECT_TRUE(pool.stop());
}

class Test1000Creator : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to create 1000 keys with the scheme "KeyX = X"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        for (int i = 1; i <= 1000; ++i)
        {
            auto buffer = createKeyName(i);
            auto kvsAccessorRes = kvsStorageHdl->SetValue(buffer, static_cast<uint32_t>(i));
            if (!kvsAccessorRes)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in Test1000Creator (creation) "
                          << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
                return false;
            }
            if (isTerminated())
            {
                return true;
            }
        }
        auto kvsAccessorRes = kvsStorageHdl->RemoveAllKeys();
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in Test1000Creator (RemoveAllKeys) "
                      << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
            return false;
        }
        kvsAccessorRes = kvsStorageHdl->SyncToStorage();
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in Test1000Creator (SyncToStorage) "
                      << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
            return false;
        }
        return true;
    }
};

class TestSyncToStorageOnly : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to call only "SyncToStorage"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto kvsAccessorRes = kvsStorageHdl->SyncToStorage();
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in TestSyncToStorageOnly (SyncToStorage) "
                      << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
            return false;
        }
        return true;
    }
};

class TestDiscardPendingChangesOnly : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to call only "DiscardPendingChanges"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto kvsAccessorRes = kvsStorageHdl->DiscardPendingChanges();
        if (!kvsAccessorRes)
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "wrong error code in TestDiscardPendingChangesOnly (DiscardPendingChanges) "
                      << kvsAccessorRes.Error().Message() << "\n";
            return false;
        }
        return true;
    }
};

class TestReadRandom1000KvsValue : public TestKVSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to call only "DiscardPendingChanges"
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openKvsStorageHandle())
        {
            return false;
        }
        auto index = getRandom(1000);
        auto buffer = createKeyName(index);
        ara::core::Result<uint32_t> kvsAccessorRes = kvsStorageHdl->GetValue<uint32_t>(buffer);
        if (!kvsAccessorRes)
        {
            if (kvsAccessorRes.Error() != ara::per::PerErrc::kKeyNotFound)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestReadRandom1000KvsValue (GetValue) "
                          << errorDomain.Message(kvsAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        else
        {
            if (kvsAccessorRes.Value() != static_cast<uint32_t>(index))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong value in TestReadRandom1000KvsValue (GetValue) " << kvsAccessorRes.Value()
                          << " , should be " << index << "\n";
                return false;
            }
        }

        return true;
    }
};

///
/// @brief test case "QT_UC3"
///
/// This tests create a thread pool with the test threads above and run all this tests in parallel
///

TEST_F(kvsConcurrentAccessQT, KeyValueStorageConcurrentAccess_QT_UC3_TS)
{
    TestThreadPool pool;
    pool.appendTestThread(std::move(std::make_unique<Test1000Creator>()));
    pool.appendTestThread(std::move(std::make_unique<Test1000Creator>()));
    pool.appendTestThread(std::move(std::make_unique<TestSyncToStorageOnly>()));
    pool.appendTestThread(std::move(std::make_unique<TestSyncToStorageOnly>()));
    pool.appendTestThread(std::move(std::make_unique<TestDiscardPendingChangesOnly>()));
    pool.appendTestThread(std::move(std::make_unique<TestDiscardPendingChangesOnly>()));
    pool.appendTestThread(std::move(std::make_unique<TestReadRandom1000KvsValue>()));
    pool.appendTestThread(std::move(std::make_unique<TestReadRandom1000KvsValue>()));
    pool.start();
    for (auto time = testTime; time > 0; --time)
    {
        std::cout << "time to run : " << time << " seconds\n" << std::flush;
        pool.sleepMs(1000U);
        if (!pool.checkAllRunning())
        {
            break;
        }
    }
    EXPECT_TRUE(pool.stop());
}

///
/// @brief main function
///
/// The main function uses the google test framework to start all test.
/// The runtime of each test can be added by the caller by adding a number as an argument.
/// If this is omitted, 60 seconds will be the default
///
int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    FileSystemHelper::removeRecursive("/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent");
    EXPECT_TRUE(FileSystemHelper::createRecursive(
        "/opt/vrte/share/demo/str-aap-ara-per/kvs-concurrent/kvs1/master", FileSystemHelper::FileType::E_IS_FILE, false));

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    auto rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "kvs_concurrent_access_QT", 1);
    setenv("LOGTRACEPROCESSID", "IN-I", 1);

    if (argc > 1)
    {
        char* endptr;
        long int value = strtol(argv[1], &endptr, 10);
        if (endptr != argv[1])
        {
            if (value > 1 && value <= 3600)
            {
                testTime = static_cast<uint64_t>(value);
            }
            else
            {
                std::cout << "illegal value " << value << "\n";
            }
        }
        else
        {
            std::cout << "illegal string \"" << argv[1] << "\"\n";
        }
    }
    std::cout << "test time is " << testTime << " seconds\n";
    auto result = RUN_ALL_TESTS();
    rt = ara::core::Deinitialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }
    else
    {
        return result;
    }
}
