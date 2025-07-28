/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "utils/ccrc_factory.h"
#include "utils/pmr.h"

#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dirent.h>

#include <fstream>
#include <limits>
#include <sstream>

//---------------mocks required for the Test--------------

class CMyMocks
{
public:
    CMyMocks() {};
    ~CMyMocks() {};

    MOCK_METHOD0(mock_create, ara::core::Result<std::shared_ptr<CICrc>>());
    MOCK_METHOD0(mock_is_open, bool());
    MOCK_METHOD0(mock_bad, bool());
    MOCK_METHOD0(mock_close, void());
    MOCK_METHOD0(mock_getline, std::string());
    MOCK_METHOD1(mock_op_ltlt, void(uint32_t));
    MOCK_METHOD1(mock_op_ltlt_u64, void(uint64_t));
    MOCK_METHOD1(mock_op_ltlt_str, void(ara::core::String&));
    MOCK_METHOD1(mock_op_ltlt_pmr_str, void(utils::pmr::String&));
    MOCK_METHOD0(mock_flush, void());
    MOCK_METHOD0(mock_fail, bool());
    MOCK_METHOD0(mock_good, bool());
    MOCK_METHOD0(mock_clear, void());
    MOCK_METHOD4(mock_calc, ara::core::Result<uint64_t>(const uint8_t*, uint32_t, uint64_t, bool));
};

// Ptr to the Mock-class so it can be used from the stubs (direct replacement that calls the mock)
static CMyMocks* myMockPtr;

// Stubs for Ifstream and ofStream classes - the functions call the mocks in the Mock-class(CMyMocks)
namespace std
{
class StubIfstream
{
public:
    StubIfstream(const std::string& __s)
    {
        (void)__s;
    }

    StubIfstream(const char*, const std::ios_base::openmode)
    { }

    bool
    is_open()
    {
        return myMockPtr->mock_is_open();
    }

    void
    close()
    {
        myMockPtr->mock_close();
    }

    bool
    good()
    {
        return myMockPtr->mock_good();
    }
};

class StubOfstream : public ofstream
{
public:
    StubOfstream(const std::string& __s)
    {
        (void)__s;
    }

    bool
    is_open()
    {
        return myMockPtr->mock_is_open();
    }

    bool
    bad()
    {
        return myMockPtr->mock_bad();
    }

    void
    close()
    {
        myMockPtr->mock_close();
    }

    bool
    fail()
    {
        return myMockPtr->mock_fail();
    }

    void
    flush()
    {
        return myMockPtr->mock_flush();
    }

    void
    clear()
    {
        myMockPtr->mock_clear();
    }
};
}  // namespace std

std::StubOfstream&
operator<<(std::StubOfstream& stream, uint32_t u32)
{
    myMockPtr->mock_op_ltlt(u32);
    return stream;
}

std::StubOfstream&
operator<<(std::StubOfstream& stream, uint64_t u64)
{
    myMockPtr->mock_op_ltlt_u64(u64);
    return stream;
}

std::StubOfstream&
operator<<(std::StubOfstream& stream, ara::core::String str)
{
    myMockPtr->mock_op_ltlt_str(str);
    return stream;
}

std::StubOfstream&
operator<<(std::StubOfstream& stream, utils::pmr::String str)
{
    myMockPtr->mock_op_ltlt_pmr_str(str);
    return stream;
}

bool
stub_getline(std::StubIfstream& stream, std::string& str)
{
    (void)stream;
    str = myMockPtr->mock_getline();
    return true;
}

namespace ara
{
namespace core
{
bool
stub_getline(std::StubIfstream& stream, utils::pmr::String& str)
{
    (void)stream;
    str = myMockPtr->mock_getline();
    return true;
}
}  // namespace core
}  // namespace ara

std::StubOfstream&
operator<<(std::StubOfstream& stream, const char* str)
{
    ara::core::String tmp { str };
    myMockPtr->mock_op_ltlt_str(tmp);
    return stream;
}

struct StubDIR
{
} mockDir;

///
/// @brief mock for File IO
///
/// this are not exported into a header because this is only a solution for this UT
class MockFileIO
{
public:
    MockFileIO()
    {
        dir_entry = reinterpret_cast<struct dirent*>(&(memory_for_dirent[0]));
    };

    MOCK_METHOD0(callOpendir, StubDIR*());
    MOCK_METHOD0(callReaddir, dirent*());
    MOCK_METHOD0(callClosedir, int());
    MOCK_METHOD0(getFileName, ara::core::String());

    uint8_t memory_for_dirent[sizeof(struct dirent) + static_cast<uint>(NAME_MAX) + 1U] {};
    dirent* dir_entry { nullptr };
};

MockFileIO* mockFileIOPtr = nullptr;
int stubreaddirerrno = 0;

