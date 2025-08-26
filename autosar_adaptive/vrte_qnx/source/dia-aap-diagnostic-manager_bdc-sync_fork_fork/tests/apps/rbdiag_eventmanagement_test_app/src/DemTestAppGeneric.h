//! @copyright 2018-2024 Robert Bosch and ETAS GmbH. All rights reserved.

#ifndef DEMTESTAPPGENERIC_H_INCLUDED
#define DEMTESTAPPGENERIC_H_INCLUDED

#include <string>
#include <vector>
#include <DemTestAppMonitor.h>
#include <DemTestAppOperationCycle.h>
#include <DemTestAppDtcInformation.h>
#include <DemTestAppEvent.h>
#include <DemTestAppCondition.h>

namespace ara {

namespace diag {

namespace test {

struct OcInstIdType
{
   ocAppIdtype testAppId;
   std::string instanceId;
};

struct MonitorInstSpecifierType
{
   std::string instanceSpecifier;
};

struct MonitorInstSpecifierTypeCounterBased
{
   std::string           instanceSpecifier;
   Monitor::CounterBased counterBasedDebouncing;
};

struct DtcInstIdType
{
   dtcAppIdtype testAppId;
   std::string  instanceId;
};

struct EventInstIdType
{
   eventAppIdtype testAppId;
   std::string    instanceId;
};

struct CondInstIdType
{
   condAppIdType testAppId;
   std::string   instanceId;
};

class DemTestAppGeneric
{
private:
   std::vector<OcInstIdType>                         m_OcInstIdList;
   std::vector<MonitorInstSpecifierType>             m_MonitorInstSpecifierList;
   std::vector<MonitorInstSpecifierTypeCounterBased> m_MonitorInstIdCounterBasedList;
   std::vector<DtcInstIdType>                        m_DtcInstIdList;
   std::vector<EventInstIdType>                      m_EventInstIdList;
   std::vector<CondInstIdType>                       m_CondInstIdList;

public:
   void parseTestAppConfiguration( std::string, uint32_t& );

   void setupServiceInterfacewrappers();

   void deleteServiceInterfacewrappers();
};

} // namespace test

} // namespace diag

} // namespace ara
#endif // include protection
