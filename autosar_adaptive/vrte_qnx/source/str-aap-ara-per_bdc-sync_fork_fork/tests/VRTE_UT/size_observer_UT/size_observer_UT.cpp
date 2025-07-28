/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

///
/// @brief SizeObserver unit test
///

#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "utils/pmr.h"

#include <iostream>
#include <limits>

using utils::FileSystemHelper;

using ara::per::PerErrc;

using namespace std;

class MockTruncate
{
public:
    MOCK_METHOD2(truncate, int(const char*, off_t));
};

MockTruncate* mockTruncatePtr = nullptr;

static constexpr const int VAL_EINTR = -2;
static constexpr const int VAL_EINVAL = -1;
static uint64_t fillFileSize { 0 };
static int isFirst { 0 };

int
truncateMock(const char* path, off_t length)
{
    std::cout << "truncate " << path << " to " << length << "byte" << std::endl;
    int result = mockTruncatePtr->truncate(path, length);
    switch (result)
    {
        case 0:
        {
            std::cout << "truncated: 0" << std::endl;
            errno = 0;
            fillFileSize = length;
            break;
        }
        case VAL_EINTR:
        {
            // simulation of interrputed driver call
            std::cout << "truncated: EINTR" << std::endl;
            errno = EINTR;
            result = -1;
            break;
        }
        default:
        {
            std::cout << "truncated: EINVAL" << std::endl;
            errno = EINVAL;
            result = -1;
            break;
        }
    }
    return result;
}

utils::pmr::String
stub_PerElementHelper_computePerMetaFilePath(const utils::pmr::String perElementPath, const utils::pmr::String perMetaFile)
{
    return perElementPath + "/" + perMetaFile;
}

utils::pmr::String
stub_PerElementHelper_getStorageWorkTransactionPath(const utils::pmr::String storagePath)
{
    return storagePath + "/work_transaction";
}

FileSystemHelper::FileType
stub_FileSystemHelper_getFileType(const char* path)
{
    if (isFirst < 2)
    {
        isFirst++;
        if (!fillFileSize)
        {
            std::cout << "FileType from " << path << " is " << "E_NO_EXISTS" << std::endl;
            return FileSystemHelper::FileType::E_NO_EXISTS;
        }
    }
    {
        std::cout << "FileType from " << path << " is " << "E_IS_FILE" << std::endl;
        return FileSystemHelper::FileType::E_IS_FILE;
    }
}

#define protected public
#define private public
#define truncate truncateMock
#include "resource_management/size_observer.cpp"
#undef truncate
#undef private
#undef protected

using ara::per::PerErrc;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::StrEq;

using resource_management::SizeObserver;

class SizeObserverUT : public ::testing::Test
{
public:
    SizeObserverUT()
    { }

    std::unique_ptr<SizeObserver> sizeObserver;

protected:
    static utils::pmr::String uri;
    static ara::core::StringView uriView;  // must be declared after uri
    static utils::pmr::String fillFileName;

    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed mocks.
    ///
    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockTruncatePtr = new MockTruncate();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
    {
        delete mockPerElementHelperPtr;
        delete mockFileSystemHelperPtr;
        delete mockTruncatePtr;
        mockConfigFileStoragePtr.reset();
        GLOBAL_MEM::get().deinitialize();
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    {
        fillFileSize = 0;
        isFirst = 0;
    }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(mockPerElementHelperPtr);
        Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr);
        Mock::VerifyAndClearExpectations(mockTruncatePtr);
        Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get());
    }

    void
    setConfig(uint32_t min, uint32_t max)
    {
        EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
            .WillOnce(Return(Span<const ara::core::StringView>(&uriView, 1)));
        EXPECT_CALL(*mockConfigFileStoragePtr, minimumSustainedSize()).WillOnce(Return(min));
        EXPECT_CALL(*mockConfigFileStoragePtr, maximumAllowedSize()).WillOnce(Return(max));
    }

    void
    setStandard()
    {
        ara::core::String path { uri + fillFileName };
        EXPECT_CALL(*mockTruncatePtr, truncate(StrEq(path.c_str()), _)).WillRepeatedly(Return(0));
    }

    void
    setElmHelper()
    {
        EXPECT_CALL(*mockPerElementHelperPtr, computePerMetaFilePath(_, _))
            .WillOnce(Invoke(stub_PerElementHelper_computePerMetaFilePath));
        EXPECT_CALL(*mockPerElementHelperPtr, getStorageWorkTransactionPath(_))
            .WillOnce(Invoke(stub_PerElementHelper_getStorageWorkTransactionPath));
    }

    void
    setFileSysHelper(uint32_t initStorageSize, uint32_t workTransactionDirSize, uint32_t initFillFileSize)
    {
        fillFileSize = initFillFileSize;
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillRepeatedly(Invoke(stub_FileSystemHelper_getFileType));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(fillFileSize));
    }
};

utils::pmr::String SizeObserverUT::uri { "test" };
ara::core::StringView SizeObserverUT::uriView = uri;
utils::pmr::String SizeObserverUT::fillFileName { "/filler" };

////////////////////////////////////////////////////////

namespace size_obsv_ut
{

/// @brief Unit Tests of the Size Observer class implementation
///
/// @page SizeObsvUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SizeObsv_UT
///      :id: TS_UT_SizeObsv
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Size Observer Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief makeSizeObserver works
///
TEST_F(SizeObserverUT, makeSizeObserverSucceeds)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);
}

/// @brief makeSizeObserver fails
///
TEST_F(SizeObserverUT, makeSizeObserverFails)
{
    // preparation
    uint32_t min = 2;
    uint32_t max = 1;
    setConfig(min, max);

    // processing
    auto sizeObserver = resource_management::makeSizeObserver(config::FileStorage { utils::mocked });
    EXPECT_EQ(sizeObserver, nullptr);
}

/// @brief constructor and destructor works(Empty storage and no fill file exists - fill file is created)
///
TEST_F(SizeObserverUT, constructorDestructorStorage0Fill0)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, min);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, 0);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor and destructor works(No Empty storage and no fill file exists - fill file is created)
///
TEST_F(SizeObserverUT, constructorDestructorStorage256Fill0)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 256 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, min - (initStorageSize - initFillFileSize));
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor and destructor works(No empty storage and only fill file exists - fill file size does not change)
///
TEST_F(SizeObserverUT, constructorDestructorStorage512Fill512)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 512;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, min - (initStorageSize - initFillFileSize));
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize - initFillFileSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor and destructor works(No Empty storage and fill file exists - Incorrect size fill file)
///
TEST_F(SizeObserverUT, constructorDestructorStorage1024Fill512)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 512;
    uint32_t initStorageSize = 512 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, min - (initStorageSize - initFillFileSize));
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize - initFillFileSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor and destructor works(Disable Minimum - fill file is not created)
///
TEST_F(SizeObserverUT, constructorDestructorDisableMinimum)
{
    // preparation
    uint32_t min = 0;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, 0);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, 0);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor and destructor works(Disable Minimum and fill file exists - fill file is truncated to zero)
///
TEST_F(SizeObserverUT, constructorDestructorDisableMinimumFillFileExists)
{
    // preparation
    uint32_t min = 0;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 256;
    uint32_t initStorageSize = 256 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, 0);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize - initFillFileSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor and destructor works(Disable Maximum - kOutOfStorageSpace does not occur)
///
TEST_F(SizeObserverUT, constructorDestructorDisableMaximum)
{
    // preparation
    uint32_t min = 0;
    uint32_t max = 0;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 4096 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver->mFillerSize, 0);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor, readFillerSize success(FileType is E_IS_DIRECTORY and removeRecursive success - In case a
/// directory with same name as fill file exists)
///
TEST_F(SizeObserverUT, constructorreadFillerSizeSuccessIsDirectoryAndremoveRecursiveSuccess)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
    }
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    {
        uint32_t contentsSize = initStorageSize - initFillFileSize;
        uint32_t fillFileSize = (contentsSize < min) ? min - contentsSize : 0;
        EXPECT_EQ(sizeObserver->mFillerSize, fillFileSize);
    }
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor, readFillerSize success(FileType is E_IS_DIRECTORY and removeRecursive success - In case a
/// directory with same name as fill file exists)
///
TEST_F(SizeObserverUT, constructorreadStorageDirCreateSuccessMorethanMin)
{
    // preparation
    uint32_t min = 512U;
    uint32_t max = 1024U;
    uint32_t initFillFileSize = 0U;
    uint32_t initStorageSize = 0U + initFillFileSize;
    uint32_t workTransactionDirSize = 0U;
    uint64_t initDirSize = 600ULL;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(initDirSize)));
    }
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    {
        uint32_t contentsSize = initStorageSize - initFillFileSize + static_cast<uint32_t>(initDirSize);
        uint32_t fillFileSize = (contentsSize < min) ? min - contentsSize : 0;
        EXPECT_EQ(sizeObserver->mFillerSize, fillFileSize);
    }
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize + initDirSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

TEST_F(SizeObserverUT, constructorreadStorageDirCreateSuccessLessthanMin)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    uint64_t initDirSize = 200;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(initDirSize)));
    }
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_EQ(sizeObserver->mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver->mMinSize, min);
    EXPECT_EQ(sizeObserver->mMaxSize, max);
    EXPECT_EQ(sizeObserver->mFolder, SizeObserverUT::uri);
    {
        uint32_t contentsSize = initStorageSize - initFillFileSize + static_cast<uint32_t>(initDirSize);
        uint32_t fillFileSize = (contentsSize < min) ? min - contentsSize : 0;
        EXPECT_EQ(sizeObserver->mFillerSize, fillFileSize);
    }
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver->mStorageSize, initStorageSize + initDirSize);
    EXPECT_TRUE(sizeObserver->valid().HasValue());
}

/// @brief constructor, parseConfig failed(Incorrect config value)
///
TEST_F(SizeObserverUT, constructorParseConfigFailedIncorrectConfigValue)
{
    // preparation
    uint32_t min = 1024;
    uint32_t max = 512;
    setConfig(min, max);
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kExtInternal);
}

/// @brief constructor, readFillerSize failed(FileType is E_IS_DIRECTORY and removeRecursive failed)
///
TEST_F(SizeObserverUT, constructorreadFillerSizeFailedIsDirectoryAndremoveRecursiveFailed)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    setConfig(min, max);

    // - setElmHelper
    {
        EXPECT_CALL(*mockPerElementHelperPtr, computePerMetaFilePath(_, _))
            .WillOnce(Invoke(stub_PerElementHelper_computePerMetaFilePath));
    }

    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(false));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief constructor, readFillerSize failed(PhysicalStorageFailure in getFileSize)
///
TEST_F(SizeObserverUT, constructorreadFillerSizeFailedgetFileSizePhysicalStorageFailure)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    setConfig(min, max);

    // - setElmHelper
    {
        EXPECT_CALL(*mockPerElementHelperPtr, computePerMetaFilePath(_, _))
            .WillOnce(Invoke(stub_PerElementHelper_computePerMetaFilePath));
    }

    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure)));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief constructor, getOccupiedSize failed(kPhysicalStorageFailure in FileSystemHelper::getOccupiedSize)
///
TEST_F(SizeObserverUT, constructorgetOccupiedSizeFailedgetOccupiedSizePhysicalStorageFailure)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 128;
    setConfig(min, max);

    // - setElmHelper
    {
        EXPECT_CALL(*mockPerElementHelperPtr, computePerMetaFilePath(_, _))
            .WillOnce(Invoke(stub_PerElementHelper_computePerMetaFilePath));
    }

    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure)));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief constructor, getOccupiedSize returns zero (kFileNotFound in FileSystemHelper::getOccupiedSize)
///
TEST_F(SizeObserverUT, constructorgetOccupiedReturnFileNotFound)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t dirSize = 256;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(dirSize)));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_TRUE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.mFillerSize, min - dirSize);
}

/// @brief constructor, getOccupiedSize returns zero (kExtInternal in FileSystemHelper::getOccupiedSize)
///
TEST_F(SizeObserverUT, constructorgetOccupiedReturnError)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    setConfig(min, max);

    // - setElmHelper
    {
        EXPECT_CALL(*mockPerElementHelperPtr, computePerMetaFilePath(_, _))
            .WillOnce(Invoke(stub_PerElementHelper_computePerMetaFilePath));
    }

    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kExtInternal);
}

/// @brief constructor, getOccupiedSize returns zero on 2nd call (kExtInternal in FileSystemHelper::getOccupiedSize)
///
TEST_F(SizeObserverUT, constructorSecondgetOccupiedReturnError)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(initStorageSize)))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kExtInternal);
}

/// @brief constructor, adjustFillSize failed(kPhysicalStorageFailure in FileSystemHelper::getOccupiedSizeSingleObject)
///
TEST_F(SizeObserverUT, constructorgetOccupiedSizeSingleObjectFailedPhysicalStorageFailure)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS))
            .WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
            .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kPhysicalStorageFailure)));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief constructor, adjustFillSize failed(kFileNotFound in FileSystemHelper::getFileType)
///
TEST_F(SizeObserverUT, constructorgetgetFileTypeFailedFileNotFound)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE))
            .WillOnce(Return(FileSystemHelper::FileType::E_IS_UNSUPPORTED));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kFileNotFound);
}

/// @brief constructor, reserveStorage failed(kOutOfStorageSpace)
///
TEST_F(SizeObserverUT, constructorreserveStorageFailedOutOfStorageSpace)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 256;
    uint32_t initStorageSize = max + 1 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    EXPECT_EQ(sizeObserver.mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver.mMinSize, min);
    EXPECT_EQ(sizeObserver.mMaxSize, max);
    EXPECT_EQ(sizeObserver.mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver.mFillerSize, initFillFileSize);
    EXPECT_TRUE(sizeObserver.mRsvMap.empty());
    EXPECT_EQ(sizeObserver.mRsvId, 0);
    EXPECT_EQ(sizeObserver.mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver.mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver.mStorageSize, 0);
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kOutOfStorageSpace);
}

/// @brief constructor, confirmStorage failed(Id dosen't exist)
/// Not feasible.

/// @brief constructor, confirmStorage failed(updateStorageSize failed - createRecursive)
///
TEST_F(SizeObserverUT, constructorconfirmStorageFailedupdateStorageSizefailedcreateRecursive)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 256 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillRepeatedly(Invoke(stub_FileSystemHelper_getFileType));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(false));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    EXPECT_EQ(sizeObserver.mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver.mMinSize, min);
    EXPECT_EQ(sizeObserver.mMaxSize, max);
    EXPECT_EQ(sizeObserver.mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver.mFillerSize, initFillFileSize);
    EXPECT_TRUE(sizeObserver.mRsvMap.empty());
    EXPECT_EQ(sizeObserver.mRsvId, 1);
    EXPECT_EQ(sizeObserver.mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver.mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver.mStorageSize, initStorageSize);
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kPhysicalStorageFailure);
}

/// @brief constructor, confirmStorage failed(updateStorageSize failed - truncate)
///
TEST_F(SizeObserverUT, constructorconfirmStorageFailedupdateStorageSizefailedtruncate)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 256 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    // - setStandard
    {
        ara::core::String path { uri + fillFileName };
        EXPECT_CALL(*mockTruncatePtr, truncate(StrEq(path.c_str()), _))
            .WillOnce(Return(VAL_EINTR))
            .WillOnce(Return(VAL_EINTR))
            .WillOnce(Return(VAL_EINTR))
            .WillOnce(Return(VAL_EINTR))
            .WillOnce(Return(VAL_EINTR))
            .WillOnce(Return(VAL_EINVAL));
    }
    // - setFileSysHelper
    {
        EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
            .Times(2)
            .WillOnce(Return(initStorageSize))
            .WillOnce(Return(workTransactionDirSize));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).WillRepeatedly(Invoke(stub_FileSystemHelper_getFileType));
        EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, removeRecursive(_)).WillRepeatedly(Return(true));
        EXPECT_CALL(*mockFileSystemHelperPtr, getFileSize(_)).WillRepeatedly(Return(initFillFileSize));
    }
    // processing
    resource_management::SizeObserver sizeObserver(config::FileStorage { utils::mocked });
    EXPECT_EQ(sizeObserver.mFillerPathName, uri + fillFileName);
    EXPECT_EQ(sizeObserver.mMinSize, min);
    EXPECT_EQ(sizeObserver.mMaxSize, max);
    EXPECT_EQ(sizeObserver.mFolder, SizeObserverUT::uri);
    EXPECT_EQ(sizeObserver.mFillerSize, initFillFileSize);
    EXPECT_TRUE(sizeObserver.mRsvMap.empty());
    EXPECT_EQ(sizeObserver.mRsvId, 1);
    EXPECT_EQ(sizeObserver.mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver.mReservedSizePositive, 0);
    EXPECT_EQ(sizeObserver.mStorageSize, initStorageSize);
    ASSERT_FALSE(sizeObserver.valid().HasValue());
    EXPECT_EQ(sizeObserver.valid().Error(), PerErrc::kIllegalWriteAccess);
}

