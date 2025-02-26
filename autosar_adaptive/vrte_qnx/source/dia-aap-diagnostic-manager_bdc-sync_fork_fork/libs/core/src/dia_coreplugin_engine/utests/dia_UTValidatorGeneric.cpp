/*!
 * \file
 *
 * \brief     Unit test for ValidatorGeneric
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library
#include <memory>

// 3rd library headers
#include <gtest/gtest.h>

// project headers
#include <dia_ValidatorGeneric.h>
#include <dia_MessageBuffer.h>
#include "dia_MessageBufferUDS.h"


namespace dia {

namespace engine {

class UTValidatorGeneric
   : public ::testing::Test
{
public:
   UTValidatorGeneric()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------

void UTValidatorGeneric::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
}

// ----------------------------------------------------------------------------

void UTValidatorGeneric::TearDown()
{
}

// ----------------------------------------------------------------------------

tDiaResult dummyFunction( MessageBuffer const& )
{
   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

TEST_F( UTValidatorGeneric, constructor )
{
   std::function<tDiaResult (MessageBuffer const&)> fct = dummyFunction;
   // Generate Generic-Validator 'ValidatorProtocolUDS'
   auto validatorGeneric { std::make_shared<ValidatorGeneric>( "ValidatorProtocolUDS", fct ) };

   ASSERT_NE( nullptr, validatorGeneric );
   validatorGeneric.reset();
}

// ----------------------------------------------------------------------------

TEST_F( UTValidatorGeneric, validateMessageWithValidFct )
{
   std::function<tDiaResult (MessageBuffer const&)> fct = dummyFunction;
   // Generate Generic-Validator 'ValidatorProtocolUDS'
   auto validatorGeneric { std::make_shared<ValidatorGeneric>( "ValidatorProtocolUDS", fct ) };

   ASSERT_NE( nullptr, validatorGeneric );

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   EXPECT_EQ( DIA_SUCCESS, validatorGeneric->validateMessage( msgBuffer ) );

   validatorGeneric.reset();
   EXPECT_EQ( nullptr, validatorGeneric );
}

// ----------------------------------------------------------------------------

TEST_F( UTValidatorGeneric, validateMessageWithNullptrFct )
{
   std::function<tDiaResult (MessageBuffer const&)> fct = nullptr;
   // Generate Generic-Validator 'ValidatorProtocolUDS'
   auto validatorGeneric { std::make_shared<ValidatorGeneric>( "ValidatorProtocolUDS", fct ) };

   ASSERT_NE( nullptr, validatorGeneric );

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, validatorGeneric->validateMessage( msgBuffer ) );
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
