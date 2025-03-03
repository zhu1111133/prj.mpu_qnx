//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::Return;
using ::testing::_;
using ::testing::Matcher;
using ::testing::Eq;
using ::testing::ReturnRef;
using ::testing::Invoke;
using ::testing::SetArgumentPointee;
using ::testing::Test;
using ::testing::An;

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia/vrteplugin/rbdiag/udsservices/WriteDataByIdentifier.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>

namespace dia {

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine

} // namespace dia
class WriteDataByIdentifier_UT
   : public Test
{
public:
   WriteDataByIdentifier_UT()
      : ::testing::Test(),
        mpMockEngineManager( nullptr )
   {
   }

   virtual ~WriteDataByIdentifier_UT()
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

dia::tDiaResult WriteDataByIdentifier_UT::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_FAILED;
}

dia::tDiaResult WriteDataByIdentifier_UT::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = &mMockEngineServer;

   return dia::DIA_SUCCESS;
}

/// Test vOnCancel.
/// Verify that cancel() is called.
TEST_F( WriteDataByIdentifier_UT, vOnCancel )
{
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), cancel( ara_diag_instance_specifier ) ).Times( 1 );
   wdbi.vOnCancel();
}


/// Test deactivate.
/// Verify that DIA_SUCCESS is returned.
TEST_F( WriteDataByIdentifier_UT, deactivate )
{
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );

   ASSERT_TRUE( dia::DIA_SUCCESS == wdbi.deactivate() );
}

/// Test activate for positive scenario.
/// Verify that DIA_SUCCESS is returned.
TEST_F( WriteDataByIdentifier_UT, activate_queryEngineServer_success_serviceHandler_success )
{
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 ).WillOnce( Invoke( this, &WriteDataByIdentifier_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   ASSERT_EQ( wdbi.activate(), dia::DIA_SUCCESS );
}

/// Test activate for negative scenario-1.
/// Verify that DIA_FAILED is returned due to failure of query Engine Server.
TEST_F( WriteDataByIdentifier_UT, activate_queryEngineServerengie_failed )
{
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 ).WillOnce( Invoke( this, &WriteDataByIdentifier_UT::fakeQueryEngineServerFail ) );
   dia::tDiaResult result = wdbi.activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test activate for negative scenario-1.
/// Verify that DIA_FAILED is returned due to failure of Service handler.
TEST_F( WriteDataByIdentifier_UT, activate_queryEngineServer_success_serviceHandler_failed )
{
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );

   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) ).Times( 1 ).WillOnce( Invoke( this, &WriteDataByIdentifier_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( mMockEngineServer, bAddServiceHandler( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   dia::tDiaResult result = wdbi.activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

/// Test vProcessRequest.
/// Verify that process() is called.
TEST_F( WriteDataByIdentifier_UT, vProcessRequest )
{
   std::vector<intptr_t>                                       req;
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   dia::engine::MessageBuffer                                  buffer {};
   uint8_t                                                     req_data[7] = { 0x2E, 0xF1, 0x20, 0xA5, 0x5A, 0x55, 0xAA };
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( wdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( buffer ) );
   EXPECT_CALL( buffer, u8GetBuffer() ).Times( 1 ).WillRepeatedly( Return( req_data ) );
   EXPECT_CALL( buffer, u32GetDataLength() ).Times( 1 ).WillRepeatedly( Return( 7 ) );
   EXPECT_CALL( buffer, getMessage() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper.get(), process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   wdbi.vProcessRequest( req );
}

/// Test onServiceResponse for positive scenario.
/// Verify that vSetPosResp() is called.
TEST_F( WriteDataByIdentifier_UT, onServiceResponse_positive )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( { 0x5A, 0xA5, 0x55 } );
   dia::engine::MessageBuffer                             buffer {};

   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );


   EXPECT_CALL( wdbi, oDiagMsgBuffer() ).Times( 3 ).WillRepeatedly( ReturnRef( buffer ) );
   EXPECT_CALL( buffer, vSetPosResp() ).Times( 1 );
   EXPECT_CALL( buffer, vSetDataLength( 6 ) ).Times( 1 );
   EXPECT_CALL( buffer, setDataArray( 3, 3, _ ) ).Times( 1 );
   EXPECT_CALL( wdbi, vResReadyAndQuit() ).Times( 1 );

   wdbi.onServiceResponse( serviceResp );
}

/// Test onServiceResponse for negative scenario.
/// Verify that vSendNegativeResponse() is called.
TEST_F( WriteDataByIdentifier_UT, onServiceResponse_negative )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse      serviceResp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequestOutOfRange );
   dia::vrteplugin::rbdiag::udsservices::WriteDataByIdentifier wdbi( 0x88, mpMockUdsServiceHandlerWrapper, "isp" );

   EXPECT_CALL( wdbi, vSendNegativeResponse( static_cast<uint8_t>( serviceResp.getResponseCode() ) ) ).Times( 1 );
   wdbi.onServiceResponse( serviceResp );
}
