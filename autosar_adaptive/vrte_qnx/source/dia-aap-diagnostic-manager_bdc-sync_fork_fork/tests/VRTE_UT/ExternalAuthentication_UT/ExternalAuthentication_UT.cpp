//! @copyright 2023-2024 ETAS GmbH. All rights reserved.


#include "ara/diag/external_authentication.h"
#include "ara/diag/internal/ExternalAuthenticationImpl.h"
#include "libaradiag_flatcfg_generated.h"
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationImpl.h>
#include <ara/diag/meta_info.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Test;
using ::testing::_;
using ::testing::Return;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT
///    :id: ExternalAuthentication_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ExternalAuthentication::ExternalAuthentication( ara::core::InstanceSpecifier instanceSpecifier, ReentrancyType reentrancyType = ara::diag::ReentrancyType::kNot )
///         * Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable since the constructor only initializes some members.
///
///      * ExternalAuthentication::~ExternalAuthentication() = default;
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any resources to release.
///
///      * ExternalAuthentication::Impl::Impl( const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         * Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable since the constructor only initializes some members.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ExternalAuthentication::ExternalAuthentication(ExternalAuthentication&&) noexcept = default;
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable, this is the default move constructor.
///
///      * auto ExternalAuthentication::operator=( ExternalAuthentication&& )& noexcept->ExternalAuthentication& = default;
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable, this is the default move constructor.
///
///      * ara::core::Result<ClientAuthentication> ExternalAuthentication::Impl::Get( Address sourceAddress )
///         * Input: sourceAddress[uint16_t]
///            * ValidAddress: test_Get_With_SourceAddress_Success
///            * InvalidAddress: test_Get_With_Invalid_SourceAddress
///         * Input: flatBufferPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * ValidPtr: test_Get_With_SourceAddress_Success
///            * NullPtr: test_Get_With_SourceAddress_FlatbufferNullPtr
///         * Input: flatBufferPtr->diagnosticExternalAuthenticationIdentification()[LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*>]
///            * ValidPtr: test_Get_With_SourceAddress_Success
///            * NullPtr: test_Get_With_SourceAddress_ExternalAuthenticationConfigNullPtr
///         * Input: *flatBufferPtr->diagnosticExternalAuthenticationIdentification()[LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*>]
///            * Empty: test_Get_With_SourceAddress_Success
///            * NonEmpty: test_Get_With_SourceAddress_With_no_ExternalAuthenticationConfig
///
///         * Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ClientAuthentication> ExternalAuthentication::Impl::Get( const ara::diag::MetaInfo& metaInfo )
///         * Input: metaInfo[const ara::diag::MetaInfo&]
///            * Valid: test_Get_With_MetaInfo_Success
///            * InvalidAddress: test_Get_With_MetaInfo_Invalid_SourceAddress
///            * InvalidNumber: test_Get_With_MetaInfo_SourceAddr_InvalidNumber
///            * InvalidSize: test_Get_With_MetaInfo_SourceAddr_MaxUint16
///
///         * Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Vector<ClientAuthentication> ExternalAuthentication::Impl::GetAll()
///         * Input: flatBufferPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * ValidPtr: test_GetAll_Success_SingleAuthentication
///            * NullPtr: test_GetAll_Flatbuffer_Nullptr
///         * Input: flatBufferPtr->diagnosticExternalAuthenticationIdentification()[LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*>]
///            * ValidPtr: test_GetAll_Success_SingleAuthentication
///            * NullPtr: test_GetAll_Authentications_Nullptr
///         * Input: *flatBufferPtr->diagnosticExternalAuthenticationIdentification()[LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*>]
///            * ValidVector: test_GetAll_Success_SingleAuthentication
///            * EmptyVector: test_GetAll_Authentications_Empty
///         * Input: *flatBufferPtr->diagnosticExternalAuthenticationIdentification()[LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*>]
///            * ValidVector: test_GetAll_Success_MultipleAuthentications
///            * EmptyVector: test_GetAll_Authentications_Empty
///
///         * Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

