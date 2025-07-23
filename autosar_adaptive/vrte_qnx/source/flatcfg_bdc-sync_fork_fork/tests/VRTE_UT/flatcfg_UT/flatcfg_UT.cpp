/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include "tests/common/fs_helper.h"

/*
 * In some UT scenarios, we need to test the compatibility check. This requires two pieces of data, one from the binary
 * and one from the header file.
 * We automatically generate the binary data in files in data/output (which get placed
 * on the target); this is done for convenience, so we're not writing long strings of hex bytes in the code, and so they
 * can be easily modified in the future.
 * When generating the binary file, the header file is also generated, so we include this generated header file here, so
 * that when the binary file is updated, the header file also receives the same update.
 */
#include "tests/generated/test_flatcfg_generated.h"

#include "tests/mocks/mock_ifstream.h"
#include "tests/mocks/mock_posix.h"
#include "tests/mocks/stub_abort.h"
#include "tests/mocks/mock_memory.h"

static bool mallocWorks = true;

void* mockedMalloc(size_t size) { return (mallocWorks) ? malloc(size) : nullptr; }

namespace memory
{
template <typename T>
std::shared_ptr<char> mockMakeSharedNothrow(char* ptr, void (*d)(void*)) noexcept
{
    return mockMakeShared->makeSharedNothrow(ptr, d);
}
} // namespace memory

#define private public
#define protected public
#define malloc mockedMalloc
#define makeSharedNothrow mockMakeSharedNothrow
#include "flatcfg/flatcfg.cpp"
#undef malloc
#undef makeSharedNothrow
#undef private
#undef protected
#include "tests/mocks/unmock_posix.h"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArrayArgument;

using namespace std;
using namespace ara::core;
using namespace flatcfg;

///
/// @brief UT test class
///

static constexpr const char* globPaths2[2] = { "1", "2" };

class flatcfg_UT : public testing::Test
{
public:
    // environment variable declaration
    static std::string envPath;

    static void SetUpTestCase()
    {
        envPath = FileSystemHelper::GetTestDataDirectoryPath();
        ASSERT_FALSE(envPath.empty());

        mockIFStreamPtr = new std::MockIFStream();
        mockPosixPtr = new MockPosix();
        mockMakeShared = new MockMakeShared();
    }
    static void TearDownTestCase()
    {
        delete mockIFStreamPtr;
        delete mockPosixPtr;
        delete mockMakeShared;
    }
    void SetUp() override { mallocWorks = true; }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockIFStreamPtr);
        Mock::VerifyAndClearExpectations(mockPosixPtr);
        Mock::VerifyAndClearExpectations(mockMakeShared);
    }
    static int GlobCall0(const char*, int, int (*)(const char*, int), glob_t* pglob)
    {
        memset(pglob, 0, sizeof(glob_t));
        pglob->gl_pathc = 0;
        pglob->gl_pathv = nullptr;
        return 0;
    }

    static int GlobCall2(const char*, int, int (*)(const char*, int), glob_t* pglob)
    {
        memset(pglob, 0, sizeof(glob_t));
        pglob->gl_pathc = sizeof(globPaths2) / sizeof(char*);
        pglob->gl_pathv = (char**)(globPaths2);
        return 0;
    }

    static int GlobCallNoMatch(const char*, int, int (*)(const char*, int), glob_t*) { return GLOB_NOMATCH; }

    static int StatCallIFREG(const char*, struct stat* s)
    {
        // ensure that file appears as regular file
        // #define S_ISREG( m ) (((m) & S_IFMT) == S_IFREG)
        s->st_mode = S_IFREG;
        return 0;
    }

    static int StatCallFails(const char*, struct stat*) { return -1; }
};

// environment variable definition
std::string flatcfg_UT::envPath;

////////////////////////////////////////////////
///
/// @brief load with empty map -> failure
///
TEST_F(flatcfg_UT, LoadEmptyMapFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidSWCLName);
}

///
/// @brief load wrong element set -> failure
///
TEST_F(flatcfg_UT, LoadMapWrongElement)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["wrong"] = ara::core::String("asd");
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidSWCLName);
}

///
/// @brief load with empty string -> failure
///
TEST_F(flatcfg_UT, LoadMapEmptyString)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    auto result = myCfg.load("");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidSWCLName);
}

///
/// @brief load open fails -> failure
///
TEST_F(flatcfg_UT, LoadOpenFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(false));
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kFileNotFound);
}

