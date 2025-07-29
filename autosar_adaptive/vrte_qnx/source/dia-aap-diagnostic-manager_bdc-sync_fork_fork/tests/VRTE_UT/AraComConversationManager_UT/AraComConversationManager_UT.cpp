//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/core/vector.h"
#include <ara/diag/diag_error_domain.h>

// This file is included before we define private as public.
// So that it is not included with the public access specifier again by FlatCfgFactory.h.
// Otherwise it creates compilation error with some std cpp structures being redefined with public and private access specifiers.
#include "libaradiag_flatcfg_generated.h"

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComConversationManager.h>
#undef private
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <atomic>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Return;
using ::testing::Test;

using bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager;

using _TConversationProxy = ara::diag::internal::proxy::DiagnosticConversationProxy;

constexpr ComErrorDomain g_ComErrorDomain;

namespace {

const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: AraComConversationManager_UT
///    :id: AraComConversationManager_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * AraComConversationManager::AraComConversationManager( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
///         *Test techniques rationale:*
///            * the constructor does nothing with its input parameter, it just forwards it to other internal method,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * AraComConversationManager& AraComConversationManager::getInstance( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
///         * Input: f_flatBufferPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * Valid: AraComConversationManager_createConversationImpls_missingConversation
///            * Invalid: AraComConversationManager_createConversationImpls_missingConfiguration
///
///      * void AraComConversationManager::createConversationImpls( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
///         * Input: f_flatBufferPtr[std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>]
///            * Valid: AraComConversationManager_createConversationImpls_missingConversation
///            * Invalid: AraComConversationManager_createConversationImpls_missingConfiguration
///         * Input: f_flatBufferPtr->conversation()[flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*>*]
///            * Invalid: AraComConversationManager_createConversationImpls_missingConversation
///         * Input: conversationConfig[LIBARADIAGFlatBuffer::Conversation*]
///            * Valid: AraComConversationManager_createConversationImpls_nullInstanceSpecifier
///            * Invalid: AraComConversationManager_createConversationImpls_conversationNullptr
///         * Input: ara::core::Vector<::com::ServiceHandle> serviceHandleVec[ara::com::InstanceIdentifier]
///            * Valid: AraComConversationManager_createConversationImpls_validProxyHandles
///            * Invalid: AraComConversationManager_createConversationImpls_emptyProxyHandles
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetConversation( const ara::diag::MetaInfo& f_metaInfo )
///         * Input: f_metaInfo[const ara::diag::MetaInfo&]
///            * Valid: AraComConversationManager_GetConversation_MetaInfo_Found
///            * Invalid: AraComConversationManager_GetConversation_Invalid_MetaInfo
///         * Input: m_conversationImpls[ara::core::Vector<std::unique_ptr<ara::diag::Conversation::Impl>>]
///            * Empty: AraComConversationManager_GetConversation_conversationImplsEmpty
///            * NonEmpty: AraComConversationManager_GetConversation_MetaInfo_Found
///         * Input: convIdentifier.HasValue()[bool]
///            * true: AraComConversationManager_GetConversation_MetaInfo_Found
///            * false: AraComConversationManager_GetConversation_ConversationIdentifier_Error
///         * Input: convIdentifier.Value().testerAddress[uint16_t]
///            * u16TesterAddress: AraComConversationManager_GetConversation_MetaInfo_Found
///            * != u16TesterAddress: AraComConversationManager_GetConversation_MetaInfo_NotFound
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Vector<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetCurrentActiveConversations()
///         * Input: result.HasValue()[bool]
///            * true: AraComConversationManager_GetCurActConv_kActive
///            * false: AraComConversationManager_GetCurActConv_error
///         * Input: result.Value()[ara::diag::ActivityStatusType]
///            * kActive: AraComConversationManager_GetCurActConv_kActive
///            * kInactive: AraComConversationManager_GetCurActConv_kInActive
///
///         *Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim
class AraComConversationManager_UT
   : public Test
{
public:
   AraComConversationManager_UT()
   {
   }

   virtual ~AraComConversationManager_UT()
   {
   }

   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock m_proxyFactoryMock {};
   ara::diag::ConversationImplMockHelper                              m_conversationImplMockHelper {};
   ara::diag::MetaInfo                                                m_meta_info { metaInfo };
   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg const>      m_flatBuffer_sp { std::make_shared<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>() };
};

/// Verify that the call is discarded on loadconfiguration when configmanager nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_createConversationImpls_missingConfiguration )
{
   EXPECT_DEATH(
   {
      AraComConversationManager conversationManager { nullptr };

      conversationManager.createConversationImpls( nullptr );
   },
      "Configuration error!" );
}

/// Verify that the call is discarded on createConversationImpls when conversation config is nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_createConversationImpls_missingConversation )
{
   EXPECT_DEATH( {
      EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 1U ).WillOnce( Return( nullptr ) );

      AraComConversationManager::getInstance( m_flatBuffer_sp ); },
                 "ConversationConfiguration error!" );
}

