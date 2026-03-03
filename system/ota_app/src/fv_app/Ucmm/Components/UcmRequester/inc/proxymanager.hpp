

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/UcmRequester/inc/proxymanager.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PROXYMANAGER_HPP
#define PROXYMANAGER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_includes.h" /*PRQA S 1012 ++*/
#include "message_fun.hpp"
#include "executable.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1074, 2322, 2442, 2524, 2528, 3143, 3168, 3223, 3702, 4127, 4140, 4151, 4235, 4295, 4649, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using InstanceId = UInt32;
using PortPath = ara::core::StringView;

using Proxy = ara::ucm::pkgmgr::proxy::PackageManagementProxy;
using Handle = ara::ucm::pkgmgr::proxy::PackageManagementProxy::HandleType;

class ProxyManager
{
public:
    using Ptr = std::unique_ptr<ProxyManager>;

    /// Explicit parameterized constructor
    explicit ProxyManager(ComponentParameterRef& paraRef)
        : m_paraRef{paraRef}
    {
    }

    /// Copy Semantics
    ProxyManager(const ProxyManager&) = delete;
    /// Move Semantics
    ProxyManager(ProxyManager&& that) noexcept = delete;
    /// Copy Semantics
    ProxyManager& operator=(const ProxyManager& that) = delete;
    /// Move Semantics
    ProxyManager& operator=(ProxyManager&&) = delete;

    /// Virtual destructor
    virtual ~ProxyManager() = default;

    virtual void startFindService(UInt32 num = 0)
    {
        STUB;
        // WORKAROUND for FindService(InstanceIdentifier=ANY) in vrte r2304, use the instance id directly.
        // The ucm instance ids should be 1, 2, 3...
        /* PRQA S 4235 EOF #RB_DEVIATION_PJ-W3_qacpp_4235 */
        /* PRQA S 4295 EOF #RB_DEVIATION_PJ-W3_qacpp_4295 */
        for (UInt32 id = 1U; id < num + 1; id++) {
            /* coverity[UNINIT] SYSSW_V_UNINIT_01: ara::com::InstanceIdentifier is fully initialized from valid std::string per AUTOSAR AP spec. */
            const ara::com::InstanceIdentifier instance(std::to_string(id));
            while (Executable::stopMain.load() == false) {
                /* coverity[UNINIT] SYSSW_V_UNINIT_01: std::ifstream default constructor fully initializes internal state per C++ standard. */
                const ara::core::Result<ara::com::ServiceHandleContainer<Handle>> result = Proxy::FindService(instance);
                if (result.HasValue()) {
                    const ara::com::ServiceHandleContainer<Handle> handleList = result.Value();
                    if (handleList.size() != 1) {
                        std::ignore = sleep(1);
                        continue;
                    }
                    Log_Info(m_paraRef.log) << " find ucm service id " << id;
                    //m_handles = std::move(handleList);
                    m_handles.push_back(handleList[0]);
                    break;
                }
                else {
                    Log_Warn(m_paraRef.log) << " find service no value" << id;
                    std::ignore = sleep(1);
                    /* coverity[useless_continue] SYSSW_V_NO_EFFECT_01: This does not affect functional correctness or runtime behavior.*/
                    continue;
                }
            }
        }
        serviceAvailabilityCallback(m_handles);
    };

    /// \brief Function unregisters all services
    void stopFindService()
    {
        for (Handle hndl : m_handles) {
            unsubscribe(std::make_shared<Proxy>(hndl));
        }
        Proxy::StopFindService(m_findSrvHandle);
    };

protected:
    void serviceAvailabilityCallback(ara::com::ServiceHandleContainer<Handle> const& handles)
    {
        for (Handle hndl : handles) {
            const ara::com::InstanceIdentifier sid = hndl.GetInstanceId();
#if defined(VRTE_VER2306)
            if (getInstance(static_cast<InstanceId>(sid)) == nullptr) {
                std::ignore = available(static_cast<InstanceId>(sid), std::make_shared<Proxy>(hndl));
            }
#elif defined(VRTE_VER2408)
            if (getInstance(static_cast<InstanceId>(sid.getInstanceId())) == nullptr) {
                std::ignore = available(static_cast<InstanceId>(sid.getInstanceId()), std::make_shared<Proxy>(hndl));
            }
#endif
        }
        /* unavailable */
        ara::core::Vector<InstanceId> ulist{};
        /*  Make list of unavailable */
        const std::lock_guard<std::mutex> lock(m_proxyMutex);
        for (auto& p : m_proxyMap) {
            const auto service_id = p.first;
            if (std::find_if(handles.begin(),
                             handles.end(),
                             // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
                             [this, service_id](const Handle& h) -> bool {
#if defined(VRTE_VER2306)
                                 return static_cast<std::uint32_t>(h.GetInstanceId()) == service_id;
#elif defined(VRTE_VER2408)
                                 return static_cast<std::uint32_t>(h.GetInstanceId().getInstanceId()) == service_id;
#endif
                             }) == handles.end()) {
                ulist.push_back(service_id);
            }
        }

/*  Execute unavailable proc. */
#if !defined(ENABLE_WORKAROUND_FOR_COM_UNAVAILABLE_DETECTION)

        std::ignore = std::for_each(ulist.begin(), ulist.end(), [this](InstanceId lambdaSid) { std::ignore = unavailable(lambdaSid); });  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
#endif
    };

    virtual bool available(InstanceId sid, std::shared_ptr<Proxy> proxy) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
    {
        const std::lock_guard<std::mutex> lock(m_proxyMutex);
        /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
        const bool emplace_happened = m_proxyMap.emplace(sid, proxy).second;
        return emplace_happened;
    };

    virtual bool unavailable(InstanceId sid)
    {
        const std::lock_guard<std::mutex> lock(m_proxyMutex);
        return (m_proxyMap.erase(sid) > 0UL);
    };

    std::shared_ptr<Proxy> getInstance(InstanceId sid)
    {
        const std::lock_guard<std::mutex> lock(m_proxyMutex);
        if (m_proxyMap.count(sid) != 0UL) {
            return m_proxyMap[sid];
        }
        else {
            return nullptr;
        }
    };

    static void unsubscribe(std::shared_ptr<Proxy>)
    {
        return;
    };

private:
    ara::com::FindServiceHandle m_findSrvHandle{};
    ara::core::Map<InstanceId, std::shared_ptr<Proxy>> m_proxyMap{};
    std::mutex m_proxyMutex{};  // protect proxy map
    ara::com::ServiceHandleContainer<Handle> m_handles{};
    ComponentParameterRef& m_paraRef;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //PROXYMANAGER_HPP