///
/// @brief load tellg fails -> failure
///
TEST_F(flatcfg_UT, LoadTellgFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(0U));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kFileAccessError);
}

///
/// @brief load tellg returns zero -> failure
///
TEST_F(flatcfg_UT, LoadTellgZeroFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(0U));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).WillOnce(Return(false));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kFileEmpty);
}

///
/// @brief load tellg seek fails -> failure
///
TEST_F(flatcfg_UT, LoadSeekFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(100U));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kFileAccessError);
}

///
/// @brief load allocation fails -> failure
///
TEST_F(flatcfg_UT, LoadAllocationFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(100U));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    mallocWorks = false;
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kMemoryAllocationFailed);
}

///
/// @brief load makeSharedNothrow fails -> failure
///
TEST_F(flatcfg_UT, LoadMakeSharedNothrowFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(100U));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(false));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _)).WillOnce(Return(std::shared_ptr<char>(nullptr)));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kMemoryAllocationFailed);
}

///
/// @brief load read fails -> failure
///
TEST_F(flatcfg_UT, LoadReadFailure)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap["asd"] = ara::core::String("asd");
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(100U));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).WillOnce(Return(false)).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _))
        .WillOnce(Return(std::shared_ptr<char>(reinterpret_cast<char*>(malloc(100U)))));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load("asd");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kFileAccessError);
}

///
/// @brief load parsing binary fails -> failure
///
TEST_F(flatcfg_UT, LoadParseBinaryFailure)
{
    const char fileSwcl[] = "MALICIOUS";
    const std::string fileData("\0\0\0a", 4);
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap[fileSwcl] = ara::core::String(fileSwcl);
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _))
        .WillOnce(Return(std::shared_ptr<char>(reinterpret_cast<char*>(malloc(fileData.size())))));
    EXPECT_CALL(*mockIFStreamPtr, Read(_, fileData.size()))
        .WillOnce(SetArrayArgument<0>(fileData.data(), fileData.data() + fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load(fileSwcl);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidBinaryFormat);
}

///
/// @brief load matching name fails -> failure
///
TEST_F(flatcfg_UT, LoadMatchNameFailure)
{
    const char fileSwcl[] = "BAD_NAME";
    const std::string fileData
        = FileSystemHelper::ReadFromFile(flatcfg_UT::envPath + "/test__" + fileSwcl + "_flatcfg.bin");
    ASSERT_FALSE(fileData.empty());
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap[fileSwcl] = ara::core::String(fileSwcl);
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _))
        .WillOnce(Return(std::shared_ptr<char>(reinterpret_cast<char*>(malloc(fileData.size())))));
    EXPECT_CALL(*mockIFStreamPtr, Read(_, fileData.size()))
        .WillOnce(SetArrayArgument<0>(fileData.data(), fileData.data() + fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load(fileSwcl);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kBadName);
}

///
/// @brief load matching version major fails -> failure
///
TEST_F(flatcfg_UT, LoadMatchVersionMajorFailure)
{
    const char fileSwcl[] = "BAD_VMAJ";
    const std::string fileData
        = FileSystemHelper::ReadFromFile(flatcfg_UT::envPath + "/test__" + fileSwcl + "_flatcfg.bin");
    ASSERT_FALSE(fileData.empty());
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap[fileSwcl] = ara::core::String(fileSwcl);
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _))
        .WillOnce(Return(std::shared_ptr<char>(reinterpret_cast<char*>(malloc(fileData.size())))));
    EXPECT_CALL(*mockIFStreamPtr, Read(_, fileData.size()))
        .WillOnce(SetArrayArgument<0>(fileData.data(), fileData.data() + fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load(fileSwcl);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kBadVersionMajor);
}

///
/// @brief load matching version minor fails -> failure
///
TEST_F(flatcfg_UT, LoadMatchVersionMinorFailure)
{
    const char fileSwcl[] = "BAD_VMIN";
    const std::string fileData
        = FileSystemHelper::ReadFromFile(flatcfg_UT::envPath + "/test__" + fileSwcl + "_flatcfg.bin");
    ASSERT_FALSE(fileData.empty());
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap[fileSwcl] = ara::core::String(fileSwcl);
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _))
        .WillOnce(Return(std::shared_ptr<char>(reinterpret_cast<char*>(malloc(fileData.size())))));
    EXPECT_CALL(*mockIFStreamPtr, Read(_, fileData.size()))
        .WillOnce(SetArrayArgument<0>(fileData.data(), fileData.data() + fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load(fileSwcl);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kBadVersionMinor);
}

