/*!
 * \file
 *
 * \brief     Unit test for ValidatorSubfunctionSupportedInActiveSession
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
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace engine {

class UTvalidatorSubFunctionSupportedInActiveSession
   : public ::testing::Test
{
public:
   UTvalidatorSubFunctionSupportedInActiveSession()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

void UTvalidatorSubFunctionSupportedInActiveSession::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorSubfunctionSupportedInActiveSession();
   ASSERT_NE( nullptr, m_testObject );
}

//-----------------------------------------------------------------------------

void UTvalidatorSubFunctionSupportedInActiveSession::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorSubfunctionSupportedInActiveSession, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_InternalMessageSuppressed )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_SUCCESS );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   requestMessageBuffer.setIsInternal( true );
   requestMessageBuffer.setValidationSuppressed( true );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionSupportedAccessInformationIsAvailable )
{
   uint8_t const              sid { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const              didLen { 4U };
   std::vector<uint8_t> const sessions {};
   std::vector<UID> const     secLevels {};

   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_8_8( { { 0u, std::make_pair( 8U, 8U ) } } );
   std::shared_ptr<ServiceAccessInfo>                serviceAccessInfo_8_8 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_8_8 ) };

   ASSERT_NE( nullptr, serviceAccessInfo_8_8 );
   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_8_8 );

   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_SUCCESS );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_IOCONTROL_BY_IDENTIFIER };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_DIA_C_U8_UDS_SID_ROUTINE_CONTROL )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_READ_MEMORY_BY_ADDRESS };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_MEMORY_BY_ADDRESS };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_DID_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSubFunctionSupportedInActiveSession, test_SubfunctionNotSupportedBySession_default_case )
{
   Validator::setErrorCodeAccessInfoSubFuncLevel( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

} // namespace engine

} // namespace dia
