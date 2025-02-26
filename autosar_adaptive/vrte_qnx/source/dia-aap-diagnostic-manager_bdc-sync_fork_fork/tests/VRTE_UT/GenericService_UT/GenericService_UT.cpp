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

#include "../GenericService_UT/mocks/dia_EngineManager.h"
#include <dia/vrteplugin/rbdiag/udsservices/GenericService.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>

namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

} // namespace dia

class GenericService_UT
   : public Test
{
public:
   GenericService_UT()
      : ::testing::Test(),
        mpMockEngineManager( nullptr )
   {
   }

   virtual ~GenericService_UT()
   {
   }

   dia::tDiaResult fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine );
   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine );

protected:
   virtual void SetUp()
   {
      mpMockEngineManager            = dia::engine::getInstanceOfEngineManager();
      mpMockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
   }

   virtual void TearDown()
   {
      delete mpMockEngineManager;
      dia::engine::EngineManager::mpInstance = nullptr;
   }

   dia::engine::EngineServer                                                           mMockEngineServer;
   dia::engine::EngineManager*                                                         mpMockEngineManager;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> mpMockUdsServiceHandlerWrapper;
};

dia::tDiaResult GenericService_UT::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_FAILED;
}

dia::tDiaResult GenericService_UT::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_SUCCESS;
}

/// Test vOnCancel.
/// Verify that cancel() is called.
TEST_F( GenericService_UT, vOnCancel )
{
   dia::vrteplugin::rbdiag::udsservices::GenericService rdd( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );
   ara::core::String                                    ara_diag_instance_specifier( "isp" );

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), cancel( ara_diag_instance_specifier ) ).Times( 1 );
   EXPECT_CALL( rdd, vCancellationConfirmed() ).Times( 1 );
   rdd.vOnCancel();
}


/// Test onServiceResponse for NRC.
/// Verify that vSendNegativeResponse is called with 0x10U for NRC.
TEST_F( GenericService_UT, onServiceResponse_NRC )
{
   dia::vrteplugin::rbdiag::udsservices::GenericService   rdd( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_CALL( rdd, vSendNegativeResponse( 0x10U ) ).Times( 1 ); // NRC 0x10 GenrealReject
   rdd.onServiceResponse( service_response );
}

/// Test onServiceResponse for Postive scenario.
/// Verify that vSetPosResp is called.
TEST_F( GenericService_UT, onServiceResponse_OK )
{
   dia::engine::MessageBuffer                           mb {};
   dia::vrteplugin::rbdiag::udsservices::GenericService rdd( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );
   // lengthFormatIdentifier = 0x10 (one byte for maxNumberOfBlockLength)
   // maxNumberOfBlockLength = 0x01 (send only one byte per transmission)
   std::vector<uint8_t> response_data { 0x10, 0x01 };

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse service_response( std::move( response_data ) );

   EXPECT_CALL( rdd, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( mb, vSetDataLength( 3 ) ).Times( 1 );
   EXPECT_CALL( mb, setDataArray( 1, 2, _ ) ).Times( 1 );
   EXPECT_CALL( rdd, vResReadyAndQuit() ).Times( 1 );
   rdd.onServiceResponse( service_response );
}

/// Test vProcessRequest.
/// Verify that process() is called.
TEST_F( GenericService_UT, vProcessRequest )
{
   // dataFormatIdentifier = 0x00
   // addressAndLengthFormatIdentifier = 0x11
   // memoryaddress = 0x00 (start from address 0)
   // memorySize = 0x01 (write only 1 byte)
   uint8_t                                                     udsMessage[5] = { 0x34, 0x00, 0x11, 0x00, 0x01 };
   dia::engine::MessageBuffer                                  mb {};
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   dia::vrteplugin::rbdiag::udsservices::GenericService        rdd( mpMockUdsServiceHandlerWrapper, ara_diag_instance_specifier, dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );
   const std::vector<dia::tArgsType>                           args;
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( rdd, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( mb ) );
   EXPECT_CALL( mb, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( udsMessage ) );
   EXPECT_CALL( mb, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 5 ) );
   EXPECT_CALL( mb, getMessage() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService, _, _ ) ).Times( 1 );
   rdd.vProcessRequest( args );
}

/// Test deactivate.
/// Verify that DIA_SUCCESS is returned.
TEST_F( GenericService_UT, deactivate )
{
   dia::vrteplugin::rbdiag::udsservices::GenericService rdd( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );
   auto                                                 result = rdd.deactivate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

/// Test activate() for failed queryEngineServer.
/// Verify that DIA_FAILED is returned due to failure of queryEngineServer.
TEST_F( GenericService_UT, activate_queryEngineServerFails )
{
   dia::vrteplugin::rbdiag::udsservices::GenericService rdd( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &GenericService_UT::fakeQueryEngineServerFail ) );
   auto result = rdd.activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test activate() for failed bAddServiceHandler.
/// Verify that DIA_FAILED is returned due to failure of bAddServiceHandler.
TEST_F( GenericService_UT, activate_bAddServiceHandlerFails )
{
   dia::vrteplugin::rbdiag::udsservices::GenericService rdd( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &GenericService_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   auto result = rdd.activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test activate() for positive scenario.
/// Verify that DIA_SUCCESS is returned.
TEST_F( GenericService_UT, activate_OK )
{
   dia::vrteplugin::rbdiag::udsservices::GenericService cc( mpMockUdsServiceHandlerWrapper, "isp", dia::engine::defsUds::DIA_C_U8_UDS_SID_COMMUNICATION_CONTROL, 0x00 );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &GenericService_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   auto result = cc.activate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}
