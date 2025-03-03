/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationDataIdentifiersDynamicallyDefined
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
#include <interfaces/dia_IMockIValidatorAuthentication.h>

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorAuthenticationDataIdentifiersDynamicallyDefined();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationDataIdentifiersDynamicallyDefined, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_Success )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const        testerSourceAddress { 0U };
   uint8_t const         serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const         msb_1 { 0xDEU };
   uint8_t const         lsb_1 { 0xADU };
   uint8_t const         msb_2 { 0xBEU };
   uint8_t const         lsb_2 { 0xEFU };
   uint8_t const         msb_3 { 0xC0U };
   uint8_t const         lsb_3 { 0xDEU };
   std::vector<uint16_t> dataIDs
   {
      static_cast<uint16_t>( ( msb_1 << 8U ) + lsb_1 ),
      static_cast<uint16_t>( ( msb_2 << 8U ) + lsb_2 ),
      static_cast<uint16_t>( ( msb_3 << 8U ) + lsb_3 )
   };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationDataIdentifiersDynamicallyDefined( testerSourceAddress, serviceId, dataIDs ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_WriteDataByIdentifier_Success )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const        testerSourceAddress { 0U };
   uint8_t const         serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const         msb_1 { 0xDEU };
   uint8_t const         lsb_1 { 0xADU };
   uint8_t const         data1 { 0x01U };
   std::vector<uint16_t> dataIDs
   {
      static_cast<uint16_t>( ( msb_1 << 8U ) + lsb_1 )
   };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationDataIdentifiersDynamicallyDefined( testerSourceAddress, serviceId, dataIDs ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, data1 } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_SvcNotSupported_BadCase )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint8_t const         serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const         msb_1 { 0xDEU };
   uint8_t const         lsb_1 { 0xADU };
   uint8_t const         msb_2 { 0xBEU };
   uint8_t const         lsb_2 { 0xEFU };
   uint8_t const         msb_3 { 0xC0U };
   uint8_t const         lsb_3 { 0xDEU };
   std::vector<uint16_t> dataIDs
   {
      static_cast<uint16_t>( ( msb_1 << 8U ) + lsb_1 ),
      static_cast<uint16_t>( ( msb_2 << 8U ) + lsb_2 ),
      static_cast<uint16_t>( ( msb_3 << 8U ) + lsb_3 )
   };

   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_QueryInterfaceFailed_BadCase )
{
   uint8_t const         serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const         msb_1 { 0xDEU };
   uint8_t const         lsb_1 { 0xADU };
   uint8_t const         msb_2 { 0xBEU };
   uint8_t const         lsb_2 { 0xEFU };
   uint8_t const         msb_3 { 0xC0U };
   uint8_t const         lsb_3 { 0xDEU };
   std::vector<uint16_t> dataIDs
   {
      static_cast<uint16_t>( ( msb_1 << 8U ) + lsb_1 ),
      static_cast<uint16_t>( ( msb_2 << 8U ) + lsb_2 ),
      static_cast<uint16_t>( ( msb_3 << 8U ) + lsb_3 )
   };

   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_addValidatorAuthenticationDynamicallyDefinedIdentifiersNullptr )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorAuthenticationDynamicallyDefinedIdentifiers( nullptr, true ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_addValidatorAuthenticationDynamicallyDefinedIdentifiersServiceSupported )
{
   auto validator = std::make_shared<ValidatorComposite>( "DummyValidator" );

   EXPECT_EQ( DIA_SUCCESS, ValidatorFactory::addValidatorAuthenticationDynamicallyDefinedIdentifiers( validator, true ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationDataIdentifiersDynamicallyDefined, test_addValidatorAuthenticationDynamicallyDefinedIdentifiersServiceNotSupported )
{
   auto validator = std::make_shared<ValidatorComposite>( "DummyValidator" );

   EXPECT_EQ( DIA_SUCCESS, ValidatorFactory::addValidatorAuthenticationDynamicallyDefinedIdentifiers( validator, false ) );
}

} // namespace engine

} // namespace dia
