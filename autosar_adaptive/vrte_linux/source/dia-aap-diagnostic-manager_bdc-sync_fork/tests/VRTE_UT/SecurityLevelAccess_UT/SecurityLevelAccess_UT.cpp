//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <dia_EngineManager.h>
#include <dia_MockEngineUds.h>


using ::testing::Return;
using ::testing::_;
using ::testing::Matcher;
using ::testing::Eq;
using ::testing::ReturnRef;
using ::testing::Invoke;
using ::testing::SetArgumentPointee;
using ::testing::Test;
using ::testing::An;
#define __INCLUDED_DIA_SECURITY_LEVEL__
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia_SecurityLevelConfiguration.h>
#include <dia_SecurityManager.h>
#include <dia_vrteplugin_rbdiag_udsservices/src/dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#define private   public
/*we want to make some extra checks on internal class variable mRequestType to see if its reset after is being set , etc*/
#include <dia_vrteplugin_rbdiag_udsservices/src/dia/vrteplugin/rbdiag/udsservices/SecurityLevelAccess.h>
#undef private


dia::ukernel::Event::Event( std::string const f_Name )
   : ObjectWithUID( f_Name )
{
}

dia::ukernel::Event::Event( std::string const f_Name, EventHandler* /*f_pHandler*/ )
   : ObjectWithUID( f_Name )
{
}

dia::ukernel::Event::Event( std::string const f_Name, std::shared_ptr<Functor> /*f_spFunctor*/ )
   : ObjectWithUID( f_Name )
{
}

dia::ukernel::Event::Event( std::string const f_Name, CbFuncEvent /*f_cbFunc*/ )
   : ObjectWithUID( f_Name )
{
}

dia::ukernel::Event::Event()
   : ObjectWithUID( getEventName( ukernel::event::enEvIdUnknown ) )
{
}

dia::ukernel::Event::Event( ukernel::event::tenEventId f_Id, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie )
{
}

dia::ukernel::Event::Event( ukernel::event::tenEventId f_Id, std::shared_ptr<ukernel::Functor> f_functor_sp, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_functor_sp{ f_functor_sp }
{
}

dia::ukernel::Event::Event( ukernel::event::tenEventId f_Id, Event::CbFuncEvent f_cbFunc, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_CbFunc{ f_cbFunc }
{
}

dia::ukernel::Event::~Event()
{
}

dia::tDiaResult dia::ukernel::Event::process()
{
   return dia::DIA_SUCCESS;
}

dia::tDiaResult dia::ukernel::Event::execute()
{
   return dia::DIA_SUCCESS;
}

const char* dia::ukernel::event::getEventName( tenEventId /*event*/ )
{
   return "N/A";
}

dia::ukernel::ObjectWithUID::ObjectWithUID( std::string const& /*f_Name*/ )
{
};

namespace dia {

namespace security {

SecurityManager* SecurityManager::mpInstance { nullptr };
bool             SecurityManager::m_force_instance_null { false };
SecurityManager* getInstanceOfSecurityManager()
{
   return SecurityManager::getInstance();
}

void deleteInstanceOfSecurityManager( void )
{
   SecurityManager::deleteInstance();
}

void force_instance_security_manager_null()
{
   SecurityManager::force_instance_null();
}

void force_instance_security_manager_reset()
{
   SecurityManager::force_instance_null_reset();
}

} // namespace security

} // namespace dia


namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief used to access protected methods of class SecurityLevelAccess
class SecurityLevelAccess_extended
   : public SecurityLevelAccess
{
public:
   SecurityLevelAccess_extended( const std::string& name, std::unique_ptr<security::SecurityLevelConfiguration> config,
                                 std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier )
      : SecurityLevelAccess( name, std::move( config ), process_proxy, ara_diag_instance_specifier )
   {
   };


   bool call_vFsmEvaluateOperationMode()
   {
      this->vFsmEvaluateOperationMode( nullptr );

      return true;
   }

   bool call_vFsmCancelConfirmed()
   {
      this->vFsmCancelConfirmed( nullptr );

      return true;
   }

   bool call_vFsmCancelProcessing()
   {
      this->vFsmCancelProcessing( nullptr );

      return true;
   }

   bool call_isCanceled()
   {
      return this->isCanceled( nullptr );
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

class SecurityLevelAccess_UT
   : public Test
{
public:
   SecurityLevelAccess_UT()
      : ::testing::Test(),
        mpMockSecurityManager( nullptr )
   {
   }

   virtual ~SecurityLevelAccess_UT()
   {
   }

   dia::tDiaResult fakeAddSecurityLevelFail( std::shared_ptr<dia::security::SecurityLevel> p_security );
   dia::tDiaResult fakeAddSecurityLevelSuccess( std::shared_ptr<dia::security::SecurityLevel> p_security );

protected:
   virtual void SetUp()
   {
      mpMockSecurityManager          = dia::security::getInstanceOfSecurityManager();
      mpMockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      //mockSecurityLevel              = std::make_shared<dia::security::SecurityLevelMock>( );
   }

   /// @brief called at the end of each testcase
   virtual void TearDown()
   {
      dia::security::deleteInstanceOfSecurityManager();
      dia::security::SecurityManager::mpInstance = nullptr;
   }

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> mpMockUdsServiceHandlerWrapper;
   dia::security::SecurityManager*                                                     mpMockSecurityManager;
   //std::shared_ptr<dia::security::SecurityLevelMock> mockSecurityLevel;

   const uint8_t REQUEST_TYPE_INVALID     = 0;
   const uint8_t REQUEST_TYPE_GET_SEED    = 1;
   const uint8_t REQUEST_TYPE_COMPARE_KEY = 2;
};

dia::tDiaResult SecurityLevelAccess_UT::fakeAddSecurityLevelFail( std::shared_ptr<dia::security::SecurityLevel> /*p_security*/ )
{
   return dia::DIA_FAILED;
}

dia::tDiaResult SecurityLevelAccess_UT::fakeAddSecurityLevelSuccess( std::shared_ptr<dia::security::SecurityLevel> /*p_security*/ )
{
   return dia::DIA_SUCCESS;
}

/// Test vOnCancel.
/// Verify that cancel() is called.
TEST_F( SecurityLevelAccess_UT, vOnCancel )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evCancel, nullptr ) ).Times( 1 );

   security_level_access_obj->vOnCancel();
}

/// Test that when we call deactivate its succceeded.
/// Verify that deactivate() is called.
TEST_F( SecurityLevelAccess_UT, deactivate )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = nullptr;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   EXPECT_EQ( dia::DIA_SUCCESS, security_level_access_obj->deactivate() );
}


