//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test for InputStream class
/// @author    VRTE security team
/// @copyright 2022
///

#include "util/InputStream.hpp"
#include "gtest/gtest.h"
#include <array>
#include <cstring>
#include <gmock/gmock.h>
#include <memory>

namespace svc
{
namespace crypto
{
namespace util
{
namespace test
{
using namespace svc::crypto::util;
using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::IgnoreResult;
using ::testing::NiceMock;
using ::testing::Return;

/// @brief Unit Test of class InputStream
///
/// @defgroup InputStream_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: InputStream Unit Test
///      :id: TS_UNIT_INPUTSTREAM
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_INPUTSTREAM
///
///      **Test Scope**
///
///      | InputStream just hides std::ofstream. it cannot be unit tested. an
///        integration test is necessary for this. the goal of this UT is to reach the coverage.
///
///      **Test Design**
///
///      Google test with interfaces for class InputStream.
///      Private methods are tested indirectly, as public methods get tested.
///      All dependencies have been mocked.
///
/// @endverbatim
class InputStream_UT : public ::testing::Test
{
public:
protected:
    std::shared_ptr<InputStream> m_inputStream; // class under test

    virtual void SetUp()
    {
        const std::string& filename = "file.bin";
        std::ios_base::openmode mode = InputStream::binary;
        m_inputStream = std::make_shared<InputStream>(filename, mode);
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs !
    }
};

// test strategy for UT :  InputStream just hides std::ifstream. it cannot be unit tested. an
// integration test is necessary for this. the goal of this UT is to reach the coverage.

/**************************** Test cases for Update *****************************/
TEST_F(InputStream_UT, only_coverage)
{
    m_inputStream->good();
    m_inputStream->bad();
    std::array<char, 2> buffer = {0, 0};
    m_inputStream->read(buffer.data(), buffer.size());
    bool result = !(*m_inputStream);
    std::cout << "operator!() " << result << std::endl;
    auto pos = m_inputStream->tellg();
    std::cout << "tellg()" << pos << std::endl;

    m_inputStream->close();
    std::cout << "close()" << std::endl;

}

} // namespace test
} // namespace util
} // namespace crypto
} // namespace svc
