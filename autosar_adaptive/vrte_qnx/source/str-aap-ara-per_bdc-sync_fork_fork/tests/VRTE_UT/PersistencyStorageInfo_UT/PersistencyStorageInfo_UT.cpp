/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_environment.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"
#include "utils/ccrc_factory.h"

#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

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
    MOCK_METHOD1(mock_op_ltlt_strv, void(ara::core::StringView&));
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

std::StubOfstream&
operator<<(std::StubOfstream& stream, ara::core::StringView str)
{
    myMockPtr->mock_op_ltlt_strv(str);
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

#define private public
#include "persistency/persistency_storage_info.h"
#undef numeric_limits
#undef private

// redefine the real classes/functions to the Mock/Stub-versions
#define fstream StubIfstream
#define ofstream StubOfstream
#define getline stub_getline

#include "persistency/persistency_storage_info.cpp"

#undef fstream
#undef ofstream

using namespace persistency;
using namespace config;
using namespace std;

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

// Implement CCrcFactory as it shall return our Mock-CRC
namespace utils
{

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

std::shared_ptr<utils::StubCrc> mCrcPtr = std::make_shared<utils::StubCrc>();

//--------------------------Test data -----------------------------------
// File to use to read/write the storages list

// uri path of persistency Storages
utils::pmr::String mFS1Path = "tmp/shared/str-aap-ara-per/FS1";
ara::core::StringView mFS1PathSV = mFS1Path;
ara::core::StringView mFS2PathSV = "tmp/shared/str-aap-ara-per/FS2";
ara::core::StringView mKVS1PathSV = "tmp/shared/str-aap-ara-per/KVS1";

// storage's instanceName(portName/processName)
auto uriFS1 = ara::core::InstanceSpecifier("File_R_Port1/persistency_demo");
auto uriFS2 = ara::core::InstanceSpecifier("File_R_Port2/persistency_demo");
auto uriKVS1 = ara::core::InstanceSpecifier("KVS_R_Port1/persistency_demo");
auto uriKVS2 = ara::core::InstanceSpecifier("KVS_R_Port2/persistency_demo");

utils::pmr::String executableVersionNo = "1.0.0.0";
utils::pmr::String storageVersionNo = "1.0.1.0";

//***************************************************************************************************

// Test class
class PersistencyStorageInfoTest : public ::testing::Test
{
public:
    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        myMockPtr = new CMyMocks();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
    }

    static void
    TearDownTestSuite()
    {
        delete myMockPtr;
        mCrcPtr.reset();
        delete mockFileSystemHelperPtr;
        GLOBAL_MEM::get().deinitialize();
    }

    config::FileStorage mockedFileStorage { utils::mocked };
    config::KeyValueStorage mockedKeyValueStorage { utils::mocked };

protected:
    void
    SetUp() override
    {
        mockEnvironmentPtr = std::make_unique<MockEnvironment>();
        mockWorkTransactionPtr = new MockWorkTransaction();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations((void*)(myMockPtr)));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations((void*)(mCrcPtr.get())));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockEnvironmentPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockWorkTransactionPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        mockEnvironmentPtr.reset();
        delete mockWorkTransactionPtr;
        mockConfigConfigPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
    };
};

namespace pers_stor_ut
{

/// @brief Unit Tests of the Persistency Storage Info class implementation
///
/// @page PersStoreUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersStor_UT
///      :id: TS_UT_PERSSTOR
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Persistency Storage Info Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief Test getStorageListHandle return error when dir creation failed
TEST_F(PersistencyStorageInfoTest, getStorageListHandle_dirCreation_fail_test)
{
    // mock calls required in getStorageListHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).Times(1).WillOnce(Return("test/uri"));
    ara::core::String processName("persistency_demo");
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return(processName.c_str()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_FALSE(storageListHandleRes);
}

/// @brief Test getStorageListHandle return error when dir creation succeeded
TEST_F(PersistencyStorageInfoTest, getStorageListHandle_dirCreation_success_test)
{
    // mock calls required in getStorageListHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).Times(1).WillOnce(Return("test/uri"));
    ara::core::String processName("persistency_demo");
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return(processName.c_str()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_)).Times(1).WillOnce(Return(FileSystemHelper::FileType::E_NO_EXISTS));
    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(true));