/// Test that we have a positive response from the test app but we didnt expect to have any answer.
/// Verify that the error code for general reject and request type invalid are set.
TEST_F( SecurityLevelAccess_UT, onServiceResponse_positive_response_uknown_service )
{
   const uint8_t REQUEST_TYPE_INVALID = 0;

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serv_resp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   security_level_access_obj->onServiceResponseInternal( serv_resp );
   EXPECT_EQ( security_level_access_obj->mErrorCode, dia::DIA_E_GENERAL_REJECT ); /*mErrorCode is private in original class SecurityLevel but public in our fake one*/
   EXPECT_EQ( security_level_access_obj->mRequestType, REQUEST_TYPE_INVALID );    /*mRequestType has to be reset at the end*/
}


/// Test that test app responds with a valid key response.
/// Verify that acceptEvent  and loadLockStatus functions are called.
TEST_F( SecurityLevelAccess_UT, onServiceResponse_positive_response_valid_key )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );


   const uint8_t REQUEST_TYPE_COMPARE_KEY = 2;

   security_level_access_obj->mRequestType = REQUEST_TYPE_COMPARE_KEY;

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock;

   sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evOnKeyValidationDone, nullptr, dia::DIA_E_NO_ERROR ) ).Times( 1 );
   EXPECT_CALL( *sec_level_mock, loadLockStatus() ).Times( 1 );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serv_resp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   security_level_access_obj->onServiceResponseInternal( serv_resp );
   EXPECT_EQ( security_level_access_obj->mErrorCode, dia::DIA_E_NO_ERROR ); /*onKeyValidationResult() execution */
   EXPECT_EQ( security_level_access_obj->mIsPassedKeyValid, true );         /*onKeyValidationResult() execution*/
}


/// Test that test app responds with a valid seed response.
/// Verify that initializeSeed and acceptEvent functions are called.
TEST_F( SecurityLevelAccess_UT, onServiceResponse_positive_response_valid_seed )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   security_level_access_obj->mRequestType = REQUEST_TYPE_GET_SEED;                               // simulate we requested previously a get seed serv request via ara::com

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, initializeSeed() ).Times( 1 );
   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evOnSeedAvailable, nullptr ) ).Times( 1 );
   ara::core::Vector<uint8_t>                             responseData { 0x01 };
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serv_resp( std::move( responseData ) );                                                                          // make the size >0 , dont care whats inside

   security_level_access_obj->onServiceResponseInternal( serv_resp );

   EXPECT_EQ( security_level_access_obj->mErrorCode, dia::DIA_E_NO_ERROR );    /* no error on pos resp*/
   EXPECT_EQ( security_level_access_obj->mRequestType, REQUEST_TYPE_INVALID ); /*mRequestType has to be reset at the end*/
}


