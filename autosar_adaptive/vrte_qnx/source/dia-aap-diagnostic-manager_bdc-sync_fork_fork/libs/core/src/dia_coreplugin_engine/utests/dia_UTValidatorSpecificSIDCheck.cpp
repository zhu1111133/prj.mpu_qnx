/*!
 * \file
 *
 * \brief     Unit test for ValidatorFactory
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ValidatorFactory.h>
#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>

// 3rd library headers
#include <gtest/gtest.h>

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorSpecificSIDCheck
   : public ::testing::Test
{
public:
   UTvalidatorSpecificSIDCheck()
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

TEST_F( UTvalidatorSpecificSIDCheck, test_CompositeValidatorRequestDownload )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD };
   uint8_t const dfi { 0x11U };
   uint8_t const alfi { 0x33U };
   bool const    isPermissionCheckManufacturerOn { false };
   bool const    isPermissionCheckSupplierOn { false };
   bool const    serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorRequestDownload( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, dfi, alfi, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } );

   EXPECT_EQ( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSpecificSIDCheck, test_CompositeValidatorTransferData )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_TRANSFER_DATA };
   uint8_t const bsc { 0x01U };
   bool const    isPermissionCheckManufacturerOn { false };
   bool const    isPermissionCheckSupplierOn { false };
   bool const    serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorTransferData( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, bsc, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U } );

   EXPECT_EQ( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSpecificSIDCheck, test_CompositeValidatorRequestFileTransfer )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER };
   uint8_t const moo { 0x01U };
   uint8_t const fpnl_msb { 0x00U };
   uint8_t const fpnl_lsb { 0x01U };
   uint8_t const fpn { 0x00U };
   uint8_t const dfi { 0x00U };
   uint8_t const fspl { 0x01U };
   uint8_t const fsu { 0x00U };
   uint8_t const fsc { 0x00U };
   bool const    isPermissionCheckManufacturerOn { false };
   bool const    isPermissionCheckSupplierOn { false };
   bool const    serviceIsSupported_Authentication { false };

   std::shared_ptr<Validator> testObject { ValidatorFactory::getCompositeValidatorRequestFileTransfer( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, moo, fpnl_msb, fpnl_lsb, fpn, dfi, fspl, fsu, fsc } );

   EXPECT_EQ( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSpecificSIDCheck, test_CompositeValidatorClearDTC )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   uint8_t const groupOfDtc_1 { 0xFFU };
   uint8_t const groupOfDtc_2 { 0xFFU };
   uint8_t const groupOfDtc_3 { 0xFFU };

   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { false };
   auto       testObject { ValidatorFactory::getCompositeValidatorClearDTC( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, groupOfDtc_1, groupOfDtc_2, groupOfDtc_3 } );

   EXPECT_EQ( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSpecificSIDCheck, test_CompositeValidatorClearDTC_wrongLength )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   uint8_t const groupOfDtc_1 { 0xFFU };
   uint8_t const groupOfDtc_2 { 0xFFU };

   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { false };
   auto       testObject { ValidatorFactory::getCompositeValidatorClearDTC( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, groupOfDtc_1, groupOfDtc_2 } );

   EXPECT_NE( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorSpecificSIDCheck, test_getValidatorTotalLength_0x14_wrongSID )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const groupOfDtc_1 { 0xFFU };
   uint8_t const groupOfDtc_2 { 0xFFU };
   uint8_t const groupOfDtc_3 { 0xFFU };

   auto testObject { ValidatorFactory::getValidatorTotalLength_0x14() };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, groupOfDtc_1, groupOfDtc_2, groupOfDtc_3 } );

   // DIA_SUCCESS is expected, because wrong SID should not let the validation fail
   EXPECT_EQ( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorTotalLength_0x14
 */
TEST_F( UTvalidatorSpecificSIDCheck, test_getValidatorTotalLength_0x14_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorTotalLength_0x14( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
