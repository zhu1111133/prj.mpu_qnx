//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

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

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/ReadDataByIdentifier.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia_EngineManager.h>

namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

} // namespace dia

class ReadDataByIdentifier_UT
   : public Test
{
public:
   ReadDataByIdentifier_UT()
      : ::testing::Test(),
        mpMockEngineManager( nullptr )
   {
   }

   virtual ~ReadDataByIdentifier_UT()
   {
   }

   dia::tDiaResult fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine );
   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine );

protected:
   virtual void SetUp()
   {
      mpMockEngineManager            = dia::engine::getInstanceOfEngineManager();
      mpMockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      minRespLength                  = 0;
      maxRespLength                  = 10;
   }

   virtual void TearDown()
   {
      delete mpMockEngineManager;
      dia::engine::EngineManager::mpInstance = nullptr;
   }

   dia::engine::EngineServer                                                           mMockEngineServer;
   dia::engine::EngineManager*                                                         mpMockEngineManager;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> mpMockUdsServiceHandlerWrapper;
   std::uint32_t                                                                       minRespLength;
   std::uint32_t                                                                       maxRespLength;
};

dia::tDiaResult ReadDataByIdentifier_UT::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_FAILED;
}

dia::tDiaResult ReadDataByIdentifier_UT::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_SUCCESS;
}

/// Test vOnCancel.
/// Verify that cancel() is called.
TEST_F( ReadDataByIdentifier_UT, vOnCancel )
{
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   ara::core::String                                          ara_diag_instance_specifier( "isp" );

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), cancel( ara_diag_instance_specifier ) ).Times( 1 );
   EXPECT_CALL( rdbi, vCancellationConfirmed() ).Times( 1 );
   rdbi.vOnCancel();
}


/// Test onServiceResponse for NRC.
/// Verify that vSendNegativeResponse is called with 0x10U for NRC.
TEST_F( ReadDataByIdentifier_UT, onServiceResponse_NRC )
{
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse     service_response( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   rdbi.onServiceResponse( service_response );
}

/// Test onServiceResponse for Postive scenario.
/// Verify that vSetPosResp is called.
TEST_F( ReadDataByIdentifier_UT, onServiceResponse_OK )
{
   dia::engine::MessageBuffer                                 mb {};
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse     service_response( { 0x88 } );


   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 4 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 3, 1, _ ) ).Times( 1 );
   EXPECT_CALL( rdbi, vResReadyAndQuit() ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test vProcessRequest.
/// Verify that process() is called.
TEST_F( ReadDataByIdentifier_UT, vProcessRequest )
{
   uint8_t                                                     udsMessage[3] = { 0x22, 0x00, 0x88 };
   dia::engine::MessageBuffer                                  mb {};
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier  rdbi( 0x88, mpMockUdsServiceHandlerWrapper, ara_diag_instance_specifier, minRespLength, maxRespLength );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( rdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 3 ) );
   EXPECT_CALL( mb, getMessage() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, _, _ ) ).Times( 1 );
   rdbi.vProcessRequest( args );
}

/// Test deactivate.
/// Verify that DIA_SUCCESS is returned.
TEST_F( ReadDataByIdentifier_UT, deactivate )
{
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   auto                                                       result = rdbi.deactivate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test activate() for failed queryEngineServer.
/// Verify that DIA_FAILED is returned due to failure of queryEngineServer.
TEST_F( ReadDataByIdentifier_UT, activate_queryEngineServerFails )
{
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadDataByIdentifier_UT::fakeQueryEngineServerFail ) );
   auto result = rdbi.activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test activate() for failed bAddServiceHandler.
/// Verify that DIA_FAILED is returned due to failure of bAddServiceHandler.
TEST_F( ReadDataByIdentifier_UT, activate_bAddServiceHandlerFails )
{
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadDataByIdentifier_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   auto result = rdbi.activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test activate() for positive scenario.
/// Verify that DIA_SUCCESS is returned.
TEST_F( ReadDataByIdentifier_UT, activate_OK )
{
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ReadDataByIdentifier_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   auto result = rdbi.activate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test the ReadDataByIdentifier onServiceResponse method when bytesRespLengthMap is empty
/// Verify that vSendNegativeResponse is called with NRC 0x10 (GeneralReject)
TEST_F( ReadDataByIdentifier_UT, onServiceResponse_invalid_ResponseLength_Configured )
{
   minRespLength = 0;
   maxRespLength = 0;
   dia::engine::MessageBuffer                                 mb {};
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse     service_response( { 0x88 } );


   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadDataByIdentifier onServiceResponse method when DID is configured with multiple data element, one of the dataElement is variable and response length is less than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x10 (GeneralReject)
TEST_F( ReadDataByIdentifier_UT, onServiceResponse_dataElement_VariableSize_ResponseTooShort )
{
   minRespLength = 2;
   maxRespLength = 3;

   dia::engine::MessageBuffer                                 mb {};
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse     service_response( { 0x01 } );


   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadDataByIdentifier onServiceResponse method when DID is configured with multiple data element, one of the dataElement is variable and response length is greater than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x14
TEST_F( ReadDataByIdentifier_UT, onServiceResponse_dataElement_VariableSize_ResponseTooLong )
{
   minRespLength = 2;
   maxRespLength = 3;

   dia::engine::MessageBuffer                                 mb {};
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse     service_response( { 0x01, 0x02, 0x03, 0x04 } );


   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}

/// Test the ReadDataByIdentifier onServiceResponse method when DID is configured with multiple data element, one of the dataElement is fixed size and response length is not equal to configured value
/// Verify that vSendNegativeResponse is called with NRC 0x14
TEST_F( ReadDataByIdentifier_UT, onServiceResponse_dataElement_FixedSize_RespsizeNotEqual )
{
   minRespLength = 2;
   maxRespLength = 2;

   dia::engine::MessageBuffer                                 mb {};
   dia::vrteplugin::rbdiag::udsservices::ReadDataByIdentifier rdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp", minRespLength, maxRespLength );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse     service_response( { 0x01, 0x02, 0x03 } );


   EXPECT_CALL( rdbi, vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) ) ).Times( 1 );
   rdbi.onServiceResponse( service_response );
}