    // mock calls required in syncListToStorage
    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal)));
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_FALSE(storageListHandleRes);
}

/// @brief Test getStorageListHandle return error when crcfactory fails
TEST_F(PersistencyStorageInfoTest, getStorageListHandle_crcfactory_fail_test)
{
    // mock calls required in getStorageListHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).Times(1).WillOnce(Return("test/uri"));
    ara::core::String processName("persistency_demo");
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return(processName.c_str()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(1)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));

    // mock calls required in syncListToStorage
    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal)));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_FALSE(storageListHandleRes);
}

/// @brief Test getStorageListHandle return error when loadListFromStorage fails
TEST_F(PersistencyStorageInfoTest, getStorageListHandle_loadListFromStorage_fail_test)
{
    // mock calls required in getStorageListHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).Times(1).WillOnce(Return("test/uri"));
    ara::core::String processName("persistency_demo");
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return(processName.c_str()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(1)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));

    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mCrcPtr)));

    // mock calls required in loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_FALSE(storageListHandleRes);
}

/// @brief Test getStorageListHandle successful
TEST_F(PersistencyStorageInfoTest, getStorageListHandle_success_test)
{
    // mock calls required in getStorageListHandle
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).Times(1).WillOnce(Return("test/uri"));
    ara::core::String processName("persistency_demo");
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).Times(1).WillOnce(Return(processName.c_str()));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(1)
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY));

    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(mCrcPtr)));

    // mock calls required in loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,1.0.1.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
}

/// @brief Test setStorageInfo successful
TEST_F(PersistencyStorageInfoTest, setStorageInfo_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set a storage info to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // check if storage info is present in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist);
}

/// @brief Test hasStorageInfo successful and fail check
TEST_F(PersistencyStorageInfoTest, hasStorageInfo_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();
    ASSERT_TRUE(storageListHandleRes);

    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // check if stored element is present in Map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist.Value());

    // check any random elementnot present  in Map
    ara::core::InstanceSpecifier falseVal("FalseValue");
    checkElementexist = pStorageListHandle->hasStorageInfo(falseVal);
    ASSERT_FALSE(checkElementexist.Value());
}

/// @brief Test getStorageVersion returns error when called on nonexisiting uri
TEST_F(PersistencyStorageInfoTest, getStorageVersion_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // get storage Version of stored storage element
    auto getStorageVersion = pStorageListHandle->getStorageVersion(ara::core::InstanceSpecifier("randomVal"));
    ASSERT_FALSE(getStorageVersion);
}

/// @brief Test getStorageVersion successful
TEST_F(PersistencyStorageInfoTest, getStorageVersion_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // check if element is stored in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist);
    ASSERT_TRUE(checkElementexist.Value());

    // get storage Version of stored storage element
    auto getStorageVersion = pStorageListHandle->getStorageVersion(uriFS1);
    ASSERT_TRUE(getStorageVersion);
    utils::pmr::String storageVersion { getStorageVersion.Value() };
    ASSERT_EQ(storageVersion, storageVersionNo);
}

/// @brief Test getExecVersion returns error when called on nonexisiting uri
TEST_F(PersistencyStorageInfoTest, getExecVersion_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // get storage Version of stored storage element
    auto getExecVersionRes = pStorageListHandle->getExecVersion(ara::core::InstanceSpecifier("randomVal"));
    ASSERT_FALSE(getExecVersionRes);
}

/// @brief Test getExecVersion successful
TEST_F(PersistencyStorageInfoTest, getExecVersion_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // check if element is stored in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist);
    ASSERT_TRUE(checkElementexist.Value());

    // get executable version of stored element
    auto getExecVersion = pStorageListHandle->getExecVersion(uriFS1);
    ASSERT_TRUE(getExecVersion);
    utils::pmr::String execVersion { getExecVersion.Value() };
    ASSERT_EQ(execVersion, executableVersionNo);
}

/// @brief Test getUri returns error when called on nonexisiting uri
TEST_F(PersistencyStorageInfoTest, getUri_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // get storage Version of stored storage element
    auto getUriRes = pStorageListHandle->getUri(ara::core::InstanceSpecifier("randomVal"));
    ASSERT_FALSE(getUriRes);
}