///
/// @brief load success
///
TEST_F(flatcfg_UT, LoadSuccess)
{
    const char fileSwcl[] = "GOOD";
    const std::string fileData
        = FileSystemHelper::ReadFromFile(flatcfg_UT::envPath + "/test__" + fileSwcl + "_flatcfg.bin");
    ASSERT_FALSE(fileData.empty());
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    myCfg.m_SwClusterPathMap[fileSwcl] = ara::core::String(fileSwcl);
    EXPECT_CALL(*mockIFStreamPtr, Is_open()).WillOnce(Return(true));
    EXPECT_CALL(*mockIFStreamPtr, Tellg()).WillOnce(Return(fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Bad()).Times(3).WillRepeatedly(Return(false));
    EXPECT_CALL(*mockMakeShared, makeSharedNothrow(_, _))
        .WillOnce(Return(std::shared_ptr<char>(reinterpret_cast<char*>(malloc(fileData.size())))));
    EXPECT_CALL(*mockIFStreamPtr, Read(_, fileData.size()))
        .WillOnce(SetArrayArgument<0>(fileData.data(), fileData.data() + fileData.size()));
    EXPECT_CALL(*mockIFStreamPtr, Close()).Times(1);
    auto result = myCfg.load(fileSwcl);
    EXPECT_TRUE(result);
}

////////////////////////////////////////////////

///
/// @brief getSwClusterList without environment
///
TEST_F(flatcfg_UT, getSwClusterListGetEnvFails)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(nullptr));
    auto result = myCfg.getSwClusterList();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidConfigPath);
}

///
/// @brief getSwClusterList with failing glob
///
TEST_F(flatcfg_UT, getSwClusterListGlobFails)
{
    char filename[] = "filename";
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(filename));
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Return(-1));
    auto result = myCfg.getSwClusterList();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kConfigFiles);
}

///
/// @brief getSwClusterList with empty glob
///
/// non empty list will be tested in "checkFilesAndGetSwClusterList"
///
TEST_F(flatcfg_UT, getSwClusterListEmptyList)
{
    char filename[] = "filename";
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(filename));
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).WillOnce(Return(0));
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Invoke(GlobCall0));
    EXPECT_CALL(*mockPosixPtr, GlobFree(_)).Times(1);
    auto result = myCfg.getSwClusterList();
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 0U);
}

////////////////////////////////////////////////

///
/// @brief getConfigPath without environment
///
TEST_F(flatcfg_UT, GetConfigPathGetEnvFails)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(nullptr));
    auto result = myCfg.getConfigPath();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidConfigPath);
}

///
/// @brief getConfigPath stat fails
///
TEST_F(flatcfg_UT, GetConfigPathStatFails)
{
    char filename[] = "filename";
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(filename));
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).WillOnce(Return(-1));
    auto result = myCfg.getConfigPath();
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidConfigPath);
}

///
/// @brief getConfigPath , slash added before returned
///
TEST_F(flatcfg_UT, GetConfigPathWithoutSlash)
{
    char filename[] = "filename";
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(filename));
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).WillOnce(Return(0));
    auto result = myCfg.getConfigPath();
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value(), "filename/");
}

///
/// @brief getConfigPath , slash is in environment
///
TEST_F(flatcfg_UT, GetConfigPathWithSlash)
{
    char filename[] = "filename/";
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, GetEnv(_)).WillOnce(Return(filename));
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).WillOnce(Return(0));
    auto result = myCfg.getConfigPath();
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value(), "filename/");
}

////////////////////////////////////////////////

///
/// @brief getConfigFiles , glob fails
///
TEST_F(flatcfg_UT, getConfigFilesGlobFails)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Return(-1));
    auto result = myCfg.getConfigFiles("");
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kConfigFiles);
}

///
/// @brief getConfigFiles , glob returns zero results
///
TEST_F(flatcfg_UT, getConfigFilesGlobEmpty)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Invoke(GlobCall0));
    EXPECT_CALL(*mockPosixPtr, GlobFree(_)).Times(1);
    auto result = myCfg.getConfigFiles("");
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 0U);
}