StubDIR*
StubOpendir(const char*)
{
    return mockFileIOPtr->callOpendir();
}

extern "C" dirent*
StubReaddir(StubDIR*)
{
    memset(&mockFileIOPtr->memory_for_dirent[0], 0, sizeof(mockFileIOPtr->memory_for_dirent));
    struct dirent* dir_entry = mockFileIOPtr->callReaddir();
    if (dir_entry != NULL)
    {
        ara::core::String nameOfFile = mockFileIOPtr->getFileName();
        std::char_traits<char>::copy(dir_entry->d_name, nameOfFile.c_str(), nameOfFile.size() + 1);
    }
    errno = stubreaddirerrno;
    return dir_entry;
}

int
StubClosedir(StubDIR*)
{
    return mockFileIOPtr->callClosedir();
}

#define private public
#include "file_storage/file_state_info.h"
#undef numeric_limits
#undef private

// redefine the real classes/functions to the Mock/Stub-versions
#define fstream StubIfstream
#define ofstream StubOfstream
#define getline stub_getline
#define opendir StubOpendir
#define readdir StubReaddir
#define closedir StubClosedir
#define DIR StubDIR
#include "file_storage/file_state_info.cpp"
#undef opendir
#undef readdir
#undef closedir
#undef DIR
#undef fstream
#undef ofstream

using namespace file_storage;
using namespace ara::per;
using namespace config;
using namespace std;

using ::testing::_;
using ::testing::ElementsAre;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::String;

// Implement CCrcFactory as it shall return our Mock-CRC
// Do not put StubCrc into the namespace utils while there are multiple implementations
// of the class (eg. PersistencyStorageInfo_UT). This will cause warnings from doxygen
class StubCrc : public CICrc
{
public:
    ~StubCrc() {};

    virtual ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
    {
        return myMockPtr->mock_calc(data, length, init, first);
    }

    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override
    {
        ara::core::Vector<uint8_t> buffer(data.length());
        static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

        return myMockPtr->mock_calc(buffer.data(), static_cast<uint32_t>(data.length()), init, first);
    }
};

namespace utils
{

ara::core::Result<std::shared_ptr<CICrc>>
CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
{
    (void)length;
    (void)algorithm;
    return myMockPtr->mock_create();
    // Do not directly return the pointer, as we have to be able to return an error, too.
    // return ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mCrcPtr);
}

}  // namespace utils

std::shared_ptr<StubCrc> mCrcPtr = std::make_shared<StubCrc>();

//--------------------------Test data -----------------------------------
// uri path of persistency Storages
utils::pmr::String mFile1Path = "fs1/user_data/file1";
utils::pmr::String mFile2Path = "fs1/user_data/file2";
utils::pmr::String mFile3Path = "fs1/user_data/file3";
utils::pmr::String mFile4Path = "fs1/user_data/file4";

FileStateInfo::FileStatesInfo fileStateInfos { FileCreationState::kCreatedDuringInstallion,
                                               FileModificationState::kModifiedDuringUpdate };

//***************************************************************************************************

// Test class
class FileStateInfoTest : public ::testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP); std::cout << "wee";
        mockFileIOPtr = new MockFileIO();
        myMockPtr = new CMyMocks();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
    }

    static void
    TearDownTestSuite()
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        delete mockFileIOPtr;
        delete myMockPtr;
        mCrcPtr.reset();
        delete mockFileSystemHelperPtr;
        GLOBAL_MEM::get().deinitialize();
    }

    std::unique_ptr<FileStateInfo> testObject { nullptr };

protected:
    void
    SetUp() override
    {
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockSizeObserverPtr = new MockSizeObserver();
        mockWorkTransactionPtr = new MockWorkTransaction();
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileIOPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations((void*)(myMockPtr)));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations((void*)(mCrcPtr.get())));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockWorkTransactionPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        delete mockWorkTransactionPtr;
        delete mockSizeObserverPtr;
        delete mockPerElementHelperPtr;

        // Reset the object under test between test cases
        testObject.reset();
    };

    std::unique_ptr<FileStateInfo>
    constructTestObject()
    {
        EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
            .WillOnce(Return(utils::pmr::String("fs1/user_data")));
        EXPECT_CALL(*myMockPtr, mock_create())
            .Times(1)
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mCrcPtr)));

        // Mock loadListFromStorage success by mocking nonexistent file
        EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));

        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        return std::make_unique<FileStateInfo>("", sizeObserver);
    }
};

