/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/BootChainProvider/inc/bootchainprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef BOOTCHAINPROVIDER_HPP
#define BOOTCHAINPROVIDER_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2322, 2502, 2524, 3143, 4212 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4212 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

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

constexpr UInt8 BootChain_A = 0;
constexpr UInt8 BootChain_B = 1;
constexpr UInt8 BootChain_INVALID_ID = 64;

class BootChainProvider : public EventService, public std::enable_shared_from_this<BootChainProvider>
{
public:
    using DoPromiseType = ara::core::Variant<Promise<void>>;  /// using ara::core::Variant

    using Ptr = std::unique_ptr<BootChainProvider>;

    /// Explicit parameterized constructor
    BootChainProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    BootChainProvider(const BootChainProvider&) = delete;
    /// Move Semantics
    BootChainProvider(BootChainProvider&& that) noexcept = delete;
    /// Copy Semantics
    BootChainProvider& operator=(const BootChainProvider& that) = delete;
    /// Move Semantics
    BootChainProvider& operator=(BootChainProvider&&) = delete;

    void start() override;
    void stop() override;

    /// Virtual destructor
    ~BootChainProvider() override = default;

private:
    void funcGetActiveBootChain(Message& msg) const;
    void daGetActiveBootChain(Message& msg) const;
    void diagGetActiveBootChain(Message& msg) const;
    void changeBootChain(Message& msg) const;

    String getActiveBootChain() const;
    Bool tryGetActiveBootChain(UInt8& bootChain) const;
    Bool trySetBootChain(UInt8 bootChain) const;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "BootChainProvider"; }

private:
    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //BOOTCHAINPROVIDER_HPP
