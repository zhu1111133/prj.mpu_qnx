/*!
 * \file
 *
 * \brief     Unit test for dia_UTValidatorProtocolUDS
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

class UTvalidatorProtocolUDS
   : public ::testing::Test
{
public:
   UTvalidatorProtocolUDS()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

void UTvalidatorProtocolUDS::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorProtocolUDS();
   ASSERT_NE( nullptr, m_testObject );
}

void UTvalidatorProtocolUDS::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorProtocolUDS, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorProtocolUDS, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorProtocolUDS, test_ProtocolSupported )
{
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

TEST_F( UTvalidatorProtocolUDS, test_ProtocolNotSupported )
{
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   // set wrong protocol
   requestMessageBuffer.setProtocol( DIA_EN_PROTOCOL_UNKNOWN );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( requestMessageBuffer ) );
}

} // namespace engine

} // namespace dia
