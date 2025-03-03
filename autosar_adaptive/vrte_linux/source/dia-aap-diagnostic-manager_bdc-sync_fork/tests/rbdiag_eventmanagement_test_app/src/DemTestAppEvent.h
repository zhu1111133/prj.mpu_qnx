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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DEMTESTAPPEVENT_H_
#define DEMTESTAPPEVENT_H_

#include <ara/diag/event.h>
#include <map>

namespace ara {

namespace diag {

namespace test {

typedef uint16_t eventAppIdtype;

struct EventStatus
{
   uint8_t status;
   bool    wasEventStatusChangedNotifierCalled;
};

class DemTestAppEvent
{
private:
   static std::shared_ptr<DemTestAppEvent> m_Instance;

public:
   static std::shared_ptr<DemTestAppEvent> getInstance()
   {
      if( nullptr == m_Instance )
      {
         m_Instance = std::make_shared<DemTestAppEvent>();
      }

      return m_Instance;
   }

   static std::shared_ptr<DemTestAppEvent> getInstanceOfDemTestAppEvent()
   {
      return DemTestAppEvent::getInstance();
   }

   static void deleteInstanceOfDemTestAppEvent()
   {
      m_Instance = nullptr;
   }

   DemTestAppEvent()
   {
   }

   bool checkIdValidity( eventAppIdtype id );
   uint8_t getEventStatus( eventAppIdtype id );

   std::map<eventAppIdtype, std::shared_ptr<ara::diag::Event>> m_MapEventInformation;

   EventStatus m_EventStatus;
};

void onEventStatusChange( ara::diag::Event::EventStatusByte EventStatusByteNew );

} // namespace test

} // namespace diag

} // namespace ara

#endif /* DEMTESTAPPEVENT_H_ */