/// Verify that the call is discarded on loadconfiguration when instance specifier nullptr.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_createConversationImpls_nullInstanceSpecifier )
{
   EXPECT_DEATH( {
      LIBARADIAGFlatBuffer::Conversation conversation;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

      conversationVec.push_back( &conversation );

      EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
      EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( nullptr ) );
      AraComConversationManager::getInstance( m_flatBuffer_sp ); },
                 "Conversation Config / Instance Specifier null" );
}

/// Verify that the function createConversationImpls() call discarded when instanceSpecifier is not configured.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_createConversationImpls_emptyProxyHandles )
{
   EXPECT_DEATH( {
      LIBARADIAGFlatBuffer::Conversation conversation;
      std::string str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
      const LIBARADIAGFlatBuffer::flatbuffer::String stringPtr( str1.c_str() );
      ara::core::Vector<::com::ServiceHandle> serviceHandleVec;
      LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

      conversationVec.push_back( &conversation );

      EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
      EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
      EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
      AraComConversationManager::getInstance( m_flatBuffer_sp ); },
                 "Empty Proxy Handles" );
}

/// Verify that the function createConversationImpls() creates with valid proxy handles.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_createConversationImpls_validProxyHandles )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
   } );
   AraComConversationManager::getInstance( m_flatBuffer_sp );
}

