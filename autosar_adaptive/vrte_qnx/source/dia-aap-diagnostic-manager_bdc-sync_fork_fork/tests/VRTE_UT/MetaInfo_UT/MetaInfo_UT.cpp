//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "ara/diag/meta_info.h"

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>

using ::testing::Eq;
using ::testing::Optional;


///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT
///   :id: MetaInfo_UT
///   :status: accepted
///
///   Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///   =================================================================================================
///
///      * MetaInfo::MetaInfo( const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType& metaInfo )
///         *Test techniques rationale:*
///            * equivalence classes testing method was applied for the constructor, focusing on the proper initialization and assignment of the 'metaInfo' parameter to the 'm_metaInfo' member variable.
///              but for the sake of simplicty, the equivalence classes were not specified since they are already covered by the tests for 'GetValue'.
///            * boundary testing is not applicable as the constructor does not involve numeric or boundary-sensitive operations.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetValue( ara::core::StringView key ) const noexcept
///         * Input: key[ara::core::StringView]
///            * Valid: test_GetValue_kSA_Success, test_GetValue_kTA_Success, test_GetValue_kTAType_Success, test_GetValue_kRequestHandle_Success, test_GetValue_kLocalIP_Success,
///              test_GetValue_kLocalPort_Success, test_GetValue_kRemoteIP_Success, test_GetValue_kRemotePort_Success, test_GetValue_kDtc_Success
///            * Invalid: test_GetValue_InvalidKey
///            * Unsupported: test_GetValue_InvalidMetaInfoTypes
///
///         *Test techniques rationale:*
///            * equivalence classes testing applied to cover various scenarios including valid keys, invalid keys, and unsupported keys, ensuring correct handling of different input values.
///            * boundary testing is not applicable as the method does not involve numeric or boundary-sensitive operations.
///
///      * ara::diag::MetaInfo::Context MetaInfo::GetContext() const noexcept
///         *Input: m_metaInfo.m_Context[ara::diag::MetaInfo::Context]
///            * Valid: test_GetContext
///
///         *Test techniques rationale:*
///            * equivalence classes testing method was applied focusing on the correct interpretation of the 'm_metaInfo.m_Context' member variable.
///            * boundary testing is not applicable as the method does not involve numeric or boundary-sensitive operations.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetTesterAddress() const noexcept
///         *Test techniques rationale:*
///            * indirectly tested through 'GetValue' with key "kSA", focusing on the retrieval of the tester address from 'm_metaInfo'.
///            * boundary testing is not applicable as the method handles string-based data without numeric boundaries.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetTargetAddress() const noexcept
///         *Test techniques rationale:*
///            * indirectly tested through 'GetValue' with key "kTA", ensuring the extraction of the target address from 'm_metaInfo'.
///            * boundary testing is not applicable as the method does not involve numeric or boundary-sensitive operations.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetTaType() const noexcept
///         *Test techniques rationale:*
///            * tested indirectly via 'GetValue' with key "kTAType", examining the method's capability to differentiate between different TA types.
///            * boundary testing is not relevant due to the non-numeric nature of the method's operation.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetRequestHandle() const noexcept
///         *Test techniques rationale:*
///            * indirectly tested in 'GetValue' with key "kRequestHandle", focusing on the retrieval of the request handle information.
///            * boundary testing is not applicable, as the method deals with string data, not numeric values.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetLocalIPAddress() const noexcept
///         *Test techniques rationale:*
///            * tested indirectly through 'GetValue' with key "kLocalIP", ensuring the extraction of local IP address data.
///            * boundary testing is not applicable due to the method's focus on string data.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetLocalPortNumber() const noexcept
///         *Test techniques rationale:*
///            * indirectly tested via 'GetValue' with key "kLocalPort", focusing on retrieving local port number information.
///            * boundary testing is not relevant as the method deals with string-based data.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetRemoteIPAddress() const noexcept
///         *Test techniques rationale:*
///            * tested indirectly through 'GetValue' with key "kRemoteIP", aimed at ensuring accurate remote IP address retrieval.
///            * boundary testing is not applicable, as the method operates with non-numeric, string data.
///
///      * ara::core::Optional<ara::core::StringView> MetaInfo::GetRemotePortNumber() const noexcept
///         *Test techniques rationale:*
///            * indirectly tested in 'GetValue' with key "kRemotePort", focused on the extraction of remote port number data.
///            * boundary testing is not applicable as this method does not involve numeric or boundary-sensitive operations.
///
///@endverbatim