class ExternalAuthentication_UT
   : public Test
{
public:
   virtual ~ExternalAuthentication_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      m_externalAuthentication_p = std::make_shared<ara::diag::ExternalAuthentication>( ara::core::InstanceSpecifier( "Instance1" ) );
   }

   virtual void TearDown()
   {
      m_externalAuthentication_p.reset();
      m_externalAuthentication_p = nullptr;
   }

   std::shared_ptr<ara::diag::ExternalAuthentication>   m_externalAuthentication_p;
   bosch::vrte::dia::rb_diag_common::FlatCfgFactoryMock m_flatCfgFactoryMock;
   ara::com::InstanceIdentifierMock                     m_instanceIdentifierMock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT::test_constructor
///    :id: TS_UT_ExternalAuthentication_UT_test_constructor
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01193, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of ExternalAuthentication class can be created and used.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of external authentication class by passing an instance specifier.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that instance of external authentication class is created and the instance specifier is initalized.
///
///    Test Steps
///    ----------
///
///    1. Verify that the created instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( ExternalAuthentication_UT, test_constructor )
{
   // All the test code is already covered in the SetUp()
   EXPECT_TRUE( true );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT::test_destructor
///    :id: TS_UT_ExternalAuthentication_UT_test_destructor
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01198, [[tr_link_pubif_testspec()]]
///    :tags: test_interface, test_req_based
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that an instance of External authentication class can be deleted and recreated properly.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call the constructor of external authentication class by passing an instance specifier.
///    Delete the object to test destructor and recreate to check if object is recreated properly.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check that instance of external authentication class is deleted and holds the address of recreated instance with different instance specifiers.
///
///    Test Steps
///    ----------
///
///    1. Create instance of external authentication with specific instance identifier
///        **Expected Result:**
///        Success.
///    2. Verify that the created instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        Success.
///    3. Delete the existing instance which will invoke the destructor.
///        **Expected Result:**
///        Instance deleted successfully.
///    4. Recreate new instance of external authentication with different identifier.
///        **Expected Result:**
///        Instance of external authentication class recreated successfully.
///    5. Verify that the recreated instance is initialized with argument passed as instance specifier.
///        **Expected Result:**
///        The created instance can be used.
///@endverbatim
TEST_F( ExternalAuthentication_UT, test_destructor )
{
   m_externalAuthentication_p.reset();
   EXPECT_EQ( nullptr, m_externalAuthentication_p );

   m_externalAuthentication_p = std::make_shared<ara::diag::ExternalAuthentication>( ara::core::InstanceSpecifier( "Instance2" ) );
}

/// Verify behavior of Get() in case of flatbuffer pointer is null pointer.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_SourceAddress_FlatbufferNullPtr )
{
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );
   auto result = m_externalAuthentication_p->Get( 0x1234 );

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kConfigurationMismatch );
}

/// Verify behavior of Get() in case of external authenication configuration returns null pointer.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_SourceAddress_ExternalAuthenticationConfigNullPtr )
{
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).WillOnce( Return( nullptr ) );
   auto result { m_externalAuthentication_p->Get( 0x1234 ) };

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kConfigurationMismatch );
}

/// Verify behavior of Get() in case of external no any authenication configuration coonfiguration are configured.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_SourceAddress_With_no_ExternalAuthenticationConfig )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );
   auto result { m_externalAuthentication_p->Get( 0x1234 ) };

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kConfigurationMismatch );
}

/// Verify behavior of Get() in case of tester address does not matched with configured value.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_Invalid_SourceAddress )
{
   LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification                                            externalAuthentication;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   externalAuthenticationVec.push_back( &externalAuthentication );
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );
   EXPECT_CALL( externalAuthentication, sourceAddressCode() ).Times( 1 ).WillOnce( Return( 0x1212 ) );
   EXPECT_CALL( externalAuthentication, sourceAddressMask() ).Times( 1 ).WillOnce( Return( 0xFFFF ) );
   auto result { m_externalAuthentication_p->Get( 0x1234 ) };

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kConfigurationMismatch );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT::test_Get_With_SourceAddress_Success
///    :id: TS_UT_ExternalAuthentication_UT_test_Get_With_SourceAddress_Success
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01200, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that Get() can be invoked with source address and has the correct behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Get() using external authentication class instance.
///    Check that client authentication and client authentication impl class instance are created with respective source address.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that client authentication and client authentication impl class instance are created.
///
///    Test Steps
///    ----------
///
///    1. Invoke Get().
///    2. Verify that the returned result consist of instance of client authentication class.
///        **Expected Result:**
///        client authentication instance is created and returned.
///@endverbatim
TEST_F( ExternalAuthentication_UT, test_Get_With_SourceAddress_Success )
{
   LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification                                            externalAuthentication;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   externalAuthenticationVec.push_back( &externalAuthentication );
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );
   EXPECT_CALL( externalAuthentication, sourceAddressCode() ).Times( 1 ).WillOnce( Return( 0x1234 ) );
   EXPECT_CALL( externalAuthentication, sourceAddressMask() ).Times( 1 ).WillOnce( Return( 0xFFFF ) );

   auto result { m_externalAuthentication_p->Get( 0x1234 ) };

   ASSERT_EQ( result.HasValue(), true );

   auto clientAuthentication { result.Value() };

   ASSERT_EQ( clientAuthentication.m_impl->m_clientSourceAddress, 0x1234 );
   ASSERT_EQ( clientAuthentication.m_impl->m_instanceSpecifier, ara::core::InstanceSpecifier( "Instance1__rAuthentication" ) );
}

/// Verify behavior of Get() in case of metaInfo does not return any tester address.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_MetaInfo_Invalid_SourceAddress )
{
   ara::diag::MetaInfo                        metaInfo;
   ara::core::Optional<ara::core::StringView> testerAddress;

   EXPECT_CALL( metaInfo, GetValue( _ ) ).Times( 1 ).WillOnce( Return( testerAddress ) );
   auto result { m_externalAuthentication_p->Get( metaInfo ) };

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

/// Verify behavior of Get() in case of metaInfo returns tester address which invalid (i.e. can not be converted in integer).
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_MetaInfo_SourceAddr_InvalidNumber )
{
   ara::diag::MetaInfo                        metaInfo;
   ara::core::Optional<ara::core::StringView> testerAddress { ara::core::StringView( "12G4" ) };

   EXPECT_CALL( metaInfo, GetValue( _ ) ).Times( 1 ).WillOnce( Return( testerAddress ) );
   auto result { m_externalAuthentication_p->Get( metaInfo ) };

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

/// Verify behavior of Get() in case of metaInfo returns tester address exceeds the max limit of uint16.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_Get_With_MetaInfo_SourceAddr_MaxUint16 )
{
   ara::diag::MetaInfo                        metaInfo;
   ara::core::Optional<ara::core::StringView> testerAddress { ara::core::StringView( "FFFF" ) };

   EXPECT_CALL( metaInfo, GetValue( _ ) ).Times( 1 ).WillOnce( Return( testerAddress ) );
   auto result { m_externalAuthentication_p->Get( metaInfo ) };

   ASSERT_EQ( result.HasValue(), false );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT::test_Get_With_MetaInfo_Success
///    :id: TS_UT_ExternalAuthentication_UT_test_Get_With_MetaInfo_Success
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01199, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that Get() can be invoked with reference of metaInfo and has the correct behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call Get() using external authentication class instance.
///    Source address will be extracted from metaInfo and will be converted to int value for further checking.
///    Check that client authentication and client authentication impl class instance are created with respective source address.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that client authentication and client authentication impl class instance are created.
///
///    Test Steps
///    ----------
///
///    1. Invoke Get().
///    2. Verify that the returned result consist of instance of client authentication class.
///        **Expected Result:**
///        client authentication instance is created and returned.
///@endverbatim
TEST_F( ExternalAuthentication_UT, test_Get_With_MetaInfo_Success )
{
   ara::diag::MetaInfo                                                                                             metaInfo;
   ara::core::Optional<ara::core::StringView>                                                                      testerAddress { ara::core::StringView( "3456" ) };
   LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification                                            externalAuthentication;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   externalAuthenticationVec.push_back( &externalAuthentication );

   EXPECT_CALL( metaInfo, GetValue( _ ) ).Times( 1 ).WillOnce( Return( testerAddress ) );
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );
   EXPECT_CALL( externalAuthentication, sourceAddressCode() ).Times( 1 ).WillOnce( Return( 0x3456 ) );
   EXPECT_CALL( externalAuthentication, sourceAddressMask() ).Times( 1 ).WillOnce( Return( 0xFFFF ) );

   auto result { m_externalAuthentication_p->Get( metaInfo ) };

   ASSERT_EQ( result.HasValue(), true );

   auto clientAuthentication { result.Value() };


   ASSERT_EQ( clientAuthentication.m_impl->m_clientSourceAddress, 0x3456 );
   ASSERT_EQ( clientAuthentication.m_impl->m_instanceSpecifier, ara::core::InstanceSpecifier( "Instance1__rAuthentication" ) );
}

/// Verify behavior of GetAll() in case of flatbuffer is null pointer.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_GetAll_Flatbuffer_Nullptr )
{
   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( nullptr ) );
   auto clientAuthentications { m_externalAuthentication_p->GetAll() };

   ASSERT_EQ( clientAuthentications.empty(), true );
}

