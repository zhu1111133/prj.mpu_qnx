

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

/// @file         src/app/otaclient/Components/VehicleDataRequester/vehicledatarequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "vehicledatarequester.hpp"
#include "messageid.hpp"
#include "commonconst.hpp"
#include "typesdefine.hpp"

namespace
{
inline std::string toString(const bosch::bsw::Vector<uint8_t>& data)
{
    std::ostringstream out;
    out << "Data= ";
    // PRQA S 1724++ # RB_DEVIATION_PJ-W3_rcma_1724
    std::ignore = std::for_each(data.begin(), data.end(), [&out](bosch::bsw::Vector<uint8_t>::value_type v) { out << std::hex << static_cast<bosch::bsw::UInt32>(v) << " "; }); /*PRQA S 3133 ++*/
    return out.str();
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::MsgId;

VehicleDataRequester::VehicleDataRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "VehicleDataReq"}
    , RequesterBase{paraRef.log, ota_const::VEHICLEDATA_PROXY_NAME}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create VehicleDataRequester";
    registerEventCallback(MsgId::kFuncGetVehicleStatus, std::bind(&VehicleDataRequester::funcGetVehicleStatusReq, this, std::placeholders::_1));
    registerEventCallback(MsgId::kFuncStopQueryVehicleStatus, std::bind(&VehicleDataRequester::stopQueryReq, this, std::placeholders::_1));
}
void VehicleDataRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";
    init();
    if (waitForProxyReady(30)) {
        Log_Info(m_paraRef.log) << "VehicleData provider is ready";
    }
    else {
        Log_Warn(m_paraRef.log) << "VehicleData provider is not ready";
    }
    m_queryThread = Thread(&VehicleDataRequester::queryMcuVehicleData, this);
}
void VehicleDataRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
    stopQueryThread();
    unregisterService();
}

void VehicleDataRequester::stopQueryThread()
{
    m_stopQuery = true;
    if (m_queryThread.joinable()) {
        Log_Info(m_paraRef.log) << "stop m_queryThread";
        m_queryThread.join();
        Log_Info(m_paraRef.log) << "stop m_queryThread done";
    }
}