/// @brief Test getUri successful
TEST_F(PersistencyStorageInfoTest, getUri_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set a storage element to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // check if element is stored in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist);
    ASSERT_TRUE(checkElementexist.Value());
    // get uri path of stored storage element
    auto geturipath = pStorageListHandle->getUri(uriFS1);
    ASSERT_TRUE(geturipath);
    ASSERT_EQ(geturipath.Value(), mFS1Path);
}

/// @brief Test remove successful
TEST_F(PersistencyStorageInfoTest, remove_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // check if element(uriFS1) is present in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist.Value());

    // remove element(uriFS1) from map
    auto checkRemove = pStorageListHandle->remove(uriFS1);

    // check if element(uriFS1) is present in map after remove
    checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_FALSE(checkElementexist.Value());
}

/// @brief Test syncListToStorage returns error when file creation fails
TEST_F(PersistencyStorageInfoTest, syncListToStorage_fileCreation_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when pos over flow
TEST_F(PersistencyStorageInfoTest, syncListToStorage_pos_over_flow_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    auto temp = pStorageListHandle->installedStoragesFileName;
    pStorageListHandle->installedStoragesFileName = "invalidpath";
    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
    pStorageListHandle->installedStoragesFileName = temp;
}

/// @brief Test syncListToStorage returns error when transaction for powerfail safe fails
TEST_F(PersistencyStorageInfoTest, syncListToStorage_transaction_Start_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_NO_EXISTS));

    EXPECT_CALL(*mockFileSystemHelperPtr, createRecursive(_, _, _)).Times(1).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when file is_open fails
TEST_F(PersistencyStorageInfoTest, syncListToStorage_IsOpen_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when crcCalc fails
TEST_F(PersistencyStorageInfoTest, syncListToStorage_crcCal_fail_test)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock_calls for syncListToStorage

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    EXPECT_CALL(*mockWorkTransactionPtr, Rollback()).Times(1).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when crcCalc fails
TEST_F(PersistencyStorageInfoTest, syncListToStorage_crcCal_fail_test_RollBackDoesNotWork)
{
    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock_calls for syncListToStorage

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    EXPECT_CALL(*mockWorkTransactionPtr, Rollback()).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage returns error when filestream fails while writing
TEST_F(PersistencyStorageInfoTest, syncListToStorage_filestream_fail_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock calls required in syncListToStorage

    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_strv(testSeparator)).Times(4);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(executableVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));

    EXPECT_CALL(*mockWorkTransactionPtr, Rollback()).Times(1).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test syncListToStorage successful
TEST_F(PersistencyStorageInfoTest, syncListToStorage_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_strv(testSeparator)).Times(4);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(executableVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_TRUE(syncRes);
}

/// @brief Test syncListToStorage transaction commit fails
TEST_F(PersistencyStorageInfoTest, syncListToStorage_test_transactionCommitFails)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // get List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_strv(testSeparator)).Times(4);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(executableVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(false));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_FALSE(syncRes);
}

/// @brief Test loadListfromStorage returns error when file is not yet created
TEST_F(PersistencyStorageInfoTest, loadListfromStorage_IsOpen_fail_test)
{
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));

    // load map from file storage
    auto loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_TRUE(loadListRes);
}

/// @brief Test loadListfromStorage returns error when data read is not proper
TEST_F(PersistencyStorageInfoTest, loadListfromStorage_ImproperData_fail_test)
{
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // load map from file storage
    auto loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadListfromStorage returns error when crcCalc fails
TEST_F(PersistencyStorageInfoTest, loadListfromStorage_crcCalc_fail_test)
{
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,1.0.1.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // load map from file storage
    auto loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadListfromStorage returns error when crcMissMatch occurred
TEST_F(PersistencyStorageInfoTest, loadListfromStorage_crcMissMatch_test)
{
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,1.0.1.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(64u)));

    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // load map from file storage
    auto loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_FALSE(loadListRes);
}

