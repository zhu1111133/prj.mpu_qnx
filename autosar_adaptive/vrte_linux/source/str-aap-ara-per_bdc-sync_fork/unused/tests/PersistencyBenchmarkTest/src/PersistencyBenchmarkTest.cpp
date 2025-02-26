/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "GlobalConfigs.h"
#include "GtestPropertyRecorder.h"
#include "PersistencyBenchmarkConfig.h"
#include "PersistencyElementSetup.h"
#include "RandomData.h"
#include "filesystem.h"

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

using namespace std;
using namespace ara::core;
using namespace ara::log;
using namespace ara::per;

#include "benchmark.h"

#include <gtest/gtest.h>

#include <getopt.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <typeinfo>
#include <vector>

// arg processing
static struct option longOptions[] = {
    {  "gen-keys", no_argument, 0, 'g'},
    {"log-enable", no_argument, 0, 'l'},
    {      "help", no_argument, 0, 'h'},
    {           0,           0, 0,   0}
};

// global variable
GlobalConfigs globalConfigs_g;
RandomData randomData_g;

static const string
GetToolName(void)
{
    string toolName;
    ifstream qnxSelfStream(qnxSelfFile);

    getline(qnxSelfStream, toolName);
    auto matchPos = toolName.rfind("/");
    if ((matchPos != std::string::npos) && ((matchPos + 1) < toolName.length()))
    {
        toolName = toolName.substr(matchPos + 1);
    }
    qnxSelfStream.close();

    return toolName;
}

static void
PrintHelp(void)
{
    cout << "Built on (" << __TIME__ << __DATE__ << ")\n";
    cout << "Usage: " << GetToolName() << " [options]\n";
    cout << "Options:\n";
    cout << "  --gen-keys               No of random KVS pair to generate, default value: " << DEFAULT_GEN_KEYS << "\n";
#ifdef ENABLE_LOGGER
    cout << "  --log-enable             Log level of ara logging, default value: " << DEFAULT_LOG_LEVEL << "\n";
#endif
    cout << "  <all gtest options>      Supports all gtest options\n";
    cout << "  --help                   Print this help\n";
}

#ifdef ENABLE_LOGGER
static bool
LogLevelConv(int32_t logLevel_i32, std::string& logLevel)
{
    bool ret = true;
    switch (logLevel_i32)
    {
        case static_cast<int>(LogLevel::kOff):
            logLevel = "off";
            break;
        case static_cast<int>(LogLevel::kFatal):
            logLevel = "fatal";
            break;
        case static_cast<int>(LogLevel::kError):
            logLevel = "error";
            break;
        case static_cast<int>(LogLevel::kWarn):
            logLevel = "warn";
            break;
        case static_cast<int>(LogLevel::kInfo):
            logLevel = "info";
            break;
        case static_cast<int>(LogLevel::kDebug):
            logLevel = "debug";
            break;
        case static_cast<int>(LogLevel::kVerbose):
            logLevel = "verbose";
            break;
        default:
            ret = false;
            break;
    }

    return ret;
}
#endif

static std::string
SizePrintHelper(uint32_t sizeInBytes_ui32)
{
    std::vector<std::pair<uint32_t, std::string>> stdByteSizesDesc = {
        {GB, "GB"},
        {MB, "MB"},
        {KB, "KB"},
        { 1,  "B"}
    };  // size has to be in descending error
    ostringstream sizePrintHelper;

    for (auto& stdByteSizeIter : stdByteSizesDesc)
    {
        auto stdByteSize = stdByteSizeIter.first;
        if (sizeInBytes_ui32 >= stdByteSize)
        {
            sizePrintHelper << sizeInBytes_ui32 / stdByteSize << stdByteSizeIter.second;
            break;
        }
    }

    return sizePrintHelper.str();
}

static bool
GetFileSize(string filePath, int64_t& fileSize_i64)
{
    bool ret = false;
    struct stat sb;

    auto statRet = stat(filePath.c_str(), &sb);
    auto errRet = errno;
    if (statRet == 0)
    {
        fileSize_i64 = sb.st_size;
        ret = true;
    }
    else
    {
        cerr << "Error in getting file size :" << strerror(errRet) << " for file:" << filePath;
    }

    return ret;
}