namespace file_state_info_ut
{

/// @brief Unit tests for file state info
///
/// @page FileStateInfoUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FileStateInfo_UT
///      :id: TS_UT_FILE_STATE_INFO
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  FileStateInfo implementation together with its functions are tested.
///
/// @endverbatim
/// @}

/// @brief Test constructor sets m_isValid = false if crc object creation fails
TEST_F(FileStateInfoTest, constructorCrcCreationFails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_)).WillOnce(Return(utils::pmr::String("")));
    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal)));

    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    testObject = std::make_unique<FileStateInfo>("", sizeObserver);
    EXPECT_FALSE(testObject->isValid());
}

/// @brief Test constructor sets m_isValid = false if loadListFromStorage fails
TEST_F(FileStateInfoTest, constructorLoadListFromStorageFails)
{
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("storage/user_data")));
    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mCrcPtr)));

    // Mock failing loadListFromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr("oneitem");  // only one item - will fail check
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDataStr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    testObject = std::make_unique<FileStateInfo>("", sizeObserver);
    EXPECT_FALSE(testObject->isValid());
}

/// @brief Test updateFileStateInfo file no exists Install
TEST_F(FileStateInfoTest, updateFileStateInfo_file_no_exists_Install_test)
{
    testObject = constructTestObject();

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
    // Length of 62 is lineString length(72) - size(0) returned by getOccupiedSize(kFileNotFound)
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(72)).WillOnce(Return(Result<uint16_t>::FromValue(12U)));
    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(12U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo file no exists Update
TEST_F(FileStateInfoTest, updateFileStateInfo_file_no_exists_Update_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringUpdate);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo file no exists Reset
TEST_F(FileStateInfoTest, updateFileStateInfo_file_no_exists_Reset_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo file no exists Recover
TEST_F(FileStateInfoTest, updateFileStateInfo_file_no_exists_Recover_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kRecover);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringRecovery);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringRecovery);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo file no exists ByApplication
TEST_F(FileStateInfoTest, updateFileStateInfo_file_no_exists_ByApplication_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kByApplication);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedByApplication);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedByApplication);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo Install
TEST_F(FileStateInfoTest, updateFileStateInfo_Install_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(2)
        .WillOnce(Return(false))
        .WillOnce(Return(false));

    // set a install file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    // set a update file state info to map
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo Update
TEST_F(FileStateInfoTest, updateFileStateInfo_Update_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(3)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(3)
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(false));

    // set a install file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    // set a update file state info to map
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);

    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate, true);
    ASSERT_TRUE(setRes);

    checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path).Value();
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringUpdate);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);

    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo Reset
TEST_F(FileStateInfoTest, updateFileStateInfo_Reset_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(2)
        .WillOnce(Return(false))
        .WillOnce(Return(false));

    // set a install file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // set a update file state info to map
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringUpdate);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo Recover
TEST_F(FileStateInfoTest, updateFileStateInfo_Recover_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(2)
        .WillOnce(Return(false))
        .WillOnce(Return(false));

    // set a install file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // set a update file state info to map
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kRecover);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringUpdate);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringRecovery);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo Recover
TEST_F(FileStateInfoTest, updateFileStateInfo_Recover_create_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(2)
        .WillOnce(Return(false))
        .WillOnce(Return(false));

    // set a install file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // set a update file state info to map
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kRecover, true);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringRecovery);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringRecovery);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo ByApplication
TEST_F(FileStateInfoTest, updateFileStateInfo_ByApplication_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(2)
        .WillOnce(Return(false))
        .WillOnce(Return(false));

    // set a install file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // set a update file state info to map
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kByApplication);
    ASSERT_TRUE(setRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringUpdate);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedByApplication);
    testObject->removeFileStateInfo(mFile1Path);
}

/// @brief Test updateFileStateInfo fail
TEST_F(FileStateInfoTest, updateFileStateInfo_error)
{
    testObject = constructTestObject();

    // set an update file state info to map(CreateFailed:InvalidEvent)
    auto setRes = testObject->updateFileStateInfo(mFile1Path, (file_storage::FileStateInfoEvent)100U);
    ASSERT_FALSE(setRes);
    ASSERT_EQ(PerErrc::kExtInternal, setRes.Error());

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(1)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(1)
        .WillOnce(Return(false));

    // set a update file state info to map(CreateSuccess)
    setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kUpdate);
    ASSERT_TRUE(setRes);

    // set an update file state info to map(UpdateFailed:InvalidEvent)
    setRes = testObject->updateFileStateInfo(mFile1Path, (file_storage::FileStateInfoEvent)100U);
    ASSERT_FALSE(setRes);
    ASSERT_EQ(PerErrc::kExtInternal, setRes.Error());
}

