/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/**
 * \details This program tests the use cases for redundancy and recovery.
 * The testcases are grouped into iterations and each of them had to be ran successively
 * Iterations are dependent on the previous iterations
 *
 * - Iteration 1
 *   - Initialize the test KVS & FS
 *   - Run the redundancy and recovery tests which involves only corruption of the files
 *   => EXPECTED: Tests ran successfully, at end of each test the corrupted files are to be restored
 *
 * - Iteration 2
 *   - This test to be started after running Iteration 1
 *   - For the KVSs and FS which are configured with MON, redundant files are deleted such that M valid copies are
 *   - present.
 *   - Run the tests with Integrity checker tests, KVS should able to open with available redundant copies
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 * - Iteration 3 and its subgroup (3.1 and 3.2)
 *   - Each test in subgroup to be started after running Iteration 1
 *   - For the KVSs which are configured with MON, redundant files are deleted such that M valid copies are not
 *   - present
 *   - Run the tests with Integrity checker tests, kIntegrityCorrupted is to be thrown on open
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 * - Iteration 3 and its subgroup (3.3 and 3.4)
 *   - Each test in subgroup to be started after running Iteration 1
 *   - For the FSs which are configured with MON, redundant files are deleted such that M valid copies are not
 *   - present
 *   - Run the tests with Integrity checker tests,kIntegrityCorrupted is to be thrown on open
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 * - Iteration 4 and its subgroup (4.1 and 4.2)
 *   - Each test in subgroup to be started after running Iteration 1
 *   - For the KVSs which are configured with CRC, the metadata crc file is deleted
 *   - Run the tests with Integrity checker tests, kIntegrityCorrupted is to be thrown on open
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 * - Iteration 4 and its subgroup (4.3 and 4.4)
 *   - Each test in subgroup to be started after running Iteration 1
 *   - For the FSs which are configured with CRC, the metadata crc file is deleted
 *   - Run the tests with Integrity checker tests, kIntegrityCorrupted is to be thrown on open
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 * - Iteration 5 and its subgroup (5.1, 5.2 and 5.3)
 *   - Each test in subgroup to be started after running Iteration 1
 *   - For the KVSs, the master file is deleted
 *   - Run the tests with Integrity checker tests,
 *   - KVS should able to open with available recover from redundant copies for 5.1 and 5.3
 *   - kIntegrityCorrupted is to be thrown on open for 5.2
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 * - Iteration 5 and its subgroup (5.4, 5.5 and 5.6)
 *   - Each test in subgroup to be started after running Iteration 1
 *   - For the FSs, the master file is deleted
 *   - Run the tests with Integrity checker tests
 *   - FS should be able to recover and read the data for 5.4 and 5.6
 *   - kIntegrityCorrupted is to be thrown on opening the file for 5.5
 *   => EXPECTED: Tests ran successfully
 *   => Post Test Step: Restore the deleted files
 *
 */

#include "redundancy_recovery_config.h"

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/RandomData.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <getopt.h>

#include <cstdlib>

using namespace std;
using namespace ara::per;
using namespace ara::core;

// Random data generator object
RandomData g_randomData;

// argument flag
float g_runIteration;

bool
InitializeKvsHelper(ara::core::String kvsPortShrtName)
{
    ara::core::InstanceSpecifier instSpec(kvsPortShrtName);
    cout << "InitializeKvsHelper open kvs : " << kvsPortShrtName << endl;
    auto kvsRes = ara::per::OpenKeyValueStorage(instSpec);
    if (!kvsRes)
    {
        cout << "InitializeKvsHelper open kvs failed" << endl;
        return false;
    }
    else
    {
        cout << "InitializeKvsHelper open kvs passed" << endl;
    }

    auto kvsHdl = move(kvsRes.Value());

    auto result = kvsHdl->RemoveAllKeys();
    if (!result)
    {
        cout << "InitializeKvsHelper RemoveAllKeys failed" << endl;
        return false;
    }
    else
    {
        cout << "InitializeKvsHelper RemoveAllKeys passed" << endl;
    }

    for (auto keyIter = 0; keyIter <= GEN_KEYS; keyIter++)
    {
        ostringstream iterStrStream;
        string randGenVal;

        iterStrStream << "Key_str_" << keyIter;
        g_randomData.GetRandAsciiData(randGenVal, GEN_VAL_STR_LEN);
        randGenVal = "Val_" + randGenVal;
        ara::core::StringView key(iterStrStream.str().c_str());
        ara::core::String val(randGenVal.c_str());

        auto resultValue = kvsHdl->SetValue(key, val);
        if (!resultValue)
        {
            cout << "InitializeKvsHelper SetValue failed" << endl;
            return false;
        }
        else
        {
            cout << "InitializeKvsHelper SetValue passed" << endl;
        }
    }

    auto syncResult = kvsHdl->SyncToStorage();
    if (!syncResult)
    {
        cout << "InitializeKvsHelper SyncToStorage failed" << endl;
        return false;
    }
    else
    {
        cout << "InitializeKvsHelper SyncToStorage passed" << endl;
    }
    return true;
}

bool
InitializeFileArrHelper(ara::core::String faPortShrtName, ara::core::String faFileName)
{
    bool syncRes = true;
    ara::core::InstanceSpecifier instSpec(faPortShrtName);
    auto fileStorageRes = ara::per::OpenFileStorage(instSpec);
    if (!fileStorageRes)
    {
        return false;
    }

    SharedHandle<FileStorage> fileStorageHdl = fileStorageRes.Value();
    auto fileWriteAccessorRes = fileStorageHdl->OpenFileWriteOnly(faFileName);
    if (!fileWriteAccessorRes)
    {
        return false;
    }

    auto fileWriteAccessorHdl = std::move(fileWriteAccessorRes).Value();

    for (auto i = GEN_FILEARR_LINES; i >= 1; --i)
    {
        // Get the random data
        string randGenVal;
        auto genDataSize = g_randomData.GetRandAsciiData(randGenVal, GEN_FILEARR_STR_LEN);
        if (GEN_FILEARR_STR_LEN != genDataSize)
        {
            return false;
        }

        fileWriteAccessorHdl->WriteText(randGenVal);
        // endl not supported
        // *fileWriteAccessorHdl << ara::per::endl;
        ara::core::StringView lineEndChar("\n");
        fileWriteAccessorHdl->WriteText(lineEndChar);
        if (!(fileWriteAccessorHdl->SyncToFile()))
        {
            cout << "InitializeFileArrHelper SyncToFile failed" << endl;
            syncRes = false;
            break;
        }
    }

    return syncRes;
}

