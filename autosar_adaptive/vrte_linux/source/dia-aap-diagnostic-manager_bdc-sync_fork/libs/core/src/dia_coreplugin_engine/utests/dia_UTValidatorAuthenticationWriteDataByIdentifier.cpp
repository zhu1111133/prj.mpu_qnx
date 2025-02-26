/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationWriteDataByIdentifier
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
#include "adapters/dia_ValidatorCompositeAdapter.h"

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorAuthenticationWriteDataByIdentifier
   : public ::testing::Test
{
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

TEST_F( UTvalidatorAuthenticationWriteDataByIdentifier, test_Name )
{
   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { false };
   auto       testObject { ValidatorFactory::getCompositeValidatorWriteDataByIdentifier( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   EXPECT_EQ( ValidatorFactory::sCompositeValidatorWriteDataByIdentifier, testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationWriteDataByIdentifier, test_validatorFunction )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   // Hint: The shared pointer must simply be existing, then the service is supported
   std::shared_ptr<ServiceAccessInfo> dummyServiceAccessInfo { std::make_shared<ServiceAccessInfo>() };

   ASSERT_NE( nullptr, dummyServiceAccessInfo );
   Validator::setAccessInformationServiceLevel( dummyServiceAccessInfo );

   uint8_t const              serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const              didLen { 4U };
   std::vector<uint8_t> const sessions {};
   std::vector<UID> const     secLevels {};

   uint8_t const msb_1 { 0xDEU };
   uint8_t const lsb_1 { 0xADU };

   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap( { { 0U, std::make_pair( 3U, 3U ) } } );
   std::shared_ptr<ServiceAccessInfo>                serviceAccessInfo { std::make_shared<ServiceAccessInfo>( serviceId, didLen, sessions, secLevels, bytesLengthMap ) };

   ASSERT_NE( nullptr, serviceAccessInfo );
   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo );

   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { true };
   auto       testObject { ValidatorFactory::getCompositeValidatorWriteDataByIdentifier( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1 } );

   // validateMessage returns no DIA_SUCCESS but this doesn't matter because in this UT we want only cover the validatorFunction.
   EXPECT_NE( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

} // namespace engine

} // namespace dia
