/*!
 * \file
 *
 * \brief     Unit test for CompositeValidatorPreChecks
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

class UTcompositeValidatorPreChecks
   : public ::testing::Test
{
public:
   UTcompositeValidatorPreChecks()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

void UTcompositeValidatorPreChecks::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getCompositeValidatorPreChecks();
   ASSERT_NE( nullptr, m_testObject );
}

void UTcompositeValidatorPreChecks::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorPreChecks, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sCompositeValidatorPreChecks, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorPreChecks, test_GoodCase )
{
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorPreChecks
 */
TEST_F( UTcompositeValidatorPreChecks, test_addValidatorPreChecks_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorPreChecks( testValidator ) );
}

} // namespace engine

} // namespace dia
