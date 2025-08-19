/*!
 * \file
 *
 * \brief     Unit test for ValidatorServiceSubfunctionSupported
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_MessageBufferUDS.h>
#include <dia_MockServiceAccessInfo.h>

namespace dia {

namespace engine {

class UTValidatorSubfunctionSupported
   : public ::testing::Test
{
public:
   UTValidatorSubfunctionSupported()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorSubfunctionSupported();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorSubfunctionSupported, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_SUCCESS );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const        did { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, did };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const        did { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, did };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER };
   uint8_t const        did { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, did };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_DIA_C_U8_UDS_SID_ROUTINE_CONTROL )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const        did { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, did };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS };
   uint8_t const        did { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, did };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS };
   uint8_t const        did { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, did };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}


//-----------------------------------------------------------------------------

TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_DIDNotSupported_default )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED );

   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x99U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in ValidatorServiceSubfunctionSupported
 */
TEST_F( UTValidatorSubfunctionSupported, test_ValidatorSubfunctionSupported_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorSubfunctionSupportedInActiveSession( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