/// @brief Test hasFileStateInfo successful and fail check
TEST_F(FileStateInfoTest, hasFileStateInfo_test)
{
    testObject = constructTestObject();

    // expectations
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(1)
        .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _))
        .Times(1)
        .WillOnce(Return(false));

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // check if stored element is present in Map
    auto checkElementExist = testObject->hasFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkElementExist);

    // check any random elementnot present  in Map
    utils::pmr::String falseVal("FalseValue");
    checkElementExist = testObject->hasFileStateInfo(falseVal);
    ASSERT_FALSE(checkElementExist);
}

/// @brief Test remove successful
TEST_F(FileStateInfoTest, removeFileStateInfo_test)
{
    testObject = constructTestObject();

    // set a file state info to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // check if element(mFile1Path) is present in map
    auto checkElementExist = testObject->hasFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkElementExist);

    // remove element(mFile1Path) from map
    testObject->removeFileStateInfo(mFile1Path);

    // check if element(mFile1Path) is present in map after remove
    checkElementExist = testObject->hasFileStateInfo(mFile1Path);
    ASSERT_FALSE(checkElementExist);
}

/// @brief Test syncListToStorage returns successfully with an empty map
TEST_F(FileStateInfoTest, syncListToStorage_empty_map_success)
{
    testObject = constructTestObject();

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_TRUE(syncRes);
}

/// @brief Test syncListToStorage returns error when file creation fails
TEST_F(FileStateInfoTest, syncListToStorage_fileCreation_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when pos over flow
TEST_F(FileStateInfoTest, syncListToStorage_pos_over_flow_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    testObject->m_fileStateInfoFilePath = "invalidpath";

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when transaction for powerfail
/// safe fails
TEST_F(FileStateInfoTest, syncListToStorage_transaction_Start_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when file getOccupiedSize fails
TEST_F(FileStateInfoTest, syncListToStorage_getOccupiedSize_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when file is_open fails
TEST_F(FileStateInfoTest, syncListToStorage_IsOpen_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when crcCalc fails
TEST_F(FileStateInfoTest, syncListToStorage_crcCal_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock_calls for syncListToStorage

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when reserveStorage fails
TEST_F(FileStateInfoTest, syncListToStorage_reserveStorage_fails)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock_calls for syncListToStorage

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(Result<uint16_t>::FromError(PerErrc::kExtInternal)));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when filestream fails while
/// writing
TEST_F(FileStateInfoTest, syncListToStorage_filestream_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));

    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(true));

    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(1U)).WillOnce(Return(Result<void>::FromValue()));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when filestream fails while
/// writing
TEST_F(FileStateInfoTest, syncListToStorage_filestream_fail_and_cancelStorage_fail_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));

    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(true));

    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(1U)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage confirmStorage fails
TEST_F(FileStateInfoTest, syncListToStorage_confirmStorage_fail_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));

    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));

    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(1U))
        .WillOnce(Return(Result<int64_t>::FromError(PerErrc::kExtInternal)));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage transaction commit fails
TEST_F(FileStateInfoTest, syncListToStorage_test_transactionCommitFails)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(100ULL)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(1U)));

    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(1U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage successful
TEST_F(FileStateInfoTest, syncListToStorage_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    // Length of 62 is lineString length(72) - size(0) returned by getOccupiedSize(kFileNotFound)
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(72)).WillOnce(Return(Result<uint16_t>::FromValue(12U)));

    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));

    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(12U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = testObject->syncListToStorage();
    ASSERT_TRUE(syncRes);
}

/// @brief Test loadListfromStorage returns error when file is not yet created
TEST_F(FileStateInfoTest, loadListfromStorage_IsOpen_fail_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));

    // load map from file storage
    auto loadListRes = testObject->loadListFromStorage();
    ASSERT_TRUE(loadListRes);
}

/// @brief Test loadListfromStorage returns error when data read is not proper
TEST_F(FileStateInfoTest, loadListfromStorage_ImproperData_fail_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr("File_R_Port1/persistency_demo");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDataStr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

    // load map from file storage
    auto loadListRes = testObject->loadListFromStorage();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadListfromStorage returns error when crcCalc fails
TEST_F(FileStateInfoTest, loadListfromStorage_crcCalc_fail_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDataStr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // load map from file storage
    auto loadListRes = testObject->loadListFromStorage();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadListfromStorage returns error when crcMissMatch occurred
TEST_F(FileStateInfoTest, loadListfromStorage_crcMissMatch_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDataStr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2223u)));

    // load map from file storage
    auto loadListRes = testObject->loadListFromStorage();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadListfromStorage successful
