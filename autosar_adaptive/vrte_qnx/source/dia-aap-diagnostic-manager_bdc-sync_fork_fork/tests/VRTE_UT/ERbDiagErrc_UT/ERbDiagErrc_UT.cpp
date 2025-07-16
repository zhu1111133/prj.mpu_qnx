//! @copyright 2021-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.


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

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ERbDiagErrc_UT
///    :id: ERbDiagErrc_UT
///    :status: accepted
///
///   Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///   =================================================================================================
///
///      * Message_ERbDiagErrc(bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc code)
///         * Input:code[ bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc]
///            * [INT32_MIN..-1]
///               * INT32.Min: Message_ERbDiagErrc
///               * -1: Message_ERbDiagErrc
///            * [0]
///               * 0: Message_ERbDiagErrc
///            * [1..100]
///               * 1: Message_ERbDiagErrc
///               * 100: Message_ERbDiagErrc
///            * [101..116]
///               * 101: Message_ERbDiagErrc
///               * 116: Message_ERbDiagErrc
///            * [117..INT32_MAX]
///               * 117: Message_ERbDiagErrc
///               * INT32.Max: Message_ERbDiagErrc
///
///@endverbatim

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
///     :tags: test_req_based
///     :tests: SWS_DM_01088, SWS_DM_01089, [[tr_link_pubif_testspec()]]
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
///     :tags: test_equi_class, test_boundary, test_req_based, test_interfaces
///     :tests: SWS_DM_01088, SWS_DM_01089, [[tr_link_pubif_testspec()]]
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

   ASSERT_STREQ( returnValue, "kNoError" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kAlreadyOffered );
   ASSERT_STREQ( returnValue, "kAlreadyOffered" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kConfigurationMismatch );
   ASSERT_STREQ( returnValue, "kConfigurationMismatch" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kDebouncingConfigurationInconsistent );
   ASSERT_STREQ( returnValue, "kDebouncingConfigurationInconsistent" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kReportIgnored );
   ASSERT_STREQ( returnValue, "kReportIgnored" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kInvalidArgument );
   ASSERT_STREQ( returnValue, "kInvalidArgument" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kNotOffered );
   ASSERT_STREQ( returnValue, "kNotOffered" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kGenericError );
   ASSERT_STREQ( returnValue, "kGenericError" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kNoSuchDTC );
   ASSERT_STREQ( returnValue, "kNoSuchDTC" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kBusy );
   ASSERT_STREQ( returnValue, "kBusy" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kFailed );
   ASSERT_STREQ( returnValue, "kFailed" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kMemoryError );
   ASSERT_STREQ( returnValue, "kMemoryError" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kWrongDtc );
   ASSERT_STREQ( returnValue, "kWrongDtc" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kRejected );
   ASSERT_STREQ( returnValue, "kRejected" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kResetTypeNotSupported );
   ASSERT_STREQ( returnValue, "kResetTypeNotSupported" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kRequestFailed );
   ASSERT_STREQ( returnValue, "kRequestFailed" );
   returnValue = Message_ERbDiagErrc( ERbDiagErrc::kCustomResetTypeNotSupported );
   ASSERT_STREQ( returnValue, "kCustomResetTypeNotSupported" );

   // tests for unsupported error codes
   std::int32_t ERbDiagErrc_UNSUPPORTED { -1 };

   returnValue = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_STREQ( returnValue, "Argument_not_supported" );

   ERbDiagErrc_UNSUPPORTED = 1U;
   returnValue             = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_STREQ( returnValue, "Argument_not_supported" );

   ERbDiagErrc_UNSUPPORTED = 100U;
   returnValue             = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_STREQ( returnValue, "Argument_not_supported" );

   ERbDiagErrc_UNSUPPORTED = 117U;
   returnValue             = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_STREQ( returnValue, "Argument_not_supported" );

   // tests limits
   ERbDiagErrc_UNSUPPORTED = INT32_MIN;

   returnValue = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_STREQ( returnValue, "Argument_not_supported" );

   ERbDiagErrc_UNSUPPORTED = INT32_MAX;
   returnValue                    = Message_ERbDiagErrc( static_cast<ERbDiagErrc>( ERbDiagErrc_UNSUPPORTED ) );
   ASSERT_STREQ( returnValue, "Argument_not_supported" );
}
