/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/ccrc_factory.h"
#include "utils/icrc.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/string.h"

#include "tests/mocks/mock_crc.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <memory>
#include <string>

using ara::per::PerErrc;

// Mock-class for all functions that shall be mocked but cannot directly be mocked
class CMyMocks
{
public:
    CMyMocks() {};
    ~CMyMocks() {};

    MOCK_METHOD0(mock_crc, uint32_t());
    MOCK_METHOD0(mock_is_open, bool());
    MOCK_METHOD0(mock_bad, bool());
    MOCK_METHOD0(mock_close, void());
    MOCK_METHOD0(mock_getline, std::string());
    MOCK_METHOD1(mock_op_ltlt, void(uint32_t));
    MOCK_METHOD1(mock_op_ltlt_str, void(ara::core::String&));
    MOCK_METHOD0(mock_create, ara::core::Result<std::shared_ptr<CICrc>>());
};

// Ptr to the Mock-class so it can be used from the stubs (direct replacement that calls the mock)
static CMyMocks* myMock_ptr;

std::shared_ptr<MockCrc> m_crcptr = std::make_shared<MockCrc>();

// Implement CCrcFactory as it shall return our Mock-CRC
namespace utils
{

CCrcFactory::~CCrcFactory()
{ }

ara::core::Result<std::shared_ptr<CICrc>>
CCrcFactory::create(std::size_t, CrcAlgo)
{
    return myMock_ptr->mock_create();
}

}  // namespace utils

// Stubs for used classes - the functions call the mocks in the Mock-class
namespace std
{
class StubIfstream
{
public:
    StubIfstream(const std::string& __s)
    {
        (void)__s;
    }

    bool
    is_open()
    {
        return myMock_ptr->mock_is_open();
    }

    void
    close()
    {
        myMock_ptr->mock_close();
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
        return myMock_ptr->mock_is_open();
    }

    bool
    bad()
    {
        return myMock_ptr->mock_bad();
    }

    void
    close()
    {
        myMock_ptr->mock_close();
    }
};
}  // namespace std

std::StubOfstream&
operator<<(std::StubOfstream& stream, uint32_t u32)
{
    myMock_ptr->mock_op_ltlt(u32);
    return stream;
}

std::StubOfstream&
operator<<(std::StubOfstream& stream, ara::core::String str)
{
    myMock_ptr->mock_op_ltlt_str(str);
    return stream;
}

void
stub_getline(std::StubIfstream& stream, std::string& str)
{
    (void)stream;
    str = myMock_ptr->mock_getline();
}

#define private public
#include "update_and_install/VersionFileHandler.h"
#undef private

// redefine the real classes/functions to the Mock/Stub-versions
#define ifstream StubIfstream
#define ofstream StubOfstream
#define getline stub_getline

// Include the file itself to make certain modifications for testing...
#include "update_and_install/VersionFileHandler.cpp"

#undef ifstream
#undef ofstream

using ::testing::_;
using ::testing::InSequence;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArgPointee;

using update_and_install::IVersionFileHandler;
using update_and_install::make_sharedVersionFileHandler;

// File to use to read/write the version number
const ara::core::String testVersionFile = "/tmp/testVersionFile";

class VersionFileHandlerTest : public ::testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        myMock_ptr = new CMyMocks();
    }

    static void
    TearDownTestCase()
    {
        delete myMock_ptr;
        m_crcptr.reset();
    }

protected:
    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations((void*)(myMock_ptr));
        Mock::VerifyAndClearExpectations((void*)(m_crcptr.get()));
    }
};

/// \brief Test make_sharedVersionFileHandler/Constructor with not existing file
TEST_F(VersionFileHandlerTest, make_shared_noFile)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);

    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_FALSE(testVFH->getVersionFileAvailable());
    EXPECT_STREQ("0.0.0-0", testVFH->getSoftwareClusterVersionString().c_str());
    EXPECT_STREQ("0.0.0-0", testVFH->getExecutableVersionString().c_str());
}

/// \brief Test make_sharedVersionFileHandler/Constructor with CRC in file being not a number
TEST_F(VersionFileHandlerTest, make_shared_File_CRC_noNum)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("1.2.3.4"));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("5.6.7.8"));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("ghik"));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);

        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtGeneric)));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);

    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_TRUE(testVFH->getVersionFileAvailable());
    EXPECT_STREQ("invalid", testVFH->getSoftwareClusterVersionString().c_str());
    EXPECT_STREQ("invalid", testVFH->getExecutableVersionString().c_str());
}

/// \brief Test make_sharedVersionFileHandler/Constructor with CRC in file being wrong
TEST_F(VersionFileHandlerTest, make_shared_File_CRC_invalid)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("1.2.3.4"));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("5.6.7.8"));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("1234"));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);

        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(4321u)));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);

    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_TRUE(testVFH->getVersionFileAvailable());
    EXPECT_STREQ("invalid", testVFH->getSoftwareClusterVersionString().c_str());
    EXPECT_STREQ("invalid", testVFH->getExecutableVersionString().c_str());
}