bool
InitializeTestSetup()
{
    bool result = false;
    result = InitializeKvsHelper(kvsMoNPortShortName);
    if (!result)
    {
        cout << "Failure in setting up KVS for M out of N\n";
        return result;
    }

    result = InitializeKvsHelper(kvsCrcPortShortName);
    if (!result)
    {
        cout << "Failure in setting up KVS for CRC\n";
        return result;
    }

    result = InitializeKvsHelper(kvsMoNCrcPortShortName);
    if (!result)
    {
        cout << "Failure in setting up KVS for M out of N & CRC";
        return result;
    }

    result = InitializeFileArrHelper(faMoNPortShortName, faTestFileName);
    if (!result)
    {
        cout << "Failure in setting up File Array for M out of N";
        return result;
    }

    result = InitializeFileArrHelper(faCrcPortShortName, faTestFileName);
    if (!result)
    {
        cout << "Failure in setting up File Array for CRC";
        return result;
    }

    result = InitializeFileArrHelper(faMoNCrcPortShortName, faTestFileName);
    if (!result)
    {
        cout << "Failure in setting up File Array for M out of N & CRC";
        return result;
    }

    return result;
}

enum PersDeleteTestGroups : int
{
    RedundantFilesRecoverable,
    RedundantFilesUnrecoverable,
    CrcFile,
    MasterFile,
};

enum PersDeleteTestSubGroups : int
{
    MON,
    CRC,
    MONCRC,
};

enum StorageType : int
{
    FS,
    KVS,
};

bool
ComputeBackupPath(PersDeleteTestSubGroups deleteTestSubGroup, string& originalPath, string& backupPath, StorageType storage)
{
    bool result = true;

    switch (deleteTestSubGroup)
    {
        case MON:
            if (storage == KVS)
            {
                originalPath = kvsMoNPath;
                backupPath = kvsMoNPath + backupSuffix;
            }
            else if (storage == FS)
            {
                originalPath = faMoNPath;
                backupPath = faMoNPath + backupSuffix;
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackuper() invalid arg StorageType:" << storage << endl;
            }
            break;
        case CRC:
            if (storage == KVS)
            {
                originalPath = kvsCrcPath;
                backupPath = kvsCrcPath + backupSuffix;
            }
            else if (storage == FS)
            {
                originalPath = faCrcPath;
                backupPath = faCrcPath + backupSuffix;
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackuper() invalid arg StorageType:" << storage << endl;
            }
            break;
        case MONCRC:
            if (storage == KVS)
            {
                originalPath = kvsMoNCrcPath;
                backupPath = kvsMoNCrcPath + backupSuffix;
            }
            else if (storage == FS)
            {
                originalPath = faMoNCrcPath;
                backupPath = faMoNCrcPath + backupSuffix;
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackuper() invalid arg StorageType:" << storage << endl;
            }
            break;
        default:
            cout << "PersistencyElementBackuper() invalid arg deleteTestSubGroup:" << deleteTestSubGroup << endl;
            result = false;
            break;
    }

    return result;
}

bool
PersistencyElementBackuper(PersDeleteTestGroups deleteTestGroup,
                           PersDeleteTestSubGroups deleteTestSubGroup,
                           StorageType storage)
{
    string originalPath;
    string backupPath;

    auto result = ComputeBackupPath(deleteTestSubGroup, originalPath, backupPath, storage);

    if (result == true)
    {
        switch (deleteTestGroup)
        {
            case RedundantFilesRecoverable:
            case RedundantFilesUnrecoverable:
            case CrcFile:
            case MasterFile:
                result &= Filesystem::Copy(originalPath, backupPath);
                break;
            default:
                cout << "PersistencyElementBackuper() invalid arg deleteTestGroup:" << deleteTestGroup << endl;
                result = false;
                break;
        }
    }

    return result;
}

bool
PersistencyElementBackupAndDeleteInternalFiles(PersDeleteTestGroups deleteTestGroup,
                                               PersDeleteTestSubGroups deleteTestSubGroup,
                                               StorageType storage)
{
    // Backup the files for which the internal files are to be deleted
    if (PersistencyElementBackuper(deleteTestGroup, deleteTestSubGroup, storage) == false)
    {
        return false;
    }

    // delete the files required for the test
    // prepare the list of files to be deleted
    std::vector<std::string> deleteFilesList;
    bool result(true);
    switch (deleteTestGroup)
    {
        case RedundantFilesRecoverable:
            if (storage == KVS)
            {
                for (auto i = 1; i <= (kvsMoNCfgN - kvsMoNCfgM); ++i)
                {
                    deleteFilesList.push_back(
                        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(i)));
                }
                for (auto i = 1; i <= (kvsMoNCrcCfgN - kvsMoNCrcCfgM); ++i)
                {
                    deleteFilesList.push_back(
                        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)));
                }
            }
            else if (storage == FS)
            {
                for (auto i = 1; i <= (faMoNCfgN - faMoNCfgM); ++i)
                {
                    deleteFilesList.push_back(
                        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNFullPath, to_string(i)));
                }
                for (auto i = 1; i <= (faMoNCrcCfgN - faMoNCrcCfgM); ++i)
                {
                    deleteFilesList.push_back(
                        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNCrcFullPath, to_string(i)));
                }
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackupAndDeleteInternalFiles() invalid arg StorageType:" << storage << endl;
            }
            break;
        case RedundantFilesUnrecoverable:
            if (storage == KVS)
            {
                if (deleteTestSubGroup == MON)
                {
                    for (auto i = 1; i <= (kvsMoNCfgM + 1); ++i)
                    {
                        deleteFilesList.push_back(
                            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(i)));
                    }
                }
                else if (deleteTestSubGroup == MONCRC)
                {
                    for (auto i = 1; (i <= (kvsMoNCrcCfgM + 1)) && (deleteTestSubGroup == MONCRC); ++i)
                    {
                        deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(
                            kvsMoNCrcPath, to_string(i)));
                    }
                }
            }
            else if (storage == FS)
            {
                if (deleteTestSubGroup == MON)
                {
                    for (auto i = 1; i <= (faMoNCfgM + 1); ++i)
                    {
                        deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(
                            faMoNFullPath, to_string(i)));
                    }
                }
                else if (deleteTestSubGroup == MONCRC)
                {
                    for (auto i = 1; (i <= (faMoNCrcCfgM + 1)) && (deleteTestSubGroup == MONCRC); ++i)
                    {
                        deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(
                            faMoNCrcFullPath, to_string(i)));
                    }
                }
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackupAndDeleteInternalFiles() invalid arg StorageType:" << storage << endl;
            }
            break;
        case CrcFile:
            if (storage == KVS)
            {
                if (deleteTestSubGroup == CRC)
                {
                    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsCrcPath));
                }
                else if (deleteTestSubGroup == MONCRC)
                {
                    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsMoNCrcPath));
                }
            }
            else if (storage == FS)
            {
                if (deleteTestSubGroup == CRC)
                {
                    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(faCrcFullPath));
                }
                else if (deleteTestSubGroup == MONCRC)
                {
                    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(faMoNCrcFullPath));
                }
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackupAndDeleteInternalFiles() invalid arg StorageType:" << storage << endl;
            }
            break;
        case MasterFile:
            if (storage == KVS)
            {
                if (deleteTestSubGroup == MON)
                {
                    deleteFilesList.push_back(kvsMoNMasterPath);
                }
                else if (deleteTestSubGroup == CRC)
                {
                    deleteFilesList.push_back(kvsCrcMasterPath);
                }
                else if (deleteTestSubGroup == MONCRC)
                {
                    deleteFilesList.push_back(kvsMoNCrcMasterPath);
                }
            }
            else if (storage == FS)
            {
                if (deleteTestSubGroup == MON)
                {
                    deleteFilesList.push_back(faMoNMasterFullPath);
                }
                else if (deleteTestSubGroup == CRC)
                {
                    deleteFilesList.push_back(faCrcMasterFullPath);
                }
                else if (deleteTestSubGroup == MONCRC)
                {
                    deleteFilesList.push_back(faMoNCrcMasterFullPath);
                }
            }
            else
            {
                result = false;
                cout << "PersistencyElementBackupAndDeleteInternalFiles() invalid arg StorageType:" << storage << endl;
            }
            break;
        default:
            cout << "PersistencyElementBackupAndDeleteInternalFiles() invalid arg:" << deleteTestGroup << endl;
            result = false;
            break;
    }
    // delete the files in list
    if (result == true)
    {
        for (uint32_t i = 0; i < deleteFilesList.size(); ++i)
        {
            Filesystem::DeleteFile(deleteFilesList.at(i));
        }
    }

    return result;
}