/// @brief Test loadListfromStorage successful
TEST_F(PersistencyStorageInfoTest, loadListfromStorage_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage element(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock calls required in syncListToStorage
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_DIRECTORY))
        .WillOnce(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_strv(testSeparator)).Times(4);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(executableVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());
    EXPECT_CALL(*mockWorkTransactionPtr, Start()).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(1).WillOnce(Return(true));

    // sync map to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_TRUE(syncRes);

    // check if element(uriFS1) is present in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist.Value());

    // remove element(uriFS1) from map
    auto checkRemove = pStorageListHandle->remove(uriFS1);

    // check if element(uriFS1) is present in map after remove
    checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_FALSE(checkElementexist.Value());

    // mock calls required in loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,1.0.1.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // load map from file storage
    auto loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_TRUE(loadListRes);

    // check if element(uriFS1) is present in map
    checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist.Value());
}

/// @brief Test getAllListKeys successful
TEST_F(PersistencyStorageInfoTest, getAllListKeys_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris())
        .Times(2)
        .WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)))
        .WillOnce(Return(Span<const StringView>(&mFS2PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillRepeatedly(ReturnRef(uriFS1));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mKVS1PathSV, 1)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, specifier()).WillRepeatedly(ReturnRef(uriKVS1));

    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set storage element (uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // set storage element (uriFS2) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // set storage element (uriKVS1) to map
    pStorageListHandle->setStorageInfo(mockedKeyValueStorage, executableVersionNo, storageVersionNo);

    // get all the map keys stored
    // check  returned vector is not empty
    auto getAllElements = pStorageListHandle->getAllListKeys();
    ASSERT_FALSE(getAllElements.Value().empty());

    // remove all stored elements from maps
    auto checkRemove = pStorageListHandle->clear();

    // get all the map keys stored
    // check  returned vector is empty
    getAllElements = pStorageListHandle->getAllListKeys();
    ASSERT_TRUE(getAllElements.Value().empty());
}

/// @brief Test updating Existing List with new data
TEST_F(PersistencyStorageInfoTest, listUpdate_test)
{
    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&mFS1PathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    // mock calls required in syncListToStorage and loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(2222u)));

    // get the List Handle
    auto storageListHandleRes = PersistencyStorageInfo::getStorageListHandle();

    ASSERT_TRUE(storageListHandleRes);
    auto pStorageListHandle = storageListHandleRes.Value();

    // set an storage info(uriFS1) to map
    pStorageListHandle->setStorageInfo(mockedFileStorage, executableVersionNo, storageVersionNo);

    // mock calls for syncListToStorage
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    utils::pmr::String mapkey(uriFS1.ToString());
    ara::core::StringView testSeparator(",");

    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_strv(testSeparator)).Times(4);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(executableVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(storageVersionNo)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mFS1Path)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_u64(2222u)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    EXPECT_CALL(*mockWorkTransactionPtr, Start()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mockWorkTransactionPtr, Commit()).Times(2).WillOnce(Return(true)).WillOnce(Return(true));

    // sync List to filestorage
    auto syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_TRUE(syncRes);

    // check if element(uriFS1) is present in map
    auto checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist.Value());

    // mock call for loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDatastr("File_R_Port1/persistency_demo,1.0.0.0,1.0.1.0,tmp/shared/str-aap-ara-per/FS1,2222");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDatastr));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // load map from file storage
    auto loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_TRUE(loadListRes);

    // Check exec_version stored
    auto getExecutableVersionRes = pStorageListHandle->getExecVersion(uriFS1);
    ASSERT_TRUE(getExecutableVersionRes);
    utils::pmr::String executableVersion { getExecutableVersionRes.Value() };
    ASSERT_EQ(executableVersion, executableVersionNo);

    // Check swc_version stored
    auto getStorageVersionRes = pStorageListHandle->getStorageVersion(uriFS1);
    ASSERT_TRUE(getStorageVersionRes);
    ASSERT_EQ(getStorageVersionRes, storageVersionNo);

    // Check uriPath stored
    auto getUriPathRes = pStorageListHandle->getUri(uriFS1);
    ASSERT_TRUE(getUriPathRes);
    ASSERT_EQ(getUriPathRes, mFS1Path);

    //----------------------------------------------------

    // update the existing uri with new Values

    utils::pmr::String testexecVers("1.1.1.1");
    utils::pmr::String testswcVers("1.1.1.1");
    utils::pmr::String testuriPath("testpath");
    ara::core::StringView testuriPathSV(testuriPath);

    // mock calls required in setStorageInfo
    EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&testuriPathSV, 1)));
    EXPECT_CALL(*mockConfigFileStoragePtr, specifier()).WillOnce(ReturnRef(uriFS1));

    EXPECT_CALL(*myMockPtr, mock_calc(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(431u)));

    pStorageListHandle->setStorageInfo(mockedFileStorage, testexecVers, testswcVers);

    // mock call for syncListToStorage
    EXPECT_CALL(*mockConfigConfigPtr, centralStorageUri()).WillOnce(Return("test/uri"));
    EXPECT_CALL(*mockFileSystemHelperPtr, getFileType(_))
        .Times(2)
        .WillRepeatedly(Return(FileSystemHelper::FileType::E_IS_FILE));

    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    EXPECT_CALL(*myMockPtr, mock_clear()).WillOnce(Return());

    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(mapkey)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_strv(testSeparator)).Times(4);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(testexecVers)).Times(2);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_pmr_str(testuriPath)).Times(1);
    EXPECT_CALL(*myMockPtr, mock_op_ltlt_u64(431u)).Times(1);

    EXPECT_CALL(*myMockPtr, mock_flush()).WillOnce(Return());
    EXPECT_CALL(*myMockPtr, mock_fail()).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // sync updated map to filestorage
    syncRes = pStorageListHandle->syncListToStorage();
    ASSERT_TRUE(syncRes);

    // remove element(uriFS1) from map
    auto checkRemove = pStorageListHandle->remove(uriFS1);

    // check if element(uriFS1) is present in map after remove
    checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_FALSE(checkElementexist.Value());

    // mock call for loadListfromStorage
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(true));
    std::string testDataStr1("File_R_Port1/persistency_demo,1.1.1.1,1.1.1.1,testpath,431");
    EXPECT_CALL(*myMockPtr, mock_getline()).WillRepeatedly(Return(testDataStr1));
    EXPECT_CALL(*myMockPtr, mock_good()).Times(2).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_CALL(*myMockPtr, mock_close()).WillOnce(Return());

    // load map from file storage
    loadListRes = pStorageListHandle->loadListFromStorage();
    ASSERT_TRUE(loadListRes);

    // check if element(uriFS1) is present in map after remove
    checkElementexist = pStorageListHandle->hasStorageInfo(uriFS1);
    ASSERT_TRUE(checkElementexist.Value());

    // Check exec_version stored
    getExecutableVersionRes = pStorageListHandle->getExecVersion(uriFS1);
    ASSERT_TRUE(getExecutableVersionRes);
    ASSERT_EQ(getExecutableVersionRes, testexecVers);

    // Check swc_version stored
    getStorageVersionRes = pStorageListHandle->getStorageVersion(uriFS1);
    ASSERT_TRUE(getStorageVersionRes);
    ASSERT_EQ(getStorageVersionRes, testswcVers);

    // Check uriPath stored
    getUriPathRes = pStorageListHandle->getUri(uriFS1);
    ASSERT_TRUE(getUriPathRes);
    ASSERT_EQ(getUriPathRes, testuriPath);
}

/// @brief Test calculate crc with nullptr
TEST_F(PersistencyStorageInfoTest, calculateCrc32WithNullptr)
{
    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));
    PersistencyStorageInfo persistencyStorageInfo("test");
    utils::pmr::String data;
    persistencyStorageInfo.calculateCrc32(data);
}

/// @brief Test remove with empty map will be checked
TEST_F(PersistencyStorageInfoTest, removeEmptyMap)
{
    EXPECT_CALL(*myMockPtr, mock_create())
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    EXPECT_CALL(*myMockPtr, mock_is_open()).WillOnce(Return(false));
    PersistencyStorageInfo persistencyStorageInfo("test");
    ara::core::InstanceSpecifier instanceSpecifier("test");
    persistencyStorageInfo.remove(instanceSpecifier);
}

}  //namespace pers_stor_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
