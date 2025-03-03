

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

/// @file         src/app/otaclient/Components/VariantRequester/variantrequester.cpp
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
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::SeqId;
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

VariantRequester::VariantRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService(std::move(eventPtr), "VariantReq")
    , RequesterBase(paraRef.log, ota_const::VARIANT_PROXY_NAME)
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create VariantRequester";
    registerEventCallback(MsgId::kFuncGetVariantInfo,
                          std::bind(&VariantRequester::funcGetVariantInfoReq, this, std::placeholders::_1));
}
void VariantRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "Variant provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "Variant provider is not ready";
    }
}
void VariantRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    unregisterService();
}

void VariantRequester::funcGetVariantInfoReq(Message& msg)
{
    bool isError{false};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetVariantInfoReq* const msgReq = dynamic_cast<FuncGetVariantInfoReq*>(&msg);
    if (nullptr == msgReq) {
        Log_Error(m_paraRef.log) << "not FuncGetVariantInfoReq message";
        return;
    }
    if (!checkProxyReady()) {
        getEvent().sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()), ErrorCode::ProxyNotReady));
        return;
    }

    auto futureSysInfo = m_araproxy->GetSysInfo();
    if (result_type::kReady == futureSysInfo.wait_for(std::chrono::seconds(1))) {
        const auto res = futureSysInfo.get(); /*PRQA S 0469 ++*/

        //m_logisticSoftwarePartNumber = res.sysinfo.manufacturerLogisticSoftwarePartNumber;
        m_bootSoftwareIdentification = res.sysinfo.bootloaderVersion;
        m_softwareVersionNumber = res.sysinfo.manufacturerEcuSoftwareVersionNumber;
        m_supplierIdentifier = res.sysinfo.systemSupplierIdentifier;
        Log_Debug(m_paraRef.log) << "GetSysBuildInfo: (" << m_bootSoftwareIdentification << ") (" << m_softwareVersionNumber << ") (" << m_supplierIdentifier << ")";
    }
    else {
        isError = true;
        Log_Error(m_paraRef.log) << "Can't GetSysBuildInfo";
    }

    auto futureSoftwarePartNumber = m_araproxy->GetSoftwarePartNumber();
    if (result_type::kReady == futureSoftwarePartNumber.wait_for(std::chrono::seconds(1))) {
        auto res = futureSoftwarePartNumber.get(); /*PRQA S 0469 ++*/
        // trim space for software part number
        std::ignore = m_logisticSoftwarePartNumber.assign(res.softwarePartNumber.begin(), std::find(res.softwarePartNumber.begin(), res.softwarePartNumber.end(), 0x20));
        Log_Debug(m_paraRef.log) << "m_logisticSoftwarePartNumber: (" << m_logisticSoftwarePartNumber << "), size: " << m_logisticSoftwarePartNumber.size();
    }
    else {
        isError = true;
        Log_Error(m_paraRef.log) << "Can't GetSoftwarePartNumber";
    }

    auto futureHardwareNumber = m_araproxy->GetHardwareNumber();
    if (result_type::kReady == futureHardwareNumber.wait_for(std::chrono::seconds(1))) {
        auto res = futureHardwareNumber.get(); /*PRQA S 0469 ++*/
        // trim space for hardware number
        std::ignore = m_hardwareNumber.assign(res.hardwareNumber.begin(), std::find(res.hardwareNumber.begin(), res.hardwareNumber.end(), 0x20));
        Log_Debug(m_paraRef.log) << "m_hardwareNumber: (" << m_hardwareNumber << "), size: " << m_hardwareNumber.size();
    }
    else {
        isError = true;
        Log_Error(m_paraRef.log) << "Can't GetHardwareNumber";
    }

    auto futureSparePartNumber = m_araproxy->GetSparePartNumber();
    if (result_type::kReady == futureSparePartNumber.wait_for(std::chrono::seconds(1))) {
        auto res = futureSparePartNumber.get();
        // trim space for spare part number
        std::ignore = m_sparePartNumber.assign(res.sparePartNumber.begin(), std::find(res.sparePartNumber.begin(), res.sparePartNumber.end(), 0x20));
        Log_Debug(m_paraRef.log) << "GetSparePartNumber: (" << m_sparePartNumber << "), size: " << m_sparePartNumber.size();
    }
    else {
        isError = true;
        Log_Error(m_paraRef.log) << "Can't GetSparePartNumber";
    }

    auto futureSerialNumber = m_araproxy->GetEcuSerialNumber();
    if (result_type::kReady == futureSerialNumber.wait_for(std::chrono::seconds(1))) {
        const auto res = futureSerialNumber.get();
        m_serialNumber = res.ecuSerialNumber;
        Log_Debug(m_paraRef.log) << "GetEcuSerialNumber: (" << m_serialNumber << ")";
    }
    else {
        isError = true;
        Log_Error(m_paraRef.log) << "m_araproxy is null";
    }

    auto futureVin = m_araproxy->GetVinDataIdentifier();
    if (result_type::kReady == futureVin.wait_for(std::chrono::seconds(1))) {
        const auto res = futureVin.get();
        m_vinDataIdentifier = res.vinDataIdentifier;
        Log_Debug(m_paraRef.log) << "GetVinDataIdentifier: (" << m_vinDataIdentifier << ")";
    }
    else {
        isError = true;
        Log_Error(m_paraRef.log) << "m_araproxy is null";
    }

    if (!isError) {
        getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetVariantInfoRes>(msgReq->getDidKey(), m_softwareVersionNumber, m_hardwareNumber, m_bootSoftwareIdentification, m_serialNumber, m_sparePartNumber, m_supplierIdentifier, m_logisticSoftwarePartNumber, m_vinDataIdentifier));
    }
    else {
        getEvent().sendEvent(msg.getSeqId(),
                             msg.getSrcId(),
                             std::make_unique<Message>(MessageInfo(MsgType::kPrcRes, msg.getMsgId()),
                                                       ErrorCode::RequestToVariantFailed));
    }
}

void VariantRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        const ara::com::InstanceIdentifier instanceID("17");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        const auto handles_result = com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const std::lock_guard<std::mutex> lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<com::bosch::wave3::sysinfo::proxy::SysInfoInterfaceProxy>(handles[0]);
                }
                else {
                    Log_Debug(m_paraRef.log) << "proxy already set ";
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "proxy handles empty";
            }
        }
        else {
            Log_Warn(m_paraRef.log) << "Not FindService by instanceID (17)";
        }
    }
    Log_Info(m_paraRef.log) << "End Init().";
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
