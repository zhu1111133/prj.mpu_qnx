//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <dia/vrteplugin/rbdiag/udsservices/AuthenticationService.h>

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationManagerMock.h>
#include <dia_InterfaceManager.h>
#include <dia_EngineManager.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <tuple>

using ::testing::Return;
using ::testing::ReturnRef;

using namespace dia::vrteplugin::rbdiag::udsservices::authentication;
using namespace bosch::vrte::dia::rb_diag_udsservices;

namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

} // namespace dia

/// @brief Test fixture for AuthenticationService class tests
class AuthenticationService_UT
   : public ::testing::Test
{
public:
   AuthenticationService_UT()
      : m_mockEngineManager( nullptr )
   {
   }

   virtual ~AuthenticationService_UT() = default;

public:
   virtual void SetUp()
   {
      m_mockEngineManager            = dia::engine::getInstanceOfEngineManager();
      m_mockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
   }

   virtual void TearDown()
   {
      delete m_mockEngineManager;
      dia::engine::EngineManager::mpInstance = nullptr;
   }

   dia::engine::EngineServer                                                           m_mockEngineServer;
   dia::engine::EngineManager*                                                         m_mockEngineManager;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> m_mockUdsServiceHandlerWrapper;
   AuthenticationManagerMock                                                           m_authenticationManagerMock;
   dia::ukernel::InterfaceManagerMock<IAuthenticationManager>                          m_interfaceManagerMock;
};

/// @brief Test fixture for parameterized tests of externally processed subfunctions
class AuthenticationService_UT_ExternalSubfunctions
   : public AuthenticationService_UT,
     public ::testing::WithParamInterface<uint8_t>
{
};

namespace {

constexpr uint32_t DIA_LENGTH_DEAUTHENTICATION_SUBFUNCTION { 0x3U };
constexpr uint32_t DIA_LENGTH_AUTHENTICATION_CONFIGURATION_SUBFUNCTION { 0x3U };
constexpr uint32_t DIA_LENGTH_SID { 0x1U };
constexpr uint32_t DIA_LENGTH_SUBFUNCTION { 0x1U };

} // namespace

/// Test cancellation method of AuthenticationService
TEST_F( AuthenticationService_UT, vOnCancel )
{
   ara::core::String                                           araDiagInstanceSpecifier( "pPortAuthentication" );
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, araDiagInstanceSpecifier, 0x11 );

   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper.get(), cancel( araDiagInstanceSpecifier ) ).Times( 1 );
   EXPECT_CALL( authenticationHandler, vCancellationConfirmed ).Times( 1 );
   authenticationHandler.vOnCancel();
}


/// Test onServiceResponse method with a negative respose
TEST_F( AuthenticationService_UT, onServiceResponse_NRC )
{
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_CALL( authenticationHandler, vSendNegativeResponse( 0x10U ) ).Times( 1 ); // NRC 0x10 GeneralReject
   authenticationHandler.onServiceResponse( serviceResponse );
}

/// Test onServiceResponse method with a positive respose
TEST_F( AuthenticationService_UT, onServiceResponse_positive )
{
   dia::engine::MessageBuffer                                  messageBuffer {};
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );

   std::vector<uint8_t> responseData { 0x10, 0x01 };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( responseData ) );

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ::testing::ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageBuffer, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( messageBuffer, vSetDataLength( static_cast<uint16_t>( DIA_LENGTH_SID + DIA_LENGTH_SUBFUNCTION + 2U ) ) ).Times( 1 ); // SID + Subfunction + 2bytes response data
   EXPECT_CALL( messageBuffer, setDataArray( 2, 2, _ ) ).Times( 1 );
   EXPECT_CALL( authenticationHandler, vResReadyAndQuit() ).Times( 1 );

   authenticationHandler.onServiceResponse( serviceResponse );
}

/// Test vProcessRequest for all externally processed subfunctions
TEST_P( AuthenticationService_UT_ExternalSubfunctions, vProcessRequest_externalSubFunctions )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x01, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   ara::core::String                                           araDiagInstanceSpecifier( "pPortAuthentication" );
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x01, m_mockUdsServiceHandlerWrapper, araDiagInstanceSpecifier, 0x1122 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   udsMessage[1] = GetParam();

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( messageBuffer, getMessage() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper, process( _, araDiagInstanceSpecifier, _ ) ).Times( 1 );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );

   authenticationHandler.vProcessRequest( args );
}