TEST_F(FileStateInfoTest, loadListfromStorage_test)
{
    testObject = constructTestObject();

    // remove element from map
    utils::pmr::String deleteKey = "File_R_Port1/persistency_demo";
    testObject->removeFileStateInfo(deleteKey);
    ara::core::String mapKey(mFile1Path);
    testObject->removeFileStateInfo(mFile1Path);
    testObject->removeFileStateInfo(mFile2Path);

    auto checkElementExist = testObject->hasFileStateInfo(mFile1Path);
    ASSERT_FALSE(checkElementExist);
    checkElementExist = testObject->hasFileStateInfo(mFile2Path);
    ASSERT_FALSE(checkElementExist);

    // mock calls required in loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr1("fs1/user_data/file1,kCreatedByApplication,kModifiedByApplication,2222\n");
    std::string testDataStr2("fs1/user_data/file2,kCreatedDuringUpdate,kModifiedByApplication,2222\n");
    EXPECT_CALL(*myMockPtr, mock_getline())
        .Times(3)
        .WillOnce(Return(testDataStr1))
        .WillOnce(Return(testDataStr2))
        .WillOnce(Return("end"));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(3).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // load map from file storage
    auto loadListRes = testObject->loadListFromStorage();
    ASSERT_TRUE(loadListRes);

    // check if elements are present in map
    checkElementExist = testObject->hasFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkElementExist);
    checkElementExist = testObject->hasFileStateInfo(mFile2Path);
    ASSERT_TRUE(checkElementExist);

    // check if expected storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path).Value();
    ASSERT_EQ(checkFileStatesInfo.creationState, FileCreationState::kCreatedByApplication);
    ASSERT_EQ(checkFileStatesInfo.modificationState, FileModificationState::kModifiedByApplication);
    checkFileStatesInfo = testObject->getFileStateInfo(mFile2Path).Value();
    ASSERT_EQ(checkFileStatesInfo.creationState, FileCreationState::kCreatedDuringUpdate);
    ASSERT_EQ(checkFileStatesInfo.modificationState, FileModificationState::kModifiedByApplication);
}

/// @brief Test updating Existing List with new data
TEST_F(FileStateInfoTest, listUpdate_test)
{
    testObject = constructTestObject();

    // mock calls required in syncListToStorage and loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(4)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // mock call for loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr1("fs1/user_data/file1,kCreatedDuringReset,kModifiedDuringReset,2222\n");
    std::string testDataStr2("fs1/user_data/file2,kCreatedDuringRecovery,kModifiedDuringRecovery,2222\n");
    std::string testDataStr3("fs1/user_data/file3,kDummy,kModifiedDuringRecovery,2222\n");
    std::string testDataStr4("fs1/user_data/file4,kCreatedDuringRecovery,kDummy,2222\n");
    EXPECT_CALL(*myMockPtr, mock_getline())
        .Times(5)
        .WillOnce(Return(testDataStr1))
        .WillOnce(Return(testDataStr2))
        .WillOnce(Return(testDataStr3))
        .WillOnce(Return(testDataStr4))
        .WillOnce(Return("fail"));
    EXPECT_CALL(*myMockPtr, mock_good())
        .Times(5)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));

    // load map from file storage
    auto loadListRes = testObject->loadListFromStorage();
    ASSERT_TRUE(loadListRes);

    // check if storage info is present in map
    auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);

    checkFileStatesInfo = testObject->getFileStateInfo(mFile2Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringRecovery);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringRecovery);

    auto checkFileStatesInfoError = testObject->getFileStateInfo(mFile3Path);
    ASSERT_EQ(PerErrc::kExtInternal, checkFileStatesInfoError.Error());
    checkFileStatesInfoError = testObject->getFileStateInfo(mFile4Path);
    ASSERT_EQ(PerErrc::kExtInternal, checkFileStatesInfoError.Error());

    //----------------------------------------------------

    // update the existing filePath with new Values
    // mock calls required in updateFileStateInfo
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(431u)));

    // mock calls for syncListToStorage called in updateFileStateInfo
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(10U)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(2U)));
    utils::pmr::String lineString1("fs1/user_data/file1,kCreatedDuringReset,kModifiedByApplication,431\n");
    utils::pmr::String lineString2("fs1/user_data/file2,kCreatedDuringRecovery,kModifiedDuringRecovery,431\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString1)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString2)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(2U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kByApplication);
    ASSERT_TRUE(setRes);

    // mock calls for syncListToStorage called in removeFileStateInfo
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(1)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(431u)));

    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(10U)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(2U)));
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString2)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(2U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).WillOnce(Return(true));

    // remove element(mFile1Path) from map
    testObject->removeFileStateInfo(mFile1Path);

    // check if element(mFile1Path) is present in map after remove
    auto hasFileStateInfo = testObject->hasFileStateInfo(mFile1Path);
    ASSERT_FALSE(hasFileStateInfo);

    // mock call for loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(431u)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr5("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,431");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDataStr5));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    // load map from file storage
    loadListRes = testObject->loadListFromStorage();
    ASSERT_TRUE(loadListRes);

    // check if storage info is present in map
    checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(checkFileStatesInfo);
    ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
    ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
}

