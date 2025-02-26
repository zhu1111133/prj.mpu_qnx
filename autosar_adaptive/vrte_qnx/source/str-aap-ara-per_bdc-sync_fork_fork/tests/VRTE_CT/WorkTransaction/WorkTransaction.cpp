/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "LoggingMock.h"

#include "utils/persistency_elmnt_helper.h"
#include "utils/work_transaction.h"

#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest-death-test.h>
#include <gtest/gtest.h>

#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>

using ara::per::PerErrc;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using utils::PerElementHelper;
using utils::WorkTransaction;

namespace utils
{
/// @brief Mock implementation to get the WorkTransaction path
utils::pmr::String
PerElementHelper::getStorageWorkTransactionPath(const utils::pmr::String perElementPath)
{
    utils::pmr::String retVal = perElementPath;
    retVal += "/work_transaction";
    return retVal;
}
};  // namespace utils

/// @brief Function to crash the program
void
crashMe(void)
{
    // Kill by sending SIGTERM to self
    std::raise(SIGTERM);
}

const std::string workingFolder { "testFolder" };  //!< Folder inside basePath that shall be used
const std::string workingFile { "testFile" };      //!< File inside basePath that shall be used

class WorkTransaction_File_SCT : public testing::Test
{
public:
    std::string basePath = "/opt/vrte/workTransactionTest";
    std::string workingFile = "testFile";

    static void
    SetUpTestSuite()
    { }

    static void
    TearDownTestSuite()
    { }

    void
    SetUp() override
    {
        // Base dir
        ASSERT_TRUE(makeDir(basePath));

        // Initial content (of the file)
        ASSERT_TRUE(createFile(basePath, workingFile, strInitialContent));
    }

    void
    TearDown() override
    {
        Filesystem::DeleteFolder(basePath);
        ASSERT_FALSE(Filesystem::PathExists(basePath));
    }

protected:
    // These are all helper functions that are required by all derived classes (avoid multiple implementation)

    // @brief Create a directory. Creates parent directories if missing
    bool
    makeDir(const std::string& path)
    {
        struct stat buffer;

        if (path.empty())
        {
            return false;
        }

        std::istringstream stream(path);
        std::string token;

        // Iterate through the path tokens separated by slash
        std::string currentDir((path.front() == '/') ? "/" : "");
        while (std::getline(stream, token, '/'))
        {
            if (token.empty())
            {
                continue;
            }

            currentDir += token;
            currentDir += '/';

            if (stat(currentDir.c_str(), &buffer) != 0)
            {  // != 0 -> parent directory does not exist, create it
                if (mkdir(currentDir.c_str(), static_cast<mode_t>(S_IRWXU)) == -1)
                {
                    return false;
                }
            }
        }

        return true;
    }

    /// @brief Delete an empty directory
    bool
    removeDir(const std::string& path)
    {
        struct stat buffer;
        std::string absPath = path + "/";
        if (stat(absPath.c_str(), &buffer) == 0)
        {  // == 0 -> file does exist
            auto rmdirRes = rmdir(absPath.c_str());
            return (rmdirRes == 0);
        }

        return false;
    }

    /// @brief Create a file
    bool
    createFile(const std::string& path, const std::string& fileName, const std::string& content)
    {
        struct stat buffer;
        std::string absPath { path + "/" + fileName };

        if (stat(absPath.c_str(), &buffer) != 0)
        {  // != 0 -> file does not exist
            std::ofstream myfile;

            myfile.open(absPath, std::ios::out | std::ios::trunc);
            if (myfile.is_open())
            {
                myfile << content;
                myfile.close();
                return true;
            }
        }

        return false;
    }

    /// @brief Modify an existing file
    bool
    changeFile(const std::string& path, const std::string& fileName, const std::string& content)
    {
        struct stat buffer;
        std::string absPath = path + "/" + fileName;

        if (stat(absPath.c_str(), &buffer) == 0)
        {  // == 0 -> file does exist
            std::ofstream myfile;

            myfile.open(absPath, std::ios::out | std::ios::trunc);
            if (myfile.is_open())
            {
                bool retVal;
                myfile << content;
                retVal = myfile.good();
                myfile.close();
                return retVal;
            }
        }

        return false;
    }

