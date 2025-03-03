/*!
 * \file
 *
 * \brief     Unit test for dia_UTValidatorPermissionCheckManufacturer.cpp
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_ValidatorPermissionCheckManufacturer.h"
#include "dia_MessageBufferUDS.h"
#include "dia_InterfaceManager.h"
#include <dia_ValidatorFactory.h>
#include <dia_Engine.h>
#include "interfaces/dia_IMockPermissionCheckManufacturer.h"
#include "interfaces/dia_IMockPermissionCheckManufacturerListener.h"
#include "dia_MockMessageBufferUDS.h"

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers
#include <limits.h>
#include <string.h>

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorPermissionCheckManufacturer
   : public ::testing::Test
{
public:
   UTvalidatorPermissionCheckManufacturer()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator>               m_testObject;
   MockMessageBufferUDS*                    m_pMockMsg { nullptr };
   tDiaResult                               mResultValidatePermissionCheckManufacturer { DIA_SUCCESS };
   IMockPermissionCheckManufacturer         m_MockPermissionManufacturerInterface;
   IMockPermissionCheckManufacturerListener m_MockPermissionManufacturerListener;

public:
   MockMessageBufferUDS* createMockMsg( std::vector<uint8_t> const& data, MessageBuffer::tFuncSendResponse sendResponceFn = nullptr )
   {
      delete m_pMockMsg;
      m_pMockMsg = new MockMessageBufferUDS( data.data(), (uint16_t) data.size(), sendResponceFn );
      EXPECT_NE( nullptr, m_pMockMsg );

      return m_pMockMsg;
   }

   tDiaResult fakeValidatePermissionCheckManufacturer( MessageBuffer const& /*f_MsgBuffer*/ ) const
   {
      return mResultValidatePermissionCheckManufacturer;
   }
};

//-----------------------------------------------------------------------------

void UTvalidatorPermissionCheckManufacturer::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorPermissionCheckManufacturer();
   ASSERT_NE( nullptr, m_testObject );

   m_pMockMsg = nullptr;

   mResultValidatePermissionCheckManufacturer = DIA_SUCCESS;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<IMockPermissionCheckManufacturer>( &m_MockPermissionManufacturerInterface ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IPermissionCheckManufacturerListener>( &m_MockPermissionManufacturerListener ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IPermissionCheckManufacturerListener, IPermissionCheckManufacturerNotifier>() ) );
}

void UTvalidatorPermissionCheckManufacturer::TearDown()
{
   delete m_pMockMsg;
   m_pMockMsg = nullptr;

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IPermissionCheckManufacturerListener>( &m_MockPermissionManufacturerListener ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckManufacturer>( &m_MockPermissionManufacturerInterface ) );
}

//-----------------------------------------------------------------------------

class ValidatorPermissionCheckManufacturerAdapter
   : public ValidatorPermissionCheckManufacturer
{
public:
   void confirmPermissionCheck( uint8_t f_ConfResult, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override
   {
      ValidatorPermissionCheckManufacturer::confirmPermissionCheck( f_ConfResult, f_message_sp );
   }
};

// MockIPermissionCheckManufacturer is created to test IPermissionCheckManufacturer::onTimeout
class MockIPermissionCheckManufacturer
   : public IPermissionCheckManufacturer
{
public:
   MOCK_METHOD1( validatePermissionCheckManufacturer, tDiaResult( MessageBuffer const& ) );
   //! Call for Supplier Permission Confirmation
   MOCK_METHOD2( confirmPermissionCheckManufacturer, tDiaResult( uint8_t const, const std::shared_ptr<ukernel::Message>& ) );
};

// MockIPermissionCheckManufacturerListenerImpl is created to test IPermissionCheckManufacturerListenerImpl
class MockIPermissionCheckManufacturerListenerImpl
   : public IPermissionCheckManufacturerListenerImpl
{
public:
   MockIPermissionCheckManufacturerListenerImpl()
   {
   }

   ~MockIPermissionCheckManufacturerListenerImpl()
   {
   }
};

class TestPermissionCheckManufacturerListener
   : public IPermissionCheckManufacturerListener
{
public:
   MOCK_METHOD1( onPermissionCheckManufacturerResult, void ( tDiaResult const ) );
};

//-----------------------------------------------------------------------------

/// Description:
///
///    Call IPermissionCheckManufacturer::onTimeout from derived class of IPermissionCheckManufacturer
///
/// Expected result:
///    DIA_E_NOT_IMPLEMENTED
TEST_F( UTvalidatorPermissionCheckManufacturer, IPermissionCheckManufacturer_onTimeout )
{
   MockIPermissionCheckManufacturer mockObj;

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, mockObj.onTimeout() );
}

//-----------------------------------------------------------------------------

/// Description:
///
///  Test is only for the purpose for code coverage
TEST_F( UTvalidatorPermissionCheckManufacturer, IPermissionCheckManufacturerListenerImpl_onPermissionCheckManufacturerResult )
{
   MockIPermissionCheckManufacturerListenerImpl mockObj;// { new IPermissionCheckManufacturerListenerImpl()};

   mockObj.onPermissionCheckManufacturerResult( DIA_SUCCESS );

   auto iPermissionCheckManufacturerNotifier_up { std::make_unique<IPermissionCheckManufacturerNotifier>() };
   auto testPermissionCheckManufacturerNotifier_up { std::make_unique<TestPermissionCheckManufacturerListener>() };

   ASSERT_NE( nullptr, iPermissionCheckManufacturerNotifier_up );
   ASSERT_NE( nullptr, testPermissionCheckManufacturerNotifier_up );

   iPermissionCheckManufacturerNotifier_up->attachListener( testPermissionCheckManufacturerNotifier_up.get() );

   EXPECT_CALL( *testPermissionCheckManufacturerNotifier_up, onPermissionCheckManufacturerResult( _ ) ).Times( 1 );
   iPermissionCheckManufacturerNotifier_up->onPermissionCheckManufacturerResult( DIA_SUCCESS );
}


