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

/// @file         src/app/otaclient/Components/StmRequester/stmrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef STMREQUESTER_HPP
#define STMREQUESTER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
//#include "ara/stm_inculdes.h" /*PRQA S 1012 ++*/
#include "message_stm.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class StmRequester : public EventService
{
public:
    enum class ECUId : UInt8
    {
        ECUMaster_SOC = 0,
        ECUMaster_MCU = 1,
        // ECUSalve_SOC = 2,
        // ECUSalve_MCU = 3,
        // ECU_NUM = 4,
        ECU_NUM = 2,
    };

    enum class ModeType : UInt8
    {
        kUpdate = 0,
        kNormal = 1,
        kInvalid = 0xFF,
    };

    using Ptr = std::unique_ptr<StmRequester>;

    /// Explicit parameterized constructor
    StmRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    StmRequester(const StmRequester&) = delete;
    /// Move Semantics
    StmRequester(StmRequester&& that) noexcept = delete;
    /// Copy Semantics
    StmRequester& operator=(const StmRequester& that) = delete;
    /// Move Semantics
    StmRequester& operator=(StmRequester&&) = delete;

    /// Virtual destructor
    ~StmRequester() override = default;

    void start() override;
    void stop() override;

    void init();

private:
    void querySystemUpdateMode();
    void funcSystemModeChangeReq(Message& msg);
    void funcSystemRebootReq(const Message& msg);
    void stmEnterUpdateModeReq(StmSystemMode mode = StmSystemMode::kUpdate);
    void stmExitUpdateModeReq(StmSystemMode mode = StmSystemMode::kNormal);

    // Send mode change request to VehicleDataRequester via IPC
    void sendSystemModeChangeToMcu(ModeType mode);
    // Send reboot request to VehicleDataRequester via IPC
    void sendSystemRebootToMcu();

    // Handle IPC response from VehicleDataRequester for system mode change
    void stmChangeSystemModeToMcuRes(Message& msg);
    // Handle IPC response from VehicleDataRequester for system reboot
    void stmRebootToMcuRes(Message& msg);

    // Handle UCMMRequester's request to switch MCU into update mode (synchronous)
    void ucmmRequestUpdateModeReq(Message& msg);

    bool isUpdateMode();
    bool isNormalMode();
    //void updateModeSyncStatus(const ara::sm::EcuModeType& status);
    void stopQueryThread();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "StmRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;

    // std::shared_ptr<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy> m_sysModeRequestProxy{nullptr};
    // std::shared_ptr<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy> m_ecuStateProxy{nullptr};
    // std::shared_ptr<ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy> m_ecu_resetProxy{nullptr};

    std::mutex m_mutex{};
    Vector<ModeType> m_modeType{};
    std::thread m_queryThread{};

    // Synchronization: wait for IPC mode-change response from VehicleDataRequester
    std::mutex              m_modeRespMutex{};
    std::condition_variable m_modeRespCv{};
    Bool                    m_modeRespReceived{false};   /**< response flag */
    Bool                    m_modeRespSuccess{false};    /**< response result */

    // Pending async reply to UCMMRequester for update-mode switch.
    std::mutex              m_ucmmUpdateReqMutex{};
    Bool                    m_ucmmUpdateReqPending{false};
    swupdate::com::SeqId    m_ucmmUpdateReqSeqId{swupdate::com::kNewSeqId};
    swupdate::com::DstEventId m_ucmmUpdateReqSrcId{swupdate::com::EventId::EventFunctionManager};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //STMREQUESTER_HPP