    /// @brief Delete a file
    bool
    deleteFile(const std::string& path, const std::string& fileName)
    {
        struct stat buffer;
        std::string absPath = path + "/" + fileName;

        if (stat(absPath.c_str(), &buffer) == 0)
        {  // == 0 -> file does exist
            std::remove(absPath.c_str());

            return (stat(absPath.c_str(), &buffer) != 0);
        }

        return false;
    }

    /// @brief Check if file exists and contains expected data
    bool
    checkFile(const std::string& path, const std::string& fileName, const std::string& exp_content)
    {
        std::string content;
        std::ifstream file;

        std::string absPath = path + "/" + fileName;

        file.open(absPath);
        if (file.is_open())
        {
            getline(file, content, '\0');
            file.close();
            if (content.size() == exp_content.size())
            {
                return (exp_content.compare(content) == 0);
            }
        }

        return false;
    }

    /// @brief Modify the testdata
    bool
    modify()
    {
        changeFile(basePath, workingFile, strModify);

        return true;
    }

    /// @brief Modify the testdata at other locations
    bool
    modify2()
    {
        changeFile(basePath, workingFile, strModify2);

        return true;
    }

    /// @brief Check if the working folder contains all changes expected after modify
    bool
    checkModified()
    {
        bool retVal = true;

        retVal &= checkFile(basePath, workingFile, strModify);

        return retVal;
    }

    /// @brief Check if the working folder contains all changes expected after modify2
    bool
    checkModified2()
    {
        bool retVal = true;

        retVal &= checkFile(basePath, workingFile, strModify2);

        return retVal;
    }

    /// @brief Check if the working folder contains the original data
    bool
    checkOriginal()
    {
        bool retVal = true;

        retVal &= checkFile(basePath, workingFile, strInitialContent);

        return retVal;
    }

    /// @brief clean up the basePath
    bool
    cleanup()
    {
        bool retVal = true;

        retVal &= deleteFile(basePath, workingFile);
        retVal &= removeDir(basePath + "/work_transaction");
        retVal &= removeDir(basePath);
        return retVal;
    }

private:
    const std::string strInitialContent = "This is the initial content.\nIt has two lines and nothing else.\n";
    const std::string strModify = "\n-------------\nModification ONE\n~~~~~~~~~~~~~~~~~\n";
    const std::string strModify2 = "lorem ipsum dolor sit amet etc. etc. blablabla\n";
};

class WorkTransaction_Folder_SCT : public testing::Test
{
public:
    std::string basePath = "/opt/vrte/workTransactionTest";
    std::string workingFolder = "testFolder";

    static void
    SetUpTestSuite()
    { }

    static void
    TearDownTestSuite()
    { }

    void
    SetUp() override
    {
        std::string workPath = basePath + "/" + workingFolder;
        // Base dir
        ASSERT_TRUE(makeDir(basePath));

        // Working dir
        ASSERT_TRUE(makeDir(workPath));

        // Initial content (directories)
        ASSERT_TRUE(makeDir(workPath + "/dir1"));
        ASSERT_TRUE(makeDir(workPath + "/dir2"));

        // Initial content (files)
        ASSERT_TRUE(createFile(workPath, "1", createStr('1')));

        ASSERT_TRUE(createFile(workPath, "2", createStr('2')));

        ASSERT_TRUE(createFile(workPath, "3", createStr('3')));

        ASSERT_TRUE(createFile(workPath + "/dir1", "4", createStr('4')));

        ASSERT_TRUE(createFile(workPath + "/dir1", "5", createStr('5')));

        ASSERT_TRUE(createFile(workPath + "/dir2", "6", createStr('6')));
    }

    void
    TearDown() override
    {
        Filesystem::DeleteFolder(basePath);
    }

    // Base class

protected:
    // These are all helper functions that are required by all derived classes (avoid multiple implementation)

