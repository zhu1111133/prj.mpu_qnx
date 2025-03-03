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
#include <dia_RoutineCtrlManager.h>
#include <VrteInternalNrcMapping.hpp>
#include <dia_Message.h>
#define private   public
#include <dia/vrteplugin/rbdiag/udsservices/RoutineControl.h>
#undef private

namespace dia {

namespace routines {

RoutineCtrlManager* RoutineCtrlManager::mpInstance { nullptr };
RoutineCtrlManager* getInstanceOfRoutineControlManager()
{
   return RoutineCtrlManager::getInstance();
}

} // namespace routines

} // namespace dia

class RoutineControl_UT
   : public Test
{
public:
   RoutineControl_UT()
      : ::testing::Test(),
        mpMockRoutineCtrlManager( nullptr )
   {
   }

   virtual ~RoutineControl_UT()
   {
   }

   dia::tDiaResult fakeAddRoutineFail( std::shared_ptr<dia::routines::Routine> pRoutine );
   dia::tDiaResult fakeAddRoutineSuccess( std::shared_ptr<dia::routines::Routine> pRoutine );

protected:
   virtual void SetUp()
   {
      mpMockRoutineCtrlManager       = dia::routines::getInstanceOfRoutineControlManager();
      mpMockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      bytesRespLengthMap[1].first    = 0;
      bytesRespLengthMap[1].second   = 10;
      bytesRespLengthMap[2].first    = 0;
      bytesRespLengthMap[2].second   = 10;
      bytesRespLengthMap[3].first    = 0;
      bytesRespLengthMap[3].second   = 10;
   }

   virtual void TearDown()
   {
      delete mpMockRoutineCtrlManager;
      dia::routines::RoutineCtrlManager::mpInstance = nullptr;
   }

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> mpMockUdsServiceHandlerWrapper;
   dia::routines::RoutineCtrlManager*                                                  mpMockRoutineCtrlManager;
   std::map<uint16_t, std::pair<uint32_t, uint32_t>>                                   bytesRespLengthMap;
};

dia::tDiaResult RoutineControl_UT::fakeAddRoutineFail( std::shared_ptr<dia::routines::Routine> )
{
   //pRoutineCtrlManager = &mpMockRoutineCtrlManager;
   return dia::DIA_FAILED;
}

dia::tDiaResult RoutineControl_UT::fakeAddRoutineSuccess( std::shared_ptr<dia::routines::Routine> )
{
   //pRoutineCtrlManager = &mpMockRoutineCtrlManager;
   return dia::DIA_SUCCESS;
}

/// Test deactivate.
/// Verify that DIA_SUCCESS is returned.
TEST_F( RoutineControl_UT, deactivate )
{
   //dia::vrteplugin::rbdiag::udsservices::RoutineControl rc("Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp");
   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   ASSERT_TRUE( dia::DIA_SUCCESS == rc->deactivate() );
}
/// Test activate.
/// Verify that DIA_SUCCESS is returned.
TEST_F( RoutineControl_UT, activate_success )
{
   //dia::vrteplugin::rbdiag::udsservices::RoutineControl rc("routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp");
   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *mpMockRoutineCtrlManager, addRoutine( _ ) ).Times( 1 ).WillOnce( Invoke( this, &RoutineControl_UT::fakeAddRoutineSuccess ) );
   ASSERT_EQ( rc->activate(), dia::DIA_SUCCESS );
}
/// Test activate.
/// Verify that DIA_SUCCESS is returned.
TEST_F( RoutineControl_UT, activate_failure )
{
   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *mpMockRoutineCtrlManager, addRoutine( _ ) ).Times( 1 ).WillOnce( Invoke( this, &RoutineControl_UT::fakeAddRoutineFail ) );
   ASSERT_EQ( rc->activate(), dia::DIA_FAILED );
}
/// Test vOnServiceCancel.
/// Verify that cancel() is called.
TEST_F( RoutineControl_UT, vOnServiceCancel )
{
   ara::core::String ara_diag_instance_specifier( "isp" );
   auto              rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, cancel( ara_diag_instance_specifier ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineCanceled( _ ) ).Times( 1 );
   rc->vOnServiceCancel();
}
/// Test onServiceResponse for positive scenario.
/// Verify that vSetPosResp() is called.
TEST_F( RoutineControl_UT, onServiceResponse_positive )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );
}
/// Test onServiceResponse for negative scenario.
/// Verify that vSetPosResp() is called.
TEST_F( RoutineControl_UT, onServiceResponse_negative )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequestOutOfRange );
   auto                                                   rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );
}

/// Test onServiceResponse for negative scenario for invalid error code.
/// Verify that vSetPosResp() is called.
TEST_F( RoutineControl_UT, onServiceResponse_negativeInvalidErrorCode )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( (bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode) 0xfe );

   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );
}