///
/// @brief getConfigFiles , stat fails
///
TEST_F(flatcfg_UT, getConfigFilesStatFails)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Invoke(GlobCall2));
    EXPECT_CALL(*mockPosixPtr, GlobFree(_)).Times(1);
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).Times(2).WillRepeatedly(Invoke(StatCallFails));
    auto result = myCfg.getConfigFiles("");
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 0U);
}

///
/// @brief getConfigFiles , glob returns GLOB_NOMATCH
///
TEST_F(flatcfg_UT, getConfigFilesGlobNomatch)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Invoke(GlobCallNoMatch));
    auto result = myCfg.getConfigFiles("");
    EXPECT_TRUE(result);
    EXPECT_TRUE(result.Value().empty());
}

///
/// @brief getConfigFiles , glob returns two results
///
TEST_F(flatcfg_UT, getConfigFilesGlob2StatResult)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    EXPECT_CALL(*mockPosixPtr, Glob(_, _, _, _)).WillOnce(Invoke(GlobCall2));
    EXPECT_CALL(*mockPosixPtr, GlobFree(_)).Times(1);
    EXPECT_CALL(*mockPosixPtr, Stat(_, _)).Times(2).WillRepeatedly(Invoke(StatCallIFREG));
    auto result = myCfg.getConfigFiles("");
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 2U);
}

////////////////////////////////////////////////

///
/// @brief checkFilesAndGetSwClusterList empty list
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterListEmpty)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 0U);
}

///
/// @brief checkFilesAndGetSwClusterList one element that does not match
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterNoMatch)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("test");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}

///
/// @brief checkFilesAndGetSwClusterList one element that does match, but matches
///        for foundSwcl and foundProcName are empty
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterMatchBothMatchesEmpty)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test___flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}

///
/// @brief checkFilesAndGetSwClusterList one element that does match and foundSwcl is valid
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterMatchSwclValid)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test__SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 1U);
}

///
/// @brief checkFilesAndGetSwClusterList one element that does match and both
///        foundSwcl and foundProcName are valid
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterMatchBothValid)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test_process__SWCLS1_flatcfg.bin");
    fileList.push_back("test_process__SWCLS2_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 2U);
}

///
/// @brief checkFilesAndGetSwClusterList one element that exists before
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterDoubleEntry)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test_process__SWCLS_flatcfg.bin");
    fileList.push_back("/test_process__SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 1U);
}

///
/// @brief checkFilesAndGetSwClusterList two element that does match and both
///        foundSwcl and foundProcName are valid, second process name matches
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterMatchTwoTimesBothValid)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test_process__SWCLS1_flatcfg.bin");
    fileList.push_back("/test_process__SWCLS2_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_TRUE(result);
    EXPECT_EQ(result.Value().size(), 2U);
}

///
/// @brief checkFilesAndGetSwClusterList two element that does match and both
///        foundSwcl and foundProcName are valid, but second process name does not match
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterMatchTwoTimesSecondProcessnameWrong)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test_process__SWCLS1_flatcfg.bin");
    fileList.push_back("/test_wrong__SWCLS2_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kMultipleProcessesInPath);
}

///
/// @brief checkFilesAndGetSwClusterList error when file name does not start with Fc name
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterSwclNameMismatch)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/nottest_process__SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}

///
/// @brief checkFilesAndGetSwClusterList error when no '__' in file name
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterNoDoubleUnderscoreInFileName)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test_process_SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}

///
/// @brief checkFilesAndGetSwClusterList error when '__' in process name
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterDoubleUnderscoreInProcessName)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test__process__SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}

///
/// @brief checkFilesAndGetSwClusterList error when no '_' between Fc and process name
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterNoUnderscoreBetweenFcAndProcessName)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/testprocess__SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}

///
/// @brief checkFilesAndGetSwClusterList error when process name has invalid character
///
TEST_F(flatcfg_UT, checkFilesAndGetSwClusterInvalidProcessName)
{
    FlatCfg myCfg(flatbuffers::vrte::TEST {});
    Vector<String> fileList;
    fileList.push_back("/test_proc@ss__SWCLS_flatcfg.bin");
    auto result = myCfg.checkFilesAndGetSwClusterList(fileList);
    EXPECT_FALSE(result);
    EXPECT_EQ(result.Error(), FlatCfgErrorCode::kInvalidFileName);
}


////////////////////////////////////////////////

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///
int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
