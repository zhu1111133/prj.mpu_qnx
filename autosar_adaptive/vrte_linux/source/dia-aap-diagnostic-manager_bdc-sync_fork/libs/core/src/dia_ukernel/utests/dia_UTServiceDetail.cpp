/*!
 * \file
 *
 * \brief     contains unit tests for class ServiceDetail
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_utilities.h>
#include "dia_ServiceDetail.h"
#include "gtest/gtest.h"

namespace dia {

namespace ukernel {

class UTServiceDetail
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

//-----------------------------------------------------------------------------

void UTServiceDetail::SetUp()
{
   // create the state machine object
}

//-----------------------------------------------------------------------------

void UTServiceDetail::TearDown()
{
   // create the state machine object
}

TEST_F( UTServiceDetail, test_getSIDMnemonic )
{
   ServiceDetail myTestObject;

   EXPECT_EQ( "---", myTestObject.getSIDMnemonic( 0x00U ) );
   EXPECT_EQ( "DSC", myTestObject.getSIDMnemonic( 0x10U ) );
   EXPECT_EQ( "NR_SI", myTestObject.getSIDMnemonic( 0x7FU ) );
   EXPECT_EQ( "---", myTestObject.getSIDMnemonic( 0xFFU ) );
}

TEST_F( UTServiceDetail, test_getNRCMnemonic )
{
   ServiceDetail myTestObject;

   EXPECT_EQ( "---", myTestObject.getNRCMnemonic( 0x00U ) );
   EXPECT_EQ( "GR", myTestObject.getNRCMnemonic( 0x10U ) );
   EXPECT_EQ( "SNSIAS", myTestObject.getNRCMnemonic( 0x7FU ) );
   EXPECT_EQ( "---", myTestObject.getNRCMnemonic( 0xFFU ) );
}

TEST_F( UTServiceDetail, test_getServiceDetailItem )
{
   ServiceDetail myTestObject;

   EXPECT_NE( "", myTestObject.getServiceDetailItem( 0x00U ).Mnemonic );
   EXPECT_EQ( "DSC", myTestObject.getServiceDetailItem( 0x10U ).Mnemonic );
}

} // namespace ukernel

} // namespace dia