    // @brief Create a directory. Creates parent directories if missing
    bool
    makeDir(const std::string& path)
    {
        struct stat buffer;

        if (path.empty())
        {
            return false;
        }

        std::istringstream stream(path);
        std::string token;

        // Iterate through the path tokens separated by slash
        std::string currentDir((path.front() == '/') ? "/" : "");
        while (std::getline(stream, token, '/'))
        {
            if (token.empty())
            {
                continue;
            }

            currentDir += token;
            currentDir += '/';

            if (stat(currentDir.c_str(), &buffer) != 0)
            {  // != 0 -> parent directory does not exist, create it
                if (mkdir(currentDir.c_str(), static_cast<mode_t>(S_IRWXU)) == -1)
                {
                    return false;
                }
            }
        }

        return true;
    }

    /// @brief Delete an empty directory
    bool
    removeDir(const std::string& path)
    {
        struct stat buffer;
        std::string absPath = path + "/";
        if (stat(absPath.c_str(), &buffer) == 0)
        {  // == 0 -> file does exist
            auto rmdirRes = rmdir(absPath.c_str());
            return (rmdirRes == 0);
        }

        return false;
    }

    /// @brief Create a file
    bool
    createFile(const std::string& path, const std::string& fileName, const std::string& content)
    {
        struct stat buffer;
        std::string absPath { path + "/" + fileName };

        if (stat(absPath.c_str(), &buffer) != 0)
        {  // != 0 -> file does not exist
            std::ofstream myfile;

            myfile.open(absPath, std::ios::out | std::ios::trunc);
            if (myfile.is_open())
            {
                myfile << content;
                myfile.close();
                return true;
            }
        }

        return false;
    }

    /// @brief Modify an existing file
    bool
    changeFile(const std::string& path, const std::string& fileName, const std::string& content)
    {
        struct stat buffer;
        std::string absPath = path + "/" + fileName;

        if (stat(absPath.c_str(), &buffer) == 0)
        {  // == 0 -> file does exist
            std::ofstream myfile;

            myfile.open(absPath, std::ios::out | std::ios::trunc);
            if (myfile.is_open())
            {
                bool retVal;
                myfile << content;
                retVal = myfile.good();
                myfile.close();
                return retVal;
            }
        }

        return false;
    }

    /// @brief Delete a file
    bool
    deleteFile(const std::string& path, const std::string& fileName)
    {
        struct stat buffer;
        std::string absPath = path + "/" + fileName;

        if (stat(absPath.c_str(), &buffer) == 0)
        {  // == 0 -> file does exist
            std::remove(absPath.c_str());

            return (stat(absPath.c_str(), &buffer) != 0);
        }

        return false;
    }

    /// @brief Check if file exists and contains expected data
    bool
    checkFile(const std::string& path, const std::string& fileName, const std::string& exp_content)
    {
        std::string content;
        std::ifstream file;

        std::string absPath = path + "/" + fileName;

        file.open(absPath);
        if (file.is_open())
        {
            getline(file, content, '\0');
            file.close();
            if (content.size() == exp_content.size())
            {
                return (exp_content.compare(content) == 0);
            }
        }

        return false;
    }

    /// @brief Modify the testdata
    bool
    modify()
    {
        std::string workPath = basePath + "/" + workingFolder;

        // Change
        changeFile(workPath, "2", createStr('3'));
        changeFile(workPath + "/dir1", "5", createStr('6'));

        // Create
        createFile(workPath + "/dir2", "7", createStr('7'));
        createFile(workPath, "8", createStr('8'));

        // Delete
        deleteFile(workPath, "1");

        return true;
    }

    /// @brief Modify the testdata at other locations
    bool
    modify2()
    {
        std::string workPath = basePath + "/" + workingFolder;

        changeFile(workPath, "3", createStr('4'));
        createFile(workPath + "/dir2", "A", createStr('A'));
        createFile(workPath, "9", createStr('9'));

        return true;
    }

    /// @brief Check if the working folder contains all changes expected after modify
    bool
    checkModified()
    {
        std::string workPath = basePath + "/" + workingFolder;
        bool retVal = true;

        // dir1 and dir2 are checked implicitly with the file-checks
        retVal &= !checkFile(workPath, "1", createStr('1'));  // Check fails if file does not exist -> OK
        retVal &= checkFile(workPath, "2", createStr('3'));   // Modification!
        retVal &= checkFile(workPath, "3", createStr('3'));
        retVal &= checkFile(workPath, "8", createStr('8'));
        retVal &= checkFile(workPath + "/dir1", "4", createStr('4'));
        retVal &= checkFile(workPath + "/dir1", "5", createStr('6'));  // Modification!
        retVal &= checkFile(workPath + "/dir2", "6", createStr('6'));
        retVal &= checkFile(workPath + "/dir2", "7", createStr('7'));

        return retVal;
    }