/// Test scenario when test app responds with a negative response for compare key
/// Verify that initializeSeed and acceptEvent are called
TEST_F( SecurityLevelAccess_UT, onServiceResponse_negative_response_compare_key )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   security_level_access_obj->mRequestType = REQUEST_TYPE_COMPARE_KEY; // simulate we requested previously a get seed serv request via ara::com

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, initializeSeed() ).Times( 0 );          /*this shouldnt be called */
   EXPECT_CALL( *sec_level_mock, acceptEvent( _, nullptr ) ).Times( 0 ); /*this shouldnt be called */
   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evOnKeyValidationDone, nullptr, dia::DIA_E_CONDITIONS_NOT_CORRECT ) ).Times( 1 );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serv_resp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect ); // simulate the test app returned a negative response

   security_level_access_obj->onServiceResponseInternal( serv_resp );

   EXPECT_EQ( security_level_access_obj->mErrorCode, dia::DIA_E_CONDITIONS_NOT_CORRECT ); /* set error on neg resp*/
   EXPECT_EQ( security_level_access_obj->mRequestType, REQUEST_TYPE_INVALID );            /*mRequestType has to be reset at the end*/
}


/// Test scenario when test app responds with a negative response for get seed
/// Verify that initializeSeed and acceptEvent are called
TEST_F( SecurityLevelAccess_UT, onServiceResponse_negative_response_get_seed )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   security_level_access_obj->mRequestType = REQUEST_TYPE_GET_SEED; // simulate we requested previously a get seed serv request via ara::com

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, initializeSeed() ).Times( 0 );                                                                                                      /*this shouldnt be called */
   EXPECT_CALL( *sec_level_mock, acceptEvent( _, nullptr ) ).Times( 0 );                                                                                             /*this shouldnt be called */
   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evOnKeyValidationDone, nullptr, dia::DIA_E_CONDITIONS_NOT_CORRECT ) ).Times( 0 ); /*this shouldnt be called */

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serv_resp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect ); // simulate the test app returned a negative response

   security_level_access_obj->onServiceResponseInternal( serv_resp );

   EXPECT_EQ( security_level_access_obj->mErrorCode, dia::DIA_E_CONDITIONS_NOT_CORRECT ); /*set the error*/
   EXPECT_EQ( security_level_access_obj->mRequestType, REQUEST_TYPE_INVALID );            /*mRequestType has to be reset at the end*/
}

/// Test scenario when plugin activate passed
/// Verify that activate function returns success
TEST_F( SecurityLevelAccess_UT, activate_success )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, initialize() ).Times( 1 );

   dia::security::SecurityManager* sec_mng = dia::security::getInstanceOfSecurityManager();

   EXPECT_NE( sec_mng, nullptr );
   EXPECT_CALL( *sec_mng, addSecurityLevel( _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );

   auto r = security_level_access_obj->activate();

   EXPECT_EQ( r, dia::DIA_SUCCESS ); /*expect that activate passed*/
   /* no need to delete sec_mng as its dealocated on teardown*/
}


/// Test scenario when plugin activate fails when  security manager instance is null
/// Verify that activate returns failure
TEST_F( SecurityLevelAccess_UT, activate_returns_error )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );


   dia::security::SecurityManager* sec_mng = dia::security::getInstanceOfSecurityManager();

   EXPECT_NE( sec_mng, nullptr );                    /*as expected*/

   dia::security::deleteInstanceOfSecurityManager(); /*delete the instance*/
   dia::security::force_instance_security_manager_null();

   sec_mng = dia::security::getInstanceOfSecurityManager();
   EXPECT_EQ( sec_mng, nullptr ); /*forced to return null*/

   auto r = security_level_access_obj->activate();

   EXPECT_EQ( r, dia::DIA_FAILED ); /*expect that activate failed*/
   /*cleanup*/
   dia::security::force_instance_security_manager_reset();
   sec_mng = dia::security::getInstanceOfSecurityManager();  /*forced to return normally */
   EXPECT_NE( sec_mng, nullptr );                            /*checked non null instance returned*/
   /* no need to delete sec_mng as its dealocated on teardown*/
}

/// Test scenario when denyKey is called by the core
/// Verify that denyKey is called
TEST_F( SecurityLevelAccess_UT, denyKey )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>( "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );

   std::vector<uint8_t> key_value;

   auto r = security_level_access_obj->denyKey( key_value );

   EXPECT_EQ( r, dia::DIA_SUCCESS );
}

/// Test scenario when acceptKey is called by the core
/// Verify that acceptKey is called
TEST_F( SecurityLevelAccess_UT, acceptKey )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );


   security_level_access_obj->mErrorCode = dia::DIA_E_RESPONSE_PENDING;

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   std::vector<uint8_t>                                        key_value { 1U, 2U, 3U };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evKeyReceived, &key_value, dia::DIA_E_RESPONSE_PENDING ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper,
                process( _, ara::core::String( "InstanceSpecifier" ), _ ) )
   .Times( 1 );

   auto r = security_level_access_obj->acceptKey( key_value );

   EXPECT_EQ( r, dia::DIA_SUCCESS );
}


