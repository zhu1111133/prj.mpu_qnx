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

/// @file         src/app/otaclient/Components/SecRequester/SecRequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SECREQUESTER_HPP
#define SECREQUESTER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
//#include "ara/stm_inculdes.h" /*PRQA S 1012 ++*/
#include "message_stm.hpp"
#include "security_otacontainer_signatureverify.hpp"
#include "security_otacontainer_decrypt.hpp"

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

class SecRequester : public EventService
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

    using Ptr = std::unique_ptr<SecRequester>;

    /// Explicit parameterized constructor
    SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    SecRequester(const SecRequester&) = delete;
    /// Move Semantics
    SecRequester(SecRequester&& that) noexcept = delete;
    /// Copy Semantics
    SecRequester& operator=(const SecRequester& that) = delete;
    /// Move Semantics
    SecRequester& operator=(SecRequester&&) = delete;

    /// Virtual destructor
    ~SecRequester() override = default;

    void start() override;
    void stop() override;

    void init();
    ComponentParameterRef& m_paraRef;


private:
    void SignatureVerification();
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "SecRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:

    // std::shared_ptr<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy> m_sysModeRequestProxy{nullptr};
    // std::shared_ptr<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy> m_ecuStateProxy{nullptr};
    // std::shared_ptr<ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy> m_ecu_resetProxy{nullptr};

    std::mutex m_mutex{};
    Vector<ModeType> m_modeType{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //STMREQUESTER_HPP