/// @brief API, Errors with invalid ID
///
TEST_F(SizeObserverUT, apiInvalidId)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);
    // ## After ctor
    // ## Storage:512 (element: 0, filler: 512, backup: 0)
    EXPECT_EQ(sizeObserver->getStorageSize(), 512);
    EXPECT_EQ(sizeObserver->mStorageSize, 0);
    EXPECT_EQ(sizeObserver->mFillerSize, 512);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    ASSERT_TRUE(sizeObserver->valid().HasValue());
    // ## Confermation process with invalid ID
    {
        auto result = sizeObserver->confirmStorage(1);
        ASSERT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    }
    // ## Cancellation process with invalid ID
    {
        auto result = sizeObserver->cancelStorage(1);
        ASSERT_FALSE(result.HasValue());
        EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
    }
    // ## Second confermation with the same ID
    {
        auto rsvResult = sizeObserver->reserveStorage(256);
        ASSERT_TRUE(rsvResult.HasValue());
        resource_management::RsvIdT id = rsvResult.Value();
        auto cnfResult = sizeObserver->confirmStorage(id);
        ASSERT_TRUE(cnfResult.HasValue());
        cnfResult = sizeObserver->confirmStorage(id);
        ASSERT_FALSE(cnfResult.HasValue());
        EXPECT_EQ(cnfResult.Error(), PerErrc::kExtInternal);
    }
    // ## Second cancellation with the same ID
    {
        auto rsvResult = sizeObserver->reserveStorage(256);
        ASSERT_TRUE(rsvResult.HasValue());
        resource_management::RsvIdT id = rsvResult.Value();
        auto cnfResult = sizeObserver->cancelStorage(id);
        ASSERT_TRUE(cnfResult.HasValue());
        cnfResult = sizeObserver->cancelStorage(id);
        ASSERT_FALSE(cnfResult.HasValue());
        EXPECT_EQ(cnfResult.Error(), PerErrc::kExtInternal);
    }
}

/// @brief API, Confirmation worked(increase)
///
TEST_F(SizeObserverUT, apiConfirmIncrease)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);
    // ## After ctor
    // ## Storage:512 (element: 0, filler: 512, backup: 0)
    EXPECT_EQ(sizeObserver->getStorageSize(), 512);
    EXPECT_EQ(sizeObserver->mStorageSize, 0);
    EXPECT_EQ(sizeObserver->mFillerSize, 512);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    ASSERT_TRUE(sizeObserver->valid().HasValue());
    // ## Reservation and confirmation process
    std::vector<resource_management::RsvIdT> id;
    {
        // Phase to make reservations
        // half of the minimum
        auto rsvResult = sizeObserver->reserveStorage(256);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 256);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one less than minimum
        rsvResult = sizeObserver->reserveStorage(255);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 511);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // equal to the minimum
        rsvResult = sizeObserver->reserveStorage(1);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 512);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one greater than minimum
        rsvResult = sizeObserver->reserveStorage(1);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 513);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // half of the maximum
        rsvResult = sizeObserver->reserveStorage(255);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 768);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one less than maximum
        rsvResult = sizeObserver->reserveStorage(255);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 1023);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // equal to the maximum
        rsvResult = sizeObserver->reserveStorage(1);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 1024);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one greater than maximum
        rsvResult = sizeObserver->reserveStorage(1);
        ASSERT_FALSE(rsvResult.HasValue());
        EXPECT_EQ(rsvResult.Error(), PerErrc::kOutOfStorageSpace);
        auto rsvnum = id.size();
        EXPECT_EQ(sizeObserver->mRsvId, rsvnum + 1);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 1024);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);

        // Phase to make confirmations
        auto idx { 0 };
        // half of the minimum
        auto cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 256);
        EXPECT_EQ(sizeObserver->mFillerSize, 256);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 768);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one less than minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 511);
        EXPECT_EQ(sizeObserver->mFillerSize, 1);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 513);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // equal to the minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 512);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 512);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one greater than minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 513);
        EXPECT_EQ(sizeObserver->mStorageSize, 513);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 511);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // 3/4 of the maximum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 768);
        EXPECT_EQ(sizeObserver->mStorageSize, 768);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 256);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // one less than maximum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 1023);
        EXPECT_EQ(sizeObserver->mStorageSize, 1023);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 1);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        // equal to the maximum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 1024);
        EXPECT_EQ(sizeObserver->mStorageSize, 1024);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_TRUE(sizeObserver->mRsvMap.empty());
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    }
}

