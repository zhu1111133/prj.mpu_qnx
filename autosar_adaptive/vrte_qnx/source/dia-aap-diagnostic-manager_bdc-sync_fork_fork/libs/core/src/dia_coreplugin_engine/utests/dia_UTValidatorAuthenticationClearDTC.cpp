/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationClearDTC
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
#include <gmock/gmock.h>

#include <dia_ValidatorFactory.h>
#include <dia_error.h>
#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>
#include "dia_InterfaceManager.h"
#include <dia_UdsMessageWrapper.h>
#include <interfaces/dia_IMockIValidatorAuthentication.h>


using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorAuthenticationClearDTC
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorAuthenticationClearDTC();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationClearDTC, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationClearDTC, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationClearDTC, test_validateMessage_Success )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const   testerSourceAddress { 0U };
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   uint8_t const    groupOfDTCHighByte { 0xDEU };
   uint8_t const    groupOfDTCMiddleByte { 0xADU };
   uint8_t const    groupOfDTCLowByte { 0xBEU };
   uint8_t const    memys { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, groupOfDTCHighByte, groupOfDTCMiddleByte, groupOfDTCLowByte, memys } );

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationClearDTC( testerSourceAddress, memys ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationClearDTC, test_QueryInterfaceFailed_BadCase )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK };
   uint8_t const dtcStatusMask { 0xFFU };
   uint8_t const memSelection { 0x55U };

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcStatusMask, memSelection } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationClearDTC, test_ReadingMemSelectionFailed_BadCase )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK };
   uint8_t const dtcStatusMask { 0xFFU };

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcStatusMask } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in ValidatorAuthenticationClearDTC
 */
TEST_F( UTvalidatorAuthenticationClearDTC, test_ValidatorAuthenticationClearDTC_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addCompositeValidatorAuthenticationClearDTC( testValidator, serviceIsSupported_Authentication ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