/// @brief Test matchFileStateInfoAndStorage returns error opendir fails
TEST_F(FileStateInfoTest, matchFileStateInfoAndStorage_opendir_fail_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*mockFileIOPtr, callOpendir()).WillOnce(Return<StubDIR*>(NULL));

    // set a file state info to map
    auto setRes = testObject->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kReset);
    ASSERT_FALSE(setRes);
}

/// @brief Test matchFileStateInfoAndStorage returns error readdir fails
TEST_F(FileStateInfoTest, matchFileStateInfoAndStorage_readdir_fail_test)
{
    testObject = constructTestObject();

    EXPECT_CALL(*mockFileIOPtr, callOpendir()).Times(1).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir()).WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).Times(1).WillOnce(Return(0));

    // set a file state info to map
    stubreaddirerrno = EBADF;
    auto setRes = testObject->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kReset);
    stubreaddirerrno = 0;
    ASSERT_FALSE(setRes);
}

/// @brief Test matchFileStateInfoAndStorage updates a file state info for
/// single file
TEST_F(FileStateInfoTest, matchFileStateInfoAndStorage_success_test)
{
    testObject = constructTestObject();

    // remove element(mFile1Path) from map
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // mock calls required for syncListToStorage called in updateFileStateInfo
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(3).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(10U)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(2U)));
    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(2U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*mockFileIOPtr, callOpendir())
        .Times(2)
        .WillOnce(Return<StubDIR*>(&mockDir))
        .WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(4)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).Times(2).WillOnce(Return(0)).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, getFileName()).Times(2).WillOnce(Return("file2")).WillOnce(Return("file2"));

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    {
        // check if storage info is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
        ASSERT_TRUE(checkFileStatesInfo);
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    }

    // match a file state info between map and storage
    setRes = testObject->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    utils::pmr::Vector<utils::pmr::String> listOfFiles = { "fs1/DUMMY", "fs1/user_data/file2" };
    setRes = testObject->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kReset, listOfFiles);
    ASSERT_TRUE(setRes);

    {
        // check if storage info(mFile1Path) is not present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
        ASSERT_FALSE(checkFileStatesInfo.HasValue());
        ASSERT_EQ(PerErrc::kExtInternal, checkFileStatesInfo.Error());
    }
    {
        // check if storage info(mFile2Path) is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile2Path);
        ASSERT_TRUE(checkFileStatesInfo.HasValue());
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);
    }
}

/// @brief Test matchFileStateInfoAndStorage updates a file state info for
/// single file
TEST_F(FileStateInfoTest, matchFileStateInfoAndStorage_fail_test)
{
    testObject = constructTestObject();

    // remove element(mFile1Path) from map
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // mock calls required for syncListToStorage called in updateFileStateInfo
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(4).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(10U)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
    utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(3U)));
    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(3U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    {
        // check if storage info is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
        ASSERT_TRUE(checkFileStatesInfo);
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    }

    EXPECT_CALL(*mockFileIOPtr, callOpendir()).Times(1).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(3)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, getFileName()).Times(2).WillOnce(Return("file2")).WillOnce(Return("dummy"));

    // match a file state info between map and storage
    setRes = testObject->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    {
        // check if storage info(mFile3Path) is not present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile3Path);
        ASSERT_FALSE(checkFileStatesInfo.HasValue());
        ASSERT_EQ(PerErrc::kExtInternal, checkFileStatesInfo.Error());
    }
    {
        // check if storage info(mFile2Path) is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile2Path);
        ASSERT_TRUE(checkFileStatesInfo.HasValue());
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);
        testObject->removeFileStateInfo(mFile2Path);
    }
}

