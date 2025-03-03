/*!
 * \file
 *
 * \brief     Unit test for ValidatorInternalMessage.cpp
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

class UTvalidatorInternalMessage
   : public ::testing::Test
{
public:
   UTvalidatorInternalMessage()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

void UTvalidatorInternalMessage::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorInternalMessage();
   ASSERT_NE( nullptr, m_testObject );
}

void UTvalidatorInternalMessage::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessage, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessage, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessage, NoInternalRequestValidationNotSuppressed )
{
   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   requestMessageBuffer.setState( MessageBuffer::holds_request );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessage, NoInternalRequestValidationSuppressed )
{
   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   // \TODO: This is not used in the comparison. Instead isInternal is used. Correct?
   // requestMessageBuffer.setState(MessageBuffer::holds_request);
   requestMessageBuffer.setIsInternal( false );
   requestMessageBuffer.setValidationSuppressed( true );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessage, InternalRequestValidationNotSuppressed )
{
   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   requestMessageBuffer.setIsInternal( true );
   // \TODO: requestMessageBuffer.setState(MessageBuffer::holds_request_internal);

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorInternalMessage, InternalRequestValidationSuppressed )
{
   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_DIAG_COMMAND };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( &messageVector[0], static_cast<uint32_t>( messageVector.size() ), nullptr );

   // \TODO: This is not used in the comparison. Instead isInternal is used. Correct?
   // requestMessageBuffer.setState(MessageBuffer::holds_request_internal);
   requestMessageBuffer.setIsInternal( true );
   requestMessageBuffer.setValidationSuppressed( true );

   EXPECT_EQ( DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorInternalMessage
 */
TEST_F( UTvalidatorInternalMessage, test_addValidatorInternalMessage_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorInternalMessage( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
