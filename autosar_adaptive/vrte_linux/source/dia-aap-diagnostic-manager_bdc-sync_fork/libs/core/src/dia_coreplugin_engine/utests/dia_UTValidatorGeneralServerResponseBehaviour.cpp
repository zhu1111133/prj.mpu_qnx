/*!
 * \file
 *
 * \brief     Unit test for CompositeValidatorGeneralServerResponseBehaviour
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
#include "adapters/dia_ValidatorCompositeAdapter.h"

namespace dia {

namespace engine {

class UTcompositeValidatorGeneralServiceBehaviour
   : public ::testing::Test
{
public:
   UTcompositeValidatorGeneralServiceBehaviour()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
   }

   void TearDown() override
   {
   }
};

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorGeneralServiceBehaviour, test_Name )
{
   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn ) };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorGeneralServerResponseBehaviour, testObject->getName() );

   testObject = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, serviceIsSupported_Authentication );

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorGeneralServerResponseBehaviourSubFunction, testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorGeneralServiceBehaviour, test_Init_AllOff )
{
   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn ) };

   Validator* pValidator { testObject.get() };

   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };


   ASSERT_NE( nullptr, pValidatorAdapter );
   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 2U, subValidators.size() );

   auto itSubValidator { subValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorPreChecks, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessage, ( *itSubValidator )->getName() );
   // Hint: No ValidatorPermissionCheckManufacturer at this position

   testObject = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, serviceIsSupported_Authentication );

   pValidator = testObject.get();

   pValidatorAdapter = static_cast<ValidatorCompositeAdapter*>( pValidator );


   ASSERT_NE( nullptr, pValidatorAdapter );
   subValidators = pValidatorAdapter->getSubValidators();

   ASSERT_EQ( 3U, subValidators.size() );

   itSubValidator = subValidators.begin();

   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupported, ( *itSubValidator )->getName() );
   ++itSubValidator;
   // Hint: No ValidatorAuthenticationService at this position
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupportedInActiveSession, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSID, ( *itSubValidator )->getName() );
   // Hint: No ValidatorPermissionCheckSupplier at this position
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorGeneralServiceBehaviour, test_Init_ManufacturerCheckOn )
{
   bool const isPermissionCheckManufacturerOn { true };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn ) };

   Validator* pValidator { testObject.get() };

   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };


   ASSERT_NE( nullptr, pValidatorAdapter );
   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 3U, subValidators.size() );

   auto itSubValidator { subValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorPreChecks, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessage, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorPermissionCheckManufacturer, ( *itSubValidator )->getName() );

   testObject = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, serviceIsSupported_Authentication );

   pValidator = testObject.get();

   pValidatorAdapter = static_cast<ValidatorCompositeAdapter*>( pValidator );


   ASSERT_NE( nullptr, pValidatorAdapter );
   subValidators = pValidatorAdapter->getSubValidators();

   ASSERT_EQ( 3U, subValidators.size() );

   itSubValidator = subValidators.begin();

   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupported, ( *itSubValidator )->getName() );
   ++itSubValidator;
   // Hint: No ValidatorAuthenticationService at this position
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupportedInActiveSession, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSID, ( *itSubValidator )->getName() );
   // Hint: No ValidatorPermissionCheckSupplier at this position
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorGeneralServiceBehaviour, test_Init_SupplierCheckOn )
{
   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { true };
   bool const serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn ) };

   Validator* pValidator { testObject.get() };

   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };


   ASSERT_NE( nullptr, pValidatorAdapter );
   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 2U, subValidators.size() );

   auto itSubValidator { subValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorPreChecks, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessage, ( *itSubValidator )->getName() );
   // Hint: No ValidatorPermissionCheckManufacturer at this position

   testObject = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, serviceIsSupported_Authentication );

   pValidator = testObject.get();

   pValidatorAdapter = static_cast<ValidatorCompositeAdapter*>( pValidator );


   ASSERT_NE( nullptr, pValidatorAdapter );
   subValidators = pValidatorAdapter->getSubValidators();

   ASSERT_EQ( 4U, subValidators.size() );

   itSubValidator = subValidators.begin();


   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupported, ( *itSubValidator )->getName() );
   ++itSubValidator;
   // Hint: No ValidatorAuthenticationService at this position
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupportedInActiveSession, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSID, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorPermissionCheckSupplier, ( *itSubValidator )->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorGeneralServiceBehaviour, test_Init_AuthenticationCheckOn )
{
   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { true };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn ) };

   Validator* pValidator { testObject.get() };

   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };


   ASSERT_NE( nullptr, pValidatorAdapter );
   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 2U, subValidators.size() );

   auto itSubValidator { subValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorPreChecks, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessage, ( *itSubValidator )->getName() );
   // Hint: No ValidatorPermissionCheckManufacturer at this position

   testObject = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, serviceIsSupported_Authentication );

   pValidator = testObject.get();

   pValidatorAdapter = static_cast<ValidatorCompositeAdapter*>( pValidator );


   ASSERT_NE( nullptr, pValidatorAdapter );
   subValidators = pValidatorAdapter->getSubValidators();

   ASSERT_EQ( 4U, subValidators.size() );

   itSubValidator = subValidators.begin();

   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupported, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationService, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupportedInActiveSession, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSID, ( *itSubValidator )->getName() );
   // Hint: No ValidatorPermissionCheckSupplier at this position
}

//-----------------------------------------------------------------------------

TEST_F( UTcompositeValidatorGeneralServiceBehaviour, test_Init_AllOn )
{
   bool const isPermissionCheckManufacturerOn { true };
   bool const isPermissionCheckSupplierOn { true };
   bool const serviceIsSupported_Authentication { true };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn ) };

   Validator* pValidator { testObject.get() };

   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };


   ASSERT_NE( nullptr, pValidatorAdapter );
   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 3U, subValidators.size() );

   auto itSubValidator { subValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorPreChecks, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorInternalMessage, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorPermissionCheckManufacturer, ( *itSubValidator )->getName() );

   testObject = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, serviceIsSupported_Authentication );

   pValidator = testObject.get();

   pValidatorAdapter = static_cast<ValidatorCompositeAdapter*>( pValidator );


   ASSERT_NE( nullptr, pValidatorAdapter );
   subValidators = pValidatorAdapter->getSubValidators();

   ASSERT_EQ( 5U, subValidators.size() );

   itSubValidator = subValidators.begin();
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupported, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationService, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupportedInActiveSession, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorSecurityAccessAllowedSID, ( *itSubValidator )->getName() );
   ++itSubValidator;
   EXPECT_EQ( ValidatorFactory::sValidatorPermissionCheckSupplier, ( *itSubValidator )->getName() );
}

} // namespace engine

} // namespace dia
