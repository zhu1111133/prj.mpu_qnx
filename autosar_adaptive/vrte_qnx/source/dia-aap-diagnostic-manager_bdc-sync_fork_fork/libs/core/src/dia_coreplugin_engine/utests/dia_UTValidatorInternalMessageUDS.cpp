/*!
 * \file
 *
 * \brief     Unit test for ValidatorInternalMessageUDS.cpp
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

namespace dia {

namespace engine {

class UTvalidatorInternalMessageUDS
   : public ::testing::Test
{
public:
   UTvalidatorInternalMessageUDS()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

void UTvalidatorInternalMessageUDS::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorInternalMessageUDS();
   ASSERT_NE( nullptr, m_testObject );
}

void UTvalidatorInternalMessageUDS::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessageUDS, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessageUDS, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessageUDS, NoInternalRequest )
{
   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   requestMessageBuffer.setState( MessageBuffer::holds_request );

   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessageUDS, InternalRequest )
{
   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   requestMessageBuffer.setState( MessageBuffer::holds_request_internal );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

} // namespace engine

} // namespace dia