/// Test requestResultWithOptionRecord.
/// Verify that requestResultWithOptionRecord() is called.
TEST_F( RoutineControl_UT, requestResultWithEmptyOptionRecord )
{
   std::vector<uint8_t>                                        params;
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->requestResultWithOptionRecord( params );
}

/// Test requestResultWithOptionRecord.
/// Verify that requestResultWithOptionRecord() is called.
TEST_F( RoutineControl_UT, requestResultWithoutEmptyOptionRecord )
{
   std::vector<uint8_t>                                        params { 0x01 };
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->requestResultWithOptionRecord( params );
}

/// Test requestResult with argument success.
/// Verify that requestResult() is called.
TEST_F( RoutineControl_UT, requestResult_with_arguments_success )
{
   std::vector<uint8_t>       results;
   ara::core::Vector<uint8_t> response_data;
   std::vector<uint8_t>       routineControlArg;

   response_data.insert( response_data.begin(), (uint8_t) 0x01 );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( response_data ) );

   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   rc->requestResultWithOptionRecord( routineControlArg );

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 2 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResponse );
   ASSERT_EQ( dia::DIA_SUCCESS, rc->requestResult( results ) );
}

/// Test requestResult with argument fail.
/// Verify that requestResult() is called.
TEST_F( RoutineControl_UT, requestResult_with_arguments_fail )
{
   std::vector<uint8_t>                                   results;
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect );

   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 2 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResponse );
   ASSERT_EQ( dia::DIA_E_CONDITIONS_NOT_CORRECT, rc->requestResult( results ) );
}
/// Test start.
/// Verify that start is called.
TEST_F( RoutineControl_UT, start )
{
   std::vector<uint8_t>                                        arg {};
   uint8_t                                                     val { 0 };
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->start( arg, val, nullptr );
}

/// Test stop.
/// Verify that stop is called.
TEST_F( RoutineControl_UT, stop )
{
   std::vector<uint8_t>                                        arg;
   ara::core::String                                           ara_diag_instance_specifier( "isp" );
   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->stop( arg );
}

/// Test the RoutineControl_UT onServiceResponse method when bytesRespLengthMap is empty
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponse_empty_bytesRespLengthMap )
{
   bytesRespLengthMap.clear();
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   auto rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// Test the RoutineControl onServiceResponse method called for response of startRoutine where, response is configured with multiple data element, one of the dataElement is variable and response length is less than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponseForStartRoutine_Response_TooShort )
{
   std::vector<uint8_t> arg {};
   uint8_t              val { 0 };
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02 };

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 3;
   bytesRespLengthMap[1].second = 4;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;
   bytesRespLengthMap[3].first  = 1;
   bytesRespLengthMap[3].second = 1;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );

   rc->start( arg, val, nullptr );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// Test the RoutineControl onServiceResponse method called for response of stopRoutine where, response is configured with multiple data element, one of the dataElement is variable and response length is less than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponseForStopRoutine_Response_TooShort )
{
   std::vector<uint8_t> arg {};
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02 };

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 1;
   bytesRespLengthMap[1].second = 1;
   bytesRespLengthMap[2].first  = 3;
   bytesRespLengthMap[2].second = 4;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->stop( arg );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// Test the RoutineControl onServiceResponse method called for response of requestResult where, response is configured with multiple data element, one of the dataElement is variable and response length is less than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponseForRequestResult_Response_TooShort )
{
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02 };
   std::vector<uint8_t> params;

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 1;
   bytesRespLengthMap[1].second = 1;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;
   bytesRespLengthMap[2].first  = 3;
   bytesRespLengthMap[2].second = 4;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->requestResultWithOptionRecord( params );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// Test the RoutineControl onServiceResponse method called for response of startRoutine where, response is configured with multiple data element, one of the dataElement is variable and response length is greater than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x14
TEST_F( RoutineControl_UT, onServiceResponseForStartRoutine_Response_TooLong )
{
   std::vector<uint8_t> arg {};
   uint8_t              val { 0 };
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02, 0x03, 0x04, 0x05 };

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 3;
   bytesRespLengthMap[1].second = 4;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;
   bytesRespLengthMap[3].first  = 1;
   bytesRespLengthMap[3].second = 1;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->start( arg, val, nullptr );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) );
}

/// Test the RoutineControl onServiceResponse method called for response of stopRoutine where, response is configured with multiple data element, one of the dataElement is variable and response length is greater than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x14
TEST_F( RoutineControl_UT, onServiceResponseForStopRoutine_Response_TooLong )
{
   std::vector<uint8_t> arg {};
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02, 0x03, 0x04, 0x05 };

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 1;
   bytesRespLengthMap[1].second = 1;
   bytesRespLengthMap[2].first  = 3;
   bytesRespLengthMap[2].second = 4;
   bytesRespLengthMap[3].first  = 1;
   bytesRespLengthMap[3].second = 1;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->stop( arg );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) );
}