INSTANTIATE_TEST_CASE_P( vProcessRequest_externalSubFunctions, AuthenticationService_UT_ExternalSubfunctions, ::testing::Values( 0x01, 0x02, 0x03 ) );

/// Test vProcessRequest for subfunction deAuthentication
TEST_F( AuthenticationService_UT, vProcessRequest_deauthentication )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x00, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   dia::ukernel::MessageMock                                   messageMock;
   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x01, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x1122 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 4 + 3 ).WillRepeatedly( ReturnRef( messageBuffer ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( messageBuffer, getMessage() ).Times( 2 ).WillRepeatedly( [message] ()
   {
      return message;
   } );

   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );

   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this]( IAuthenticationManager** arg0 )
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( m_authenticationManagerMock, deauthenticate( _ ) ).Times( 1 );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );


   EXPECT_CALL( messageBuffer, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( messageBuffer, vSetDataLength( DIA_LENGTH_DEAUTHENTICATION_SUBFUNCTION ) ).Times( 1 );
   EXPECT_CALL( messageBuffer, setDataArray( 2, 1, _ ) ).WillOnce( []( auto f_arg0, auto f_arg1, auto f_arg2 )
   {
      static_cast<void>( f_arg0 );
      static_cast<void>( f_arg1 );
      EXPECT_EQ( *f_arg2, 0x10 );

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( authenticationHandler, vResReadyAndQuit() ).Times( 1 );

   authenticationHandler.vProcessRequest( args );
}

/// Test vProcessRequest for subfunction deAuthentication failure because of queryInterface
TEST_F( AuthenticationService_UT, vProcessRequest_deauthentication_queryInterface_failed )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x00, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   dia::ukernel::MessageMock                                   messageMock;
   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x01, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 4 ).WillRepeatedly( ReturnRef( messageBuffer ) );

   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( messageBuffer, getMessage() ).Times( 2 ).WillRepeatedly( [message] ()
   {
      return message;
   } );

   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );

   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this]( IAuthenticationManager** arg0 )
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_FAILED;
   } );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );
   EXPECT_CALL( authenticationHandler, vSendNegativeResponse( 0x10 ) ).Times( 1 );

   authenticationHandler.vProcessRequest( args );
}

/// Test vProcessRequest method failed to get tester address
TEST_F( AuthenticationService_UT, vProcessRequest_failedToGetTesterAddress )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x00, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   dia::ukernel::MessageMock                                   messageMock;
   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   ara::core::String                                           araDiagInstanceSpecifier( "pPortAuthentication" );
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, araDiagInstanceSpecifier, 0x1122 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 4 ).WillRepeatedly( ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageMock, getPropertyUInt64( "TesterAddress", _ ) ).WillOnce( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( messageBuffer, getMessage() ).Times( 2 ).WillRepeatedly( Return( message ) );
   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );

   EXPECT_CALL( authenticationHandler, vSendNegativeResponse( 0x10 ) ).Times( 1 );

   authenticationHandler.vProcessRequest( args );
}

