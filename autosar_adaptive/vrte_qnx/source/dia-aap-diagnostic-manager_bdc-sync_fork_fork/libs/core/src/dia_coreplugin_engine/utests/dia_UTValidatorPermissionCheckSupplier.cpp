/*!
 * \file
 *
 * \brief     Unit test for dia_UTValidatorPermissionCheckSupplier.cpp
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_ValidatorPermissionCheckSupplier.h"
#include "dia_MessageBufferUDS.h"
#include "dia_InterfaceManager.h"
#include <dia_ValidatorFactory.h>
#include <dia_Engine.h>
#include "interfaces/dia_IMockPermissionCheckSupplier.h"
#include "interfaces/dia_IMockPermissionCheckSupplierListener.h"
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

class UTvalidatorPermissionCheckSupplier
   : public ::testing::Test
{
public:
   UTvalidatorPermissionCheckSupplier()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator>           m_testObject;
   MockMessageBufferUDS*                m_pMockMsg { nullptr };
   tDiaResult                           mResultValidatePermissionCheckSupplier { DIA_SUCCESS };
   IMockPermissionCheckSupplier         m_MockPermissionSupplierInterface;
   IMockPermissionCheckSupplierListener m_MockPermissionSupplierListener;
public:
   MockMessageBufferUDS* createMockMsg( std::vector<uint8_t> const& data, MessageBuffer::tFuncSendResponse sendResponceFn = nullptr )
   {
      delete m_pMockMsg;
      m_pMockMsg = new MockMessageBufferUDS( data.data(), (uint16_t) data.size(), sendResponceFn );
      EXPECT_NE( nullptr, m_pMockMsg );

      return m_pMockMsg;
   }

   tDiaResult fakeValidatePermissionCheckSupplier( MessageBuffer const& /*f_MsgBuffer*/ ) const
   {
      return mResultValidatePermissionCheckSupplier;
   }
};

//-----------------------------------------------------------------------------

void UTvalidatorPermissionCheckSupplier::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorPermissionCheckSupplier();
   ASSERT_NE( nullptr, m_testObject );

   m_pMockMsg                             = nullptr;
   mResultValidatePermissionCheckSupplier = DIA_SUCCESS;
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<IMockPermissionCheckSupplier>( &m_MockPermissionSupplierInterface ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IPermissionCheckSupplierListener>( &m_MockPermissionSupplierListener ) );
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IPermissionCheckSupplierListener, IPermissionCheckSupplierNotifier>() ) );
}

void UTvalidatorPermissionCheckSupplier::TearDown()
{
   delete m_pMockMsg;
   m_pMockMsg = nullptr;

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IPermissionCheckSupplierListener>( &m_MockPermissionSupplierListener ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckSupplier>( &m_MockPermissionSupplierInterface ) );
}

//-----------------------------------------------------------------------------

class ValidatorPermissionCheckSupplierAdapter
   : public ValidatorPermissionCheckSupplier
{
public:
   void confirmPermissionCheck( uint8_t f_ConfResult, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override
   {
      ValidatorPermissionCheckSupplier::confirmPermissionCheck( f_ConfResult, f_message_sp );
   }
};

// MockIPermissionCheckSupplier is created to test IPermissionCheckSupplier::onTimeout
class MockIPermissionCheckSupplier
   : public IPermissionCheckSupplier
{
public:
   MOCK_METHOD1( validatePermissionCheckSupplier, tDiaResult( MessageBuffer const& ) );
   //! Call for Supplier Permission Confirmation
   MOCK_METHOD2( confirmPermissionCheckSupplier, tDiaResult( uint8_t const, const std::shared_ptr<ukernel::Message>& ) );
};

// MockIPermissionCheckSupplierListenerImpl is created to test IPermissionCheckSupplierListenerImpl
class MockIPermissionCheckSupplierListenerImpl
   : public IPermissionCheckSupplierListenerImpl
{
public:
   MockIPermissionCheckSupplierListenerImpl()
   {
   }

   ~MockIPermissionCheckSupplierListenerImpl()
   {
   }
};

class TestPermissionCheckSupplierListener
   : public IPermissionCheckSupplierListener
{
public:
   MOCK_METHOD1( onPermissionCheckSupplierResult, void ( tDiaResult const ) );
};

//-----------------------------------------------------------------------------

/// Description:
///
///    Call IPermissionCheckSupplier::onTimeout from derived class of IPermissionCheckSupplier
///
/// Expected result:
///    DIA_E_NOT_IMPLEMENTED
TEST_F( UTvalidatorPermissionCheckSupplier, IPermissionCheckSupplier_onTimeout )
{
   MockIPermissionCheckSupplier mockObj;

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, mockObj.onTimeout() );
}