    /// @brief Check if the working folder contains all changes expected after modify2
    bool
    checkModified2()
    {
        std::string workPath = basePath + "/" + workingFolder;
        bool retVal = true;

        // dir1 and dir2 are checked implicitly with the file-checks
        retVal &= !checkFile(workPath, "1", createStr('1'));  // Check fails if file does not exist -> OK
        retVal &= checkFile(workPath, "2", createStr('3'));   // Modification!
        retVal &= checkFile(workPath, "3", createStr('4'));   // Modification!
        retVal &= checkFile(workPath, "8", createStr('8'));
        retVal &= checkFile(workPath, "9", createStr('9'));
        retVal &= checkFile(workPath + "/dir1", "4", createStr('4'));
        retVal &= checkFile(workPath + "/dir1", "5", createStr('6'));  // Modification!
        retVal &= checkFile(workPath + "/dir2", "6", createStr('6'));
        retVal &= checkFile(workPath + "/dir2", "7", createStr('7'));
        retVal &= checkFile(workPath + "/dir2", "A", createStr('A'));

        return retVal;
    }

    /// @brief Check if the working folder contains the original data
    bool
    checkOriginal()
    {
        std::string workPath = basePath + "/" + workingFolder;
        bool retVal = true;

        // dir1 and dir2 are checked implicitly with the file-checks
        retVal &= checkFile(workPath, "1", createStr('1'));
        retVal &= checkFile(workPath, "2", createStr('2'));
        retVal &= checkFile(workPath, "3", createStr('3'));
        retVal &= checkFile(workPath + "/dir1", "4", createStr('4'));
        retVal &= checkFile(workPath + "/dir1", "5", createStr('5'));
        retVal &= checkFile(workPath + "/dir2", "6", createStr('6'));

        return retVal;
    }

    /// @brief clean up the workPath
    bool
    cleanup()
    {
        std::string workPath = basePath + "/" + workingFolder;
        bool retVal = true;

        retVal &= deleteFile(workPath + "/dir2", "A") | true;  // might not exist (modify2)
        retVal &= deleteFile(workPath + "/dir2", "7") | true;  // might not exist (modify)
        retVal &= deleteFile(workPath + "/dir2", "6");
        retVal &= deleteFile(workPath + "/dir1", "5");
        retVal &= deleteFile(workPath + "/dir1", "4");

        retVal &= deleteFile(workPath, "9") | true;  // might not exist (modify2)
        retVal &= deleteFile(workPath, "8") | true;  // might not exist (unmodified)
        retVal &= deleteFile(workPath, "3");
        retVal &= deleteFile(workPath, "2");
        retVal &= deleteFile(workPath, "1") | true;  // might be deleted (modify)
        retVal &= removeDir(workPath + "/dir2");
        retVal &= removeDir(workPath + "/dir1");
        retVal &= removeDir(workPath);
        retVal &= removeDir(basePath + "/work_transaction");
        retVal &= removeDir(basePath);

        return retVal;
    }

private:
    // std::string basePath;
    // std::string workingDir;

    std::string
    createStr(unsigned char c)
    {
        return std::string(1023, c) + "\n";
    }
};

TEST_F(WorkTransaction_File_SCT, S1_Commit)
{  // Separate scope to control when the transaction goes out of scope
    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Commit());

    EXPECT_TRUE(checkModified());
}

TEST_F(WorkTransaction_File_SCT, S2_Abort)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Rollback());

    EXPECT_TRUE(checkOriginal());
}

TEST_F(WorkTransaction_File_SCT, S3_FlushCommit)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Flush());

    EXPECT_TRUE(checkModified());

    EXPECT_TRUE(modify2());

    EXPECT_TRUE(transaction.Commit());

    EXPECT_TRUE(checkModified2());
}

