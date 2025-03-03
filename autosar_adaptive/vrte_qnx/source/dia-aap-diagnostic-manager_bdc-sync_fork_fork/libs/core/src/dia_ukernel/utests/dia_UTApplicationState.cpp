/*!
 * \file
 *
 * \brief      UT for ApplicationState Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_core.h>
#include <dia_ApplicationState.h>

namespace dia {

namespace ukernel {

void dummyFunction()
{
}

class UTApplicationState
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<ApplicationState> m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTApplicationState::SetUp()
{
   m_TestObj.reset( new ApplicationState( "UT_ApplicationState" ) );
}

// ------------------------------------------------------------------

void UTApplicationState::TearDown()
{
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, addEntryEvent )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addEntryEvent( "newEntryEvent" ) );
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, addExitEvent )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addExitEvent( "newExitEvent" ) );
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, addEntryAction )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addEntryAction( dummyFunction ) );
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, addExitAction )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addExitAction( dummyFunction ) );
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, setStateReachedAction )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setStateReachedAction( dummyFunction ) );
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, enter_noEntryFunction )
{
   m_TestObj->enter();
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, enter )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addEntryAction( dummyFunction ) );
   m_TestObj->enter();
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, leave_noExitFunction )
{
   m_TestObj->leave();
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, leave )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addExitAction( dummyFunction ) );
   m_TestObj->leave();
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, onStateEntered_noState )
{
   m_TestObj->onStateEntered();
}

// ------------------------------------------------------------------

TEST_F( UTApplicationState, onStateEntered )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->setStateReachedAction( dummyFunction ) );
   m_TestObj->onStateEntered();
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