bool
PersistencyElementRestorer(PersDeleteTestGroups deleteTestGroup,
                           PersDeleteTestSubGroups deleteTestSubGroup,
                           StorageType storage)
{
    string originalPath;
    string backupPath;

    auto result = ComputeBackupPath(deleteTestSubGroup, originalPath, backupPath, storage);

    if (result == true)
    {
        switch (deleteTestGroup)
        {
            case RedundantFilesRecoverable:
            case RedundantFilesUnrecoverable:
            case CrcFile:
            case MasterFile:
                Filesystem::DeleteFolder(originalPath);
                result &= Filesystem::Move(backupPath, originalPath);
                break;
            default:
                cout << "PersistencyElementRestorer() invalid arg:" << deleteTestGroup << endl;
                result = false;
                break;
        }
    }

    return result;
}

class RedundancyRecovery_QT : public testing::Test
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
    { }

    void
    TearDown() override
    { }

    enum PersContentType
    {
        TextType,
        BinaryType,
        KvsValType,
    };

    /// @brief Corrupts only the value part of the CSV entry
    static void
    CorruptCsvValues(const std::string& filename)
    {
        auto contents = Filesystem::ReadWithWsFromFile(filename);
        int shuffleState = 0;
        std::string::iterator valStart;
        std::string::iterator valEnd;
        for (std::string::iterator it = contents.begin(); it < contents.end(); ++it)
        {
            if (*it == ',')
            {
                switch (shuffleState)
                {
                    case 0:
                        valStart = std::next(it);
                        shuffleState = 1;
                        break;
                    case 1:
                        valEnd = std::prev(it);
                        std::random_shuffle(valStart, valEnd);
                        shuffleState = 0;
                        break;
                }
            }
        }
        Filesystem::WriteToFile(filename, contents);
    }

    void
    KvsCorruptionTester(const ara::core::InstanceSpecifier kvsInstSpec,
                        const string kvsPath,
                        const PersContentType contentType,
                        const bool recoverable,
                        const std::vector<string>& corruptFilesList)
    {
        string origFileContent;
        std::vector<char> origBinContent;
        // read the content before corruption
        switch (contentType)
        {
            case TextType:
            case KvsValType:
                origFileContent = Filesystem::ReadWithWsFromFile(corruptFilesList.at(0));
                break;
            case BinaryType:
                origBinContent = BinaryHelper::ReadFromFile(corruptFilesList.at(0));
                break;
        }

        // corrupt the data
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            switch (contentType)
            {
                case TextType:
                    Filesystem::CorruptFile(corruptFilesList.at(i));
                    break;
                case KvsValType:
                    CorruptCsvValues(corruptFilesList.at(i));
                    break;
                case BinaryType:
                    BinaryHelper::CorruptFile(corruptFilesList.at(i));
                    break;
            }
        }

        // reopen the kvs and check if it detects error
        ostringstream corruptedFiles;
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            corruptedFiles << corruptFilesList.at(i) << endl;
        }
        // open KVS in scope and check
        {
            auto kvs = ara::per::OpenKeyValueStorage(kvsInstSpec);
            if (recoverable == false)
            {
                EXPECT_FALSE(kvs) << "Able to open kvs: " << kvsPath << " after corrupting:" << corruptedFiles.str();
                if (!kvs)
                {
                    EXPECT_EQ(kvs.Error(), ara::per::PerErrc::kValidationFailed) << "Incorrect error code returned";
                }
            }
            else
            {
                EXPECT_TRUE(kvs) << "Unable to open kvs: " << kvsPath << " after corrupting:" << corruptedFiles.str();
            }
        }

        // restore the original content
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            switch (contentType)
            {
                case TextType:
                case KvsValType:
                    Filesystem::WriteToFile(corruptFilesList.at(i), origFileContent);
                    break;
                case BinaryType:
                    BinaryHelper::WriteToFile(corruptFilesList.at(i), origBinContent);
                    break;
            }
        }

        // reopen the kvs in scope and check if it opens after correction
        {
            auto kvs = ara::per::OpenKeyValueStorage(kvsInstSpec);
            EXPECT_TRUE(kvs) << "Unable to open kvs: " << kvsPath << " after correcting:" << corruptedFiles.str();
        }
    }

    void
    FileArrayCorruptionTester(const ara::core::InstanceSpecifier fsInstSpec,
                              const string fileArrayName,
                              const string fileArrayPath,
                              const PersContentType contentType,
                              const bool recoverable,
                              const std::vector<string>& corruptFilesList)
    {
        ASSERT_FALSE(contentType == KvsValType) << "Unsupported contentType:" << contentType;

        auto mstrContent =
            Filesystem::ReadWithWsFromFile(PersistencyElementSetupHelper::ComputePerMasterFilePath(fileArrayPath));

        std::vector<char> origBinContent;
        // read the content before corruption
        switch (contentType)
        {
            case TextType:
                // nothing to do, master file is always read
                break;
            case BinaryType:
                origBinContent = BinaryHelper::ReadFromFile(corruptFilesList.at(0));
                break;
            default:
                FAIL() << "Unsupported contentType:" << contentType;
                break;
        }

        // corrupt the data
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            switch (contentType)
            {
                case TextType:
                    Filesystem::CorruptFile(corruptFilesList.at(i));
                    break;
                case BinaryType:
                    BinaryHelper::CorruptFile(corruptFilesList.at(i));
                    break;
                default:
                    FAIL() << "Unsupported contentType:" << contentType;
                    break;
            }
        }

        // reopen the file array and check if it detects error
        ostringstream corruptedFiles;
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            corruptedFiles << corruptFilesList.at(i) << endl;
        }
        // open file array in scope and check
        {
            auto fileStorageRes = ara::per::OpenFileStorage(fsInstSpec);
            ASSERT_TRUE(fileStorageRes) << "Unable to Open File Storage for port: " << fsInstSpec.ToString()
                                        << " after corrupting:" << corruptedFiles.str();

            SharedHandle<FileStorage> fileStorageHdl = fileStorageRes.Value();
            auto fileReadAccessorRes = fileStorageHdl->OpenFileReadOnly(static_cast<ara::core::String>(fileArrayName));
            ASSERT_TRUE(fileReadAccessorRes)
                << "Unable to open file array: " << fileArrayPath << " after corrupting:" << corruptedFiles.str();

            ara::core::String readString;
            auto fileReadAccessor = std::move(fileReadAccessorRes).Value();
            auto readRes = fileReadAccessor->ReadText(mstrContent.size());

            if (recoverable == false)
            {
                ASSERT_FALSE(readRes) << "Able to read after corruption!\nRead Data:" << readRes.Value();
                EXPECT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed) << "Incorrect error code returned";
            }
            else
            {
                ASSERT_TRUE(readRes) << readRes.Error().Message();
                auto readString = readRes.Value();
                auto readLen = readString.length();
                EXPECT_EQ(readLen, mstrContent.size())
                    << "After correction, mismatch in size! Read Size:" << readLen << " Master content size:\n"
                    << mstrContent.size();
                EXPECT_EQ(readString.compare(0, readLen, mstrContent), 0) << "After correction, mismatch in content! "
                                                                             "Read Data:\n"
                                                                          << readString << "\nMaster content:\n"
                                                                          << mstrContent;
            }
        }

        // restore the original content
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            switch (contentType)
            {
                case TextType:
                    // write back the master content
                    Filesystem::WriteToFile(corruptFilesList.at(i), mstrContent);
                    break;
                case BinaryType:
                    BinaryHelper::WriteToFile(corruptFilesList.at(i), origBinContent);
                    break;
                default:
                    FAIL() << "Unsupported contentType:" << contentType;
                    break;
            }
        }

        // reopen the file array in scope and check if it opens after correction
        {
            auto fileStorageRes = ara::per::OpenFileStorage(fsInstSpec);
            ASSERT_TRUE(fileStorageRes) << "Unable to Open File Storage for port: " << fsInstSpec.ToString()
                                        << " after correcting:" << corruptedFiles.str();

            SharedHandle<FileStorage> fileStorageHdl = fileStorageRes.Value();
            auto fileReadAccessorRes = fileStorageHdl->OpenFileReadOnly(static_cast<ara::core::String>(fileArrayName));
            ASSERT_TRUE(fileReadAccessorRes)
                << "Unable to open file array: " << fileArrayPath << " after correcting:" << corruptedFiles.str();

            ara::core::String readString;
            auto fileReadAccessor = std::move(fileReadAccessorRes).Value();
            auto readRes = fileReadAccessor->ReadText(mstrContent.size());
            ASSERT_TRUE(readRes) << readRes.Error().Message();
            readString = readRes.Value();
            auto readLen = readString.length();

            EXPECT_EQ(readLen, mstrContent.size())
                << "After correction, mismatch in size! Read Size:" << readLen << " Master content size:\n"
                << mstrContent.size();
            EXPECT_EQ(readString.compare(0, readLen, mstrContent), 0) << "After correction, mismatch in content! Read "
                                                                         "Data:\n"
                                                                      << readString << "\nMaster content:\n"
                                                                      << mstrContent;
        }
    }

    void
    KvsIntegrityTester(const ara::core::InstanceSpecifier kvsInstSpec,
                       const string kvsPath,
                       const bool recoverable,
                       const std::vector<string>& deleteFilesList)
    {
        // reopen the kvs and check if it detects error
        ostringstream deletedFiles;
        // we are preparing only the files which are delted, the actual deletion is done in before the testcase is
        // executed and pre step the deleted files are restored after the test execution in post step
        for (uint32_t i = 0; i < deleteFilesList.size(); ++i)
        {
            deletedFiles << deleteFilesList.at(i) << endl;
        }
        // open KVS in scope and check
        {
            auto kvs = ara::per::OpenKeyValueStorage(kvsInstSpec);
            if (recoverable == false)
            {
                EXPECT_FALSE(kvs) << "Able to open kvs: " << kvsPath << " after deleting:" << deletedFiles.str();
                if (!kvs)
                {
                    EXPECT_EQ(kvs.Error(), ara::per::PerErrc::kIntegrityCorrupted) << "Incorrect error code returned";
                }
            }
            else
            {
                EXPECT_TRUE(kvs) << "Unable to open kvs: " << kvsPath << " after deleting:" << deletedFiles.str();
            }
        }
    }

    void
    FileArrayIntegrityTester(const ara::core::InstanceSpecifier fsInstSpec,
                             const string fileArrayName,
                             const string fileArrayPath,
                             const PersContentType contentType,
                             const bool recoverable,
                             const std::vector<string>& deleteFilesList)
    {
        ASSERT_FALSE(contentType == KvsValType) << "Unsupported contentType:" << contentType;

        auto mstrContent =
            Filesystem::ReadWithWsFromFile(PersistencyElementSetupHelper::ComputePerMasterFilePath(fileArrayPath));
        // reopen the kvs and check if it detects error
        ostringstream deletedFiles;
        // we are preparing only the files which are delted, the actual deletion is done in before the testcase is
        // executed and pre step the deleted files are restored after the test execution in post step
        for (uint32_t i = 0; i < deleteFilesList.size(); ++i)
        {
            deletedFiles << deleteFilesList.at(i) << endl;
        }
        // open KVS in scope and check

        auto fileStorageRes = ara::per::OpenFileStorage(fsInstSpec);
        ASSERT_TRUE(fileStorageRes) << "Unable to Open File Storage for port: " << fsInstSpec.ToString()
                                    << " after deleting:" << deletedFiles.str();

        SharedHandle<FileStorage> fileStorageHdl = fileStorageRes.Value();
        auto fileReadAccessorRes = fileStorageHdl->OpenFileReadOnly(static_cast<ara::core::String>(fileArrayName));

        if (recoverable == false)
        {
            ASSERT_FALSE(fileReadAccessorRes)
                << "Able to open file: " << fileArrayPath << " after deleting:" << deletedFiles.str();
            if (!fileReadAccessorRes)
            {
                ASSERT_EQ(fileReadAccessorRes.Error(), ara::per::PerErrc::kIntegrityCorrupted) << "Incorrect error "
                                                                                                  "code returned";
            }
        }
        else
        {
            ASSERT_TRUE(fileReadAccessorRes)
                << "Unable to open file: " << fileArrayPath << " after deleting:" << deletedFiles.str();

            ara::core::String readString;
            auto fileReadAccessor = std::move(fileReadAccessorRes).Value();
            auto readRes = fileReadAccessor->ReadText();

            EXPECT_TRUE(readRes) << "Unable to read file: " << fileArrayPath << " after deleting:" << deletedFiles.str()
                                 << "    , read Error: " << readRes.Error().Message();
        }
    }
};