namespace {

const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType INVALID_META_INFO;

}

class MetaInfo_UT
   : public ::testing::Test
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
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a source address.
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when invalid key is passed.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns empty optional if invalid key is passed.
///        **Expected Result:**
///        The GetValue returns empty optional as operation is unsuccessful.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_InvalidKey )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   meta_info.m_SA = { 'F', 'E', '8', '0' };
   ara::diag::MetaInfo metaInfoObj( meta_info );


   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kSuppPosResponse" ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_InvalidMetaInfoTypes
///    :id: TS_UT_MetaInfo_UT_test_GetValue_InvalidMetaInfoTypes
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing different MetaInfo.
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when invalid MetaIngfo is passed.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns empty optional if invalid MetaInfo is passed.
///        **Expected Result:**
///        The GetValue returns empty optional as operation is unsuccessful.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_InvalidMetaInfoTypes )
{
   ara::diag::MetaInfo metaInfoObj( INVALID_META_INFO );

   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kSA" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kTA" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kTAType" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kRequestHandle" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kLocalIP" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kLocalPort" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kRemoteIP" ) );
   EXPECT_EQ( ara::core::nullopt, metaInfoObj.GetValue( "kRemotePort" ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kSA_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kSA_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a source address.
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid source address is updated in SA.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the source address.
///        **Expected Result:**
///        The GetValue returns source address which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kSA_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   meta_info.m_SA = { 'F', 'E', '8', '0' };
   ara::diag::MetaInfo metaInfoObj( meta_info );

   EXPECT_THAT( metaInfoObj.GetValue( "kSA" ), Optional( Eq( "FE80" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kTA_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kTA_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a target address.
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid target address is updated in TA.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the target address.
///        **Expected Result:**
///        The GetValue returns target address which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kTA_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_TA = { '2', '7', '2', '8' };

   EXPECT_THAT( metaInfoObj.GetValue( "kTA" ), Optional( Eq( "2728" ) ) );
}


///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kTAType_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kTAType_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a valid TAType .
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid TA Type is updated.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the target address.
///        **Expected Result:**
///        The GetValue returns target address which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kTAType_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_TAType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kPhysical;

   EXPECT_THAT( metaInfoObj.GetValue( "kTAType" ), Optional( Eq( "PHYS" ) ) );

   meta_info.m_TAType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kFunctional;

   EXPECT_THAT( metaInfoObj.GetValue( "kTAType" ), Optional( Eq( "FUNC" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kRequestHandle_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kRequestHandle_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a valid Request Handle
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid request handle
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the request handle.
///        **Expected Result:**
///        The GetValue returns the request handle which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kRequestHandle_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_RequestHandle = { '2', '\0', '\0', '\0', '\0', '\0' };

   EXPECT_THAT( metaInfoObj.GetValue( "kRequestHandle" ), Optional( Eq( "2" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kLocalIP_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kLocalIP_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a valid Local IP Address
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid Local IP Address
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the Local IP Address.
///        **Expected Result:**
///        The GetValue returns the Local IP which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kLocalIP_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_LocalIP = { '1', '9', '2', '.', '1', '6', '8', '.', '1', '.', '9', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0' };

   EXPECT_THAT( metaInfoObj.GetValue( "kLocalIP" ), Optional( Eq( "192.168.1.9" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kLocalPort_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kLocalPort_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a valid Local Port Number
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid Local Port Number
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the Local Port Number.
///        **Expected Result:**
///        The GetValue returns the Local Port Number which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kLocalPort_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_LocalPort = { '6', '0', '3', '7', '3', '\0' };

   EXPECT_THAT( metaInfoObj.GetValue( "kLocalPort" ), Optional( Eq( "60373" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kRemoteIP_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kRemoteIP_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a valid Remote IP Address
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid Remote IP Address
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the Remote IP Address.
///        **Expected Result:**
///        The GetValue returns the Remote IP which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kRemoteIP_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_RemoteIP = { '1', '9', '2', '.', '1', '6', '8', '.', '1', '.', '9', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0' };

   EXPECT_THAT( metaInfoObj.GetValue( "kRemoteIP" ), Optional( Eq( "192.168.1.9" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kRemotePort_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kRemotePort_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a valid Remote Port Number
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid Remote Port Number
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the Remote Port Number.
///        **Expected Result:**
///        The GetValue returns the Remote Port Number which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kRemotePort_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_RemotePort = { '6', '0', '3', '7', '3', '\0' };

   EXPECT_THAT( metaInfoObj.GetValue( "kRemotePort" ), Optional( Eq( "60373" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetValue_kDtc_Success
///    :id: TS_UT_MetaInfo_UT_test_GetValue_kDtc_Success
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00978, [[tr_link_pubif_testspec()]]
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
///    Call the constructor of MetaInfo class by passing a DTC Number.
///    Call GetValue to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetValue() when valid key is passed and valid DTC is updated.
///
///    Test Steps
///    ----------
///
///    1. Verify that GetValue() returns the DTC Number
///        **Expected Result:**
///        The GetValue returns DTC which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetValue_kDtc_Success )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;

   ara::diag::MetaInfo metaInfoObj( meta_info );

   meta_info.m_Dtc = { '2', '7', '2', '8', '2', '5' };

   EXPECT_THAT( metaInfoObj.GetValue( "kDtc" ), Optional( Eq( "272825" ) ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_GetContext
///    :id: TS_UT_MetaInfo_UT_test_GetContext
///    :status: accepted
///    :tags: test_interface, test_req_based, test_equi_class
///    :tests: SWS_DM_00979, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of MetaInfo gets created and validate the functionality of GetContext.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of MetaInfo class with default MetaInfo
///    Call GetContext to test its functionality for different cases.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that MetaInfo instance is created and validate the behavior of GetContext()
///
///    Test Steps
///    ----------
///
///    1. Verify that GetContext() returns the MetaInfo Context
///        **Expected Result:**
///        The GetContext returns the MetaInfo Context which is stored at the time of construction.
///@endverbatim
TEST_F( MetaInfo_UT, test_GetContext )
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType meta_info = INVALID_META_INFO;
   ara::diag::MetaInfo                                                          metaInfoObj( meta_info );

   EXPECT_THAT( metaInfoObj.GetContext(), ara::diag::MetaInfo::Context::kDiagnosticCommunication );

   meta_info.m_Context = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kFaultMemory;
   EXPECT_THAT( metaInfoObj.GetContext(), ara::diag::MetaInfo::Context::kFaultMemory );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_MetaInfoClassProperties
///    :id: TS_UT_MetaInfo_UT_test_MetaInfoClassProperties
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00971, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the basic class properties of MetaInfo.
///
///    Procedure
///    ~~~~~~~~~
///
///    Check if MetaInfo is a class and if it is a final class.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that MetaInfo is a class and it is declared final.
///
///    Test Steps
///    ----------
///
///    1. Verify that MetaInfo is a class.
///        **Expected Result:**
///        MetaInfo is a class.
///
///    2. Verify that MetaInfo is a final class.
///        **Expected Result:**
///        MetaInfo is a final class.
///@endverbatim
TEST_F( MetaInfo_UT, test_MetaInfoClassProperties )
{
   // Check if MetaInfo is a class
   EXPECT_TRUE( std::is_class<ara::diag::MetaInfo>::value );

   // Check if MetaInfo is a final class
   EXPECT_TRUE( std::is_final<ara::diag::MetaInfo>::value );

   //the proper namespace will be detected at compile time because its impossible to create a MetaInfo object without the proper namespace
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_defaultConstructor
///    :id: TS_UT_MetaInfo_UT_test_defaultConstructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00972, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that MetaInfo class is not default constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_default_constructible with MetaInfo as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the class is not default constructible.
///
///    Test Steps
///    ----------
///
///    1. Verify that the class is not default constructible.
///        **Expected Result:**
///        The class is not default constructible.
///@endverbatim
TEST_F( MetaInfo_UT, test_defaultConstructor )
{
   EXPECT_FALSE( std::is_default_constructible<ara::diag::MetaInfo>::value );
}

//----------------------------------------------------------------------


///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_CopyConstructor
///    :id: TS_UT_MetaInfo_UT_test_CopyConstructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00973, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the MetaInfo class's copy constructor cannot be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Attempt to use the copy constructor of MetaInfo.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the copy constructor is not usable.
///
///    Test Steps
///    ----------
///
///    1. Verify that the copy constructor is not usable.
///        **Expected Result:**
///        The copy constructor is not usable.
///@endverbatim
TEST_F( MetaInfo_UT, test_CopyConstructor )
{
   EXPECT_TRUE( !std::is_copy_constructible<ara::diag::MetaInfo>::value );
}


///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_CopyAssignment
///    :id: TS_UT_MetaInfo_UT_test_CopyAssignment
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00975, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the MetaInfo class's copy assignment operator cannot be used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Attempt to use the copy assignment operator of MetaInfo.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the copy assignment operator is not usable.
///
///    Test Steps
///    ----------
///
///    1. Verify that the copy assignment operator is not usable.
///        **Expected Result:**
///        The copy assignment operator is not usable.
///@endverbatim
TEST_F( MetaInfo_UT, test_CopyAssignment )
{
   EXPECT_FALSE( std::is_copy_assignable<ara::diag::MetaInfo>::value );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_EnumContext
///    :id: TS_UT_MetaInfo_UT_test_EnumContext
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00977, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the MetaInfo class contains an internal enum class Context.
///
///    Procedure
///    ~~~~~~~~~
///
///    Check the existence and the values of the enum class Context inside MetaInfo.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the enum class Context exists with the specified values.
///
///    Test Steps
///    ----------
///
///    1. Verify the existence and values of the enum class Context.
///        **Expected Result:**
///        The enum class Context exists with the correct values.
///@endverbatim
TEST_F( MetaInfo_UT, test_EnumContext )
{
   EXPECT_TRUE( std::is_enum<ara::diag::MetaInfo::Context>::value );
   EXPECT_EQ( static_cast<std::uint32_t>( ara::diag::MetaInfo::Context::kDiagnosticCommunication ), 1U );
   EXPECT_EQ( static_cast<std::uint32_t>( ara::diag::MetaInfo::Context::kFaultMemory ), 2U );
   EXPECT_EQ( static_cast<std::uint32_t>( ara::diag::MetaInfo::Context::kDoIP ), 3U );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: MetaInfo_UT::test_DefaultDestructor
///    :id: TS_UT_MetaInfo_UT_test_DefaultDestructor
///    :status: accepted
///    :tags: test_interface, test_req_based
///    :tests: SWS_DM_00980, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the MetaInfo class has a default destructor.
///
///    Procedure
///    ~~~~~~~~~
///
///    Check that the default destructor for MetaInfo exists and is noexcept.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that the default destructor exists and is noexcept.
///
///    Test Steps
///    ----------
///
///    1. Verify the existence and noexcept property of the default destructor.
///        **Expected Result:**
///        The default destructor exists and is noexcept.
///@endverbatim
TEST_F( MetaInfo_UT, test_DefaultDestructor )
{
   EXPECT_TRUE( std::is_nothrow_destructible<ara::diag::MetaInfo>::value );
}