TEST(PersistencyBenchmark, KVSWriteBenchmark)
{
    BenchmarkWrap<ara::per::KeyValueStorage, BenchmarkChrono> kvsWrap("KVSWriteBenchmark");
    auto genKeys = globalConfigs_g.GetGenKeys();
    GtestPropertyRecorder gtestPropertyRecorder;
    ara::core::InstanceSpecifier instSpec(kvsPortShrtName);

    // set the function pointer of gtest RecordProperty of this test case to property recorder
    gtestPropertyRecorder.SetGtestRecordPropertyHandle(RecordProperty);

    kvsWrap.Start();
    auto kvs = ara::per::OpenKeyValueStorage(instSpec);
    kvsWrap.Stop();
    ASSERT_TRUE(kvs);
    kvsWrap.LogLastRun() << "KeyValueStorage creation took \n";
    gtestPropertyRecorder.Record("CreateKeyValueStorage") << kvsWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";
    gtestPropertyRecorder.Record("NumOfKeys") << genKeys;

    // set the KVS handle to benchmark
    kvsWrap = const_cast<ara::per::KeyValueStorage*>(kvs.Value().operator->());

    auto result = kvsWrap->RemoveAllKeys();
    ASSERT_TRUE(result);
    kvsWrap.LogLastRun() << "KeyValueStorage remove all keys took \n";
    gtestPropertyRecorder.Record("RemoveAllKeys") << kvsWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

    kvsWrap.MarkIterationStart();
    for (auto keyIter = 1; keyIter <= genKeys; keyIter++)
    {
        ostringstream iterStrStream;
        string randGenVal;

        iterStrStream << "Key_str_" << keyIter;
        randomData_g.GetRandAsciiData(randGenVal);
        randGenVal = "Val_" + randGenVal;
        ara::core::StringView key(iterStrStream.str().c_str());
        ara::core::String val(randGenVal.c_str());
        auto result = kvsWrap->SetValue(key, val);
        ASSERT_TRUE(result);
    }
    kvsWrap.MarkIterationStop();
    kvsWrap.LogLastIterationRun() << "KeyValueStorage SetValue for " << genKeys << " keys took \n";
    gtestPropertyRecorder.Record("SetValue") << kvsWrap.LastIterationRunTime() * MILLI_SEC_CONVERSION << "ms";

    kvsWrap->SyncToStorage();
    auto syncToStorageTimeSec = kvsWrap.LastRunTime();
    kvsWrap.LogLastRun() << "KeyValueStorage SyncToStorage took \n";
    gtestPropertyRecorder.Record("SyncToStorage") << syncToStorageTimeSec * MILLI_SEC_CONVERSION << "ms";

    int64_t fileSize_i64;
    auto fileSizeRet = GetFileSize(kvsPhysicalPath, fileSize_i64);
    if (fileSizeRet == true)
    {
        double fileSize_d = static_cast<double>(fileSize_i64) / MB;
        double writeDataRate_d = fileSize_d / syncToStorageTimeSec;
        kvsWrap << "File Size:" << fileSize_d << "MB Write Data Rate:" << writeDataRate_d << "MB/s \n";
        gtestPropertyRecorder.Record("FileSize") << fileSize_d << "MB";
        gtestPropertyRecorder.Record("WriteDataRate") << writeDataRate_d << "MB/s";
    }

    kvsWrap.DumpTotalLog();
}