/// @brief Check KVS Redundant files
/// compare redundant files with master file
TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCheckRedundancy)
{
    auto masterFile = BinaryHelper::ReadFromFile(kvsMoNMasterPath);

    for (auto i = 1; i <= kvsMoNCfgN; ++i)
    {
        auto path = PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(i));
        auto metaFile = BinaryHelper::ReadFromFile(path);

        EXPECT_TRUE(0 == memcmp(masterFile.data(), metaFile.data(), max(masterFile.size(), metaFile.size())))
            << "Meta file: " << path << " content not matching with master file\n";
    }
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNRedundantCopyCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNPortShortName);

    unsigned int metaDataToCorrupt;
    g_randomData.GetRandDataInRange<unsigned int>(metaDataToCorrupt, 1, kvsMoNCfgN);
    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(
        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(metaDataToCorrupt)));

    SCOPED_TRACE("Iter1_KvsMoNRedundantCopyCorruptRecover");
    KvsCorruptionTester(instSpec, kvsMoNPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNAllRedundantCopiesCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNPortShortName);

    std::vector<string> corruptFilesList;
    for (auto i = 1; i <= kvsMoNCfgN; ++i)
    {
        corruptFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(i)));
    }

    SCOPED_TRACE("Iter1_KvsMoNAllRedundantCopiesCorruptDetect");
    KvsCorruptionTester(instSpec, kvsMoNPath, BinaryType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNMasterCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(kvsMoNMasterPath);

    SCOPED_TRACE("Iter1_KvsMoNMasterCorruptRecover");
    KvsCorruptionTester(instSpec, kvsMoNPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsCrcMasterCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(kvsCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(kvsCrcMasterPath);

    SCOPED_TRACE("Iter1_KvsCrcMasterCorruptDetect");
    KvsCorruptionTester(instSpec, kvsCrcPath, BinaryType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsCrcMetaCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(kvsCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsCrcPath));

    SCOPED_TRACE("Iter1_KvsCrcMetaCorruptDetect");
    KvsCorruptionTester(instSpec, kvsCrcPath, BinaryType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCCheckRedundancy)
{
    auto mstrContent = Filesystem::ReadWithWsFromFile(kvsMoNCrcMasterPath);

    for (auto i = 1; i <= kvsMoNCrcCfgN; ++i)
    {
        ostringstream metaFilePath;
        metaFilePath << PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i));
        auto metaFileContent = Filesystem::ReadWithWsFromFile(metaFilePath.str());
        EXPECT_EQ(mstrContent.compare(metaFileContent), 0)
            << "Meta file:" << metaFilePath.str() << " not matching with Master!";
    }
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCMetaRedundantCopyCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    unsigned int metaDataToCorrupt;
    g_randomData.GetRandDataInRange<unsigned int>(metaDataToCorrupt, 1, kvsMoNCrcCfgN);
    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(
        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(metaDataToCorrupt)));

    SCOPED_TRACE("Iter1_KvsMoNCRCMetaRedundantCopyCorruptRecover");
    KvsCorruptionTester(instSpec, kvsMoNCrcPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCMetaAllRedundantCopiesCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    for (auto i = 1; i <= kvsMoNCrcCfgN; ++i)
    {
        corruptFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)));
    }

    SCOPED_TRACE("Iter1_KvsMoNCRCMetaAllRedundantCopiesCorruptRecover");
    KvsCorruptionTester(instSpec, kvsMoNCrcPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCMasterCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(kvsMoNCrcMasterPath);

    SCOPED_TRACE("Iter1_KvsMoNCRCMasterCorruptRecover");
    KvsCorruptionTester(instSpec, kvsMoNCrcPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCMasterAndMetaAllRedundantCopiesCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(kvsMoNCrcMasterPath);
    for (auto i = 1; i <= kvsMoNCrcCfgN; ++i)
    {
        corruptFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)));
    }

    SCOPED_TRACE("Iter1_KvsMoNCRCMasterAndMetaAllRedundantCopiesCorruptDetect");
    KvsCorruptionTester(instSpec, kvsMoNCrcPath, BinaryType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCMetaCrcCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsMoNCrcPath));

    SCOPED_TRACE("Iter1_KvsMoNCRCMetaCrcCorruptRecover");
    KvsCorruptionTester(instSpec, kvsMoNCrcPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_KvsMoNCRCMetaAllRedundantCopiesAndCrcCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    auto mstrContent = BinaryHelper::ReadFromFile(kvsMoNCrcMasterPath);
    auto crcContent = BinaryHelper::ReadFromFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsMoNCrcPath));

    // corrupt the content all N copies
    for (auto i = 1; i <= kvsMoNCrcCfgN; ++i)
    {
        BinaryHelper::CorruptFile(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)));
    }
    // corrupt the CRC content
    BinaryHelper::CorruptFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsMoNCrcPath));

    // open KVS in scope and check
    {
        auto kvs = ara::per::OpenKeyValueStorage(instSpec);
        EXPECT_FALSE(kvs) << "Able to open kvs: " << kvsMoNCrcPath << " after corrupting all meta N copies and crc";
        if (!kvs)
        {
            EXPECT_EQ(kvs.Error(), ara::per::PerErrc::kValidationFailed) << "Incorrect error code returned";
        }
    }

    // restore the original content of all N copies
    for (uint32_t i = 0; i < kvsMoNCrcCfgN; ++i)
    {
        BinaryHelper::WriteToFile(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)), mstrContent);
    }
    // restore the CRC content
    BinaryHelper::WriteToFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsMoNCrcPath), crcContent);

    // reopen the kvs in scope and check if it opens after correction
    {
        auto kvs = ara::per::OpenKeyValueStorage(instSpec);
        EXPECT_TRUE(kvs) << "Unable to open kvs: " << kvsMoNCrcPath << " after correcting all meta N copies and crc";
    }
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNCheckRedundancy)
{
    auto mstrContent = Filesystem::ReadWithWsFromFile(faMoNMasterFullPath);

    for (auto i = 1; i <= faMoNCfgN; ++i)
    {
        string metaFilePath = PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNFullPath, to_string(i));
        auto metaFileContent = Filesystem::ReadWithWsFromFile(metaFilePath);
        EXPECT_EQ(mstrContent.compare(metaFileContent), 0)
            << "Meta file:" << metaFilePath << " not matching with Master!";
    }
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNMetaCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNPortShortName);

    unsigned int metaDataToCorrupt;
    g_randomData.GetRandDataInRange<unsigned int>(metaDataToCorrupt, 1, faMoNCfgN);
    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(
        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNFullPath, to_string(metaDataToCorrupt)));

    SCOPED_TRACE("Iter1_FileArrMoNMetaCorruptRecover");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNFullPath, TextType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNMasterCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(faMoNMasterFullPath);

    SCOPED_TRACE("Iter1_FileArrMoNMasterCorruptRecover");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNFullPath, TextType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNAllRedundantCopiesCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(faMoNPortShortName);

    std::vector<string> corruptFilesList;
    for (auto i = 1; i <= faMoNCfgN; ++i)
    {
        corruptFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNFullPath, to_string(i)));
    }

    SCOPED_TRACE("Iter1_FileArrMoNAllRedundantCopiesCorruptDetect");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNFullPath, TextType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrCrcMasterCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(faCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(faCrcMasterFullPath);

    auto mstrContent = Filesystem::ReadWithWsFromFile(faCrcMasterFullPath);
    SCOPED_TRACE("Iter1_FileArrCrcMasterCorruptDetect");
    FileArrayCorruptionTester(instSpec, faTestFileName, faCrcFullPath, TextType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrCrcMetaCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(faCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(faCrcFullPath));

    SCOPED_TRACE("Iter1_FileArrCrcMetaCorruptDetect");
    FileArrayCorruptionTester(instSpec, faTestFileName, faCrcFullPath, BinaryType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNCRCCheckRedundancy)
{
    auto mstrContent = Filesystem::ReadWithWsFromFile(faMoNCrcMasterFullPath);

    for (auto i = 1; i <= faMoNCrcCfgN; ++i)
    {
        ostringstream metaFilePath;
        metaFilePath << PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNCrcFullPath, to_string(i));
        auto metaFileContent = Filesystem::ReadWithWsFromFile(metaFilePath.str());
        EXPECT_EQ(mstrContent.compare(metaFileContent), 0)
            << "Meta file:" << metaFilePath.str() << " not matching with Master!";
    }
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNCRCMetaNCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    unsigned int metaDataToCorrupt;
    g_randomData.GetRandDataInRange<unsigned int>(metaDataToCorrupt, 1, faMoNCrcCfgN);
    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(
        PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNCrcFullPath, to_string(metaDataToCorrupt)));

    SCOPED_TRACE("Iter1_FileArrMoNCRCMetaNCorruptRecover");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNCrcFullPath, TextType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNCRCMasterCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(faMoNCrcMasterFullPath);

    SCOPED_TRACE("Iter1_FileArrMoNCRCMasterCorruptRecover");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNCrcFullPath, TextType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNCRCMetaCrcCorruptRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(faMoNCrcFullPath));

    SCOPED_TRACE("Iter1_FileArrMoNCRCMetaCrcCorruptRecover");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNCrcFullPath, BinaryType, true, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter1_FileArrMoNCRCMasterAndAllMetaNCRCCorruptDetect)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> corruptFilesList;
    corruptFilesList.push_back(faMoNCrcMasterFullPath);
    for (auto i = 1; i <= faMoNCrcCfgN; ++i)
    {
        corruptFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNCrcFullPath, to_string(i)));
    }

    SCOPED_TRACE("Iter1_FileArrMoNCRCMasterAndAllMetaNCRCCorruptDetect");
    FileArrayCorruptionTester(instSpec, faTestFileName, faMoNCrcFullPath, TextType, false, corruptFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter2_KvsMoNDeleteRedundantCopiesRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (kvsMoNCfgN - kvsMoNCfgM); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(i)));
    }

    SCOPED_TRACE("Iter2_KvsMoNDeleteRedundantCopiesRecover");
    KvsIntegrityTester(instSpec, kvsMoNPath, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter2_KvsMoNCRCDeleteRedundantCopiesRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (kvsMoNCrcCfgN - kvsMoNCrcCfgM); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)));
    }

    SCOPED_TRACE("Iter2_KvsMoNCRCDeleteRedundantCopiesRecover");
    KvsIntegrityTester(instSpec, kvsMoNCrcPath, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter2_FileArrMoNDeleteRedundantCopiesRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (faMoNCfgN - faMoNCfgM); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNFullPath, to_string(i)));
    }

    SCOPED_TRACE("Iter2_FileArrMoNDeleteRedundantCopiesRecover");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNFullPath, TextType, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter2_FileArrMoNCRCDeleteRedundantCopiesRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (faMoNCfgN - faMoNCfgM); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNCrcFullPath, to_string(i)));
    }

    SCOPED_TRACE("Iter2_FileArrMoNCRCDeleteRedundantCopiesRecover");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNCrcFullPath, TextType, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter3sub1_KvsMoNDeleteRedundantCopiesFail)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (kvsMoNCfgM + 1); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNPath, to_string(i)));
    }

    SCOPED_TRACE("Iter3sub1_KvsMoNDeleteRedundantCopiesFail");
    KvsIntegrityTester(instSpec, kvsMoNPath, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter3sub2_KvsMoNCRCDeleteRedundantCopiesFail)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (kvsMoNCrcCfgM + 1); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(kvsMoNCrcPath, to_string(i)));
    }

    SCOPED_TRACE("Iter3sub2_KvsMoNCRCDeleteRedundantCopiesFail");
    KvsIntegrityTester(instSpec, kvsMoNCrcPath, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter3sub3_FileArrMoNDeleteRedundantCopiesRecoverFail)
{
    ara::core::InstanceSpecifier instSpec(faMoNPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (faMoNCfgM + 1); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNFullPath, to_string(i)));
    }

    SCOPED_TRACE("Iter3sub3_FileArrMoNDeleteRedundantCopiesRecoverFail");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNFullPath, TextType, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter3sub4_FileArrMoNCRCDeleteRedundantCopiesRecoverFail)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    for (auto i = 1; i <= (faMoNCfgM + 1); ++i)
    {
        deleteFilesList.push_back(
            PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(faMoNCrcFullPath, to_string(i)));
    }

    SCOPED_TRACE("Iter3sub4_FileArrMoNCRCDeleteRedundantCopiesRecoverFail");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNCrcFullPath, TextType, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter4sub1_KvsCrcDeleteMetaCrcFail)
{
    ara::core::InstanceSpecifier instSpec(kvsCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsCrcPath));

    SCOPED_TRACE("Iter4sub1_KvsCrcDeleteMetaCrcFail");
    KvsIntegrityTester(instSpec, kvsCrcPath, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter4sub2_KvsMoNCRCDeleteMetaCrcFail)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(kvsMoNCrcPath));

    SCOPED_TRACE("Iter4sub2_KvsMoNCRCDeleteMetaCrcFail");
    KvsIntegrityTester(instSpec, kvsMoNCrcPath, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter4sub3_FileArrCrDeleteMetaRecoverFail)
{
    ara::core::InstanceSpecifier instSpec(faCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(faMoNCrcFullPath));

    SCOPED_TRACE("Iter4sub3_FileArrCrDeleteMetaRecoverFail");
    FileArrayIntegrityTester(instSpec, faTestFileName, faCrcFullPath, BinaryType, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter4sub4_FileArrMoNCRCDeleteMetaCrcRecoverFalse)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(faMoNCrcFullPath));

    SCOPED_TRACE("Iter4sub4_FileArrMoNCRCDeleteMetaCrcRecoverFalse");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNCrcFullPath, BinaryType, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter5sub1_KvsMoNDeleteMasterRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(kvsMoNMasterPath);

    SCOPED_TRACE("Iter5sub1_KvsMoNDeleteMasterRecover");
    KvsIntegrityTester(instSpec, kvsMoNPath, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter5sub2_KvsCrcDeleteMasterFail)
{
    ara::core::InstanceSpecifier instSpec(kvsCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(kvsCrcMasterPath);

    SCOPED_TRACE("Iter5sub2_KvsCrcDeleteMasterFail");
    KvsIntegrityTester(instSpec, kvsCrcPath, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter5sub3_KvsMoNCRCDeleteMasterRecover)
{
    ara::core::InstanceSpecifier instSpec(kvsMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(kvsMoNCrcMasterPath);

    SCOPED_TRACE("Iter5sub3_KvsMoNCRCDeleteMasterRecover");
    KvsIntegrityTester(instSpec, kvsMoNCrcPath, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter5sub4_FileArrMoNDeleteMasterRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(faMoNMasterFullPath);

    SCOPED_TRACE("Iter5sub4_FileArrMoNDeleteMasterRecover");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNFullPath, TextType, true, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter5sub5_FileArrCrDeleteMasterRecoverFail)
{
    ara::core::InstanceSpecifier instSpec(faCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(faCrcMasterFullPath);

    SCOPED_TRACE("Iter5sub5_FileArrCrDeleteMasterRecoverFail");
    FileArrayIntegrityTester(instSpec, faTestFileName, faCrcFullPath, TextType, false, deleteFilesList);
}

TEST_F(RedundancyRecovery_QT, Iter5sub6_FileArrMoNCRCDeleteMasterRecover)
{
    ara::core::InstanceSpecifier instSpec(faMoNCrcPortShortName);

    std::vector<string> deleteFilesList;
    deleteFilesList.push_back(faMoNCrcMasterFullPath);

    SCOPED_TRACE("Iter5sub6_FileArrMoNCRCDeleteMasterRecover");
    FileArrayIntegrityTester(instSpec, faTestFileName, faMoNCrcFullPath, TextType, true, deleteFilesList);
}

const string
GetToolName(void)
{
    string toolName;
    ifstream qnxSelfStream("/proc/self/exefile");  // Qnx has a special file for a process to get information about itself

    getline(qnxSelfStream, toolName);
    auto matchPos = toolName.rfind("/");
    if ((matchPos != string::npos) && ((matchPos + 1) < toolName.length()))
    {
        toolName = toolName.substr(matchPos + 1);
    }
    qnxSelfStream.close();

    return toolName;
}

// Some of the test iteration has subgroup. This is argument is given by "TestIteration"."Subgroup" (e.g., 3.1 5.2)
// But the same format cannot be given for the test fixture name, since a function name cannot have a "."
// In this case the test fixture will be named as "TestIteration"sub"Subgroup", the below function will convert the
// iteration input to the test fixture name
const string
IterationToTestFilterName(float iteration)
{
    ostringstream gtestFilterConverter;
    const string search(".");
    const string substitute("sub");

    gtestFilterConverter << iteration;
    auto gtestFilterHelper = gtestFilterConverter.str();
    std::string::size_type startPos = gtestFilterHelper.find(search, 0);
    if (startPos != string::npos)
    {
        gtestFilterHelper.replace(startPos, search.size(), substitute);
    }

    return gtestFilterHelper;
}

void
PrintHelp(void)
{
    cout << "Built on (" << __TIME__ << __DATE__ << ")\n";
    cout << "Usage: " << GetToolName() << " [options]\n";
    cout << "Options:\n";
    cout << "  -i, --iteration              Iteration to run (accepted values 1 to 5)\n";
    cout << "  ?, -h, --help                Print this help\n";
}

bool
ArgumentProcessing(int argc, char* argv[])
{
    bool valid(true);

    // arg processing
    static struct option longOptions[] = {
        {"iteration", required_argument, 0, 'd'},
        {     "help",       no_argument, 0, 'h'},
        {          0,                 0, 0,   0}
    };

    // process arg
    while (1)
    {
        int optionIdx = 0;
        auto c = getopt_long(argc, argv, "h:i:", longOptions, &optionIdx);

        if (c == -1)
        {
            break;
        }

        switch (static_cast<char>(c))
        {
            case 'h':
            case '?':
                PrintHelp();
                valid = false;
                break;
            case 'i':
                g_runIteration = static_cast<float>(atof(optarg));
                if (((g_runIteration >= 1) && (g_runIteration < 6)) == 0)
                {
                    PrintHelp();
                    valid = false;
                    cout << "invalid arg -i : " << g_runIteration << endl;
                }
                else
                {
                    cout << "arg -i : " << g_runIteration << endl;
                }
                break;
            default:
                break;
        }
    }

    return valid;
}

int
main(int argc, char* argv[])
{

    // process the arguments
    if (ArgumentProcessing(argc, argv) == false)
    {
        return 1;
    }

    /* Set env variables for logging parameters */
    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", 1);
    setenv("LOGTRACELOGMODE", "network,console", 1);
    setenv("LOGTRACEPROCESSDESC", "RedundancyRecovery_QT", 1);
    setenv("LOGTRACEPROCESSID", "StRR", 1);

    ara::core::Result<void> rt;

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    rt = ara::core::Initialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    // Pre steps
    // initialize random data
    g_randomData.Initialize(GEN_VAL_STR_LEN);

    // run the iteration specific pre test steps
    bool preStepResult(false);
    if (g_runIteration == 1)
    {
        preStepResult = InitializeTestSetup();
    }
    else if (g_runIteration == 2)
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesRecoverable, MON, KVS);
        preStepResult &= PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesRecoverable, MONCRC, KVS);
        preStepResult &= PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesRecoverable, MON, FS);
        preStepResult &= PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesRecoverable, MONCRC, FS);
    }
    else if (g_runIteration == float(3.1))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesUnrecoverable, MON, KVS);
    }
    else if (g_runIteration == float(3.2))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesUnrecoverable, MONCRC, KVS);
    }
    else if (g_runIteration == float(3.3))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesUnrecoverable, MON, FS);
    }
    else if (g_runIteration == float(3.4))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(RedundantFilesUnrecoverable, MONCRC, FS);
    }
    else if (g_runIteration == float(4.1))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(CrcFile, CRC, KVS);
    }
    else if (g_runIteration == float(4.2))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(CrcFile, MONCRC, KVS);
    }
    else if (g_runIteration == float(4.3))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(CrcFile, CRC, FS);
    }
    else if (g_runIteration == float(4.4))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(CrcFile, MONCRC, FS);
    }
    else if (g_runIteration == float(5.1))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(MasterFile, MON, KVS);
    }
    else if (g_runIteration == float(5.2))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(MasterFile, CRC, KVS);
    }
    else if (g_runIteration == float(5.3))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(MasterFile, MONCRC, KVS);
    }
    else if (g_runIteration == float(5.4))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(MasterFile, MON, FS);
    }
    else if (g_runIteration == float(5.5))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(MasterFile, CRC, FS);
    }
    else if (g_runIteration == float(5.6))
    {
        preStepResult = PersistencyElementBackupAndDeleteInternalFiles(MasterFile, MONCRC, FS);
    }
    else
    {
        cout << "Invalid Iteration:" << g_runIteration << endl;
    }

    if (preStepResult == false)
    {
        cout << "Error in pre step execution for iteration group:" << g_runIteration << " exiting !" << endl;
        return 1;
    }

    // run the tests

    // build the gtest filter argument to run only the selected iteration group
    ostringstream gtestArgHelper;
    gtestArgHelper.str("");
    gtestArgHelper << "--gtest_filter=*.Iter" << IterationToTestFilterName(g_runIteration) << "_*";
    char iterationGtestFilter[gtestArgHelper.str().size() + 1];
    strncpy(iterationGtestFilter, gtestArgHelper.str().c_str(), gtestArgHelper.str().size());
    iterationGtestFilter[sizeof(iterationGtestFilter) - 1] = '\0';
    // build the gtest report argument, each iteration group generates individual report
    gtestArgHelper.str("");
    gtestArgHelper << "--gtest_output=xml:/opt/vrte/_test_reports/RedundancyRecovery_QT_Iteration" << g_runIteration
                   << "_report.xml";
    char iterationGtestReport[gtestArgHelper.str().size() + 1];
    strncpy(iterationGtestReport, gtestArgHelper.str().c_str(), gtestArgHelper.str().size());
    iterationGtestReport[sizeof(iterationGtestReport) - 1] = '\0';
    // construct the gtest argument to run only the selected iteration group
    char* gtestArgv[3];
    // argument 0 is necessary, since arg 0 is always the bin which is executed
    // gtest starts processing from the second argument
    gtestArgv[0] = argv[0];
    gtestArgv[1] = iterationGtestFilter;
    gtestArgv[2] = iterationGtestReport;
    int gtestArgc = 3;

    ::testing::InitGoogleTest(&gtestArgc, gtestArgv);
    // run the tests
    auto gtest_rt = RUN_ALL_TESTS();

    // post steps
    // release random data resource
    g_randomData.Finalize();
    // run the iteration specific post test steps
    bool postStepResult(false);
    if (g_runIteration == float(1))
    {
        // Nothing to do
        postStepResult = true;
    }
    else if (g_runIteration == float(2))
    {
        postStepResult = PersistencyElementRestorer(RedundantFilesRecoverable, MON, KVS);
        postStepResult &= PersistencyElementRestorer(RedundantFilesRecoverable, MONCRC, KVS);
        postStepResult &= PersistencyElementRestorer(RedundantFilesRecoverable, MON, FS);
        postStepResult &= PersistencyElementRestorer(RedundantFilesRecoverable, MONCRC, FS);
    }
    else if (g_runIteration == float(3.1))
    {
        postStepResult = PersistencyElementRestorer(RedundantFilesUnrecoverable, MON, KVS);
    }
    else if (g_runIteration == float(3.2))
    {
        postStepResult = PersistencyElementRestorer(RedundantFilesUnrecoverable, MONCRC, KVS);
    }
    else if (g_runIteration == float(3.3))
    {
        postStepResult = PersistencyElementRestorer(RedundantFilesUnrecoverable, MON, FS);
    }
    else if (g_runIteration == float(3.4))
    {
        postStepResult = PersistencyElementRestorer(RedundantFilesUnrecoverable, MONCRC, FS);
    }
    else if (g_runIteration == float(4.1))
    {
        postStepResult = PersistencyElementRestorer(CrcFile, CRC, KVS);
    }
    else if (g_runIteration == float(4.2))
    {
        postStepResult = PersistencyElementRestorer(CrcFile, MONCRC, KVS);
    }
    else if (g_runIteration == float(4.3))
    {
        postStepResult = PersistencyElementRestorer(CrcFile, CRC, FS);
    }
    else if (g_runIteration == float(4.4))
    {
        postStepResult = PersistencyElementRestorer(CrcFile, MONCRC, FS);
    }
    else if (g_runIteration == float(5.1))
    {
        postStepResult = PersistencyElementRestorer(MasterFile, MON, KVS);
    }
    else if (g_runIteration == float(5.2))
    {
        postStepResult = PersistencyElementRestorer(MasterFile, CRC, KVS);
    }
    else if (g_runIteration == float(5.3))
    {
        postStepResult = PersistencyElementRestorer(MasterFile, MONCRC, KVS);
    }
    else if (g_runIteration == float(5.4))
    {
        postStepResult = PersistencyElementRestorer(MasterFile, MON, FS);
    }
    else if (g_runIteration == float(5.5))
    {
        postStepResult = PersistencyElementRestorer(MasterFile, CRC, FS);
    }
    else if (g_runIteration == float(5.6))
    {
        postStepResult = PersistencyElementRestorer(MasterFile, MONCRC, FS);
    }
    else
    {
        cout << "Invalid Iteration:" << g_runIteration << endl;
    }

    if (postStepResult == false)
    {
        cout << "Error in post step execution for iteration group:" << g_runIteration << " exiting!" << endl;
        return 1;
    }

    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return gtest_rt;
}