void VehicleDataRequester::init()
{
    Log_Info(m_paraRef.log) << "Enter Init().";
    {
        const ara::com::InstanceIdentifier instanceID("102");

        Log_Debug(m_paraRef.log) << "Finding service for instance(" << instanceID.ToString() << ")... ";
        const auto handles_result = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(instanceID);
        if (handles_result.HasValue()) {
            auto handles = handles_result.Value();
            Log_Debug(m_paraRef.log) << "Finding service...: " << handles.size();

            if (!handles.empty()) {
                const Lock lock(m_mutex);
                if (m_araproxy == nullptr) {
                    m_araproxy = std::make_shared<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(handles[0]);

                    std::ignore = m_araproxy->EventIncData.Subscribe(1);
                    std::ignore = m_araproxy->EventIncData.SetReceiveHandler(
                        std::bind(&VehicleDataRequester::eincDataReceived, this));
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
            Log_Warn(m_paraRef.log) << "Not FindService by instanceID (102)";
        }
    }
    Log_Info(m_paraRef.log) << "End Init().";
}

void VehicleDataRequester::eincDataReceived()
{
    /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    const auto result = m_araproxy->EventIncData.GetNewSamples(
        [this](const ara::com::SamplePtr<const IncData> l_samples) {
            if (isPrintCycle()) {
                Log_Debug(m_paraRef.log) << "origin : " << std::to_string((*l_samples).origin)
                                         << ", channel : " << (*l_samples).channel
                                         << ", msg_status : " << std::to_string((*l_samples).msg_status)
                                         << ", msg_id : " << std::to_string((*l_samples).msg_id)
                                         << ", msg size : " << std::to_string((*l_samples).msg_data.size())
                                         << ", msg data : " << toString((*l_samples).msg_data);
            }

            // ToDo check the msg_id, make sure is otaclient send.
            //switch ((*l_samples).msg_id) {
            //case READ_CAN_ID_REQUEST:
            //    break;
            //default:
            //    break;
            //}
            // msg_status:
            //  0 -  no error
            // -1 - E2E counter error, current data is OK
            // -2 - E2E CRC error
            // -3 - EINC link error
            // -4 - EINC send receive error
            // -5 - system error
            int32_t msg_status = (*l_samples).msg_status;
            if (msg_status == 0 || msg_status == -1) {
                const Vector<UInt8> payload((*l_samples).msg_data.begin(), (*l_samples).msg_data.end());
                this->processVehicleData(payload);
            }
            else {
                Log_Warn(m_paraRef.log) << "received invalid inc data, msg_status " << msg_status;
            }
        });

    if (!result.HasValue()) {
        Log_Debug(m_paraRef.log) << "error: No EINC data received!";
    }
}

void VehicleDataRequester::processVehicleData(const Vector<UInt8>& data)
{
    if (data.size() < sizeof(st_EincVehicle_type)) {
        Log_Error(m_paraRef.log) << "invalid data size " << data.size();
        return;
    }

    // little endian
    const ActualGearEnum actualGear = static_cast<ActualGearEnum>(data[0]);
    const ActualGearValidEnum actualGearValid = static_cast<ActualGearValidEnum>((data[2] << 8) | data[1]);
    const UInt16 vehicleSpeedVSOSig = static_cast<UInt16>((data[4] << 8) | data[3]);
    const VehicleSpeedVSOSigValidEnum vehicleSpeedVSOSigValid = static_cast<VehicleSpeedVSOSigValidEnum>((data[6] << 8) | data[5]);

    VectorVehicleData out{};

    if (vehicleSpeedVSOSigValid == VehicleSpeedVSOSigValidEnum::Vaild) {
        if (isPrintCycle()) {
            Log_Info(m_paraRef.log) << "origin speed " << vehicleSpeedVSOSig << ", real speed " << static_cast<Double>(vehicleSpeedVSOSig) * 0.0625;
        }
        out.push_back({"Speed", std::to_string(static_cast<Double>(vehicleSpeedVSOSig) * 0.0625)});
    }
    else {
        if (isPrintCycle()) {
            Log_Warn(m_paraRef.log) << "invalid speed";
        }
    }
    if (actualGearValid == ActualGearValidEnum::Vaild) {
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        static Map<ActualGearEnum, String> sActualGearMap{
            {ActualGearEnum::GearP, "P"},
            {ActualGearEnum::GearR, "R"},
            {ActualGearEnum::GearN, "N"},
            {ActualGearEnum::GearD, "D"},
        };
        if (isPrintCycle()) {
            Log_Info(m_paraRef.log) << "Gear " << static_cast<uint16_t>(actualGear);
        }
        if (sActualGearMap.count(actualGear) != 0) {
            if (isPrintCycle()) {
                Log_Info(m_paraRef.log) << "Gear " << sActualGearMap.at(actualGear);
            }
            out.push_back({"Gear", sActualGearMap.at(actualGear)});
        }
    }
    else {
        if (isPrintCycle()) {
            Log_Warn(m_paraRef.log) << "invalid gear";
        }
    }

    // if the data is requested by otaclient msg
    if (m_promiseMap.count(m_outsideReqID.load()) > 0 && m_reqByOutside.load()) {
        auto pr = safeMapAt(m_outsideReqID.load());
        Promise<VectorVehicleData>* const p = pr.get<Promise<VectorVehicleData>>();
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(m_outsideReqID.load());
        }
        m_reqByOutside.store(false);
    }
    else if (m_promiseMap.count(m_reqID.load()) > 0) {  // requested by inside thread query
        auto pr = safeMapAt(m_reqID.load());
        Promise<VectorVehicleData>* const p = pr.get<Promise<VectorVehicleData>>();
        if (nullptr != p) {
            p->set_value(out);
            safeMapErase(m_reqID.load());
        }
    }
    else {
        // if the id is not in the map, it means this message is not otaclient requests.
        Log_Info(m_paraRef.log) << "there is event from MCU that not requested by otaclient ";
    }
}

void VehicleDataRequester::stopQueryReq(const Message& msg)
{
    std::ignore = msg;
    Log_Info(m_paraRef.log) << "received stop query vehicle data thread msg";
    m_stopQuery = true;
}

void VehicleDataRequester::queryMcuVehicleData()
{
    Log_Info(m_paraRef.log) << "start queryMcuVehicleData thead";
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("queryVeData");
    // call the EventService::stop() will set the flag to true
    while (!m_endflag && !m_stopQuery) {
        if (!checkProxyReady()) {
            Log_Warn(m_paraRef.log) << __func__ << " proxy not ready";
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }
        m_reqID++;
        VectorVehicleData vectorVehicleData{};
        Promise<VectorVehicleData> p;
        Future<VectorVehicleData> f = p.get_future();
        safeMapEmplace(m_reqID.load(), std::move(p));
        reqMcuVehicleData();
        if (result_type::kTimeout == f.wait_for(std::chrono::seconds(5))) {
            Log_Warn(m_paraRef.log) << "reqMcuVehicleData Timeout";
        }
        else {
            const ara::core::Result<VectorVehicleData, ara::core::ErrorCode> result = f.GetResult();
            if (result.HasValue()) {
                const VectorVehicleData& out = result.Value();
                //Log_Info(m_paraRef.log) << "get vehicle data, size " << out.size();
                vectorVehicleData.assign(out.begin(), out.end());
                for (const auto& item : vectorVehicleData) {
                    m_paraRef.dataMgr->updateVehicleStatus(item.key, item.value);
                }
            }
            else {
                Log_Warn(m_paraRef.log) << "vehicle data no value";
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    Log_Info(m_paraRef.log) << "exit queryMcuVehicleData thread";
}

void VehicleDataRequester::reqMcuVehicleData()
{
    if (!checkProxyReady()) {
        Log_Warn(m_paraRef.log) << __func__ << " proxy not ready";
        return;
    }

    Vector<UInt8> data{};
    constexpr UInt16 speedCanID = 0x0000;
    data.push_back(static_cast<UInt8>(speedCanID >> 8));
    data.push_back(static_cast<UInt8>(speedCanID & 0xff));
    //Log_Debug(m_paraRef.log) << "req Master_mcu_speed";
    /* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803 */
    m_araproxy->MethodSendIncDataAsync(static_cast<UInt16>(EINCDomain::DOMAIN_MASTER_MCU), "VehicleData", READ_CAN_ID_REQUEST, std::move(data));
}

void VehicleDataRequester::funcGetVehicleStatusReq(Message& msg)
{
    VectorVehicleData vectorVehicleData{};
    /* PRQA S 3400 EOF #RB_DEVIATION_PJ-W3_qacpp_3400 */
    const FuncGetVehicleStatusReq* const reqMsg = dynamic_cast<FuncGetVehicleStatusReq*>(&msg);
    if (nullptr != reqMsg) {
        m_reqByOutside = true;
        m_outsideReqID.store(reqMsg->getSeqId());
        Promise<VectorVehicleData> p;
        Future<VectorVehicleData> f = p.get_future();
        safeMapEmplace(m_outsideReqID.load(), std::move(p));
        reqMcuVehicleData();
        if (result_type::kTimeout == f.wait_for(std::chrono::seconds(5))) {
            Log_Warn(m_paraRef.log) << "Timeout";
        }
        else {
            const ara::core::Result<VectorVehicleData, ara::core::ErrorCode> result = f.GetResult();
            if (result.HasValue()) {
                const VectorVehicleData& out = result.Value();
                Log_Info(m_paraRef.log) << "get vehicle data, size " << out.size();
                vectorVehicleData.assign(out.begin(), out.end());
            }
            else {
                Log_Warn(m_paraRef.log) << "vehicle data no value";
            }
        }
    }
    getEvent().sendEvent(msg.getSeqId(), EventId::EventFunctionManager, std::make_unique<FuncGetVehicleStatusRes>(vectorVehicleData));
}

void VehicleDataRequester::safeMapEmplace(SeqId seqId, VehicleDataRequester::DoPromiseType&& pr)
{
    Log_Trace(m_paraRef.log) << "safeMapEmplace:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    std::ignore = m_promiseMap.emplace(seqId, std::move(pr));
}

VehicleDataRequester::DoPromiseType&& VehicleDataRequester::safeMapAt(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapAt:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    return std::move(m_promiseMap[seqId]);
}

void VehicleDataRequester::safeMapErase(SeqId seqId)
{
    Log_Trace(m_paraRef.log) << "safeMapErase:" << seqId;
    const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
    std::ignore = m_promiseMap.erase(seqId);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
