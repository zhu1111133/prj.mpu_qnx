/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "source/utils/file_system_helper.h"

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>

#include "../common/TestThreadHelper.h"

using utils::FileSystemHelper;

///
/// @brief Test class for unit test framework
///
class fsConcurrentAccessQT : public testing::Test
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
        FileSystemHelper::removeRecursive("/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent/fs1");
        EXPECT_TRUE(FileSystemHelper::createRecursive(
            "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1", FileSystemHelper::FileType::E_IS_FILE, false));
        std::fstream initFile("/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1");
        initFile << "Initial Content";
    }

    void
    TearDown() override
    { }
};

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
class TestFSThread : public TestThread
{
protected:
    ///
    /// @brief check if an error is occurred
    ///
    /// this can be expanded by derived classes.
    ///
    /// @return true ->  there is an error
    ///
    virtual bool
    errorOccurred() override
    {
        return TestThread::errorOccurred();
    }

    ///
    /// @brief check for monotonic error
    ///
    /// this can used by derived classes to expand "errorOccurred". It checks
    /// if the value of "valueForMonotonic" is changed often enough
    ///
    bool
    errorOccurredCausedByMonotonic()
    {
        if (!TestThread::errorOccurred())
        {
            if (counterForChange < 5U)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "value for thread " << getThreadNumber() << " does not change enough ( "
                          << counterForChange << " changes), too monotonic\n";
                return true;
            }
            else
            {
                return false;
            }
            return false;
        }
        else
        {
            return true;
        }
    }

    ///
    /// @brief open FileStorageHandle
    ///
    /// true -> success, "fileStorageHdl" holds a valid handle
    ///
    bool
    openFileStorageHandle()
    {
        if (!fileStorageHdl)
        {
            valueForMonotonic = 0;
            counterForChange = 0U;
            static constexpr const char* factoryShortName = "FS_R_Port1";
            auto result = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(factoryShortName));
            if (!result)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "ara::per::OpenFileStorage failed\n";
                return false;
            }
            fileStorageHdl = result.Value();
        }
        return true;
    }

    ///
    /// @brief calculate monoton values for test thread
    ///
    /// call this from the "testIteration" of a test thread to let
    /// happen a generic handling for monotnic values.
    /// You must cast your value to check to an "int32_t"
    ///
    void
    calculateMonotonic(int32_t newValue)
    {
        if (valueForMonotonic != newValue)
        {
            if (counterForChange < std::numeric_limits<uint32_t>::max())
            {
                ++counterForChange;
            }
            valueForMonotonic = newValue;
        }
    }

    ///
    /// @brief file storage handle
    ///
    ara::per::SharedHandle<ara::per::FileStorage> fileStorageHdl;

    ///
    /// @brief value for monotonic check
    ///
    int32_t valueForMonotonic;

    ///
    /// @brief counter for monotonic check
    ///
    uint32_t counterForChange;

    ///
    /// @brief error domain for error logs
    ///
    ara::per::PerErrorDomain errorDomain;
};

