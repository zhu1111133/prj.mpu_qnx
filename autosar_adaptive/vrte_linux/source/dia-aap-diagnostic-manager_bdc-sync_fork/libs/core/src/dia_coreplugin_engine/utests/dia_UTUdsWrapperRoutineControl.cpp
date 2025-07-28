/*!
 * \file
 *
 * \brief      Contains unit tests for class
 *             - UdsWrapperRoutineControl
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_error.h>

#include <dia_MessageBufferUDS.h>
#include <dia_UdsMessageWrapper.h>

using namespace ::testing;

namespace dia {

namespace engine {

class UTudsWrapperRoutineControl
   : public ::testing::Test
{
public:
   UTudsWrapperRoutineControl()
      : ::testing::Test()
   {
   }

protected:
   void SetUp() override
   {
   }

   void TearDown()  override
   {
   }
};

//-----------------------------------------------------------------------------
TEST_F( UTudsWrapperRoutineControl, test_bIsSubfunctionAvailable_GoodCase )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const subFunc { 0x00U };
   uint8_t const msb { 0xBEU };
   uint8_t const lsb { 0xEFU };

   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsSubfunctionAvailable() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperRoutineControl, test_bIsSubfunctionAvailable_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   MessageBufferUDS msgBuffer( { serviceId } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsSubfunctionAvailable() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperRoutineControl, test_bIsCorrectServiceId_GoodCase )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const subFunc { 0x00U };
   uint8_t const msb { 0xBEU };
   uint8_t const lsb { 0xEFU };

   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperRoutineControl, test_bIsCorrectServiceId_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const    subFunc { 0x00U };
   uint8_t const    msb { 0xBEU };
   uint8_t const    lsb { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperRoutineControl, test_getRoutineIdentifier_GoodCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const    subFunc { 0x00U };
   uint8_t const    msb { 0xBEU };
   uint8_t const    lsb { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   uint8_t _msb { 0x00U };
   uint8_t _lsb { 0x00U };

   ASSERT_EQ( DIA_SUCCESS, wrapper.getRoutineIdentifier( _msb, _lsb ) );
   EXPECT_EQ( msb, _msb );
   EXPECT_EQ( lsb, _lsb );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperRoutineControl, test_getRoutineIdentifier_WrongServiceId_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const    subFunc { 0x00U };
   uint8_t const    msb { 0xBEU };
   uint8_t const    lsb { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   uint8_t _msb { 0x00U };
   uint8_t _lsb { 0x00U };

   EXPECT_EQ( DIA_FAILED, wrapper.getRoutineIdentifier( _msb, _lsb ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperRoutineControl, test_getRoutineIdentifier_MessageTooShort_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const    subFunc { 0x00U };
   MessageBufferUDS msgBuffer( { serviceId, subFunc } );

   UdsWrapperRoutineControl wrapper( msgBuffer );

   uint8_t _msb { 0x00U };
   uint8_t _lsb { 0x00U };

   EXPECT_EQ( DIA_FAILED, wrapper.getRoutineIdentifier( _msb, _lsb ) );
}

} // namespace engine

} // namespace dia
