/*!
 * \file
 *
 * \brief      Unittest for Facade Driver of coreplugin_udd
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "gtest/gtest.h"

#include <udd_DriverFacade.h>
#include <dia_MockCommChannel.h>
#include <dia_MockUddDriverFacade.h>

namespace dia {

namespace udd {

constexpr UID testUID = 0x01234567U;

class UTFacadeUDDDriver
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   MockDriverFacade* mpTestObj { nullptr };
   MockCommChannel*  mpTestChannel { nullptr };
   DriverFacade*     mpTestObj2 { nullptr };
};

//------------------------------------------------------------------------------------------------------------------ //

void UTFacadeUDDDriver::SetUp()
{
   MockDriverFacade::s_settings.storeAndSet( true );

   mpTestObj = static_cast<MockDriverFacade*>( getInstanceOfFacadeUDD() );
   ASSERT_NE( nullptr, mpTestObj );

   mpTestChannel = new MockCommChannel;
   ASSERT_NE( nullptr, mpTestChannel );

   mpTestObj2 = getInstanceOfFacadeUDD();
   ASSERT_NE( nullptr, mpTestObj2 );
}

//------------------------------------------------------------------------------------------------------------------ //

void UTFacadeUDDDriver::TearDown()
{
   delete mpTestChannel;
   mpTestChannel = nullptr;
   releaseInstanceOfFacadeUDD();
   mpTestObj = nullptr;
   releaseInstanceOfFacadeUDD();
   mpTestObj2 = nullptr;

   MockDriverFacade::s_settings.restore();
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTFacadeUDDDriver, addCommunicationChannel_Ok )
{
   auto res = mpTestObj->DriverFacade::addCommChannel( testUID, *mpTestChannel );

   EXPECT_EQ( DIA_SUCCESS, res );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTFacadeUDDDriver, addCommunicationChannel_NotOK_AddedTwice )
{
   auto res = mpTestObj->DriverFacade::addCommChannel( testUID, *mpTestChannel );

   EXPECT_EQ( DIA_SUCCESS, res );
   res = mpTestObj->DriverFacade::addCommChannel( testUID, *mpTestChannel );
   EXPECT_EQ( DIA_FAILED, res );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTFacadeUDDDriver, queryCommChannel_Ok )
{
   // Add a dummy channel and check if query works
   auto resAssign = mpTestObj->DriverFacade::addCommChannel( testUID, *mpTestChannel );

   EXPECT_EQ( DIA_SUCCESS, resAssign );

   auto res = mpTestObj->DriverFacade::queryCommChannel( testUID, (CommChannel**) &mpTestChannel );

   EXPECT_EQ( DIA_SUCCESS, res );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTFacadeUDDDriver, queryCommChannel_UnknownChannel )
{
   // query for an UID which is not known
   auto res = mpTestObj->DriverFacade::queryCommChannel( testUID, (CommChannel**) &mpTestChannel );

   EXPECT_EQ( DIA_FAILED, res );
}

//------------------------------------------------------------------------------------------------------------------ //

TEST_F( UTFacadeUDDDriver, queryCommChannel_Nok )
{
   // query for an UID but not channel for this UID is added right now
   auto res = mpTestObj->DriverFacade::queryCommChannel( testUID, nullptr );

   EXPECT_EQ( DIA_FAILED, res );
}

//------------------------------------------------------------------------------------------------------------------ //

} // namespace udd

} // namespace dia