/// @brief Test matchFileStateInfoAndStorage updates a file state info for 2
/// files
TEST_F(FileStateInfoTest, matchFileStateInfoAndStorage_remove_non_present_file_info_test)
{
    testObject = constructTestObject();

    // set a file state info(mFile1Path) to file state storage file
    {
        EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
            .Times(1)
            .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

        // mock calls required for syncListToStorage called in updateFileStateInfo
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(10U)));
        EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
        utils::pmr::String lineString("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
        EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString)).Times(1);
        EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(5U)));
        EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
        EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
        EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(5U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
        EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

        // set a storage element(mFile1Path) to map
        auto setRes1 = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
        ASSERT_TRUE(setRes1);

        // check if storage info is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile1Path);
        ASSERT_TRUE(checkFileStatesInfo);
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    }

    // set a file state info(mFile2Path) to file state storage file
    {
        EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
            .Times(2)
            .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

        // mock calls required for syncListToStorage called in updateFileStateInfo
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(4).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _)).WillOnce(Return(Result<uint64_t>::FromValue(10U)));
        EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());
        utils::pmr::String lineString1("fs1/user_data/file1,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
        utils::pmr::String lineString2("fs1/user_data/file2,kCreatedDuringInstallion,kModifiedDuringUpdate,2222\n");
        EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString1)).Times(1);
        EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(lineString2)).Times(1);
        EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(Result<uint16_t>::FromValue(2U)));
        EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
        EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
        EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(2U)).WillOnce(Return(Result<int64_t>::FromValue(123)));
        EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

        // set a storage element(mFile1Path) to map
        auto setRes2 = testObject->updateFileStateInfo(mFile2Path, file_storage::FileStateInfoEvent::kInstall);
        ASSERT_TRUE(setRes2);

        // check if storage info is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile2Path);
        ASSERT_TRUE(checkFileStatesInfo);
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringInstallion);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringUpdate);
    }

    EXPECT_CALL(*mockFileIOPtr, callOpendir()).Times(1).WillOnce(Return<StubDIR*>(&mockDir));
    EXPECT_CALL(*mockFileIOPtr, callReaddir())
        .Times(5)
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(mockFileIOPtr->dir_entry))
        .WillOnce(Return<dirent*>(nullptr));
    EXPECT_CALL(*mockFileIOPtr, callClosedir()).Times(1).WillOnce(Return(0));
    EXPECT_CALL(*mockFileIOPtr, getFileName())
        .Times(4)
        .WillOnce(Return("file2"))
        .WillOnce(Return("file3"))
        .WillOnce(Return("."))
        .WillOnce(Return(".."));

    // match a file state info between map and storage
    auto setRes = testObject->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kReset);
    ASSERT_TRUE(setRes);

    {
        // check if storage info(mFile1Path) is not present in map
        auto checkFileStatesInfoE = testObject->getFileStateInfo(mFile1Path);
        ASSERT_FALSE(checkFileStatesInfoE.HasValue());
        ASSERT_EQ(PerErrc::kExtInternal, checkFileStatesInfoE.Error());
    }
    {
        // check if storage info(mFile2Path) is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile2Path);
        ASSERT_TRUE(checkFileStatesInfo.HasValue());
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);
    }
    {
        // check if storage info(mFile3Path) is present in map
        auto checkFileStatesInfo = testObject->getFileStateInfo(mFile3Path);
        ASSERT_TRUE(checkFileStatesInfo.HasValue());
        ASSERT_EQ(checkFileStatesInfo.Value().creationState, FileCreationState::kCreatedDuringReset);
        ASSERT_EQ(checkFileStatesInfo.Value().modificationState, FileModificationState::kModifiedDuringReset);
    }
}

