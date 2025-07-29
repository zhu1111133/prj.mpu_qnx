/**
 * \file
 *
 * \brief      Contains unit tests for classes in  dia_IRoutineControlListener.h
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <interfaces/dia_IMockRoutineControlListener.h>
#include <dia_MockRoutine.h>
#include "dia_RoutineCtrlManager.h"

namespace dia {

namespace routines {

/*!
 * \class   UTIRoutineControlListener
 *
 * \brief
 *
 * \see     ::testing::Test
 *
 * \ingroup dia_coreplugin_routines_UT
 *
 */
class UTIRoutineControlListener
   : public ::testing::Test
{
public:
   UTIRoutineControlListener()
      : ::testing::Test()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   IMockRoutineControlListenerImpl* m_pListener { nullptr };
};

/*!
 *
 * set up unit test
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 */
void UTIRoutineControlListener::SetUp()
{
   m_pListener = new IMockRoutineControlListenerImpl();
   ASSERT_NE( nullptr, m_pListener );
}

//-----------------------------------------------------------------------------

/*!
 *
 * tear down unit test
 *
 * \ingroup  dia_coreplugin_routines_UT
 *
 */
void UTIRoutineControlListener::TearDown()
{
   delete m_pListener;
   m_pListener = nullptr;
}

//-----------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTIRoutineControlListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   // TODO: Listener file UTs need to be discussed to increase Coverage
   const std::string&    name { "MockRoutine" };
   uint16_t              udsRoutineID { 0x01U };
   RoutineMonitoringMode monitoring { RoutineMonitoringMode::NOT_SUPPORTED };

   IRoutineControlNotifier* myIRoutineControlNotifier = new IRoutineControlNotifier();

   auto mockRoutineptr = new MockRoutine( name, udsRoutineID, monitoring );

   ASSERT_NE( nullptr, myIRoutineControlNotifier );
   ASSERT_NE( nullptr, mockRoutineptr );
   m_pListener->IRoutineControlListenerImpl::vOnRoutineUpdate( *mockRoutineptr );

   myIRoutineControlNotifier->vOnRoutineUpdate( *mockRoutineptr );

   delete mockRoutineptr;
   mockRoutineptr = nullptr;
}

// This test is for coverage of IRoutineControlListenerImpl::vOnRoutineCanceled()
TEST_F( UTIRoutineControlListener, vOnRoutineCanceled )
{
   const std::string&       name { "MockRoutine" };
   uint16_t                 udsRoutineID { 0x01U };
   RoutineMonitoringMode    monitoring { RoutineMonitoringMode::NOT_SUPPORTED };
   IRoutineControlNotifier* myIRoutineControlNotifier_p { new IRoutineControlNotifier() };
   auto                     mockRoutine_p = new MockRoutine( name, udsRoutineID, monitoring );

   m_pListener->IRoutineControlListenerImpl::vOnRoutineCanceled( *mockRoutine_p );

   myIRoutineControlNotifier_p->vOnRoutineCanceled( *mockRoutine_p );
   delete mockRoutine_p;
   mockRoutine_p = nullptr;
}

} // namespace routines

} // namespace dia
