/*!
 * \file
 *
 * \brief      OperationCycle QT app: OperationCycle wrapper
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rbdiag_eventmanagement_test_app
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <DemTestAppOperationCycle.h>

constexpr uint8_t operationCycle18Callback = 0x01;
constexpr uint8_t operationCycle14Callback = 0x02;

namespace ara {

namespace diag {

namespace test {

uint8_t    DemTestAppOperationCycle::s_callbacksStatus = 0x00;
std::mutex DemTestAppOperationCycle::s_mtx;

bool DemTestAppOperationCycle::checkIdValidity( ocAppIdtype id )
{
   if( m_MapOperationCycle.find( id ) != m_MapOperationCycle.end() )
   {
      return true;
   }
   else
   {
      return false;
   }
}

bool DemTestAppOperationCycle::restartOperationCycle( ocAppIdtype id )
{
   auto result = m_MapOperationCycle[id]->RestartOperationCycle();

   if( result.HasValue() )
   {
      return true;
   }
   else
   {
      std::cout << "RestartOperationCycle Failed" << std::endl;

      return false;
   }
}

void onOperationCycleChange14()
{
   std::cout << "onOperationCycleChange OperationCycle: 14 " << std::endl;
   // guard access to callback status with a mutex as the reading of callback status can be done in parallel from the python code
   std::lock_guard<std::mutex> lock( DemTestAppOperationCycle::s_mtx );

   DemTestAppOperationCycle::s_callbacksStatus |= operationCycle14Callback;
}

void onOperationCycleChange18()
{
   std::cout << "onOperationCycleChange OperationCycle: 18 " << std::endl;
   // guard access to callback status with a mutex as the reading of callback status can be done in parallel from the python code
   std::lock_guard<std::mutex> lock( DemTestAppOperationCycle::s_mtx );

   DemTestAppOperationCycle::s_callbacksStatus |= operationCycle18Callback;
}

} // namespace test

} // namespace diag

} // namespace ara
