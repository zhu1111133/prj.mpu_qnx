#include "radar_activity.h"

#include "ara/core/future.h"

#include <cstdlib>
#include <cstring>
#include <stdint.h>

namespace radar
{
RadarActivity::RadarActivity(ara::core::String logPrefix)
    : m_logPrefix(logPrefix),
      m_pLogger(&(ara::log::CreateLogger("ACTIVITY", "radar's RadarActivity class", ara::log::LogLevel::kVerbose)))
{
    ara::com::InstanceIdentifier IServiceControllerPrimaryInstance("1");
    ara::com::InstanceIdentifier IServiceControllerSecondaryInstance("401");
    ara::com::InstanceIdentifier ITestMultiServiceInstancePrimaryInstance("2");
    ara::com::InstanceIdentifier ITestMultiServiceInstanceSecondaryInstance("402");

    m_ServiceControllerPrimarySkeleton.reset(
        new IServiceControllerSkeletonImpl(IServiceControllerPrimaryInstance, ITestMultiServiceInstancePrimaryInstance));
    m_ServiceControllerSecondarySkeleton.reset(
        new IServiceControllerSkeletonImpl(IServiceControllerSecondaryInstance,
                                           ITestMultiServiceInstanceSecondaryInstance));

    m_pLogger->LogDebug() << m_logPrefix.c_str() << std::string("object address") << this;
}

RadarActivity::~RadarActivity()
{
    m_ServiceControllerPrimarySkeleton.reset(nullptr);
    m_ServiceControllerSecondarySkeleton.reset(nullptr);
}

void RadarActivity::init()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("enter init()");

    // Offering Service.
    m_ServiceControllerPrimarySkeleton->OfferService();
    m_ServiceControllerSecondarySkeleton->OfferService();
}

void RadarActivity::deinit()
{
    m_pLogger->LogInfo() << ara::core::StringView(m_logPrefix.c_str()) << ara::core::StringView("enter deinit()");

    // StopOfferService
    m_ServiceControllerPrimarySkeleton->StopOfferService();
    m_ServiceControllerSecondarySkeleton->StopOfferService();
}

void RadarActivity::act()
{
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("radar act") << m_act_count;

    auto eventValue = m_eventValue.load(std::memory_order_acquire);
    m_pLogger->LogInfo() << m_logPrefix.c_str() << std::string("eventValue") << eventValue;
    m_act_count++;
    (m_pLogger->LogInfo()).Flush();
    (m_pLogger->LogDebug()).Flush();
    (m_pLogger->LogVerbose()).Flush();
}
} // namespace radar
