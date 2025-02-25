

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

/// @file         src/app/otaclient/Components/VehicleDataRequester/vehicledatarequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef VEHICLEDATAREQUESTER_HPP
#define VEHICLEDATAREQUESTER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/vehicle_include.h" /*PRQA S 1012 ++*/
#include "message_fun.hpp"
#include "requesterbase.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

// these enum values shall be same with DBC from mcu.

using VehicleSpeedVSOSigValidEnum = enum class VehicleSpeedVSOSigValidEnumType : UInt16 {
    Vaild = 0x0000,
    NotVaild = 0x0001,
};

using ActualGearValidEnum = enum class ActualGearValidEnumType : UInt16 {
    NotVaild = 0x0000,
    Vaild = 0x0001,
};

using ActualGearEnum = enum class ActualGearEnumType : UInt16 {
    NotRequest = 0x0000,
    GearP = 0x0001,
    GearR = 0x0002,
    GearN = 0x0003,
    GearD = 0x0004,
    Invalid = 0x0007,
};

/* PRQA S 1040 EOF #RB_DEVIATION_PJ-W3_qacpp_1040 */
#pragma pack(push)
#pragma pack(1)
typedef struct
{
    UInt8 ActualGear;
    UInt16 ActualGearValid;
    UInt16 VehicleSpeedVSOSig;  //PhValue = VehicleSpeed_u16(Raw Value) * (0.0625)
    UInt16 VehicleSpeedVSOSigValid;
} st_EincVehicle_type;
#pragma pack(pop)

// msg id
constexpr UInt8 READ_CAN_ID_REQUEST = 0;

class VehicleDataRequester : public EventService, public swupdate::app::RequesterBase<com::bosch::wave3::einc::proxy::EincInterfaceProxy>
{
public:
    using Ptr = std::unique_ptr<VehicleDataRequester>;
    using DoPromiseType = Variant<Promise<VectorVehicleData>>;

    /// Explicit parameterized constructor
    VehicleDataRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    VehicleDataRequester(const VehicleDataRequester&) = delete;
    /// Move Semantics
    VehicleDataRequester(VehicleDataRequester&& that) noexcept = delete;
    /// Copy Semantics
    VehicleDataRequester& operator=(const VehicleDataRequester& that) = delete;
    /// Move Semantics
    VehicleDataRequester& operator=(VehicleDataRequester&&) = delete;

    /// Virtual destructor
    ~VehicleDataRequester() override = default;
    void start() override;
    void stop() override;

private:
    void init() override;

    void queryMcuVehicleData();
    void eincDataReceived();
    void reqMcuVehicleData();
    void processVehicleData(const Vector<UInt8>& data);
    Bool isPrintCycle() const { return m_reqID % 900 == 0 || m_reqByOutside.load(); }

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VehicleReq"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    void funcGetVehicleStatusReq(Message& msg);
    void stopQueryReq(const Message& msg);
    void stopQueryThread();

private:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

private:
    using EINCDomain = enum class EINCDomainType : UInt16 {
        DOMAIN_MASTER_SOC = 0x01uL,
        DOMAIN_MASTER_MCU = 0x02uL,
        DOMAIN_SLAVE_SOC = 0x03uL,
        DOMAIN_SLAVE_MCU = 0x04uL,
        DOMAIN_RESERVED
    };
    using Lock = std::lock_guard<std::mutex>;
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    std::atomic<UInt16> m_reqID{0};
    Bool m_stopQuery{false};
    std::atomic<Bool> m_reqByOutside{false};
    std::atomic<UInt16> m_outsideReqID{0};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //VEHICLEDATAREQUESTER_HPP
