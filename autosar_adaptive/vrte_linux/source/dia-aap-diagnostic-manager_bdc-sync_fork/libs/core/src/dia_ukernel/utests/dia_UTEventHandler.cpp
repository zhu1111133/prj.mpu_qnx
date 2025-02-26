/*!
 * \file
 *
 * \brief      UT for Event Handler Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_Event.h>
#include "../dia_EventHandler.h"

namespace dia {

namespace ukernel {

class UTEventHandler
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<EventHandler> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTEventHandler::SetUp()
{
   m_TestObj = std::make_shared<EventHandler>( "UT_EventHandler" );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTEventHandler::TearDown()
{
   m_TestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Calling handle Event (Event is a nullptr).
///
/// Expected result:
///    Return DIA_FAILED.
TEST_F( UTEventHandler, handleEvent_nullptr )
{
   std::shared_ptr<Event> l_Event { nullptr };

   EXPECT_EQ( DIA_FAILED, m_TestObj->handleEvent( l_Event ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Calling handle Event.
///
/// Expected result:
///    Return DIA_SUCCESS.
TEST_F( UTEventHandler, handleEvent )
{
   std::shared_ptr<Event> l_Event( new Event( "MyTestEvent", nullptr ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->handleEvent( l_Event ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
