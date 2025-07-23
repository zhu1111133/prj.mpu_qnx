//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include <ara/core/string.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

#include <dia/vrteplugin/rbdiag/udsservices/ServiceValidationManufacturer.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceHandlerWrapperMock.h>

#include "dia_InterfaceManager.h"
#include "MockPermissionCheckManufacturerListener.h"
#include <dia_EngineManager.h>
#include <dia_EngineUds.h>
#include <dia_MessageBufferUDS.h>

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

uint8_t len = 1; // for MessageBuffer mock class

namespace dia {

// mocks for Event
ukernel::Event::Event( std::string const f_Name )
   : ObjectWithUID( f_Name )
{
}

ukernel::Event::Event( std::string const f_Name, std::shared_ptr<Functor> /*f_spFunctor*/ )
   : ObjectWithUID( f_Name )
{
}

ukernel::Event::Event()
   : ObjectWithUID( getEventName( ukernel::event::enEvIdUnknown ) )
{
}

ukernel::Event::Event( ukernel::event::tenEventId f_Id, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie )
{
}

ukernel::Event::Event( ukernel::event::tenEventId f_Id, std::shared_ptr<ukernel::Functor> f_functor_sp, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_functor_sp{ f_functor_sp }
{
}

ukernel::Event::Event( ukernel::event::tenEventId f_Id, Event::CbFuncEvent f_cbFunc, tCookieType f_pCookie )
   : ObjectWithUID( ukernel::event::getEventName( f_Id ) ),
     m_EventID( f_Id ),
     m_Cookie( f_pCookie ),
     m_CbFunc{ f_cbFunc }
{
}

ukernel::Event::~Event()
{
}

tDiaResult dia::ukernel::Event::process()
{
   return dia::DIA_SUCCESS;
}

tDiaResult dia::ukernel::Event::execute()
{
   return dia::DIA_SUCCESS;
}

const char* dia::ukernel::event::getEventName( tenEventId /*event*/ )
{
   return "N/A";
}

ukernel::ObjectWithUID::ObjectWithUID( std::string const& /*f_Name*/ )
{
}

bool getInstanceOfInterfaceManagerReturnNullPtr = false;

//! extern InterfaceManager getInstanceOfInterfaceManager definition. Declaration in dia_InterfaceManager.h -> can be moved to a
//! dia_InterfaceManager.cpp file
ukernel::InterfaceManager* ukernel::getInstanceOfInterfaceManager()
{
   if( getInstanceOfInterfaceManagerReturnNullPtr )
   {
      return nullptr;
   }

   return ukernel::InterfaceManager::getInstance();
}

//! static InterfaceManager definition. Declaration in dia_InterfaceManager.h -> can be moved to a dia_InterfaceManager.cpp file
ukernel::InterfaceManager* ukernel::InterfaceManager::imng = 0;

tDiaResult queryPermissionCheckManufacturerListenerMockReturnValue = DIA_FAILED;

namespace engine {

// initialize mock
IPermissionCheckManufacturerListener* pPermissionCheckManufacturerListenerMock { nullptr };

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

} // namespace engine
namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

// ServiceValidationManufacturer mock class
class ServiceValidationManufacturerMock
   : public ServiceValidationManufacturer
{
public:
   MOCK_METHOD1( callPermissionCheckListener, void ( dia::tDiaResult retCode ) );
   using ServiceValidationManufacturer::ServiceValidationManufacturer;
   void realCallPermissionCheckListener( dia::tDiaResult retCode )
   {
      return ServiceValidationManufacturer::callPermissionCheckListener( retCode );
   }
};

// Test class to test if proxy is null
class ServiceValidationManufacturerTestNullProxy
   : public ::testing::Test
{
protected:
   virtual void SetUp()
   {
      getInstanceOfInterfaceManagerReturnNullPtr = false;
      std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> proxy;
      auto                                                                                specifier { ara::core::String( "dummy" ) };

      validation = std::make_shared<ServiceValidationManufacturerMock>( proxy, specifier );
   }

   std::shared_ptr<ServiceValidationManufacturerMock> validation;
};

// Test class to test if proxy is valid
class ServiceValidationManufacturerTest
   : public ::testing::Test
{
public:
   ServiceValidationManufacturerTest()
      : ::testing::Test(),
        m_mockEngineManager_p( nullptr )
   {
   }

   virtual ~ServiceValidationManufacturerTest()
   {
   }

   dia::tDiaResult fakeQueryEngineServerFail( dia::UID f_uid, dia::engine::EngineUds** f_engine_pp );
   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID f_uid, dia::engine::EngineUds** f_engine_pp );

protected:
   virtual void SetUp()
   {
      getInstanceOfInterfaceManagerReturnNullPtr = false;
      proxy                                      = std::make_shared<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock>();
      auto specifier = ara::core::String( "dummy" );

      validation            = std::make_shared<ServiceValidationManufacturerMock>( proxy, specifier );
      m_mockEngineManager_p = dia::engine::getInstanceOfEngineManager();
   }

   virtual void TearDown()
   {
      delete m_mockEngineManager_p;
      dia::engine::EngineManager::mpInstance = nullptr;
   }

   std::shared_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceHandlerWrapperMock> proxy;
   std::shared_ptr<ServiceValidationManufacturerMock>                                  validation;
   dia::engine::EngineManager*                                                         m_mockEngineManager_p;
   dia::engine::EngineUds                                                              m_mockEngineUdsServer;
};

dia::tDiaResult ServiceValidationManufacturerTest::fakeQueryEngineServerFail( dia::UID f_uid, dia::engine::EngineUds** f_engine_pp )
{
   (void) f_uid;

   if( nullptr != f_engine_pp )
   {
      *f_engine_pp = nullptr;
   }

   return dia::DIA_FAILED;
}

dia::tDiaResult ServiceValidationManufacturerTest::fakeQueryEngineServerSuccess( dia::UID f_uid, dia::engine::EngineUds** f_engine_pp )
{
   (void) f_uid;

   if( nullptr != f_engine_pp )
   {
      *f_engine_pp = &m_mockEngineUdsServer;

      return dia::DIA_SUCCESS;
   }

   return dia::DIA_FAILED;
}

TEST_F( ServiceValidationManufacturerTest, activate_Success )
{
   auto result = validation->activate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTest, activate_Fail )
{
   getInstanceOfInterfaceManagerReturnNullPtr = true;
   auto result = validation->activate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

TEST_F( ServiceValidationManufacturerTest, deactivate_Success )
{
   auto result = validation->deactivate();

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTest, deactivate_Fail )
{
   getInstanceOfInterfaceManagerReturnNullPtr = true;
   auto result = validation->deactivate();

   ASSERT_EQ( result, dia::DIA_FAILED );
}

TEST_F( ServiceValidationManufacturerTest, validatePermissionCheckManufacturer_Success )
{
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate, _, _ ) ).Times( 1 );
   EXPECT_CALL( *proxy, process( _, _, _ ) );
   engine::MessageBufferUDS messageBuffer;
   auto                     result = validation->validatePermissionCheckManufacturer( messageBuffer );

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTestNullProxy, validatePermissionCheckManufacturer_Fail )
{
   engine::MessageBufferUDS messageBuffer;
   auto                     result = validation->validatePermissionCheckManufacturer( messageBuffer );

   ASSERT_EQ( result, dia::DIA_FAILED );
}