TEST(PersistencyBenchmark, KVSReadBenchmark)
{
    BenchmarkWrap<ara::per::KeyValueStorage, BenchmarkChrono> kvsWrap("KVSReadBenchmark");
    auto genKeys = globalConfigs_g.GetGenKeys();
    GtestPropertyRecorder gtestPropertyRecorder;
    ara::core::InstanceSpecifier instSpec(kvsPortShrtName);

    // set the function pointer of gtest RecordProperty of this test case to property recorder
    gtestPropertyRecorder.SetGtestRecordPropertyHandle(RecordProperty);

    kvsWrap.Start();
    auto kvs = ara::per::OpenKeyValueStorage(instSpec);
    kvsWrap.Stop();
    ASSERT_TRUE(kvs);
    auto createKVSTimeSec = kvsWrap.LastRunTime();
    kvsWrap.LogLastRun() << "KeyValueStorage creation took \n";
    gtestPropertyRecorder.Record("CreateKeyValueStorage") << createKVSTimeSec * MILLI_SEC_CONVERSION << "ms";
    gtestPropertyRecorder.Record("NumOfKeys") << genKeys;

    // set the KVS handle to benchmark
    kvsWrap = const_cast<ara::per::KeyValueStorage*>(kvs.Value().operator->());

    kvsWrap.MarkIterationStart();
    for (auto keyIter = 1; keyIter <= genKeys; keyIter++)
    {
        ostringstream iterStrStream;
        iterStrStream << "Key_str_" << keyIter;
        ara::core::StringView key(iterStrStream.str().c_str());
        auto result = kvsWrap->GetValue<ara::core::String>(key);
        ASSERT_TRUE(result) << "Error when reading key:" << key;
    }
    kvsWrap.MarkIterationStop();
    kvsWrap.LogLastIterationRun() << "KeyValueStorage GetValue for " << genKeys << " keys took \n";
    gtestPropertyRecorder.Record("GetValue") << kvsWrap.LastIterationRunTime() * MILLI_SEC_CONVERSION << "ms";

    int64_t fileSize_i64;
    auto fileSizeRet = GetFileSize(kvsPhysicalPath, fileSize_i64);
    if (fileSizeRet == true)
    {
        double fileSize_d = static_cast<double>(fileSize_i64) / MB;
        double readDataRate_d = fileSize_d / createKVSTimeSec;
        kvsWrap << "File Size:" << fileSize_d << "MB Read Data Rate:" << readDataRate_d << "MB/s \n";
        gtestPropertyRecorder.Record("FileSize") << fileSize_d << "MB";
        gtestPropertyRecorder.Record("ReadDataRate") << readDataRate_d << "MB/s";
    }

    kvsWrap.DumpTotalLog();
}

TEST(PersistencyBenchmark, FileArrayWriteBenchmark)
{
    BenchmarkWrap<ara::per::ReadWriteAccessor, BenchmarkChrono> fileArrayWrap("FileArrayWriteBenchmark");
    GtestPropertyRecorder gtestPropertyRecorder;
    ara::core::InstanceSpecifier instSpec(fileArrayPortShrtName);

    // set the function pointer of gtest RecordProperty of this test case to property recorder
    gtestPropertyRecorder.SetGtestRecordPropertyHandle(RecordProperty);

    fileArrayWrap.Start();
    auto fileStorage = ara::per::OpenFileStorage(instSpec);
    fileArrayWrap.Stop();
    ASSERT_TRUE(fileStorage);
    fileArrayWrap.LogLastRun() << "Open File Storage creation took \n";
    gtestPropertyRecorder.Record("OpenFileStorage") << fileArrayWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

    SharedHandle<FileStorage> fileStorageHdl = fileStorage.Value();
    fileArrayWrap.Start();
    auto fileWriteAccessor = fileStorageHdl->OpenFileWriteOnly(fileArrayName);
    fileArrayWrap.Stop();
    ASSERT_TRUE(fileWriteAccessor);
    fileArrayWrap.LogLastRun() << "Write Accessor creation took \n";
    gtestPropertyRecorder.Record("OpenFileWriteOnly") << fileArrayWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

    // set the file array read write accessor handle to benchmark
    fileArrayWrap = const_cast<ara::per::ReadWriteAccessor*>(fileWriteAccessor.Value().operator->());

    // Get the random data
    string randGenVal;
    auto genDataSize = randomData_g.GetRandAsciiData(randGenVal, DEFAULT_FILE_ARRAY_SIZE);
    ASSERT_EQ(DEFAULT_FILE_ARRAY_SIZE, genDataSize);

    // write the data
    fileArrayWrap->WriteText(randGenVal);
    fileArrayWrap.LogLastRun() << "write took \n";
    gtestPropertyRecorder.Record("Write") << fileArrayWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";
    auto writeSyncTimeSec = fileArrayWrap.LastRunTime();

    // SyncToFile data to ensure it is in storage
    fileArrayWrap->SyncToFile();
    fileArrayWrap.LogLastRun() << "SyncToFile took \n";
    gtestPropertyRecorder.Record("SyncToFile") << fileArrayWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";
    writeSyncTimeSec += fileArrayWrap.LastRunTime();  // time to write is both WriteText() and SyncToFile()

    double fileSize_d = static_cast<double>(DEFAULT_FILE_ARRAY_SIZE) / MB;
    double writeDataRate_d = fileSize_d / writeSyncTimeSec;
    fileArrayWrap << "File Size:" << fileSize_d << "MB Write Data Rate:" << writeDataRate_d << "MB/s \n";
    gtestPropertyRecorder.Record("FileSize") << fileSize_d << "MB";
    gtestPropertyRecorder.Record("WriteDataRate") << writeDataRate_d << "MB/s";

    fileArrayWrap.DumpTotalLog();
}

