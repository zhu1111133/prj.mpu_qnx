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

#ifndef DEMTESTAPPOPERATIONCYCLE_H_
#define DEMTESTAPPOPERATIONCYCLE_H_

#include <ara/diag/operation_cycle.h>
#include <map>

namespace ara {

namespace diag {

namespace test {

typedef uint16_t ocAppIdtype;

class DemTestAppOperationCycle
{
private:
   static std::shared_ptr<DemTestAppOperationCycle> m_Instance;

public:
   static std::shared_ptr<DemTestAppOperationCycle> getInstance()
   {
      if( nullptr == m_Instance )
      {
         m_Instance = std::make_shared<DemTestAppOperationCycle>();
      }

      return m_Instance;
   }

   static std::shared_ptr<DemTestAppOperationCycle> getInstanceOfDemTestAppOperationCycle()
   {
      return DemTestAppOperationCycle::getInstance();
   }

   static void deleteInstanceOfDemTestAppOperationCycle()
   {
      m_Instance = nullptr;
   }

   DemTestAppOperationCycle()
   {
   }

   bool checkIdValidity( ocAppIdtype id );
   bool restartOperationCycle( ocAppIdtype id );

   std::map<ocAppIdtype, std::unique_ptr<ara::diag::OperationCycle>> m_MapOperationCycle;
   static uint8_t                                                    s_callbacksStatus;
   static std::mutex                                                 s_mtx;
};

void onOperationCycleChange14();

void onOperationCycleChange18();

} // namespace test

} // namespace diag

} // namespace ara
#endif /* DEMTESTAPPOPERATIONCYCLE_H_ */
