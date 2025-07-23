/**
 * \file       ERbDiagErrc_UT.cpp
 *
 * \brief      Contains unit tests for class bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc
 *
 * \details   Component Testing for bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */


#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "ara/core/future.h"
#include <limits.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>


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
using ::testing::Test;

using bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc;


class ERbDiagErrc_UT
   : public Test
{
public:
   virtual ~ERbDiagErrc_UT()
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

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ERbDiagErrc_UT::ERbDiagErrc
///     :id: TS_UT_ERbDiagErrc_UT_ERbDiagErrc
///     :status: accepted
///     :tests: SWS_DM_01088, SWS_DM_01089
///
///     Test Design
///     -----------
///     Test that the bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc enum values are as per specification
///
///     Test Steps
///     ----------
///     1. Compare the enum members with the value from the requirement
///         **Expected Result:**
///         equal
/// @endverbatim
TEST_F( ERbDiagErrc_UT, ERbDiagErrc )
{
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kNoError ), 0 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kAlreadyOffered ), 101 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kConfigurationMismatch ), 102 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kDebouncingConfigurationInconsistent ), 103 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kReportIgnored ), 104 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kInvalidArgument ), 105 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kNotOffered ), 106 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kGenericError ), 107 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kNoSuchDTC ), 108 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kBusy ), 109 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kFailed ), 110 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kMemoryError ), 111 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kWrongDtc ), 112 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kRejected ), 113 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kResetTypeNotSupported ), 114 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kRequestFailed ), 115 );
   ASSERT_EQ( static_cast<int>( ERbDiagErrc::kCustomResetTypeNotSupported ), 116 );
}

/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ERbDiagErrc_UT::Message_ERbDiagErrc
///     :id: TS_UT_ERbDiagErrc_UT_Message_ERbDiagErrc
///     :status: accepted
///     :tests: SWS_DM_01088, SWS_DM_01089
///
///     Test Design
///     -----------
///     Test functionality of Message_ERbDiagErrc.
///
///     Test Steps
///     ----------
///     1. Verify that Message_ERbDiagErrc is invoked and pass ERbDiagErrc as argument.
///         **Expected Result:**
///         Matching string from ERbDiagErrc.
/// @endverbatim
TEST_F( ERbDiagErrc_UT, Message_ERbDiagErrc )
{
   auto returnValue = Message_ERbDiagErrc( ERbDiagErrc::kNoError );

   ASSERT_EQ( returnValue, "kNoError" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kAlreadyOffered );
   ASSERT_EQ( returnValue, "kAlreadyOffered" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kConfigurationMismatch );
   ASSERT_EQ( returnValue, "kConfigurationMismatch" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kDebouncingConfigurationInconsistent );
   ASSERT_EQ( returnValue, "kDebouncingConfigurationInconsistent" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kReportIgnored );
   ASSERT_EQ( returnValue, "kReportIgnored" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kInvalidArgument );
   ASSERT_EQ( returnValue, "kInvalidArgument" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kNotOffered );
   ASSERT_EQ( returnValue, "kNotOffered" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kGenericError );
   ASSERT_EQ( returnValue, "kGenericError" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kNoSuchDTC );
   ASSERT_EQ( returnValue, "kNoSuchDTC" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kBusy );
   ASSERT_EQ( returnValue, "kBusy" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kFailed );
   ASSERT_EQ( returnValue, "kFailed" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kMemoryError );
   ASSERT_EQ( returnValue, "kMemoryError" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kWrongDtc );
   ASSERT_EQ( returnValue, "kWrongDtc" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kRejected );
   ASSERT_EQ( returnValue, "kRejected" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kResetTypeNotSupported );
   ASSERT_EQ( returnValue, "kResetTypeNotSupported" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kRequestFailed );
   ASSERT_EQ( returnValue, "kRequestFailed" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kCustomResetTypeNotSupported );
   ASSERT_EQ( returnValue, "kCustomResetTypeNotSupported" );

   // tests for unsupported error codes
   std::uint8_t ERbDiagErrc_UNSUPPORTED { 8U };

   returnValue = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_EQ( returnValue, "Argument_not_supported" );

   ERbDiagErrc_UNSUPPORTED = 117U;
   returnValue             = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_EQ( returnValue, "Argument_not_supported" );
}