TEST(PersistencyBenchmark, FileArrayReadBenchmark)
{
    BenchmarkWrap<ara::per::ReadAccessor, BenchmarkChrono> fileArrayWrap("FileArrayReadBenchmark");
    std::vector<uint32_t> readChunkSizeList = { 1,       256,      512,      4 * KB,   16 * KB,
                                                32 * KB, 128 * KB, 256 * KB, 512 * KB, 1 * MB };
    GtestPropertyRecorder gtestPropertyRecorder;
    ara::core::InstanceSpecifier instSpec(fileArrayPortShrtName);

    // set the function pointer of gtest RecordProperty of this test case to property recorder
    gtestPropertyRecorder.SetGtestRecordPropertyHandle(RecordProperty);

    fileArrayWrap.Start();
    auto fileStorage = ara::per::OpenFileStorage(instSpec);
    fileArrayWrap.Stop();
    ASSERT_TRUE(fileStorage);
    fileArrayWrap.LogLastRun() << "Open File Storage creation took \n";
    gtestPropertyRecorder.Record("OpenFileStorage") << fileArrayWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

    SharedHandle<FileStorage> fileStorageHdl = fileStorage.Value();
    fileArrayWrap.Start();
    auto fileReadAccessorRes = fileStorageHdl->OpenFileReadOnly(fileArrayName);
    fileArrayWrap.Stop();
    ASSERT_TRUE(fileReadAccessorRes);
    fileArrayWrap.LogLastRun() << "Read Accessor creation took \n";
    gtestPropertyRecorder.Record("OpenFileReadOnly") << fileArrayWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

// get the file size
#if 0
    fileReadAccessorRes.Value()->seek(0, Origin::kEnd);
    const uint32_t fileSize_ui32 = fileReadAccessorRes.Value()->tell();
    ASSERT_EQ(DEFAULT_FILE_ARRAY_SIZE, fileSize_ui32);
#else
    // due to known issue assigning directly the size
    const uint32_t fileSize_ui32 = DEFAULT_FILE_ARRAY_SIZE;
#endif

    // ReadAccessor* fileReadAccessor = const_cast<ara::per::ReadAccessor*>(fileReadAccessorRes.Value().operator->());
    // set the file array read write accessor handle to benchmark
    fileArrayWrap = const_cast<ara::per::ReadAccessor*>(fileReadAccessorRes.Value().operator->());
    // UniqueHandle<ReadAccessor> fileReadAccessor(std::move(fileReadAccessorRes.Value()));
    UniqueHandle<ReadAccessor> fileReadAccessor(std::move(fileReadAccessorRes).Value());

    auto writtenStr = Filesystem::ReadWithWsFromFile(
        PersistencyElementSetupHelper::ComputePerMasterFilePath(fsPhysicalPath + "/" + fileArrayName));

    ara::core::String readString;

    gtestPropertyRecorder.Record("FileSize") << static_cast<double>(fileSize_ui32) / MB << "MB";

    for (auto& readChunkIter : readChunkSizeList)
    {
        // move the pointer back to beginning
        auto movePositionResult = fileReadAccessor->MovePosition(Origin::kBeginning, 0);
        ASSERT_TRUE(movePositionResult);
        ASSERT_EQ(fileReadAccessor->GetPosition(), 0);
        readString.clear();
        uint32_t fileSizeToRead_ui32 = fileSize_ui32;
        fileArrayWrap.MarkIterationStart();
        uint32_t cycle = 0;
        while (fileSizeToRead_ui32 > 0)
        {
            auto readChunkSize = min(readChunkIter, fileSizeToRead_ui32);
            auto readRes = fileArrayWrap->ReadText(readChunkSize);
            ASSERT_TRUE(readRes) << readRes.Error().Message();
            auto str = readRes.Value();
            readString.append(str);
            fileSizeToRead_ui32 -= readChunkSize;
            cycle++;
        }
        fileArrayWrap.MarkIterationStop();
        fileArrayWrap.LogLastIterationRun()
            << "read for chunk:" << SizePrintHelper(readChunkIter) << " took cycle:" << cycle << "\n";

        ASSERT_EQ(readString.compare(0, fileSize_ui32, writtenStr), 0)
            << "Mismatch in content! chunk:" << SizePrintHelper(readChunkIter);

        // calc data rate and record in report
        double fileSize_d = static_cast<double>(fileSize_ui32) / MB;
        auto readTimeSec = fileArrayWrap.LastIterationRunTime();
        double readDataRate_d = fileSize_d / readTimeSec;
        std::string gtestReportKey = "ReadDataRate_" + SizePrintHelper(readChunkIter) + "_chunk";
        gtestPropertyRecorder.Record(gtestReportKey) << readDataRate_d << "MB/s";
    }
    fileArrayWrap.DumpTotalLog();
}

