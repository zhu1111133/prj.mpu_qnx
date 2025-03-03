/*!
 * \file
 *
 * \brief     Unit test for Validator
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <gtest/gtest.h>

#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>

#include <dia_ValidatorFactory.h>
#include <dia_ValidatorComposite.h>

namespace dia {

namespace engine {

class UTvalidator
   : public ::testing::Test
{
public:
   UTvalidator()
   {
   }

   static void setLambdaResultValue( tDiaResult value )
   {
      m_LambdaResult = value;
   }

   static void resetLambdaResultValue()
   {
      m_LambdaResult = DIA_FAILED;
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      resetLambdaResultValue();
   }

   void TearDown() override
   {
   }

   static tDiaResult m_LambdaResult;
};

tDiaResult UTvalidator::m_LambdaResult { DIA_FAILED };

TEST_F( UTvalidator, test_setActiveSession_getActiveSession )
{
   uint8_t const activeSession { 0x01U };

   Validator::setActiveSession( activeSession );
   EXPECT_EQ( activeSession, Validator::getActiveSession() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidator, test_setActiveSessionPtr_getActiveSessionPtr )
{
   Session* pActiveSession { nullptr };

   Validator::setActiveSessionPtr( pActiveSession );
   EXPECT_EQ( pActiveSession, Validator::getActiveSessionPtr() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidator, test_setDiagnosticRequest_getDiagnosticRequest )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   Validator::setDiagnosticRequest( msgBuffer );
   EXPECT_EQ( &msgBuffer, Validator::getDiagnosticRequest() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidator, test_onTimeout )
{
   std::shared_ptr<Validator> testObject { ValidatorFactory::getValidatorTotalLength() };

   testObject->onTimeout(); // gives only out a trace, no further check possible
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidator, test_onCancel )
{
   std::shared_ptr<Validator> testObject { ValidatorFactory::getValidatorTotalLength() };

   testObject->onCancel(); // gives only out a trace, no further check possible
}

//-----------------------------------------------------------------------------

class ValidatorAdapter
   : public Validator
{
public:
   void sendValidationResult( tDiaResult f_Result )
   {
      Validator::sendValidationResult( f_Result );
   }
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidator, test_sendValidationResult_NoCallbackFunctionGiven )
{
   std::shared_ptr<Validator> testObject { ValidatorFactory::getValidatorTotalLength() };

   ( static_cast<ValidatorAdapter*>( testObject.get() ) )->sendValidationResult( 0x99 ); // no further check possible
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidator, test_sendValidationResult_WithCallbackFunction )
{
   std::shared_ptr<Validator> testObject { ValidatorFactory::getValidatorTotalLength() };

   Validator::setValidationResultCallback(
      [this]( tDiaResult resultCode )
         {
            UTvalidator::setLambdaResultValue( resultCode );
         }
      );

   ( static_cast<ValidatorAdapter*>( testObject.get() ) )->sendValidationResult( 0x99U );

   EXPECT_EQ( 0x99U, m_LambdaResult );
}

} // namespace engine

} // namespace dia
