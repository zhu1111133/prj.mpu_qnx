//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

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

   bool checkIdValidity( eventAppIdtype f_id );
   uint8_t getEventStatus( eventAppIdtype f_id );
   int8_t getFaultDetectionCounter( eventAppIdtype f_id );
   uint8_t getDebouncingStatus( eventAppIdtype f_id );

   std::map<eventAppIdtype, std::shared_ptr<ara::diag::Event>> m_MapEventInformation;

   EventStatus m_EventStatus;
};

void onEventStatusChange( ara::diag::Event::EventStatusByte f_eventStatusByteNew );

} // namespace test

} // namespace diag

} // namespace ara

#endif /* DEMTESTAPPEVENT_H_ */