TEST(PersistencyBenchmark, FileWriteBenchmark)
{
    BenchmarkWrap<std::fstream, BenchmarkChrono> fileWrap("FStreamWriteBenchmark");
    GtestPropertyRecorder gtestPropertyRecorder;

    // set the function pointer of gtest RecordProperty of this test case to property recorder
    gtestPropertyRecorder.SetGtestRecordPropertyHandle(RecordProperty);

    std::fstream fs;

    fileWrap.Start();
    fs.open(fstreamPhysicalPath, std::fstream::in | std::fstream::out | std::fstream::trunc);
    fileWrap.Stop();

    ASSERT_TRUE(fs.good());
    fileWrap.LogLastRun() << "Open fstream took \n";
    gtestPropertyRecorder.Record("fs.open") << fileWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

    // set the file array read write accessor handle to benchmark
    fileWrap = const_cast<std::fstream*>(&fs);

    // Get the random data
    string randGenVal;
    auto genDataSize = randomData_g.GetRandAsciiData(randGenVal, DEFAULT_FILE_ARRAY_SIZE);
    ASSERT_EQ(DEFAULT_FILE_ARRAY_SIZE, genDataSize);

    // write the data
    fileWrap->write(randGenVal.c_str(), genDataSize);
    fileWrap.LogLastRun() << "write took \n";
    gtestPropertyRecorder.Record("Write") << fileWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";
    auto writeSyncTimeSec = fileWrap.LastRunTime();

    // fsync data to ensure it is in storage
    fileWrap->sync();
    fileWrap.LogLastRun() << "fsync took \n";
    gtestPropertyRecorder.Record("fsync") << fileWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";
    writeSyncTimeSec += fileWrap.LastRunTime();  // time to write is both write() and fsync()

    double fileSize_d = static_cast<double>(DEFAULT_FILE_ARRAY_SIZE) / MB;
    double writeDataRate_d = fileSize_d / writeSyncTimeSec;
    fileWrap << "File Size:" << fileSize_d << "MB Write Data Rate:" << writeDataRate_d << "MB/s \n";
    gtestPropertyRecorder.Record("FileSize") << fileSize_d << "MB";
    gtestPropertyRecorder.Record("WriteDataRate") << writeDataRate_d << "MB/s";

    fileWrap.DumpTotalLog();
}