/// Verify that the function GetConversation() returns correctly when MetaInfo is found.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetConversation_MetaInfo_Found )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );

   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   EXPECT_CALL( m_meta_info, GetValue( _ ) ).Times( 1U ).WillOnce( Return( ara::core::StringView( "F000" ) ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
      EXPECT_CALL( f_impl, implGetConversationIdentifier ).WillOnce( Return( ara::core::Result<ara::diag::Conversation::ConversationIdentifierType>( { "UDS", 0U, 0xF000U } ) ) );
      EXPECT_CALL( f_impl, getConversation() ).Times( 1U );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   conversationManager.GetConversation( m_meta_info );
}

/// Verify that the function GetConversation() returns kGenericError when MetaInfo is not found.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetConversation_MetaInfo_NotFound )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );

   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   EXPECT_CALL( m_meta_info, GetValue( _ ) ).Times( 1U ).WillOnce( Return( ara::core::StringView( "D000" ) ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
      EXPECT_CALL( f_impl, implGetConversationIdentifier ).WillOnce( Return( ara::core::Result<ara::diag::Conversation::ConversationIdentifierType>( { "UDS", 0U, 0xF000U } ) ) );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   ASSERT_TRUE( conversationManager.GetConversation( m_meta_info ).CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// Verify that the function GetConversation() returns kGenericError when MetaInfo is invalid.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetConversation_Invalid_MetaInfo )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );

   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   EXPECT_CALL( m_meta_info, GetValue( _ ) ).Times( 1U ).WillOnce( Return( ara::core::nullopt ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   ASSERT_TRUE( conversationManager.GetConversation( m_meta_info ).CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// Verify that the function GetConversation() returns kGenericError when m_conversationImpls is empty.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetConversation_conversationImplsEmpty )
{
   auto& araComConversationManager { AraComConversationManager::getInstance( nullptr ) };

   araComConversationManager.m_conversationImpls.clear();
   EXPECT_CALL( m_meta_info, GetValue( _ ) ).Times( 1U ).WillOnce( Return( ara::core::nullopt ) );
   ASSERT_TRUE( araComConversationManager.GetConversation( m_meta_info ).CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// Verify that the function GetCurrentActiveConversations() can return the active conversation vector correctly.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetCurActConv_kActive )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
      EXPECT_CALL( f_impl, implGetActivityStatus() ).Times( 1U ).WillOnce( Return( ara::diag::ActivityStatusType::kActive ) );
      EXPECT_CALL( f_impl, getConversation() ).Times( 1U );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   auto convRef_vec { conversationManager.GetCurrentActiveConversations() };

   ASSERT_EQ( 1U, convRef_vec.size() );
}

/// Verify that the function GetCurrentActiveConversations() can return an empty conversation vector when there are no active conversations.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetCurActConv_kInActive )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
      EXPECT_CALL( f_impl, implGetActivityStatus() ).Times( 1U ).WillOnce( Return( ara::diag::ActivityStatusType::kInactive ) );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   auto convRef_vec { conversationManager.GetCurrentActiveConversations() };

   ASSERT_TRUE( convRef_vec.empty() );
}

/// Verify that the function GetCurrentActiveConversations() can return an empty conversation vector when there are errors in getting the activity status.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetCurActConv_error )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
      EXPECT_CALL( f_impl, implGetActivityStatus() ).Times( 1U )
      .WillOnce( Return( ara::core::Result<ara::diag::ActivityStatusType>( ara::diag::DiagErrc::kGenericError ) ) );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   auto convRef_vec { conversationManager.GetCurrentActiveConversations() };

   ASSERT_TRUE( convRef_vec.empty() );
}


/// Verify that the function GetAllConversations() can return the conversations vector correctly.
///
/// Test Methods:
/// test_equi_class
TEST_F( AraComConversationManager_UT, AraComConversationManager_GetAllConversations )
{
   LIBARADIAGFlatBuffer::Conversation                                            conversation;
   std::string                                                                   str1 { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation" };
   const LIBARADIAGFlatBuffer::flatbuffer::String                                stringPtr( str1.c_str() );
   ara::core::Vector<com::ServiceHandle>                                         serviceHandleVec;
   com::ServiceHandle                                                            proxyHandle( ara::com::InstanceIdentifier( "1" ) );
   LIBARADIAGFlatBuffer::flatbuffer::Vector<LIBARADIAGFlatBuffer::Conversation*> conversationVec;

   conversationVec.push_back( &conversation );
   serviceHandleVec.push_back( proxyHandle );
   EXPECT_CALL( m_conversationImplMockHelper, ctor ).Times( 1U );
   EXPECT_CALL( *m_flatBuffer_sp.get(), conversation() ).Times( 2U ).WillRepeatedly( Return( &conversationVec ) );
   EXPECT_CALL( conversation, instanceSpecifier() ).Times( 2U ).WillRepeatedly( Return( &stringPtr ) );
   EXPECT_CALL( m_proxyFactoryMock, getProxyHandles( _ ) ).Times( 1U ).WillOnce( Return( serviceHandleVec ) );
   ON_CALL( m_conversationImplMockHelper, ctor ).WillByDefault( [this](ara::diag::Conversation::Impl& f_impl, auto)
   {
      EXPECT_CALL( f_impl, setProxy( _ ) ).Times( 1U );
      EXPECT_CALL( f_impl, getConversation() ).Times( 1U );
   } );

   AraComConversationManager conversationManager { m_flatBuffer_sp };

   auto convRef_vec { conversationManager.GetAllConversations() };

   ASSERT_EQ( convRef_vec.size(), conversationManager.m_conversationImpls.size() );
}