/// Test scenario when acceptKey is called by the core but there is no pending state
/// Verify that acceptKey returns early and no process method is called
TEST_F( SecurityLevelAccess_UT, acceptKey_not_pending )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );

   security_level_access_obj->mErrorCode = dia::DIA_FAILED;

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock =
      std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   std::vector<uint8_t>                                        key_value { 0x01U, 0x02U, 0x03U };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evKeyReceived, &key_value, dia::DIA_E_RESPONSE_PENDING ) )
   .WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, _, _ ) ).Times( 0 );

   auto r = security_level_access_obj->acceptKey( key_value );

   EXPECT_EQ( r, dia::DIA_FAILED );
}

/// Test scenario when vFsmEvaluateOperationMode_not_null is called and mpFSM is null
/// Verify that vFsmEvaluateOperationMode call doesnt crash
TEST_F( SecurityLevelAccess_UT, vFsmEvaluateOperationMode_null )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess_extended>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );

   auto r = security_level_access_obj->call_vFsmEvaluateOperationMode();

   ASSERT_EQ( r, true );
}

/// Test vFsmCancelConfirmed.
/// Verify that notifyCancellationConfirmed() is called.
TEST_F( SecurityLevelAccess_UT, vFsmCancelConfirmed )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess_extended>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *sec_level_mock, notifyCancellationConfirmed() ).Times( 1 );

   security_level_access_obj->mIsCanceled = true;

   auto r = security_level_access_obj->call_vFsmCancelConfirmed();

   ASSERT_EQ( r, true );
   ASSERT_EQ( security_level_access_obj->mIsCanceled, false );
}

/// Test vFsmCancelProcessing.
/// Verify that cancel() is called.
TEST_F( SecurityLevelAccess_UT, vFsmCancelProcessing )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = mpMockUdsServiceHandlerWrapper;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess_extended>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );
   const auto nr_times_cancel_method_called = 1;

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, cancel( ara::core::String( "InstanceSpecifier" ) ) ).Times( nr_times_cancel_method_called );
   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evCancellationConfirmed, nullptr ) ).Times( 1 );

   security_level_access_obj->mIsCanceled = false;

   auto r = security_level_access_obj->call_vFsmCancelProcessing();

   ASSERT_EQ( r, true );
   ASSERT_EQ( security_level_access_obj->mIsCanceled, true );
}

/// Test vFsmCancelProcessing.
/// Verify that cancel() is NOT called.
TEST_F( SecurityLevelAccess_UT, vFsmCancelProcessing_processProxy_null )
{
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> processProxy              = nullptr;
   std::unique_ptr<dia::security::SecurityLevelConfiguration>                          l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                                                security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess_extended>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), processProxy, "InstanceSpecifier" );
   const auto nr_times_cancel_method_called = 0;

   std::shared_ptr<dia::security::SecurityLevelMock> sec_level_mock = std::dynamic_pointer_cast<dia::security::SecurityLevelMock>( security_level_access_obj );

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, cancel( ara::core::String( "InstanceSpecifier" ) ) ).Times( nr_times_cancel_method_called );
   EXPECT_CALL( *sec_level_mock, acceptEvent( dia::security::dia_SecurityLevelFSM::evCancellationConfirmed, nullptr ) ).Times( 1 );

   security_level_access_obj->mIsCanceled = false;

   auto r = security_level_access_obj->call_vFsmCancelProcessing();

   ASSERT_EQ( r, true );
   ASSERT_EQ( security_level_access_obj->mIsCanceled, true );
}

/// Test isCanceled when mIsCanceled is true.
/// Verify that return value is true.
TEST_F( SecurityLevelAccess_UT, isCanceled_true )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess_extended>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );

   security_level_access_obj->mIsCanceled = true;

   auto r = security_level_access_obj->call_isCanceled();

   ASSERT_EQ( r, true );
}

/// Test isCanceled when mIsCanceled is false.
/// Verify that return value is false.
TEST_F( SecurityLevelAccess_UT, isCanceled_false )
{
   std::unique_ptr<dia::security::SecurityLevelConfiguration> l_sec_level_config        = std::make_unique<dia::security::SecurityLevelConfiguration>();
   auto                                                       security_level_access_obj = std::make_shared<dia::vrteplugin::rbdiag::udsservices::SecurityLevelAccess_extended>(
      "SECA_LEVEL_1", std::move( l_sec_level_config ), mpMockUdsServiceHandlerWrapper, "InstanceSpecifier" );

   security_level_access_obj->mIsCanceled = false;

   auto r = security_level_access_obj->call_isCanceled();

   ASSERT_EQ( r, false );
}
