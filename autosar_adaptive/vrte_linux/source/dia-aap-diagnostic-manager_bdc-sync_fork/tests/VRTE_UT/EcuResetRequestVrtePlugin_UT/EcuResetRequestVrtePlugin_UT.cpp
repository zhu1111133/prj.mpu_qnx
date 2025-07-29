//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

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

#include <dia/vrteplugin/rbdiag/udsservices/EcuResetRequest.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>
#include <dia_EcuResetManager.h>
#include <memory>


namespace dia {

namespace ecureset {

EcuResetManager* EcuResetManager::ecuResetMng { nullptr };
EcuResetManager* getInstanceOfEcuResetManager()
{
   return EcuResetManager::getInstance();
}

} // namespace ecureset

} // namespace dia

class EcuResetRequestVrtePlugin_UT
   : public Test
{
public:
   virtual ~EcuResetRequestVrtePlugin_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      mpMockUdsServiceHandlerWrapper = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      ecureset                       = std::make_shared<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>( reset_name, reset_type, mpMockUdsServiceHandlerWrapper, "instance_specifier" );
      ASSERT_NE( nullptr, ecureset );
   }

   virtual void TearDown()
   {
      mpMockUdsServiceHandlerWrapper = nullptr;
      ecureset                       = nullptr;
   }

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::EcuResetRequest>              ecureset;
   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> mpMockUdsServiceHandlerWrapper;
   const std::string                                                                   reset_name { "Hard" };
   uint8_t                                                                             reset_type = 0x01;
};
/// Test EcuResetRequest Constructor
/// constructor success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_constructor )
{
   ASSERT_NE( ecureset, nullptr );
}

/// Test EcuResetRequest activate()
/// activate() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_activate )
{
   ASSERT_EQ( ecureset->activate(), dia::DIA_SUCCESS );
}
/// Test EcuResetRequest deactivate()
/// deactivate() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_deactivate )
{
   ASSERT_EQ( ecureset->deactivate(), dia::DIA_SUCCESS );
}
/// Test EcuResetRequest vFsmPreProcessReset()
/// vFsmPreProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmPreProcessReset )
{
   void*                                                       prg { nullptr };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest, _ ) ).Times( 1 );
   ecureset->vFsmPreProcessReset( prg );
}
/// Test EcuResetRequest vFsmProcessReset()
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmProcessReset )
{
   void*                                                       prg { nullptr };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, _ ) ).Times( 1 );
   ecureset->vFsmProcessReset( prg );
}

/// Test EcuResetRequest onServiceResponse() with EcuResetRequest and positive response
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_onServiceResponse_EcuResetRequest_positive )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   EXPECT_CALL( *ecureset, acceptEvent( _, _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ecureset->onServiceResponse( serviceResponse );
}
/// Test EcuResetRequest onServiceResponse()with ExecuteReset and positive response
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_onServiceResponse_ExecuteReset_positive )
{
   void*                                                       prg { nullptr };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( *ecureset, acceptEvent( _, _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, _ ) ).Times( 1 );
   ecureset->vFsmProcessReset( prg );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   ecureset->onServiceResponse( serviceResponse );
}
/// Test EcuResetRequest onServiceResponse() with EcuResetRequest and negative response
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_onServiceResponse_EcuResetRequest_negative )
{
   EXPECT_CALL( *ecureset, acceptEvent( _, _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   ecureset->onServiceResponse( serviceResponse );
}
/// Test EcuResetRequest onServiceResponse()with ExecuteReset and negative response
/// vFsmProcessReset() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_onServiceResponse_ExecuteReset_negative )
{
   void*                                                       prg { nullptr };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, process( _, _, _ ) ).Times( 1 );
   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, _ ) ).Times( 1 );
   EXPECT_CALL( *ecureset, acceptEvent( _, _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ecureset->vFsmProcessReset( prg );
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   ecureset->onServiceResponse( serviceResponse );
}
/// Test EcuResetRequest vFsmCancelProcessing()
/// vFsmCancelProcessing() success
TEST_F( EcuResetRequestVrtePlugin_UT, EcuResetRequest_vFsmCancelProcessing )
{
   void* prg { nullptr };

   EXPECT_CALL( *mpMockUdsServiceHandlerWrapper, cancel( _ ) ).Times( 1 );
   EXPECT_CALL( *ecureset, acceptEvent( _, _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   ecureset->vFsmCancelProcessing( prg );
}