/// Test the RoutineControl onServiceResponse method called for response of requestResult where, response is configured with multiple data element, one of the dataElement is variable and response length is greater than the configured
/// Verify that vSendNegativeResponse is called with NRC 0x14
TEST_F( RoutineControl_UT, onServiceResponseForRequestResult_Response_TooLong )
{
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02, 0x03, 0x04, 0x05 };
   std::vector<uint8_t> params;

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 1;
   bytesRespLengthMap[1].second = 1;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;
   bytesRespLengthMap[3].first  = 3;
   bytesRespLengthMap[3].second = 4;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->requestResultWithOptionRecord( params );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) );
}

/// Test the RoutineControl onServiceResponse method called for response of startRoutine where, response is configured with dataElement is fixed size and response length is not equal to configured value
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponseforstartRoutine_FixedSize_ResponseNotEqual )
{
   std::vector<uint8_t> arg {};
   uint8_t              val { 0 };
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02, 0x03, 0x04 };

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 3;
   bytesRespLengthMap[1].second = 3;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;
   bytesRespLengthMap[3].first  = 1;
   bytesRespLengthMap[3].second = 1;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->start( arg, val, nullptr );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// Test the RoutineControl onServiceResponse method called for response of stopRoutine where, response is configured with dataElement is fixed size and response length is not equal to configured value
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponseForStopRoutine_FixedSize_ResponseNotEqual )
{
   std::vector<uint8_t> arg {};
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02, 0x03, 0x04 };

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 1;
   bytesRespLengthMap[1].second = 1;
   bytesRespLengthMap[2].first  = 3;
   bytesRespLengthMap[2].second = 3;
   bytesRespLengthMap[3].first  = 1;
   bytesRespLengthMap[3].second = 1;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->stop( arg );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// Test the RoutineControl onServiceResponse method called for response of request result where, response is configured with dataElement is fixed size and response length is not equal to configured value
/// Verify that vSendNegativeResponse is called with NRC 0x10
TEST_F( RoutineControl_UT, onServiceResponseForRequestResult_FixedSize_ResponseNotEqual )
{
   ara::core::String    ara_diag_instance_specifier( "isp" );
   std::vector<uint8_t> response_data { 0x01, 0x02, 0x03, 0x04 };
   std::vector<uint8_t> params;

   bytesRespLengthMap.clear();
   bytesRespLengthMap[1].first  = 1;
   bytesRespLengthMap[1].second = 1;
   bytesRespLengthMap[2].first  = 1;
   bytesRespLengthMap[2].second = 1;
   bytesRespLengthMap[3].first  = 3;
   bytesRespLengthMap[3].second = 3;

   auto                                                        rc { std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22, dia::routines::RoutineType::SHORT_TERM, mpMockUdsServiceHandlerWrapper, "isp", bytesRespLengthMap ) };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, rc );
   EXPECT_CALL( *rc, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult, _, _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   rc->requestResultWithOptionRecord( params );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResp( std::move( response_data ) );

   EXPECT_CALL( *rc, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockRoutineCtrlManager, vOnRoutineUpdate( _ ) ).Times( 1 );
   rc->onServiceResponse( serviceResp );

   EXPECT_EQ( rc->mErrorCode, VrteNrcInternalMapping::getInternalNrc( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

/// This test is to cover the method getErrorCode() of class RoutineControl.
TEST_F( RoutineControl_UT, test_getErrorCode )
{
   std::vector<uint8_t> params {};
   ara::core::String    ara_diag_instance_specifier( "isp" );
   auto                 testRoutineControl_sp = std::make_shared<dia::vrteplugin::rbdiag::udsservices::RoutineControl>( "Routine", 0xAA22,
                                                                                                                        dia::routines::RoutineType::SHORT_TERM,
                                                                                                                        mpMockUdsServiceHandlerWrapper,
                                                                                                                        "isp",
                                                                                                                        bytesRespLengthMap );
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   ASSERT_NE( nullptr, testRoutineControl_sp );

   EXPECT_CALL( *testRoutineControl_sp, getRoutineID() ).Times( 1 );
   EXPECT_CALL( *testRoutineControl_sp, setResultReady( _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::
                                                      RoutineControlRequestResult,
                                                      _,
                                                      _ ) ).Times( 1 );
   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, ara_diag_instance_specifier, _ ) ).Times( 1 );
   testRoutineControl_sp->requestResultWithOptionRecord( params );

   EXPECT_EQ( dia::DIA_SUCCESS, testRoutineControl_sp->getErrorCode() );
}
