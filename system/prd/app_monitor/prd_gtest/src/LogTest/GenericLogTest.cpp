#include "TestMacros.hpp"
#include "gtest/gtest.h"
#include <iostream>
#define protected public
#define private public
#include "mocks/Mock_ILogChannel.hpp"
#include "fileUtility.hpp"
#include "threadhelper.hpp"
#include "filechannel.hpp"
#include "filechannelbase.hpp"
#include "logger.hpp"
#undef private
#undef protected
using namespace generic::log;
using namespace generic::utl;

namespace prd
{
namespace testing
{
    
TEST(T_LOG, LogChannelSetLogLevel)
{
    String _name = "FileChannel";
    Mock_ILogChannel logChannel(_name);
    logChannel.setLogLevel(LogLevel::LTrace);
}

TEST(T_LOG, LoggersetLevel)
{
    String _name = "FileChannel";
    Mock_ILogChannel logChannel(_name);
    Logger genericLog;
    genericLog.setLevel(LogLevel::LTrace);
    genericLog.del(_name);
    
}

TEST(T_LOG, LogChannelFormat)
{
    String _name = "LogChannel";
    Mock_ILogChannel logChannel(_name);
    std::fstream fstream_;
    LogContext::Ptr ctx = std::make_shared<LogContext>(LogLevel::LTrace, "test","test",1,"test");
    logChannel.format(fstream_, ctx, true, true);
}

TEST(T_LOG, FileUtilityFileGetSize)
{
    String _path = "FileUtilityFile_path"; 
    fileGetSize(_path);
    String _path2 = TEST_CONFIGURATION_FILES_DIR "/prd.xml"; 
    fileGetSize(_path2);  
}

TEST(T_LOG, FileUtilityFileExists)
{
    String _name = "FileUtilityFile";
    fileExists(_name);
    fileExists("");
}

TEST(T_LOG, FileUtilityDirGetSize)
{
    String _dir = "FileUtilityFile_dir";
    dirGetSize(_dir);
    String _dir2 = TEST_CONFIGURATION_FILES_DIR;
    dirGetSize(_dir2);
}

TEST(T_LOG, FileUtilityFileGetBuffer)
{
    String _name = "FileUtilityFile";
    int len;
    fileGetBuffer(_name, (char*)&len, 2);
    String _name2 = TEST_CONFIGURATION_FILES_DIR "/prd.xml";
    fileGetBuffer(_name2, (char*)&len, 2);
}

TEST(T_LOG, FileUtilityCopyFile)
{
    char* _from_name = (char*)"FileUtility";
    char* _to_name = (char*)"ToFileUtility";
    copyFile(_from_name, _to_name);
}

TEST(T_LOG, FileUtilityCreatePath)
{
    char* _path = (char*)"/path/test/";
    char* _path2 = (char*)"";
    createPath(_path);
    createPath(_path2);
}
TEST(T_LOG, FileUtilityFileGetDir)
{
    String _name = "FileUtilityFile/test";
    String _name2 = "FileUtilityFile";
    String _name3 = "/FileUtilityFile";
    String _name_empty = "";
    fileGetDir(_name);
    fileGetDir(_name2);
    fileGetDir(_name3);
    fileGetDir(_name_empty);
    fileGetName(_name);
    fileGetName(_name2);
    fileGetName(_name3);
    fileGetName(_name_empty);
}

TEST(T_LOG, FileUtilityGetDiskSpace)
{
    String _path = "FileUtility_path"; 
    getDiskSpace(_path);
}

TEST(T_LOG, FileUtilityDeleteFile)
{
    String _name = "FileUtility";
    deleteFile(_name);
    deleteAllFiles(_name);
}

TEST(T_LOG, FileUtilityRenameFile)
{
    String _name = "FileUtility";
    String _name2 = TEST_CONFIGURATION_FILES_DIR;
    copyAllFiles(_name, _name2);
    copyAllFiles(_name2, _name);
}


TEST(T_LOG, FileUtilityGet)
{
    String _path = "FileUtility_path"; 
    File file(_path,FileType::kFile);
    file.getNestCount();
    file.getPath();
    file.isDirectory();
    file.isFile();
    File file2(file);
    File file3(std::move(file));
}

TEST(T_LOG, ThreadHelperTest)
{
    String _name = "ThreadHelper";
    String _name_null = "";
    ThreadHelper::setThreadName(_name);
    ThreadHelper::getThreadName();
    ThreadHelper::setThreadName(_name_null);
    ThreadHelper::getThreadName();
    ThreadHelper::getCurrentThreadId();
    ThreadHelper::getCurrentThreadId();
}

TEST(T_LOG, LogContextTest)
{
    LogContext logContext1(LogLevel::LTrace, "test","test",1,"12345678901234");
    LogContext logContext2(LogLevel::LTrace, "test","test",1,"1234567890123");
}

}
}