TEST_F( ServiceValidationManufacturerTest, confirmPermissionCheckManufacturer_Success )
{
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation, _ ) ).Times( 1 );
   EXPECT_CALL( *proxy, process( nullptr, _, _ ) );
   auto result = validation->confirmPermissionCheckManufacturer( 0 );

   ASSERT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTestNullProxy, confirmPermissionCheckManufacturer_Fail )
{
   auto result = validation->confirmPermissionCheckManufacturer( 0 );

   ASSERT_EQ( result, dia::DIA_FAILED );
}

TEST_F( ServiceValidationManufacturerTest, onServiceResponse_validation_kPositiveResponce )
{
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate, _, _ ) ).Times( 1 );
   EXPECT_CALL( *proxy, process( _, _, _ ) );
   engine::MessageBufferUDS messageBuffer;
   auto                     result = validation->validatePermissionCheckManufacturer( messageBuffer );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );

   EXPECT_CALL( *validation, callPermissionCheckListener( dia::DIA_SUCCESS ) );
   validation->onServiceResponse( serviceResponse );
}

TEST_F( ServiceValidationManufacturerTest, onServiceResponse_validation_kGeneralReject )
{
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate, _, _ ) ).Times( 1 );
   EXPECT_CALL( *proxy, process( _, _, _ ) );
   engine::MessageBufferUDS messageBuffer;
   auto                     result = validation->validatePermissionCheckManufacturer( messageBuffer );

   ASSERT_EQ( result, dia::DIA_SUCCESS );

   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_CALL( *validation, callPermissionCheckListener( dia::DIA_E_GENERAL_REJECT ) );
   validation->onServiceResponse( serviceResponse );
}

