//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private   public
#include <ara/diag/meta_info.h>
#undef private
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>

using ::testing::Eq;
using ::testing::Return;
using ::testing::An;
using ::testing::Test;

class MetaInfo_UT
   : public Test
{
protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_InvalidKey
///    :id: TS_UT_MetaInfo_UT_test_GetValue_InvalidKey
///    :status: accepted
///    :tests: SWS_DM_00978
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of MetaInfo gets created and validate the functionality of GetValue.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of MetaInfo class by passing an source address.
///    Call GetValue to test its funcationality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when invalid key is passed.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized with argument passed as source address.
///        **Expected Result:**
///        The MetaInfo instance is created with source address updated as passed parameter.
///    2. Verify that GetValue() returns empty optional if invalid key is passed.
///        **Expected Result:**
///        The GetValue returns empty optional as operation is unsuccessful.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_InvalidKey )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfoType { 'F', 'E', '8', '0' };
   ara::diag::MetaInfo                                                          metaInfoObj( metaInfoType );

   EXPECT_EQ( 'F', metaInfoObj.m_metaInfo.m_SA[0] );
   EXPECT_EQ( 'E', metaInfoObj.m_metaInfo.m_SA[1] );
   EXPECT_EQ( '8', metaInfoObj.m_metaInfo.m_SA[2] );
   EXPECT_EQ( '0', metaInfoObj.m_metaInfo.m_SA[3] );
   EXPECT_EQ( ara::core::Optional<ara::core::StringView>{}, metaInfoObj.GetValue( "kTA" ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_InvalidSA
///    :id: TS_UT_MetaInfo_UT_test_GetValue_InvalidSA
///    :status: accepted
///    :tests: SWS_DM_00978
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of MetaInfo gets created and validate the functionality of GetValue.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of MetaInfo class by passing an source address.
///    Call GetValue to test its funcationality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when invalid source address is passed.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized with argument passed as source address.
///        **Expected Result:**
///        The MetaInfo instance is created with source address updated as passed parameter.
///    2. Verify that GetValue() returns empty optional if invalid source address is passed.
///        **Expected Result:**
///        The GetValue returns empty optional as operation is unsuccessful.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_InvalidSA )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfoType { '0', '0', '0', '0' };
   ara::diag::MetaInfo                                                          metaInfoObj( metaInfoType );

   EXPECT_EQ( '0', metaInfoObj.m_metaInfo.m_SA[0] );
   EXPECT_EQ( '0', metaInfoObj.m_metaInfo.m_SA[1] );
   EXPECT_EQ( '0', metaInfoObj.m_metaInfo.m_SA[2] );
   EXPECT_EQ( '0', metaInfoObj.m_metaInfo.m_SA[3] );
   EXPECT_EQ( ara::core::Optional<ara::core::StringView>{}, metaInfoObj.GetValue( "kSA" ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_Sucess
///    :id: TS_UT_MetaInfo_UT_test_GetValue_Sucess
///    :status: accepted
///    :tests: SWS_DM_00978
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of MetaInfo gets created and validate the functionality of GetValue.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of MetaInfo class by passing an source address.
///    Call GetValue to test its funcationality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid source address is updated in SA.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized with argument passed as source address.
///        **Expected Result:**
///        The MetaInfo instance is created with source address updated as passed parameter.
///    2. Verify that GetValue() returns the source address.
///        **Expected Result:**
///        The GetValue returns source address which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_Sucess )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfoType { 'F', 'E', '8', '0' };
   ara::diag::MetaInfo                                                          metaInfoObj( metaInfoType );

   EXPECT_EQ( 'F', metaInfoObj.m_metaInfo.m_SA[0] );
   EXPECT_EQ( 'E', metaInfoObj.m_metaInfo.m_SA[1] );
   EXPECT_EQ( '8', metaInfoObj.m_metaInfo.m_SA[2] );
   EXPECT_EQ( '0', metaInfoObj.m_metaInfo.m_SA[3] );
   EXPECT_EQ( ara::core::Optional<ara::core::StringView>{ "FE80" }, metaInfoObj.GetValue( "kSA" ) );
}
