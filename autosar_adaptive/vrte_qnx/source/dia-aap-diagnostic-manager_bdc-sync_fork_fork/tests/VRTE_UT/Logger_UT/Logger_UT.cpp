//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_delegatee.h"
#include <ara/core/string_view.h>
#include "ara/log/logger.h"

using ::testing::Test;
using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: Logger_UT
///    :id: Logger_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * Logger::Logger( )
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the constructor does nothing and 
///              it does not have any parameters.
///
///      * Logger::~Logger()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * static ara::log::Logger& getLogger()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the function does not have any parameters, any branches.
///
///@endverbatim

namespace ara {

namespace log {

class LoggerMock
   : public MockDelegatee<LoggerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "LoggerMock";
   }

   static LoggerMock& GetDelegatee()
   {
      return MockDelegatee<LoggerMock>::GetDelegatee();
   }

   MOCK_METHOD( Logger&, CreateLogger, ( ara::core::StringView ctxId, ara::core::StringView ctxDescription ) );
};

Logger& CreateLogger( ara::core::StringView ctxId, ara::core::StringView ctxDescription )
{
   return LoggerMock::GetDelegatee().CreateLogger( ctxId, ctxDescription );
}

} // namespace log

} //namespace ara
class Logger_UT
   : public Test
{
public:
   virtual ~Logger_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

/// Test that logger instance is created and can be used
/// Verify that getLogger can be invoked using logger instance
TEST_F( Logger_UT, testLogger )
{
   ara::log::LoggerMock _mock;
   ara::log::Logger     loggerInst;

   EXPECT_CALL( _mock, CreateLogger( _, _ ) ).Times( 1 ).WillOnce( ReturnRef( loggerInst ) );
   bosch::vrte::dia::rb_diag_common::Logger::getLogger();
}