TEST_F( ServiceValidationManufacturerTest, callPermissionCheckListener_Success )
{
   queryPermissionCheckManufacturerListenerMockReturnValue = DIA_SUCCESS;
   MockPermissionCheckManufacturerListener listener;

   dia::engine::pPermissionCheckManufacturerListenerMock = &listener;

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ServiceValidationManufacturerTest::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( m_mockEngineUdsServer, vEmit( _ ) );
   validation->realCallPermissionCheckListener( dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTest, callPermissionCheckListener_FailWithInvalidDiagSessionUds )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ServiceValidationManufacturerTest::fakeQueryEngineServerFail ) );
   queryPermissionCheckManufacturerListenerMockReturnValue = DIA_SUCCESS;
   validation->realCallPermissionCheckListener( dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTest, callPermissionCheckListener_FailWithInvalidListener )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ServiceValidationManufacturerTest::fakeQueryEngineServerSuccess ) );
   queryPermissionCheckManufacturerListenerMockReturnValue = DIA_FAILED;
   validation->realCallPermissionCheckListener( dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTest, onTimeout_Success )
{
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequestMock udsServiceRequest;

   EXPECT_CALL( udsServiceRequest, UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation, _ ) ).Times( 1 );
   EXPECT_CALL( *proxy, process( _, _, _ ) );
   auto result = validation->onTimeout();

   EXPECT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTestNullProxy, onTimeout_FailWithNullProxy )
{
   auto result = validation->onTimeout();

   EXPECT_EQ( result, dia::DIA_FAILED );
   // Expect cancel() is not called, but we can't confirm because proxy is null.
}

TEST_F( ServiceValidationManufacturerTest, onCancel_Success )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ServiceValidationManufacturerTest::fakeQueryEngineServerSuccess ) );

   EXPECT_CALL( *proxy, cancel( _ ) );
   EXPECT_CALL( m_mockEngineUdsServer, vEmit( _ ) );

   auto result = validation->onCancel();

   EXPECT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTest, onCancel_Success_with_vCancellationConfirmed_Fail )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineUds**>() ) ).Times( 1 )
   .WillOnce( Invoke( this, &ServiceValidationManufacturerTest::fakeQueryEngineServerFail ) );

   EXPECT_CALL( *proxy, cancel( _ ) );
   auto result = validation->onCancel();

   EXPECT_EQ( result, dia::DIA_SUCCESS );
}

TEST_F( ServiceValidationManufacturerTestNullProxy, onCancel_FailWithNullProxy )
{
   auto result = validation->onCancel();

   EXPECT_EQ( result, dia::DIA_FAILED );
   // Expect cancel() is not called, but we can't confirm because proxy is null.
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