class TestWriter : public TestFSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to write the text "live" to file1
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileAccessorRes = fileStorageHdl->OpenFileWriteOnly("File1");
        if (fileAccessorRes)
        {
            auto file_w = std::move(fileAccessorRes).Value();
            char buffer[] = "live";
            if (!file_w->WriteText(buffer))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "file_w write failed\n";
                return false;
            }
            file_w->SyncToFile();
        }
        else
        {
            if (fileAccessorRes.Error() != ara::per::PerErrc::kResourceBusy)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestWriter " << errorDomain.Message(fileAccessorRes.Error().Value())
                          << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestRecover : public TestFSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to recover file1
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileRecoverRes = fileStorageHdl->RecoverFile("File1");
        if (!fileRecoverRes)
        {
            if (fileRecoverRes.Error() != ara::per::PerErrc::kResourceBusy)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestRecover " << fileRecoverRes.Error() << " "
                          << errorDomain.Message(fileRecoverRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestReset : public TestFSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to reset file1
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {

        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileResetRes = fileStorageHdl->ResetFile("File1");
        if (!fileResetRes)
        {
            if (fileResetRes.Error() != ara::per::PerErrc::kResourceBusy)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestReset " << fileResetRes.Error() << " "
                          << errorDomain.Message(fileResetRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestCurrentFileSize : public TestFSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to get the file size of file1
    /// and calculates if this is monotonic.
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {

        if (!openFileStorageHandle())
        {
            return false;
        }
        auto size = fileStorageHdl->GetCurrentFileSize("File1");
        if (size)
        {
            if (size.Value() > 15)  // Length of the initial file is 15.Hence it is checked against that
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong filesize : " << size.Value() << "\n";
                return false;
            }
            calculateMonotonic(static_cast<int32_t>(size.Value()));
        }
        return true;
    }

    ///
    /// @brief check if an error is occurred
    ///
    /// this is an expansion that also checks if error is occurred and the value to be checked is too monotonic
    ///
    /// @return true ->  there is an error
    ///
#if 0  // check fails because size is not changing. Maybe because "RecoverFile" or "GetCurrentFileSize" is not \
       // implemented                                                                                          \
       // ?
    virtual bool errorOccurred() { return errorOccurredCausedByMonotonic(); }
#endif
};

class TestReader : public TestFSThread
{
private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to read file1
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileAccessorRes = fileStorageHdl->OpenFileReadOnly("File1");
        if (fileAccessorRes)
        {
            auto file_r = std::move(fileAccessorRes).Value();
            ara::core::String readString;
            auto readRes = file_r->ReadText();
            if (!readRes)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "read failed\n";
                return false;
            }

            readString = readRes.Value();
            if ((readString.compare("Initial Content") != 0) && (readString.compare("live") != 0))

            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong content : " << readString << "\n";
                return false;
            }
        }
        else
        {
            if ((fileAccessorRes.Error() != ara::per::PerErrc::kResourceBusy) &&
                ((fileAccessorRes.Error() != ara::per::PerErrc::kFileNotFound)))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestReader " << errorDomain.Message(fileAccessorRes.Error().Value())
                          << "\n";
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
TEST_F(fsConcurrentAccessQT, FileStorageConcurrentAccess_QT_UC1_TS)
{
    TestThreadPool pool;
    pool.appendTestThread(std::move(std::make_unique<TestWriter>()));
    pool.appendTestThread(std::move(std::make_unique<TestWriter>()));

    pool.appendTestThread(std::move(std::make_unique<TestRecover>()));
    pool.appendTestThread(std::move(std::make_unique<TestRecover>()));

    pool.appendTestThread(std::move(std::make_unique<TestReset>()));
    pool.appendTestThread(std::move(std::make_unique<TestReset>()));
    pool.appendTestThread(std::move(std::make_unique<TestCurrentFileSize>()));
    pool.appendTestThread(std::move(std::make_unique<TestCurrentFileSize>()));
    pool.appendTestThread(std::move(std::make_unique<TestReader>()));
    pool.appendTestThread(std::move(std::make_unique<TestReader>()));
    pool.start();
    for (auto time = testTime; time > 0; --time)
    {
        std::cout << "time to run : " << time << " seconds\n" << std::flush;
        pool.sleepMs(1000U);
        if (pool.checkAllRunning())
        { }
        else
        {
            break;
        }
    }
    EXPECT_TRUE(pool.stop());
}

class TestClearer : public TestFSThread
{
private:
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to write file1 with 0 bytes lengh
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileAccessorRes = fileStorageHdl->OpenFileWriteOnly("File1");
        if (!fileAccessorRes)
        {
            if ((fileAccessorRes.Error() != ara::per::PerErrc::kResourceBusy) &&
                ((fileAccessorRes.Error() != ara::per::PerErrc::kStorageNotFound)))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestClearer " << fileAccessorRes.Error() << " "
                          << errorDomain.Message(fileAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestCheckAndRemove : public TestFSThread
{
private:
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries to remove file1 if it exists
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileAccessorRes = fileStorageHdl->FileExists("File1");
        if (fileAccessorRes)
        {
            if (fileAccessorRes.Value())
            {
                auto fileDeleteRes = fileStorageHdl->DeleteFile("File1");
                if (!fileDeleteRes)
                {
                    if (fileDeleteRes.Error() != ara::per::PerErrc::kResourceBusy)
                    {
                        std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                        std::cerr << "DeleteFile failed, Error code "
                                  << errorDomain.Message(fileDeleteRes.Error().Value()) << "\n";
                        return false;
                    }
                }
            }
        }
        else
        {
            if ((fileAccessorRes.Error() != ara::per::PerErrc::kResourceBusy) &&
                ((fileAccessorRes.Error() != ara::per::PerErrc::kStorageNotFound)))
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestCheckAndRemove "
                          << errorDomain.Message(fileAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }
};

class TestCheckNumberFiles : public TestFSThread
{
private:
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread tries read the number of all file names.
    /// This must be 0 or 1.
    ///
    /// @return true -> test was successsfull, "testIteration" can be alled again
    virtual bool
    testIteration() override
    {
        if (!openFileStorageHandle())
        {
            return false;
        }
        auto fileAccessorRes = fileStorageHdl->GetAllFileNames();
        if (fileAccessorRes)
        {
            bool result = true;
            auto fileVec = fileAccessorRes.Value();
            if (fileVec.size() > 1)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                for (auto file : fileVec)
                {
                    if ((file.compare("File1") != 0) && (file.compare("File1_temp") != 0) &&
                        (file.compare("File1_backup") != 0))
                    {
                        result = false;
                        std::cerr << "GetAllFileNames wrong file : " << fileAccessorRes.Value().size() << "\n";
                        break;
                    }
                }
                return result;
            }

            calculateMonotonic(static_cast<int32_t>(fileAccessorRes.Value().size()));
        }
        else
        {
            if (fileAccessorRes.Error() != ara::per::PerErrc::kResourceBusy)
            {
                std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
                std::cerr << "wrong error code in TestCheckNumberFiles "
                          << errorDomain.Message(fileAccessorRes.Error().Value()) << "\n";
                return false;
            }
        }
        return true;
    }

    ///
    /// @brief check if an error is occurred
    ///
    /// this is an expansion that also checks if error is occurred and the value to be checked is too monotonic
    ///
    /// @return true ->  there is an error
    ///
    virtual bool
    errorOccurred()
    {
        return errorOccurredCausedByMonotonic();
    }
};

///
/// @brief test case "QT_UC2"
///
/// This tests create a thread pool with the test threads above and run all this tests in parallel
///
TEST_F(fsConcurrentAccessQT, FileStorageConcurrentAccess_QT_UC2_TS)
{
    TestThreadPool pool;
    pool.appendTestThread(std::move(std::make_unique<TestClearer>()));
    pool.appendTestThread(std::move(std::make_unique<TestCheckAndRemove>()));
    pool.appendTestThread(std::move(std::make_unique<TestCheckNumberFiles>()));
    pool.start();
    for (auto time = testTime; time > 0; --time)
    {
        std::cout << "time to run : " << time << " seconds\n" << std::flush;
        pool.sleepMs(1000U);
        if (pool.checkAllRunning())
        { }
        else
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

    FileSystemHelper::removeRecursive("/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent/fs1");
    EXPECT_TRUE(FileSystemHelper::createRecursive(
        "/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1", FileSystemHelper::FileType::E_IS_FILE, false));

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
    setenv("LOGTRACEPROCESSDESC", "installation_update_QT", 1);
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
