/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "LoggingMock.h"

#include "utils/persistency_elmnt_helper.h"
#include "utils/work_transaction.h"

#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <csignal>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

using utils::PerElementHelper;
using utils::WorkTransaction;

namespace utils
{
//! \brief Mock implementation to get the WorkTransaction path
ara::core::String
PerElementHelper::getStorageWorkTransactionPath(const ara::core::String perElementPath)
{
    ara::core::String retVal = perElementPath;
    retVal += "/work_transaction";
    return retVal;
}
};  // namespace utils

//! \brief WorkTransaction Test class, that is doing the actual filesystem operations
class CWTTest
{
public:
    CWTTest() = default;
    virtual ~CWTTest() = default;

    //! \brief Create the folders and files used for testing
    virtual bool
    initialize() = 0;

    //! \brief Modify the testdata
    virtual bool
    modify() = 0;

    //! \brief Modify the testdata at other locations
    virtual bool
    modify2() = 0;

    //! \brief Check if the working folder contains all changes expected after modify
    virtual bool
    checkModified() = 0;

    //! \brief Check if the working folder contains all changes expected after modify2
    virtual bool
    checkModified2() = 0;

    //! \brief Check if the working folder contains the original data
    virtual bool
    checkOriginal() = 0;

    //! \brief clean up the workPath
    virtual bool
    cleanup() = 0;

protected:
    // These are all helper functions that are required by all derived classes (avoid multiple implementation)

    //! \brief Create a directory. Creates parent directories if missing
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
                if (mkdir(currentDir.c_str(), S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH) == -1)
                {
                    return false;
                }
            }
        }

        return true;
    }

    //! \brief Delete an empty directory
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

    //! \brief Create a file
    bool
    createFile(const std::string& path, const std::string& fileName, const std::string& content)
    {
        struct stat buffer;
        std::string absPath = path + "/" + fileName;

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

    //! \brief Modify an existing file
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

    //! \brief Delete a file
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

    //! \brief Check if file exists and contains expected data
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
};

//! \brief Worker class, that is doing the actual filesystem operations (folders)
class CWTTest_Folder : public CWTTest
{
public:
    CWTTest_Folder() = delete;

    CWTTest_Folder(const std::string& path, const std::string& workDir) : basePath(path), workingDir(workDir)
    { }

    virtual ~CWTTest_Folder() = default;

    //! \brief Create the folders and files used for testing
    bool
    initialize() override
    {
        std::string workPath = basePath + "/" + workingDir;
        // Base dir
        if (!makeDir(basePath)) return false;

        // Working dir
        if (!makeDir(workPath)) return false;

        // Initial content (directories)
        if (!makeDir(workPath + "/dir1")) return false;
        if (!makeDir(workPath + "/dir2")) return false;

        // Initial content (files)
        if (!createFile(workPath, "1", createStr('1'))) return false;

        if (!createFile(workPath, "2", createStr('2'))) return false;

        if (!createFile(workPath, "3", createStr('3'))) return false;

        if (!createFile(workPath + "/dir1", "4", createStr('4'))) return false;

        if (!createFile(workPath + "/dir1", "5", createStr('5'))) return false;

        if (!createFile(workPath + "/dir2", "6", createStr('6'))) return false;

        return true;
    }