/// Test vProcessRequest method for authenticationConfiguration subfunction
TEST_F( AuthenticationService_UT, vProcessRequest_authenticationConfiguration )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x08, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x08, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x1122 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 3 + 3 ).WillRepeatedly( ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( messageBuffer, getMessage() ).WillOnce( Return( message ) );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );

   EXPECT_CALL( messageBuffer, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( messageBuffer, vSetDataLength( DIA_LENGTH_AUTHENTICATION_CONFIGURATION_SUBFUNCTION ) ).Times( 1 );
   EXPECT_CALL( messageBuffer, setDataArray( 2, 1, _ ) ).WillOnce( []( auto f_arg0, auto f_arg1, auto f_arg2 )
   {
      static_cast<void>( f_arg0 );
      static_cast<void>( f_arg1 );
      EXPECT_EQ( *f_arg2, 0x02 );

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( authenticationHandler, vResReadyAndQuit() ).Times( 1 );

   authenticationHandler.vProcessRequest( args );
}

// Test Method
// test_interface
/// Test vProcessRequest for subfunction transmitCertificate (0x04) with certificate evaluation id supported
TEST_F( AuthenticationService_UT, vProcessRequest_transmitCertificate )
{
   uint8_t udsMessage[6] = { 0x29, 0x04, 0x11, 0x22, 0x00, 0x01 };

   ara::core::String          araDiagInstanceSpecifier( "pPortAuthentication" );
   dia::engine::MessageBuffer messageBuffer {};

   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x04, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x1122 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( messageBuffer, getMessage() ).WillOnce( Return( message ) );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );

   EXPECT_CALL( *m_mockUdsServiceHandlerWrapper, process( _, araDiagInstanceSpecifier, _ ) ).Times( 1 );

   authenticationHandler.vProcessRequest( args );
}

// Test Method
// test_interface, test
/// Test vProcessRequest for subfunction transmitCertificate (0x04) with certificate evaluation id not supported
TEST_F( AuthenticationService_UT, vProcessRequest_transmitCertificate_evaluationIdNotSupported )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x04, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x04, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x0121 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( messageBuffer, getMessage() ).WillOnce( Return( message ) );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );

   EXPECT_CALL( authenticationHandler, vSendNegativeResponse( 0x31 ) ).Times( 1 ); // NRC 0x31 RequestOutOfRange

   authenticationHandler.vProcessRequest( args );
}

/// Test vProcessRequest for an invalid subfunction
TEST_F( AuthenticationService_UT, vProcessRequest_invalidSubfunction )
{
   uint8_t                    udsMessage[6] = { 0x29, 0x06, 0x11, 0x22, 0x00, 0x01 };
   dia::engine::MessageBuffer messageBuffer {};

   const auto                                                  message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x04, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x1122 );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( authenticationHandler, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( messageBuffer ) );
   EXPECT_CALL( messageBuffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( messageBuffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( messageBuffer, getMessage() ).WillOnce( Return( message ) );

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, _, _ ) ).Times( 1 );

   EXPECT_CALL( authenticationHandler, vSendNegativeResponse( 0x12 ) ).Times( 1 );                                                                       // NRC 0x12 SubfunctionNotSupported

   authenticationHandler.vProcessRequest( args );
}

/// Test deactivate method AuthenticationService class
TEST_F( AuthenticationService_UT, deactivate )
{
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );

   ASSERT_EQ( authenticationHandler.deactivate(), dia::DIA_SUCCESS );
}

/// Test activate method of AuthenticationService class when queryEngineServer fails
TEST_F( AuthenticationService_UT, activate_queryEngineServerFails )
{
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );

   EXPECT_CALL( *m_mockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineServer**>() ) ).WillOnce( [this]( auto f_arg0, auto f_arg1 )
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_mockEngineServer;

      return dia::DIA_FAILED;
   } );

   ASSERT_EQ( authenticationHandler.activate(), dia::DIA_FAILED );
}

/// Test activate method of AuthenticationService class when adding the service handler fails
TEST_F( AuthenticationService_UT, activate_bAddServiceHandlerFails )
{
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );

   EXPECT_CALL( *m_mockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineServer**>() ) ).WillOnce( [this]( auto f_arg0, auto f_arg1 )
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_mockEngineServer;

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( m_mockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );

   ASSERT_EQ( authenticationHandler.activate(), dia::DIA_FAILED );
}

/// Test activate method of AuthenticationService class success return value
TEST_F( AuthenticationService_UT, activate_success )
{
   dia::vrteplugin::rbdiag::udsservices::AuthenticationService authenticationHandler( 0x02, m_mockUdsServiceHandlerWrapper, "pPortAuthentication", 0x11 );

   EXPECT_CALL( *m_mockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, ::testing::An<dia::engine::EngineServer**>() ) ).WillOnce( [this]( auto f_arg0, auto f_arg1 )
   {
      static_cast<void>( f_arg0 );
      *f_arg1 = &m_mockEngineServer;

      return dia::DIA_SUCCESS;
   } );

   EXPECT_CALL( m_mockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ASSERT_EQ( authenticationHandler.activate(), dia::DIA_SUCCESS );
}
