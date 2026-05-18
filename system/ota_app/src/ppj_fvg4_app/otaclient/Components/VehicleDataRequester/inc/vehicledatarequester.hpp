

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
#include "hb_ipcf_hal.h"
// PRQA S 2427 EOF # 2427 direct use of fundamental type required by HAL interface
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

enum class IPCRequesID : UInt8
{
    NotRequest = 0x00,
    VehicleSpeed = 0x01,
    GearPosition = 0x02, 
    McuSoftwareVersion = 0x03,
    Programming = 0x04,        // OTA requests MCU to change system mode to update
    Reboot = 0x05,             // OTA requests MCU to reboot
    ExitProgramming = 0x06,    // OTA requests MCU to change system mode to normal
};

using ActualGearEnum = enum class ActualGearEnumType : UInt8 {
    UNDEFINED = 0x00, ///< Undefined position
    GearP = 0x01,     ///< Park
    GearN = 0x02,     ///< Neutral
    GearR = 0x03,     ///< Reverse
    GearD = 0x04,     ///< Drive
    GearE = 0x06,     ///< Eco
    GearS = 0x07      ///< Sport
};

/// Constant expressions to handle Error value
/// Constant expression to hold the factor required to compute the Vehicle Speed from physical value to raw value
constexpr Double g_vehicleSpeed_factor_f32 = 0.01;
/// Constant expressions to handle Error value
constexpr UInt32 g_signal_ErrorValue_u32 = 0xFFFFFFFEU;
constexpr UInt8 g_signal_ErrorValue_u8 = 0xFE;

/* PRQA S 1040 EOF #RB_DEVIATION_PJ-W3_qacpp_1040 */
#pragma pack(push)
#pragma pack(1)
#pragma pack(pop)

class VehicleDataRequester : public EventService, public std::enable_shared_from_this<VehicleDataRequester>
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
    void init();

    void queryMcuVehicleData();
    UInt32 reqVehicleSpeed();
    UInt8 reqGearPosition();
    void reqMcuSoftwareVersion();

    // Initialize IPC channel
    Bool initialize_ipc();
    // De-initializes the global IPC channels(Rx and Tx) before the application exits.
    void cleanup_ipc();
    Int32 ipc_request_response(const Vector<UInt8>& request_msg, Vector<UInt8>& response_msg);
    void write_int32(UInt8 * s, int num);
    Int32 ipcfhal_send(ipcfhal_chan_t* channel, const UInt8* data, int len);

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "VehicleReq"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    void funcGetVehicleStatusReq(Message& msg);
    void stopQueryReq(const Message& msg);
    void startQueryReq(const Message& msg);
    void startQueryThread();
    void stopQueryThread();

    // STMRequester -> VehicleDataRequester: change system mode via IPC
    void stmChangeSystemModeToMcuReq(Message& msg);
    void stmRebootToMcuReq(Message& msg);

    // IPC helpers for new request types
    Bool ipcChangeSystemMode(UInt8 mode);  // mode: 0=update, 1=normal
    Bool ipcSystemReboot();

private:
    using Lock = std::lock_guard<std::mutex>;
    ComponentParameterRef& m_paraRef;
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