/// \brief Test make_sharedVersionFileHandler/Constructor (successful case)
TEST_F(VersionFileHandlerTest, make_shared_success)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("1.2.3.4"));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("5.6.7.8"));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("1234"));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);

        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1234u)));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);

    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_TRUE(testVFH->getVersionFileAvailable());
    EXPECT_STREQ("1.2.3.4", testVFH->getSoftwareClusterVersionString().c_str());
    EXPECT_STREQ("5.6.7.8", testVFH->getExecutableVersionString().c_str());
}

/// \brief Test setSoftwareClusterVersionString
TEST_F(VersionFileHandlerTest, set_SWC)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);

    ASSERT_NE(testVFH.get(), nullptr);

    testVFH->setSoftwareClusterVersionString("56.11.99.23");

    EXPECT_FALSE(testVFH->getVersionFileAvailable());
    EXPECT_STREQ("56.11.99.23", testVFH->getSoftwareClusterVersionString().c_str());
    EXPECT_STREQ("0.0.0-0", testVFH->getExecutableVersionString().c_str());
}

/// \brief Test setExecutableVersionString
TEST_F(VersionFileHandlerTest, set_Exec)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);

    ASSERT_NE(testVFH.get(), nullptr);

    testVFH->setExecutableVersionString("13554.99876.12.666");

    EXPECT_FALSE(testVFH->getVersionFileAvailable());
    EXPECT_STREQ("0.0.0-0", testVFH->getSoftwareClusterVersionString().c_str());
    EXPECT_STREQ("13554.99876.12.666", testVFH->getExecutableVersionString().c_str());
}

/// \brief Test save with failing to open file
TEST_F(VersionFileHandlerTest, save_File_problem)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));

        // save
        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);
    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_FALSE(testVFH->getVersionFileAvailable());

    testVFH->save();

    EXPECT_FALSE(testVFH->getVersionFileAvailable());
}

/// \brief Test save with failing to calculate CRC (create crc-Object fails)
TEST_F(VersionFileHandlerTest, save_CRC_invalid1)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));

        // save 1 (create crc fails)
        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtGeneric)));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);
    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_FALSE(testVFH->getVersionFileAvailable());

    testVFH->save();
    EXPECT_FALSE(testVFH->getVersionFileAvailable());
}

/// \brief Test save with failing to calculate CRC (crc calculation fails)
TEST_F(VersionFileHandlerTest, save_CRC_invalid2)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtGeneric)));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);
    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_FALSE(testVFH->getVersionFileAvailable());

    testVFH->save();
    EXPECT_FALSE(testVFH->getVersionFileAvailable());
}

/// \brief Test save with failing to open write to file
TEST_F(VersionFileHandlerTest, save_File_bad)
{
    {
        InSequence dummy;
        ara::core::String swc_vers = "1.2.3.4";
        ara::core::String exec_vers = "5.6.7.8";

        // make_shared/Constructor (success)
        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return(swc_vers.c_str()));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return(exec_vers.c_str()));
        EXPECT_CALL(*myMock_ptr, mock_getline()).WillOnce(Return("1234"));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);
        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1234u)));

        // save
        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1234u)));

        EXPECT_CALL(*myMock_ptr, mock_op_ltlt_str(swc_vers)).Times(1);
        EXPECT_CALL(*myMock_ptr, mock_op_ltlt_str(exec_vers)).Times(1);
        EXPECT_CALL(*myMock_ptr, mock_op_ltlt(1234u)).Times(1);

        EXPECT_CALL(*myMock_ptr, mock_bad()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);
    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_TRUE(testVFH->getVersionFileAvailable());

    testVFH->save();

    EXPECT_FALSE(testVFH->getVersionFileAvailable());
}

/// \brief Test save (successful)
TEST_F(VersionFileHandlerTest, save_successful)
{
    {
        InSequence dummy;

        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(false));

        // save
        EXPECT_CALL(*myMock_ptr, mock_is_open()).WillOnce(Return(true));
        EXPECT_CALL(*myMock_ptr, mock_create())
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(m_crcptr)));
        EXPECT_CALL(*m_crcptr, calc(_, _, _)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(9752u)));
        ara::core::String swc_vers = "0.0.0-0";
        ara::core::String exec_vers = "0.0.0-0";
        EXPECT_CALL(*myMock_ptr, mock_op_ltlt_str(swc_vers)).Times(1);
        EXPECT_CALL(*myMock_ptr, mock_op_ltlt_str(exec_vers)).Times(1);
        EXPECT_CALL(*myMock_ptr, mock_op_ltlt(9752u)).Times(1);
        EXPECT_CALL(*myMock_ptr, mock_bad()).WillOnce(Return(false));
        EXPECT_CALL(*myMock_ptr, mock_close()).Times(1);
    }

    std::shared_ptr<IVersionFileHandler> testVFH = make_sharedVersionFileHandler(testVersionFile);
    ASSERT_NE(testVFH.get(), nullptr);
    EXPECT_FALSE(testVFH->getVersionFileAvailable());

    testVFH->save();

    EXPECT_TRUE(testVFH->getVersionFileAvailable());
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