TEST_F(WorkTransaction_File_SCT, S4_FlushAbort)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Flush());

    EXPECT_TRUE(checkModified());

    EXPECT_TRUE(modify2());

    EXPECT_TRUE(transaction.Rollback());

    EXPECT_TRUE(checkModified());
}

TEST_F(WorkTransaction_File_SCT, S5_CrashStart)
{  // Separate scope to control when the transaction goes out of scope

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

        EXPECT_TRUE(transaction.Start());

        EXPECT_TRUE(modify());

        EXPECT_DEATH(crashMe(), ".*");
    };

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

        ASSERT_TRUE(transaction.Start());

        EXPECT_TRUE(checkOriginal());
    };
}

TEST_F(WorkTransaction_File_SCT, S6_FlushCrashStart)
{  // Separate scope to control when the transaction goes out of scope

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

        EXPECT_TRUE(transaction.Start());

        EXPECT_TRUE(modify());

        EXPECT_TRUE(transaction.Flush());

        EXPECT_DEATH(crashMe(), ".*");
    };

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

        ASSERT_TRUE(transaction.Start());

        EXPECT_TRUE(checkModified());
    };
}

TEST_F(WorkTransaction_File_SCT, S7_CrashRecoverFailed)
{  // Separate scope to control when the transaction goes out of scope

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

        EXPECT_TRUE(transaction.RecoverFailed());

        EXPECT_TRUE(checkOriginal());

        EXPECT_TRUE(transaction.Start());

        EXPECT_TRUE(modify());

        EXPECT_DEATH(crashMe(), ".*");
    };

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFile });

        ASSERT_TRUE(transaction.RecoverFailed());

        EXPECT_TRUE(checkOriginal());
    };
}

TEST_F(WorkTransaction_Folder_SCT, S1_Commit)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Commit());

    EXPECT_TRUE(checkModified());
}

TEST_F(WorkTransaction_Folder_SCT, S2_Abort)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Rollback());

    EXPECT_TRUE(checkOriginal());
}

TEST_F(WorkTransaction_Folder_SCT, S3_FlushCommit)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Flush());

    EXPECT_TRUE(checkModified());

    EXPECT_TRUE(modify2());

    EXPECT_TRUE(transaction.Commit());

    EXPECT_TRUE(checkModified2());
}

TEST_F(WorkTransaction_Folder_SCT, S4_FlushAbort)
{  // Separate scope to control when the transaction goes out of scope

    WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

    EXPECT_TRUE(transaction.Start());

    EXPECT_TRUE(modify());

    EXPECT_TRUE(transaction.Flush());

    EXPECT_TRUE(checkModified());

    EXPECT_TRUE(modify2());

    EXPECT_TRUE(transaction.Rollback());

    EXPECT_TRUE(checkModified());
}

TEST_F(WorkTransaction_Folder_SCT, S5_CrashStart)
{  // Separate scope to control when the transaction goes out of scope

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

        EXPECT_TRUE(transaction.Start());

        EXPECT_TRUE(modify());

        EXPECT_DEATH(crashMe(), ".*");
    };

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

        ASSERT_TRUE(transaction.Start());

        EXPECT_TRUE(checkOriginal());
    };
}

TEST_F(WorkTransaction_Folder_SCT, S6_FlushCrashStart)
{  // Separate scope to control when the transaction goes out of scope

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

        EXPECT_TRUE(transaction.Start());

        EXPECT_TRUE(modify());

        EXPECT_TRUE(transaction.Flush());

        EXPECT_DEATH(crashMe(), ".*");
    };

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

        ASSERT_TRUE(transaction.Start());

        EXPECT_TRUE(checkModified());
    };
}

TEST_F(WorkTransaction_Folder_SCT, S7_CrashRecoverFailed)
{  // Separate scope to control when the transaction goes out of scope

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

        EXPECT_TRUE(transaction.RecoverFailed());

        EXPECT_TRUE(checkOriginal());

        EXPECT_TRUE(transaction.Start());

        EXPECT_TRUE(modify());

        EXPECT_DEATH(crashMe(), ".*");
    };

    {

        WorkTransaction transaction(utils::pmr::String { basePath }, utils::pmr::String { workingFolder });

        ASSERT_TRUE(transaction.RecoverFailed());

        EXPECT_TRUE(checkOriginal());
    };
}

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}