/// @brief API, Confirmation worked(decrease)
///
TEST_F(SizeObserverUT, apiConfirmDecrease)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = max + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);
    // ## After ctor
    // ## Storage:512 (element: 0, filler: 512, backup: 0)
    EXPECT_EQ(sizeObserver->getStorageSize(), 1024);
    EXPECT_EQ(sizeObserver->mStorageSize, 1024);
    EXPECT_EQ(sizeObserver->mFillerSize, 0);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    ASSERT_TRUE(sizeObserver->valid().HasValue());
    // ## Reservation and confirmation process
    std::vector<resource_management::RsvIdT> id;
    {
        // Phase to make reservations
        // 3/4 of the maximum
        auto rsvResult = sizeObserver->reserveStorage(-256);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 256);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one greater than minimum
        rsvResult = sizeObserver->reserveStorage(-255);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 511);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // equal to the minimum
        rsvResult = sizeObserver->reserveStorage(-1);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 512);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one less than minimum
        rsvResult = sizeObserver->reserveStorage(-1);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 513);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // half of the minimum
        rsvResult = sizeObserver->reserveStorage(-255);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 768);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one greater than zero
        rsvResult = sizeObserver->reserveStorage(-255);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 1023);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // equal to zero
        rsvResult = sizeObserver->reserveStorage(-1);
        ASSERT_TRUE(rsvResult.HasValue());
        id.push_back(rsvResult.Value());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 1024);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one less than zero
        rsvResult = sizeObserver->reserveStorage(-1);
        ASSERT_FALSE(rsvResult.HasValue());
        EXPECT_EQ(rsvResult.Error(), PerErrc::kOutOfStorageSpace);
        auto rsvnum = id.size();
        EXPECT_EQ(sizeObserver->mRsvId, rsvnum + 1);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 1024);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);

        // Phase to make confirmations
        auto idx { 0 };
        // 3/4 of the maximum
        auto cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 768);
        EXPECT_EQ(sizeObserver->mStorageSize, 768);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 768);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one greater than minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 513);
        EXPECT_EQ(sizeObserver->mStorageSize, 513);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 513);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // equal to the minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 512);
        EXPECT_EQ(sizeObserver->mFillerSize, 0);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 512);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one less than minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 511);
        EXPECT_EQ(sizeObserver->mFillerSize, 1);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 511);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // half of the minimum
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 256);
        EXPECT_EQ(sizeObserver->mFillerSize, 256);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 256);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // one greater than zero
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 1);
        EXPECT_EQ(sizeObserver->mFillerSize, 511);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), rsvnum - idx);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 1);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        // equal to zero
        cnfResult = sizeObserver->confirmStorage(id[idx++]);
        ASSERT_TRUE(cnfResult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 0);
        EXPECT_EQ(sizeObserver->mFillerSize, 512);
        EXPECT_TRUE(sizeObserver->mRsvMap.empty());
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    }
}

