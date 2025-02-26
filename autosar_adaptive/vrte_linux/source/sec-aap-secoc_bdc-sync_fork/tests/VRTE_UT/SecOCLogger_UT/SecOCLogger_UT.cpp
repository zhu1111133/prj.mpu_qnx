//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  |___/_/|_| /_/ /___/          well as the communication of its contents to others without
//                                explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for SecOCMAC class
/// @author    VRTE security team
/// @copyright 2021
///

#include "logging/SecOCLogger.hpp"
#include <gmock/gmock.h> //This is a standard header file required to utilize gtest features.
#include <gtest/gtest.h> //This is a standard header file required to utilize gmock features.
#include <memory>

using ::testing::Return;
using namespace bosch::vrte::sec;

/* * Fixture class of SecOCLogger
 *
 */
/// @brief Unit Test of SecOCLogger
///
/// @page SecOCLoggerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SecOCLogger Unit Test
///      :id: TS_SecOCLogger
///      :status: accepted
///      
///
///      **Test Scope**
///
///          This unit test case is to verify the functionality of SecOCLogger functions
///
///      **Test Design**
///
///          SecOCLogger is just a wrapper around ara::log::Logger methods. Functions will be
///          called, replacing trace&log by a mock. No exception shall be thrown.
///
///      **Test cases**
///
///      .. doxygenpage:: SecOCLoggerTestCases
///         :project: sec-aap-secoc
///
/// @endverbatim
/// @}
class SecOCLoggerFixture : public ::testing::Test
{
public:
protected:
    //   std::shared_ptr<ISecOCLogger>             m_utils_mock;
    //   LoadKeyStorageProviderMock               mockKSP;
    //   std::unique_ptr<KeyStorageProviderMock>  mKeyStorageProvider;
    //   std::unique_ptr<KeySlotMock>             mKeySlot;
    //   std::unique_ptr<CryptoProviderMock>      mCryptoProvider;
    //   std::unique_ptr<SymmetricKeyMock>        mSymKey;
    //   std::unique_ptr<MessageAuthnCodeCtxMock> mMacCtx;
    //   std::unique_ptr<SignatureMock>           mSignature;

    SecOCLoggerFixture()
    {
        // Initialize all basic and common inputs for test class. Or DoNothing.
        // This constructor is optional.
    }

    void SetUp()
    {
    }

    void TearDown()
    {
        // It is called after each test method completes.
    }

    virtual ~SecOCLoggerFixture()
    {
    }
};

namespace testing
{
namespace sec_oc_logger_ut
{

/// @page SecOCLoggerTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Log_events_all_levels**
///        Get a logger and log events of all levels
///
/// =================================================================================
/// ===================== Test Step Description Result ==============================
/// =================================================================================
///     1     get an instance of the logger
///     2     log an event for every log level
///     3     event is logged, no exception is thrown
/// =================================================================================
///
/// @endverbatim
/// @}
TEST_F(SecOCLoggerFixture, Log_events_all_levels)
{
    logging::SecOCLogger& logger(logging::SecOCLogger::GetLogger(ara::log::LogLevel::kDebug));
    ASSERT_NO_THROW(logger.LogVerbose() << "Verbose event\n");
    ASSERT_NO_THROW(logger.LogDebug() << "Debug event\n");
    ASSERT_NO_THROW(logger.LogInfo() << "Info event\n");
    ASSERT_NO_THROW(logger.LogWarn() << "Warn event\n");
    ASSERT_NO_THROW(logger.LogError() << "Error event\n");
    ASSERT_NO_THROW(logger.LogFatal() << "Fatal event\n");
}

} // namespace sec_oc_logger_ut
} // namespace testing

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);
    return RUN_ALL_TESTS();
}