TEST(PersistencyBenchmark, FileReadBenchmark)
{

    BenchmarkWrap<std::fstream, BenchmarkChrono> fileWrap("FStreamReadBenchmark");
    std::vector<uint32_t> readChunkSizeList = { 1,       256,      512,      4 * KB,   16 * KB,
                                                32 * KB, 128 * KB, 256 * KB, 512 * KB, 1 * MB };
    GtestPropertyRecorder gtestPropertyRecorder;

    // set the function pointer of gtest RecordProperty of this test case to property recorder
    gtestPropertyRecorder.SetGtestRecordPropertyHandle(RecordProperty);

    std::fstream fs;

    fileWrap.Start();
    // Open file for reading
    fs.open(fstreamPhysicalPath, std::fstream::in);
    fileWrap.Stop();
    ASSERT_TRUE(fs.good());

    fileWrap.LogLastRun() << "Open fstream took \n";
    gtestPropertyRecorder.Record("fs.open") << fileWrap.LastRunTime() * MILLI_SEC_CONVERSION << "ms";

// get the file size
#if 0
    fileReadAccessorRes.Value()->seek(0, Origin::kEnd);
    const uint32_t fileSize_ui32 = fileReadAccessorRes.Value()->tell();
    ASSERT_EQ(DEFAULT_FILE_ARRAY_SIZE, fileSize_ui32);
#else
    // due to known issue assigning directly the size
    const uint32_t fileSize_ui32 = DEFAULT_FILE_ARRAY_SIZE;
#endif

    fileWrap = const_cast<std::fstream*>(&fs);

    char* readBufferData_p = new char[fileSize_ui32];
    ASSERT_TRUE(readBufferData_p);

    gtestPropertyRecorder.Record("FileSize") << static_cast<double>(fileSize_ui32) / MB << "MB";

    for (auto& readChunkIter : readChunkSizeList)
    {
        fileWrap->clear();
        fileWrap->seekg(0);  // move the pointer back to beginning
        ASSERT_EQ(fileWrap->tellg(), 0);

        uint32_t fileSizeToRead_ui32 = fileSize_ui32;
        fileWrap.MarkIterationStart();
        uint32_t cycle = 0;
        while (fileSizeToRead_ui32 > 0)
        {
            auto readChunkSize = min(readChunkIter, fileSizeToRead_ui32);
            fileWrap->read(readBufferData_p + (fileSize_ui32 - fileSizeToRead_ui32), readChunkSize);
            fileSizeToRead_ui32 -= readChunkSize;
            cycle++;
        }
        fileWrap.MarkIterationStop();
        fileWrap.LogLastIterationRun() << "read for chunk:" << SizePrintHelper(readChunkIter) << " took cycle:" << cycle
                                       << "\n";
        std::string readStr(readBufferData_p);

        // calc data rate and record in report
        double fileSize_d = static_cast<double>(fileSize_ui32) / MB;
        auto readTimeSec = fileWrap.LastIterationRunTime();
        double readDataRate_d = fileSize_d / readTimeSec;
        std::string gtestReportKey = "ReadDataRate_" + SizePrintHelper(readChunkIter) + "_chunk";
        gtestPropertyRecorder.Record(gtestReportKey) << readDataRate_d << "MB/s";
    }
    fileWrap.DumpTotalLog();
}

int
main(int argc, char* argv[])
{
    int result = 0;
    bool helpFlg = false;
    int32_t genKeys_i32 = DEFAULT_GEN_KEYS;
#ifdef ENABLE_LOGGER
    int32_t logLevel_i32 = static_cast<int>(DEFAULT_LOG_LEVEL);
    std::string logLevel = "verbose";
#endif

    ::testing::InitGoogleTest(&argc, argv);

    // process arg
    while (1)
    {
        int optionIdx = 0;
        auto c = getopt_long(argc, argv, "h:g:l:", longOptions, &optionIdx);

        if (c == -1)
        {
            break;
        }

        switch (static_cast<char>(c))
        {
            case 'h':
            case '?':
                helpFlg = true;
                break;
            case 'g':
                genKeys_i32 = static_cast<int32_t>(atoi(optarg));
                break;
#ifdef ENABLE_LOGGER
            case 'l':
                logLevel_i32 = static_cast<int32_t>(atoi(optarg));
                break;
#endif
            default:
                break;
        }
    }
    if (genKeys_i32 < 1)
    {
        cout << "Invalid arg for --gen-keys parameter \n";
        helpFlg = true;
    }
    else
    {
        globalConfigs_g.SetGenKeys(genKeys_i32);
    }
#ifdef ENABLE_LOGGER
    if (LogLevelConv(logLevel_i32, logLevel) == false)
    {
        cout << "Invalid arg for --log-enable parameter \n";
        helpFlg = true;
    }
    else
    {
        /* Set env variables for logging parameters */
        setenv("LOGTRACEDEFAULTLOGLEVEL", logLevel.c_str(), 1);
    }
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "PersistencyBenchmarkTest", 1);
    setenv("LOGTRACEPROCESSID", testLogId.c_str(), 1);
#endif
    if (helpFlg)
    {
        PrintHelp();
        return 0;
    }

    ara::core::Result<void> rt;

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    // setup for KVS
    PersistencyElementSetupHelper::SetupPerElemDb(kvsPhysicalPath, 0, false, true);
    // setup for File Storage
    Filesystem::DeleteFolder(fsPhysicalPath);
    Filesystem::CreateFolder(fsPhysicalPath);

    // initialize random data
    randomData_g.Initialize(RAND_DATA_MAX_STR_LEN);
    // run the tests
    result = RUN_ALL_TESTS();
    // release random data resource
    randomData_g.Finalize();

    rt = ara::core::Deinitialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return result;
}