/// Description:
///
///  Test is only for the purpose for code coverage
TEST_F( UTvalidatorPermissionCheckSupplier, IPermissionCheckSupplierNotifier_onPermissionCheckManufacturerResult )
{
   MockIPermissionCheckSupplierListenerImpl mockObj;

   mockObj.onPermissionCheckSupplierResult( DIA_SUCCESS );

   auto iPermissionCheckSupplierNotifier_up { std::make_unique<IPermissionCheckSupplierNotifier>() };
   auto testPermissionCheckSupplierNotifier_up { std::make_unique<TestPermissionCheckSupplierListener>() };

   ASSERT_NE( nullptr, iPermissionCheckSupplierNotifier_up );
   ASSERT_NE( nullptr, testPermissionCheckSupplierNotifier_up );

   iPermissionCheckSupplierNotifier_up->attachListener( testPermissionCheckSupplierNotifier_up.get() );

   EXPECT_CALL( *testPermissionCheckSupplierNotifier_up, onPermissionCheckSupplierResult( _ ) ).Times( 1 );
   iPermissionCheckSupplierNotifier_up->onPermissionCheckSupplierResult( DIA_SUCCESS );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorPermissionCheckSupplier, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, handleMessage_validate )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionSupplierInterface, validatePermissionCheckSupplier( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, handleMessage_validate_neg )
{
   mResultValidatePermissionCheckSupplier = DIA_FAILED;

   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionSupplierInterface, validatePermissionCheckSupplier( testing::An<engine::MessageBuffer const&>() ) ).WillRepeatedly( Invoke( this, &UTvalidatorPermissionCheckSupplier::fakeValidatePermissionCheckSupplier ) );
   ASSERT_NE( nullptr, m_pMockMsg );
   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, handleMessage_confirm )
{
   EXPECT_CALL( m_MockPermissionSupplierInterface, confirmPermissionCheckSupplier( 0, _ ) ).Times( 1 );
   MessageBufferUDS::enConfirmationStatusType const responseType { MessageBufferUDS::enConfirmationStatusType::EN_RES_POS_OK };

   ValidatorPermissionCheckSupplierAdapter* pValidatorPermissionCheckSupplierAdapter = static_cast<ValidatorPermissionCheckSupplierAdapter*>( m_testObject.get() );

   pValidatorPermissionCheckSupplierAdapter->confirmPermissionCheck( static_cast<uint8_t>( responseType ) ); // To check if Interface function is called on validate message
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, onTimeout_success )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionSupplierInterface, validatePermissionCheckSupplier( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );

   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   EXPECT_CALL( m_MockPermissionSupplierInterface, onTimeout() ).WillOnce( Return( DIA_SUCCESS ) );
   m_testObject->onTimeout();
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, onTimeout_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionSupplierInterface, validatePermissionCheckSupplier( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );

   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   EXPECT_CALL( m_MockPermissionSupplierInterface, onTimeout() ).WillOnce( Return( DIA_FAILED ) );
   m_testObject->onTimeout();
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, onTimeoutSupplier_queryInterface_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckSupplier>( &m_MockPermissionSupplierInterface ) );
   ASSERT_NE( nullptr, m_pMockMsg );

   // To check if validateMessage method is called with no required Interface then the function returns error.
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_testObject->validateMessage( *m_pMockMsg ) );

   EXPECT_CALL( m_MockPermissionSupplierInterface, onTimeout() ).Times( 0 );
   m_testObject->onTimeout();
}

//-----------------------------------------------------------------------------
// The following 3 tests are for coverage increment of a void function where no result can be tested
TEST_F( UTvalidatorPermissionCheckSupplier, onPermissionCheckSupplierResult_FuncIsNullptr )
{
   std::function<void (tDiaResult validationResult)> cbFunc { nullptr };

   m_testObject->setValidationResultCallback( cbFunc );

   ( static_cast<ValidatorPermissionCheckSupplier*>( m_testObject.get() ) )->onPermissionCheckSupplierResult( DIA_SUCCESS );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, onPermissionCheckSupplierResult_mpDiagIsNullptr )
{
   m_testObject->setValidationResultCallback(
      [this]( tDiaResult resultCode )
         {
            DIA_TR_LAMBDA_INF( "lambda validator with result %d", resultCode );
         }
      );

   ( static_cast<ValidatorPermissionCheckSupplier*>( m_testObject.get() ) )->onPermissionCheckSupplierResult( DIA_SUCCESS );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorPermissionCheckSupplier, onPermissionCheckSupplierResult_validPtrs )
{
   m_testObject->setValidationResultCallback(
      [this]( tDiaResult resultCode )
         {
            DIA_TR_LAMBDA_INF( "lambda validator with result %d", resultCode );
         }
      );

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   Validator::setDiagnosticRequest( msgBuffer );

   ( static_cast<ValidatorPermissionCheckSupplier*>( m_testObject.get() ) )->onPermissionCheckSupplierResult( DIA_SUCCESS );
   msgBuffer.onConfirmation( DIA_SUCCESS );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTvalidatorPermissionCheckSupplier, onCancel_success )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_CALL( m_MockPermissionSupplierInterface, validatePermissionCheckSupplier( testing::An<engine::MessageBuffer const&>() ) ).Times( 1 );
   ASSERT_NE( nullptr, m_pMockMsg );

   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   m_testObject->onCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTvalidatorPermissionCheckSupplier, onCancel_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckSupplier>( &m_MockPermissionSupplierInterface ) );
   ASSERT_NE( nullptr, m_pMockMsg );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_testObject->validateMessage( *m_pMockMsg ) ); // To check if Interface function is called on validate message

   m_testObject->onCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTvalidatorPermissionCheckSupplier, onCancel_queryInterface_fail )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };   // 0x11
   uint8_t const subServiceId { 0x01U };

   createMockMsg( std::vector<uint8_t>{ serviceId, subServiceId } );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IMockPermissionCheckSupplier>( &m_MockPermissionSupplierInterface ) );
   ASSERT_NE( nullptr, m_pMockMsg );

   // To check if validateMessage method is called with no required Interface then the function returns error.
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_testObject->validateMessage( *m_pMockMsg ) );

   m_testObject->onCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

/*
 * Test is only for coverage of error branch in addValidatorPermissionCheckSupplier
 */
TEST_F( UTvalidatorPermissionCheckSupplier, test_addValidatorPermissionCheckSupplier_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          isPermissionCheckSupplierOn { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorPermissionCheckSupplier( testValidator, isPermissionCheckSupplierOn ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
