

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

/// @file         src/app/Recovery_Linux/Components/RecoveryPowerRequester/powerrequeseter.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef POWERREQUESETER_HPP
#define POWERREQUESETER_HPP

#include <memory>
#include "typesdefine.hpp"
#include "message_stm.hpp"
#include "eventservice.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class PowerRequeseter : public EventService
{
public:
    using Ptr = std::unique_ptr<PowerRequeseter>;

    /// Explicit parameterized constructor
    PowerRequeseter(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    PowerRequeseter(const PowerRequeseter&) = delete;
    /// Move Semantics
    PowerRequeseter(PowerRequeseter&& that) noexcept = delete;
    /// Copy Semantics
    PowerRequeseter& operator=(const PowerRequeseter& that) = delete;
    /// Move Semantics
    PowerRequeseter& operator=(PowerRequeseter&&) = delete;

    /// Virtual destructor
    virtual ~PowerRequeseter() = default;

    void ResetPowerReq(Message& msg);

    virtual void start() override;
    virtual void stop() override;

private:
    std::mutex m_promiseMapMutex{};  /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //POWERREQUESETER_HPP
