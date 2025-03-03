//! @copyright 2018-2023 Robert Bosch GmbH. All rights reserved.

#ifndef DEMTESTAPPGENERIC_H_
#define DEMTESTAPPGENERIC_H_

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

struct MonitorInstIdType
{
   monitorAppIdtype testAppId;
   std::string      instanceId;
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
   std::vector<OcInstIdType>      m_OcInstIdList;
   std::vector<MonitorInstIdType> m_MonitorInstIdList;
   std::vector<DtcInstIdType>     m_DtcInstIdList;
   std::vector<EventInstIdType>   m_EventInstIdList;
   std::vector<CondInstIdType>    m_CondInstIdList;

public:
   void parseTestAppConfiguration( std::string, uint32_t& );

   void setupServiceInterfacewrappers();

   void deleteServiceInterfacewrappers();
};

} // namespace test

} // namespace diag

} // namespace ara
#endif /* DEMTESTAPPGENERIC_H_ */