//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorPermissionCheckManufacturer, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, handleMessage_validate )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionManufacturerInterface, validatePermissionCheckManufacturer( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, handleMessage_validate_neg )
{
   mResultValidatePermissionCheckManufacturer = DIA_FAILED;

   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionManufacturerInterface, validatePermissionCheckManufacturer( testing::An<engine::MessageBuffer const&>() ) ).WillRepeatedly( Invoke( this, &UTvalidatorPermissionCheckManufacturer::fakeValidatePermissionCheckManufacturer ) );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( *m_pMockMsg ) );  // To check if Interface function is called on validate message
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, handleMessage_confirm )
{
   EXPECT_CALL( m_MockPermissionManufacturerInterface, confirmPermissionCheckManufacturer( 0, _ ) ).Times( 1 );
   MessageBufferUDS::enConfirmationStatusType const responseType { MessageBufferUDS::enConfirmationStatusType::EN_RES_POS_OK };

   ValidatorPermissionCheckManufacturerAdapter* pValidatorPermissionCheckManufacturerAdapter = static_cast<ValidatorPermissionCheckManufacturerAdapter*>( m_testObject.get() );

   pValidatorPermissionCheckManufacturerAdapter->confirmPermissionCheck( static_cast<uint8_t>( responseType ) ); // To check if Interface function is called on validate message
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, onTimeout_success )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionManufacturerInterface, validatePermissionCheckManufacturer( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   EXPECT_CALL( m_MockPermissionManufacturerInterface, onTimeout() ).WillOnce( Return( DIA_SUCCESS ) );

   m_testObject->onTimeout();
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, onTimeout_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionManufacturerInterface, validatePermissionCheckManufacturer( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   EXPECT_CALL( m_MockPermissionManufacturerInterface, onTimeout() ).WillOnce( Return( DIA_FAILED ) );
   m_testObject->onTimeout();
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, queryInterface_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckManufacturer>( &m_MockPermissionManufacturerInterface ) );
   ASSERT_NE( nullptr, m_pMockMsg );

   // To check if validateMessage method is called with no required Interface then the function returns error.
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_testObject->validateMessage( *m_pMockMsg ) );

   EXPECT_CALL( m_MockPermissionManufacturerInterface, onTimeout() ).Times( 0 );
   m_testObject->onTimeout();
}

//-----------------------------------------------------------------------------
// The following 3 tests are for coverage increment of a void function where no result can be tested
TEST_F( UTvalidatorPermissionCheckManufacturer, onPermissionCheckManufacturerResult_FuncIsNullptr )
{
   std::function<void (tDiaResult validationResult)> cbFunc { nullptr };

   m_testObject->setValidationResultCallback( cbFunc );

   ( static_cast<ValidatorPermissionCheckManufacturer*>( m_testObject.get() ) )->onPermissionCheckManufacturerResult( DIA_SUCCESS );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, onPermissionCheckManufacturerResult_mpDiagIsNullptr )
{
   m_testObject->setValidationResultCallback(
      [this]( tDiaResult resultCode )
         {
            DIA_TR_LAMBDA_INF( "lambda validator with result %d", resultCode );
         }
      );

   ( static_cast<ValidatorPermissionCheckManufacturer*>( m_testObject.get() ) )->onPermissionCheckManufacturerResult( DIA_SUCCESS );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckManufacturer, onPermissionCheckManufacturerResult_validPtrs )
{
   m_testObject->setValidationResultCallback(
      [this]( tDiaResult resultCode )
         {
            DIA_TR_LAMBDA_INF( "lambda validator with result %d", resultCode );
         }
      );

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   Validator::setDiagnosticRequest( msgBuffer );

   ( static_cast<ValidatorPermissionCheckManufacturer*>( m_testObject.get() ) )->onPermissionCheckManufacturerResult( DIA_SUCCESS );
   msgBuffer.onConfirmation( DIA_SUCCESS );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTvalidatorPermissionCheckManufacturer, onCancel_success )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionManufacturerInterface, validatePermissionCheckManufacturer( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   m_testObject->onCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTvalidatorPermissionCheckManufacturer, onCancel_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckManufacturer>( &m_MockPermissionManufacturerInterface ) );
   ASSERT_NE( nullptr, m_pMockMsg );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   m_testObject->onCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTvalidatorPermissionCheckManufacturer, onCancel_queryInterface_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };    // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckManufacturer>( &m_MockPermissionManufacturerInterface ) );
   ASSERT_NE( nullptr, m_pMockMsg );

   // To check if validateMessage method is called with no required Interface then the function returns error.
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_testObject->validateMessage( *m_pMockMsg ) );

   m_testObject->onCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

/*
 * Test is only for coverage of error branch in addValidatorPermissionCheckManufacturer
 */
TEST_F( UTvalidatorPermissionCheckManufacturer, test_addValidatorPermissionCheckManufacturer_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          isPermissionCheckManufacturerOn { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorPermissionCheckManufacturer( testValidator, isPermissionCheckManufacturerOn ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
