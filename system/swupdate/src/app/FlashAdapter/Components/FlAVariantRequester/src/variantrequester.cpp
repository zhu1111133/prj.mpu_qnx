

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/VariantRequester/variantrequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "variantrequester.hpp"
#include "event.hpp"
#include "message_fun.hpp"
#include "commonconst.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

VariantRequester::VariantRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "VariantReq"}
    , RequesterBase{paraRef.log, ota_const::VARIANT_PROXY_NAME}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create VariantRequester";
}

void VariantRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();

    if (waitForProxyReady(3)) {
        Log_Info(m_paraRef.log) << "variant provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "variant provider is not ready";
    }
}

void VariantRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    unregisterService();
}

void VariantRequester::init()
{
    readMcuVersion();
}

void VariantRequester::readMcuVersion()
{
    const ara::com::InstanceIdentifier l_instance("17");
    const auto serviceHandlesResult = SysInfoInterfaceProxy::FindService(l_instance);

    if (!serviceHandlesResult.HasValue()) {
        Log_Error(m_paraRef.log) << "readMcuVersion: failed to find Service";
        return;
    }
    auto serviceHandles = serviceHandlesResult.Value();
    if (0 != serviceHandles.size()) {
        if (nullptr == m_araproxy) {
            m_araproxy = std::make_unique<SysInfoInterfaceProxy>(serviceHandles[0U]);
        }
        if (nullptr != m_araproxy) {
            auto future = m_araproxy->GetSysInfo();
            if (result_type::kReady == future.wait_for(std::chrono::seconds(2))) {
                const ara::core::Result<com::bosch::wave3::sysinfo::OutputGetSysInfo, ara::core::ErrorCode> result = future.GetResult();
                if (result.HasValue()) {
                    const auto res = result.Value(); /*PRQA S 0469 ++*/
                    if (res.sysinfo.mcuVersion.empty()) {
                        return;
                    }
                    else {
                        Log_Info(m_paraRef.log) << "socVersion: " << res.sysinfo.socVersion;
                        Log_Info(m_paraRef.log) << "mcuVersion: " << res.sysinfo.mcuVersion;
                        Log_Info(m_paraRef.log) << "mcuBoardId: 0x" << std::hex << res.sysinfo.mcuBoardId;
                        return;
                    }
                }
                else {
                    Log_Error(m_paraRef.log) << "TriggerOut_EcuStateNotifierProxy EcuStateNotifier result has no value";
                }
            }
        }
        else {
            Log_Error(m_paraRef.log) << "VariantRequester proxy handles empty!";
        }
    }
}

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch
