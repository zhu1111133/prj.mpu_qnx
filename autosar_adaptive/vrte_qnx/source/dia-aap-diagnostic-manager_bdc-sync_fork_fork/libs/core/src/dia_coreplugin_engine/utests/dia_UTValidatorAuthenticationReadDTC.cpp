/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationReadDTC
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

class UTvalidatorAuthenticationReadDTC
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorAuthenticationReadDTC();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationReadDTC, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationReadDTC, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationReadDTC, test_Success_UserDefMemoryDTCByStatusMask )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const testerSourceAddress { 0U };
   uint8_t const  serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const  subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK };
   uint8_t const  dtcStatusMask { 0xFFU };
   uint8_t const  memSelection { 0x55U };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationReadDTC( testerSourceAddress, memSelection ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcStatusMask, memSelection } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationReadDTC, test_Success_UserDefMemoryDTCSnapshotRecordByDTCNumber )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const testerSourceAddress { 0U };
   uint8_t const  serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const  subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER };
   uint8_t const  dtcHighByte { 0x12U };
   uint8_t const  dtcMiddleByte { 0x34U };
   uint8_t const  dtcLowByte { 0x56U };
   uint8_t const  userDefDTCSnapshotRecordNumber { 0x44U };
   uint8_t const  memSelection { 0x55U };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationReadDTC( testerSourceAddress, memSelection ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcHighByte, dtcMiddleByte, dtcLowByte, userDefDTCSnapshotRecordNumber, memSelection } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationReadDTC, test_Success_UserDefMemoryDTCExtDataRecordByDTCNumber )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const testerSourceAddress { 0U };
   uint8_t const  serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const  subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_EXT_DATA_RECORD_BY_DTC_NUMBER };
   uint8_t const  dtcHighByte { 0x12U };
   uint8_t const  dtcMiddleByte { 0x34U };
   uint8_t const  dtcLowByte { 0x56U };
   uint8_t const  userDefDTCSnapshotRecordNumber { 0x44U };
   uint8_t const  memSelection { 0x55U };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationReadDTC( testerSourceAddress, memSelection ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcHighByte, dtcMiddleByte, dtcLowByte, userDefDTCSnapshotRecordNumber, memSelection } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationReadDTC, test_QueryInterfaceFailed_BadCase )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK };
   uint8_t const dtcStatusMask { 0xFFU };
   uint8_t const memSelection { 0x55U };

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcStatusMask, memSelection } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationReadDTC, test_ReadingMemSelectionFailed_BadCase )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK };
   uint8_t const dtcStatusMask { 0xFFU };

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcStatusMask } );

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addCompositeValidatorAuthenticationReadDTC
 */
TEST_F( UTvalidatorAuthenticationReadDTC, test_addCompositeValidatorAuthenticationReadDTC_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addCompositeValidatorAuthenticationReadDTC( testValidator, serviceIsSupported_Authentication ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addCompositeValidatorAuthenticationReadDTC
 */
TEST_F( UTvalidatorAuthenticationReadDTC, test_addCompositeValidatorAuthenticationReadDTC_serviceSupportedFalse )
{
   std::shared_ptr<ValidatorComposite> testValidator { std::make_shared<ValidatorComposite>( "TestValidator" ) };
   bool const                          serviceIsSupported_Authentication { false };

   EXPECT_EQ( DIA_SUCCESS, ValidatorFactory::addCompositeValidatorAuthenticationReadDTC( testValidator, serviceIsSupported_Authentication ) );
}

} // namespace engine

} // namespace dia
