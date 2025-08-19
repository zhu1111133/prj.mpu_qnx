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
/// @brief     Unit test for OutputStream class
/// @author    VRTE security team
/// @copyright 2022
///

#include "util/OutputStream.hpp"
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

/// @brief Unit Test of class OutputStream
///
/// @defgroup OutputStream_Unit_Test KeySlot Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: OutputStream Unit Test
///      :id: TS_UNIT_OUTPUTSTREAM
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_OUTPUTSTREAM
///
///      **Test Scope**
///
///      | OutputStream just hides std::ifstream. it cannot be unit tested. an
///        integration test is necessary for this. the goal of this UT is to reach the coverage.
///
///      **Test Design**
///
///      Google test with interfaces for class OutputStream.
///      Private methods are tested indirectly, as public methods get tested.
///      All dependencies have been mocked.
///
/// @endverbatim
class OutputStream_UT : public ::testing::Test
{
public:
protected:
    std::shared_ptr<OutputStream> m_outputStream; // class under test

    virtual void SetUp()
    {
        const std::string& filename = "file.bin";
        std::ios_base::openmode mode = OutputStream::binary;
        m_outputStream = std::make_shared<OutputStream>(filename, mode);
    }
    virtual void TearDown()
    {
        // nothing to tear down , all are smart ptrs !
    }
};

// test strategy for UT :  OutputStream just hides std::ifstream. it cannot be unit tested. an
// integration test is necessary for this. the goal of this UT is to reach the coverage.

/**************************** Test cases for Update *****************************/
TEST_F(OutputStream_UT, only_coverage)
{
    m_outputStream->good();
    std::array<char, 2> buffer = {0x33, 0x66};
    m_outputStream->write(buffer.data(), buffer.size());
    auto fail = !(*m_outputStream);
    std::cout << "operator!() " << fail << std::endl;
    
    if((*m_outputStream))
    {
         std::cout << "operator bool() " << std::endl;
    }
}

} // namespace test
} // namespace util
} // namespace crypto
} // namespace svc