    //! \brief Modify the testdata
    bool
    modify() override
    {
        std::string workPath = basePath + "/" + workingDir;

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

    //! \brief Modify the testdata at other locations
    bool
    modify2() override
    {
        std::string workPath = basePath + "/" + workingDir;

        changeFile(workPath, "3", createStr('4'));
        createFile(workPath + "/dir2", "A", createStr('A'));
        createFile(workPath, "9", createStr('9'));

        return true;
    }

    //! \brief Check if the working folder contains all changes expected after modify
    bool
    checkModified() override
    {
        std::string workPath = basePath + "/" + workingDir;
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

    //! \brief Check if the working folder contains all changes expected after modify2
    bool
    checkModified2() override
    {
        std::string workPath = basePath + "/" + workingDir;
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

    //! \brief Check if the working folder contains the original data
    bool
    checkOriginal() override
    {
        std::string workPath = basePath + "/" + workingDir;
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

    //! \brief clean up the workPath
    bool
    cleanup() override
    {
        std::string workPath = basePath + "/" + workingDir;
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
    std::string basePath;
    std::string workingDir;

    std::string
    createStr(unsigned char c)
    {
        return std::string(1023, c) + "\n";
    }
};

//! \brief Worker class, that is doing the actual filesystem operations (files)
class CWTTest_File : public CWTTest
{
public:
    CWTTest_File() = delete;

    CWTTest_File(const std::string& path, const std::string& workFile) : basePath(path), workingFile(workFile)
    { }

    virtual ~CWTTest_File() = default;

    //! \brief Create the folders and files used for testing
    bool
    initialize() override
    {
        // Base dir
        if (!makeDir(basePath)) return false;

        // Initial content (of the file)
        if (!createFile(basePath, workingFile, strInitialContent)) return false;

        return true;
    }

    //! \brief Modify the testdata
    bool
    modify() override
    {
        changeFile(basePath, workingFile, strModify);

        return true;
    }

    //! \brief Modify the testdata at other locations
    bool
    modify2() override
    {
        changeFile(basePath, workingFile, strModify2);

        return true;
    }

    //! \brief Check if the working folder contains all changes expected after modify
    bool
    checkModified() override
    {
        bool retVal = true;

        retVal &= checkFile(basePath, workingFile, strModify);

        return retVal;
    }

    //! \brief Check if the working folder contains all changes expected after modify2
    bool
    checkModified2()
    {
        bool retVal = true;

        retVal &= checkFile(basePath, workingFile, strModify2);

        return retVal;
    }

    //! \brief Check if the working folder contains the original data
    bool
    checkOriginal() override
    {
        bool retVal = true;

        retVal &= checkFile(basePath, workingFile, strInitialContent);

        return retVal;
    }

    //! \brief clean up the basePath
    bool
    cleanup() override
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

    std::string basePath;
    std::string workingFile;
};

class COutput
{
public:
    void
    testText(const std::string& text)
    {
        testString = text;
        testRes = true;
        std::cout << std::string(16, '=') << std::endl;
        std::cout << "Running " << testString << std::endl;
    }

    int
    testResult()
    {
        std::cout << std::string(16, '=') << std::endl;
        std::cout << testString << " " << (testRes ? "[SUCCESS]" : " [FAILED]") << std::endl;

        return testRes ? EXIT_SUCCESS : EXIT_FAILURE;
    }

    void
    stepText(const std::string& text)
    {
        std::cout << "Step: " << text;
        std::cout.flush();
    }

    void
    stepResult(bool ret)
    {
        testRes &= ret;
        std::cout << " [" << (ret ? "OK" : "FAIL") << "]" << std::endl;
    }

private:
    std::string testString;
    bool testRes;
};

//! \brief Function to crash the program
void
crashMe(void)
{
    // Kill with nullptr-access
    //    char* a = nullptr;
    //    *a = 42;

    // Kill by sending SIGTERM to self
    std::raise(SIGTERM);
}

//! \brief main function. Check which test shall be run
//! \param[in] argc argument count
//! \param[in] argv argument array
int
main(int argc, char** argv)
{
    std::string basePath = "/workTransactionTest";   //!< Path in which the test will run
    const std::string workingFolder = "testFolder";  //!< Folder inside basePath that shall be used
    const std::string workingFile = "testFile";      //!< File inside basePath that shall be used
    std::string scenario = "Folder";

    int retVal = 0;

    if (argc == 4)
    {
        basePath = argv[3];
    }

    basePath += "/working/";

    if ((argc == 3) || (argc == 4))
    {
        // Append /working to basePath to separate working and transaction safety directories
        std::string parentDir = basePath;
        std::string fileName {};
        CWTTest* testRunner;

        // Specify used test scenario
        if (std::string("file").compare(argv[1]) == 0)
        {
            testRunner = new CWTTest_File { basePath, workingFile };
            fileName = workingFile;
            scenario = "File";
        }
        else
        {
            testRunner = new CWTTest_Folder { basePath, workingFolder };
            fileName = workingFolder;
            scenario = "Folder";
        }

        COutput output;
        // Location in which the test takes place (file or folder)

        if (strcmp(argv[2], "usecase1") == 0)
        {
            output.testText(scenario + "::Usecase1");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Transaction: Commit");
                output.stepResult(transaction.Commit());

                output.stepText("Check data");
                output.stepResult(testRunner->checkModified());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else if (strcmp(argv[2], "usecase2") == 0)
        {
            output.testText(scenario + "::Usecase2");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Transaction: Rollback");
                output.stepResult(transaction.Rollback());

                output.stepText("Check data is unmodified");
                output.stepResult(testRunner->checkOriginal());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else if (strcmp(argv[2], "usecase3") == 0)
        {
            output.testText(scenario + "::Usecase3");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Transaction: Flush");
                output.stepResult(transaction.Flush());

                output.stepText("Check that data was persisted correctly");
                output.stepResult(testRunner->checkModified());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify2());

                output.stepText("Transaction: Commit");
                output.stepResult(transaction.Commit());

                output.stepText("Check data is modified");
                output.stepResult(testRunner->checkModified2());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else if (strcmp(argv[2], "usecase4") == 0)
        {
            output.testText(scenario + "::Usecase4");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Transaction: Flush");
                output.stepResult(transaction.Flush());

                output.stepText("Check that data was persisted correctly");
                output.stepResult(testRunner->checkModified());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify2());

                output.stepText("Transaction: Rollback");
                output.stepResult(transaction.Rollback());

                output.stepText("Check data is same as after first modification");
                output.stepResult(testRunner->checkModified());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else if (strcmp(argv[2], "usecase5a") == 0)
        {
            output.testText(scenario + "::Usecase5a");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Crashing the application - please run again with 'test5b' ... ");
                crashMe();
            }
        }
        else if (strcmp(argv[2], "usecase5b") == 0)
        {
            output.testText(scenario + "::Usecase5b");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Check data unmodified");
                output.stepResult(testRunner->checkOriginal());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else if (strcmp(argv[2], "usecase6a") == 0)
        {
            output.testText(scenario + "::Usecase6a");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Transaction: Flush");
                output.stepResult(transaction.Flush());

                output.stepText("Crashing the application - please run again with 'test6b' ... ");
                crashMe();
            }
        }
        else if (strcmp(argv[2], "usecase6b") == 0)
        {
            output.testText(scenario + "::Usecase6b");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Check data is modified");
                output.stepResult(testRunner->checkModified());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else if (strcmp(argv[2], "usecase7a") == 0)
        {
            output.testText(scenario + "::Usecase7a");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Initialize");
                output.stepResult(testRunner->initialize());

                output.stepText("Transaction: RecoverFailed");
                output.stepResult(transaction.RecoverFailed());

                output.stepText("Check data unmodified");
                output.stepResult(testRunner->checkOriginal());

                output.stepText("Transaction: Start");
                output.stepResult(transaction.Start());

                output.stepText("Modify data");
                output.stepResult(testRunner->modify());

                output.stepText("Crashing the application - please run again with 'test7b' ... ");
                crashMe();
            }
        }
        else if (strcmp(argv[2], "usecase7b") == 0)
        {
            output.testText(scenario + "::Usecase7b");

            {  // Separate scope to control when the transaction goes out of scope
                WorkTransaction transaction(parentDir, fileName);

                output.stepText("Transaction: RecoverFailed");
                output.stepResult(transaction.RecoverFailed());

                output.stepText("Check data unmodified");
                output.stepResult(testRunner->checkOriginal());
            }

            output.stepText("Cleanup");
            output.stepResult(testRunner->cleanup());

            retVal = output.testResult();
        }
        else
        {
            std::cout << "parameter '" << argv[2] << "' is not a valid usecase" << std::endl;
            retVal = EXIT_FAILURE;
        }

        delete testRunner;
    }
    else
    {
        std::cout << "usage: " << argv[0] << " file|folder usecase{1234}|usecase{567}{ab} [<path_to_use>]" << std::endl
                  << "The first parameter specifies the testscenario: file or folder based WorkTransaction" << std::endl
                  << "The second parameter specifies which usecase to execute" << std::endl
                  << "The third, optional, parameter allows to specify the path in which the test is storing its data"
                  << std::endl;

        retVal = EXIT_FAILURE;
    }
    exit(retVal);
}