/// @brief API, Cancellation worked
///
TEST_F(SizeObserverUT, apiCancel)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 256;
    uint32_t initStorageSize = 256 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);
    // ## After ctor
    // ## Storage:512 (element: 0, filler: 512, backup: 0)
    EXPECT_EQ(sizeObserver->getStorageSize(), 512);
    EXPECT_EQ(sizeObserver->mStorageSize, 256);
    EXPECT_EQ(sizeObserver->mFillerSize, 256);
    EXPECT_TRUE(sizeObserver->mRsvMap.empty());
    EXPECT_EQ(sizeObserver->mRsvId, 1);
    EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
    EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    ASSERT_TRUE(sizeObserver->valid().HasValue());
    // ## Reservation and cancellation process
    {
        auto rsvResult = sizeObserver->reserveStorage(256);
        ASSERT_TRUE(rsvResult.HasValue());
        resource_management::RsvIdT id1 = rsvResult.Value();
        rsvResult = sizeObserver->reserveStorage(-256);
        ASSERT_TRUE(rsvResult.HasValue());
        resource_management::RsvIdT id2 = rsvResult.Value();
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 256);
        EXPECT_EQ(sizeObserver->mFillerSize, 256);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), 2);
        EXPECT_EQ(sizeObserver->mRsvId, 3);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 256);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 256);
        auto cancelresult = sizeObserver->cancelStorage(id1);
        ASSERT_TRUE(cancelresult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 256);
        EXPECT_EQ(sizeObserver->mFillerSize, 256);
        EXPECT_EQ(sizeObserver->mRsvMap.size(), 1);
        EXPECT_EQ(sizeObserver->mRsvId, 3);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 256);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
        cancelresult = sizeObserver->cancelStorage(id2);
        ASSERT_TRUE(cancelresult.HasValue());
        EXPECT_EQ(sizeObserver->getStorageSize(), 512);
        EXPECT_EQ(sizeObserver->mStorageSize, 256);
        EXPECT_EQ(sizeObserver->mFillerSize, 256);
        EXPECT_TRUE(sizeObserver->mRsvMap.empty());
        EXPECT_EQ(sizeObserver->mRsvId, 3);
        EXPECT_EQ(sizeObserver->mReservedSizeNegative, 0);
        EXPECT_EQ(sizeObserver->mReservedSizePositive, 0);
    }
}

/// @brief reset
///
TEST_F(SizeObserverUT, reset)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);

    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NO_THROW(sizeObserver->reset());
}

/// @brief registerReservation RsvId increment overflow failed
///
TEST_F(SizeObserverUT, registerReservationRsvIdOverflow)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);

    sizeObserver->mRsvId = std::numeric_limits<uint16_t>::max();
    auto registerResult = sizeObserver->registerReservation(256);
    EXPECT_EQ(registerResult.HasValue(), false);
    EXPECT_EQ(registerResult.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

/// @brief registerReservation ReservedSize add overflow failed
///
TEST_F(SizeObserverUT, registerReservationReservedSizeAddOverflow)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);

    sizeObserver->mReservedSizePositive = std::numeric_limits<int64_t>::max();
    auto registerResult = sizeObserver->registerReservation(256);
    EXPECT_EQ(registerResult.HasValue(), false);
    EXPECT_EQ(registerResult.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

/// @brief registerReservation ReservedSize sub overflow failed
///
TEST_F(SizeObserverUT, registerReservationReservedSizeSubOverflow)
{
    // preparation
    uint32_t min = 512;
    uint32_t max = 1024;
    uint32_t initFillFileSize = 0;
    uint32_t initStorageSize = 0 + initFillFileSize;
    uint32_t workTransactionDirSize = 0;
    setConfig(min, max);
    setElmHelper();
    setStandard();
    setFileSysHelper(initStorageSize, workTransactionDirSize, initFillFileSize);
    // processing
    config::FileStorage mockedStorageCfg { utils::mocked };
    auto sizeObserver = resource_management::makeSizeObserver(mockedStorageCfg);
    EXPECT_NE(sizeObserver, nullptr);

    sizeObserver->mReservedSizeNegative = std::numeric_limits<int64_t>::max();
    auto registerResult = sizeObserver->registerReservation(-256);
    EXPECT_EQ(registerResult.HasValue(), false);
    EXPECT_EQ(registerResult.Error(), ara::per::PerErrc::kExtArithmeticOverflow);
}

}  //namespace size_obsv_ut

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
    testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
