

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

/// @file         src/app/FlashAdapter/Components/EthernetUpdater/ethernetupdater.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ETHERNETUPDATER_HPP
#define ETHERNETUPDATER_HPP

#include <memory>
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "message_eth.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

using EthUpdateType = enum class EthUpdateTypeDef : UInt8 {
    ETH_UPDATE_NORMAL = 0x00UL,
    ETH_UPDATE_REVERT = 0x01UL,
    ETH_UPDATE_UNKOWN = 0x02UL,
};

class EthernetUpdater : public EventService
{
public:
    using Ptr = std::unique_ptr<EthernetUpdater>;

    /// Explicit parameterized constructor
    EthernetUpdater(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    EthernetUpdater(const EthernetUpdater&) = delete;
    /// Move Semantics
    EthernetUpdater(EthernetUpdater&& that) noexcept = delete;
    /// Copy Semantics
    EthernetUpdater& operator=(const EthernetUpdater& that) = delete;
    /// Move Semantics
    EthernetUpdater& operator=(EthernetUpdater&&) = delete;

    /// Virtual destructor
    ~EthernetUpdater() override = default;

    void fmEthEfuseStsReq(const Message& msg);
    void getEthEfuseSts(Bool& efuseResult, EfuseStatus& efuseSts) const;
    void setEthEfuseSts(Bool efuseResult, EfuseStatus efuseSts);
    void fmEthEfuseStsRes(Message& msg);

    void fmProcessSwPackage(Message& msg);
    void fmStartActivating(const Message& msg);
    void fmStartReverting(Message& msg);
    void setEthUpdateType(EthUpdateType type);
    EthUpdateType getEthUpdateType() const;

    void funcSwitchFwUpdateRes(Message& msg);
    void funcResultReadRes(Message& msg);

    void start() override;
    void stop() override;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "EthUpdater"; }

private:
    ComponentParameterRef& m_paraRef;
    std::atomic<EthFWResultReadRes::UpdateCode> m_updateCode{EthFWResultReadRes::UpdateCode::NORMAL};
    std::atomic<UInt8> m_progress{0};
    EthUpdateType m_ethUpdateType{EthUpdateType::ETH_UPDATE_NORMAL};
    EfuseStatus m_efuseSts{EfuseStatus::NONE_EFUSE};
    Bool m_efuseStsResult{false};
    Map<EfuseStatus, String> m_mapEfuseSts2Value{
        {EfuseStatus::NONE_EFUSE, "N"},
        {EfuseStatus::EFUSE, "Y"},
    };
    std::chrono::steady_clock::time_point m_startTime;
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  //ETHERNETUPDATER_HPP