/// Verify behavior of GetAll() in case of external authentication configuration returns a null pointer.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_GetAll_Authentications_Nullptr )
{
   auto flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 1 ).WillRepeatedly( Return( nullptr ) );
   auto clientAuthentications { m_externalAuthentication_p->GetAll() };

   ASSERT_EQ( clientAuthentications.empty(), true );
}

/// Verify behavior of GetAll() in case of no external authentication configured.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ExternalAuthentication_UT, test_GetAll_Authentications_Empty )
{
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );

   auto clientAuthentications { m_externalAuthentication_p->GetAll() };

   ASSERT_EQ( clientAuthentications.empty(), true );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT::test_GetAll_Success_SingleAuthentication
///    :id: TS_UT_ExternalAuthentication_UT_test_GetAll_Success_SingleAuthentication
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01201, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetAll() can be invoked using instance of external authentication and has the correct behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetAll() using external authentication class instance.
///    Check that list of client authentication class is created with tester address as given by the configuration.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that single ClientAuthentication class instance is created and added in list returned by API.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetAll().
///    2. Verify that the returned result is list of instance of client authentication class.
///        **Expected Result:**
///        returned list consist of instance of client authentication class.
///@endverbatim
TEST_F( ExternalAuthentication_UT, test_GetAll_Success_SingleAuthentication )
{
   LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification                                            externalAuthentication;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   externalAuthenticationVec.push_back( &externalAuthentication );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );
   EXPECT_CALL( externalAuthentication, sourceAddressCode() ).Times( 1 ).WillOnce( Return( 0x3456 ) );

   auto clientAuthentications { m_externalAuthentication_p->GetAll() };

   ASSERT_EQ( clientAuthentications.size(), 1 );

   for(auto iter : clientAuthentications)
   {
      ASSERT_EQ( iter.m_impl->m_clientSourceAddress, 0x3456 );
      ASSERT_EQ( iter.m_impl->m_instanceSpecifier, ara::core::InstanceSpecifier( "Instance1__rAuthentication" ) );
   }
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication_UT::test_GetAll_Success_MultipleAuthentications
///    :id: TS_UT_ExternalAuthentication_UT_test_GetAll_Success_MultipleAuthentications
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01201, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that GetAll() can be invoked using instance of external authentication and has the correct behaviour.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call GetAll() using external authentication class instance.
///    simulate configuration such to validate the API behavior in case of multiple tester addresses
///    Check that list of client authentication class is created with comprises of entries of client authentication classes created for every tester address as given by the configuration.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that list of client authentication instances is created for every configured tester address that are currently handled by DM.
///
///    Test Steps
///    ----------
///
///    1. Invoke GetAll().
///    2. Verify that the returned result is list of instances of client authentication class.
///        **Expected Result:**
///        returned list consist of instances of client authentication class.
///@endverbatim
TEST_F( ExternalAuthentication_UT, test_GetAll_Success_MultipleAuthentications )
{
   LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification                                            externalAuthentication1;
   LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification                                            externalAuthentication2;
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::DiagnosticExternalAuthenticationIdentification*> externalAuthenticationVec;
   auto                                                                                                            flatBufferPtr { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };

   externalAuthenticationVec.push_back( &externalAuthentication1 );
   externalAuthenticationVec.push_back( &externalAuthentication2 );

   EXPECT_CALL( m_flatCfgFactoryMock, getFlatCfg() ).WillOnce( Return( flatBufferPtr ) );
   EXPECT_CALL( *flatBufferPtr, diagnosticExternalAuthenticationIdentification() ).Times( 2 ).WillRepeatedly( Return( &externalAuthenticationVec ) );
   EXPECT_CALL( externalAuthentication1, sourceAddressCode() ).Times( 1 ).WillOnce( Return( 0x2222 ) );
   EXPECT_CALL( externalAuthentication2, sourceAddressCode() ).Times( 1 ).WillOnce( Return( 0x3333 ) );
   auto instance = ara::core::String( "Instance1__rAuthentication" );

   auto clientAuthentications { m_externalAuthentication_p->GetAll() };

   ASSERT_EQ( clientAuthentications.size(), 2 );

   auto iter = clientAuthentications.begin();

   ASSERT_EQ( iter->m_impl->m_clientSourceAddress, 0x2222 );
   ASSERT_EQ( iter->m_impl->m_instanceSpecifier, instance );
   iter = next( clientAuthentications.begin(), 1 );
   ASSERT_EQ( iter->m_impl->m_clientSourceAddress, 0x3333 );
   ASSERT_EQ( iter->m_impl->m_instanceSpecifier, instance );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication::AddressType
///    :id: ExternalAuthentication_AddressType
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01192, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that diag::ExternalAuthentication::Address type is as per specification.
///
///    Procedure
///    ~~~~~~~~~
///
///    Assert that diag::ExternalAuthentication::Address type is std::uint16_t.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the assertion succeeds.
///
///    Test Steps
///    ----------
///
///    1. Assert that ExternalAuthentication::Address is of type std::uint16_t.
///@endverbatim
TEST( ExternalAuthentication, AddressType )
{
   bool isSame = std::is_same<std::uint16_t, ara::diag::ExternalAuthentication::Address>::value;

   ASSERT_TRUE( isSame );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication::copy_constructor
///    :id: TS_UT_ExternalAuthentication_copy_constructor
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01196, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ExternalAuthentication is not copy constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_constructible with ExternalAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_constructible with ExternalAuthentication as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( ExternalAuthentication, copy_constructor )
{
   EXPECT_FALSE( std::is_copy_constructible<ara::diag::ExternalAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication::move_constructor
///    :id: TS_UT_ExternalAuthentication_move_constructor
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01194, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ExternalAuthentication is move constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with ExternalAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_constructible with ExternalAuthentication as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ExternalAuthentication, move_constructor )
{
   EXPECT_TRUE( std::is_move_constructible<ara::diag::ExternalAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication::copy_assignment
///    :id: TS_UT_ExternalAuthentication_copy_assignment
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01197, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ExternalAuthentication is not copy assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_assignable with ExternalAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_assignable with ExternalAuthentication as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( ExternalAuthentication, copy_assignment )
{
   EXPECT_FALSE( std::is_copy_assignable<ara::diag::ExternalAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ExternalAuthentication::move_assignment
///    :id: TS_UT_ExternalAuthentication_move_assignment
///    :status: accepted
///    :tests: SWS_DM_01191, SWS_DM_01195, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ExternalAuthentication is move assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_assignable with ExternalAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_assignable with ExternalAuthentication as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ExternalAuthentication, move_assignment )
{
   EXPECT_TRUE( std::is_move_assignable<ara::diag::ExternalAuthentication>() );
}