/// @brief Test createFileStateInfo successful
TEST_F(FileStateInfoTest, createFileStateInfo_success_test)
{
    testObject = constructTestObject();

    testObject->removeFileStateInfo(mFile3Path);

    // create a file state info
    auto getRes = testObject->createFileStateInfo(mFile3Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(getRes);

    testObject->removeFileStateInfo(mFile3Path);

    auto checkElementExist = testObject->hasFileStateInfo(mFile3Path);
    ASSERT_FALSE(checkElementExist);
}

/// @brief Test createFileStateInfo fail
TEST_F(FileStateInfoTest, createFileStateInfo_fail_test)
{
    testObject = constructTestObject();

    testObject->removeFileStateInfo(mFile3Path);

    // create a file state info
    auto getRes = testObject->createFileStateInfo(mFile3Path, (file_storage::FileStateInfoEvent)100U);
    ASSERT_FALSE(getRes);

    auto checkElementExist = testObject->hasFileStateInfo(mFile3Path);
    ASSERT_FALSE(checkElementExist);
}

/// @brief Test getFileStateInfo successful and fail check
TEST_F(FileStateInfoTest, getFileStateInfo_test)
{
    testObject = constructTestObject();

    testObject->removeFileStateInfo(mFile1Path);

    // set a file state info to map
    auto getRes = testObject->getFileStateInfo(mFile1Path);
    ASSERT_FALSE(getRes);

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // set a file state info to map
    getRes = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(getRes);
}

/// @brief Test getFileStateInfo successful and fail check
TEST_F(FileStateInfoTest, concatenateStateInfoStrings_test)
{
    testObject = constructTestObject();

    ara::core::Map<utils::pmr::String, file_storage::FileStateInfo::FileStatesInfo> fileStateMap;
    fileStateInfos = { FileCreationState::kCreatedDuringUpdate, FileModificationState::kModifiedDuringReset };
    fileStateMap.emplace("fs1/user_data/file1", fileStateInfos);
    fileStateInfos = { FileCreationState::kCreatedDuringReset, FileModificationState::kModifiedDuringRecovery };
    fileStateMap.emplace("fs1/user_data/file2", fileStateInfos);
    fileStateInfos = { FileCreationState::kCreatedDuringRecovery, FileModificationState::kModifiedByApplication };
    fileStateMap.emplace("fs1/user_data/file3", fileStateInfos);
    fileStateInfos = { FileCreationState::kCreatedByApplication, FileModificationState::kModifiedByApplication };
    fileStateMap.emplace("fs1/user_data/file4", fileStateInfos);
    fileStateInfos = { (FileCreationState)100U, (FileModificationState)100U };
    fileStateMap.emplace("fs1/user_data/file5", fileStateInfos);

    auto it = fileStateMap.begin();

    auto getRes = testObject->concatenateStateInfoStrings(it);
    ASSERT_EQ(getRes, "fs1/user_data/file1kCreatedDuringUpdatekModifiedDuringReset");
    ++it;
    getRes = testObject->concatenateStateInfoStrings(it);
    ASSERT_EQ(getRes, "fs1/user_data/file2kCreatedDuringResetkModifiedDuringRecovery");
    ++it;
    getRes = testObject->concatenateStateInfoStrings(it);
    ASSERT_EQ(getRes, "fs1/user_data/file3kCreatedDuringRecoverykModifiedByApplication");
    ++it;
    getRes = testObject->concatenateStateInfoStrings(it);
    ASSERT_EQ(getRes, "fs1/user_data/file4kCreatedByApplicationkModifiedByApplication");
    ++it;
    getRes = testObject->concatenateStateInfoStrings(it);
    ASSERT_EQ(getRes, "fs1/user_data/file5");
}

/// @brief Test calculateCrc32 fail check
TEST_F(FileStateInfoTest, calculateCrc32_nullptr_test)
{
    testObject = constructTestObject();

    testObject->mInfoCrc.reset();
    utils::pmr::String dummyStr { "" };
    auto rmRes = testObject->calculateCrc32(dummyStr);
    ASSERT_FALSE(rmRes);
    ASSERT_EQ(PerErrc::kExtInternal, rmRes.Error());
}

/// @brief Test getAllInstalledFileNames
TEST_F(FileStateInfoTest, getAllInstalledFileNames_test1)
{
    testObject = constructTestObject();

    // set a storage element to the map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // call getAllInstalledFileNames()
    auto result = testObject->getAllInstalledFileNames();
    ASSERT_THAT(result, ElementsAre(utils::pmr::String("file1")));
}

/// @brief Test getAllInstalledFileNames
TEST_F(FileStateInfoTest, getAllInstalledFileNames_test2)
{
    testObject = constructTestObject();

    // set a storage element to the map
    auto setRes = testObject->updateFileStateInfo("test", file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // call getAllInstalledFileNames()
    auto result = testObject->getAllInstalledFileNames();
    ASSERT_THAT(result, ElementsAre(utils::pmr::String("test")));
}

/// \brief Test getAllInstalledFileNames
TEST_F(FileStateInfoTest, getAllInstalledFileNames_test3)
{
    testObject = constructTestObject();

    // set storage elements to the map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);
    setRes = testObject->updateFileStateInfo(mFile2Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);
    setRes = testObject->updateFileStateInfo(mFile3Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);
    setRes = testObject->updateFileStateInfo(mFile4Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // call getAllInstalledFileNames()
    auto result = testObject->getAllInstalledFileNames();
    ASSERT_THAT(result,
                ElementsAre(utils::pmr::String("file1"),
                            utils::pmr::String("file2"),
                            utils::pmr::String("file3"),
                            utils::pmr::String("file4")));
}

/// @brief Test reset
TEST_F(FileStateInfoTest, reset_test)
{
    testObject = constructTestObject();

    // set a storage element(mFile1Path) to map
    auto setRes = testObject->updateFileStateInfo(mFile1Path, file_storage::FileStateInfoEvent::kInstall);
    ASSERT_TRUE(setRes);

    // check that the file info is available
    auto getRes = testObject->getFileStateInfo(mFile1Path);
    ASSERT_TRUE(getRes);

    // reset the map
    EXPECT_NO_THROW(testObject->reset());

    // check that the file info is not available anymore
    getRes = testObject->getFileStateInfo(mFile1Path);
    ASSERT_FALSE(getRes);
    EXPECT_TRUE(testObject->m_fileStateMap.empty());

    // check that the test object is still usable
    EXPECT_TRUE(testObject->isValid());
    EXPECT_FALSE(testObject->m_userDataDirPath.empty());
    EXPECT_FALSE(testObject->m_fileStateInfoFilePath.empty());
}

}  // namespace file_state_info_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
