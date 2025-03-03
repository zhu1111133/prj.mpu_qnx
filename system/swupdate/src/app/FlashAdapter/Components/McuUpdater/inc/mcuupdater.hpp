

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

/// @file         src/app/FlashAdapter/Components/McuUpdater/inc/mcuupdater.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MCU_UPDATER_MCUUPDATER_HPP__
#define MCU_UPDATER_MCUUPDATER_HPP__

#include "componentParameterRef.hpp"
#include "event.hpp"
#include "eventservice.hpp"
#include "mcuupdaterparameters.hpp"
#include "mcuupdateresult.hpp"
#include "message_fun.hpp"
#include "typesdefine.hpp"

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

class McuUpdater : public EventService
{
public:
    using Ptr = std::unique_ptr<McuUpdater>;

    /// Explicit parameterized constructor
    McuUpdater(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    McuUpdater(const McuUpdater&) = delete;
    /// Move Semantics
    McuUpdater(McuUpdater&& that) noexcept = delete;
    /// Copy Semantics
    McuUpdater& operator=(const McuUpdater& that) = delete;
    /// Move Semantics
    McuUpdater& operator=(McuUpdater&&) = delete;

    void fmProcessSwPackage(Message& msg);
    void fmStartActivating(const Message& msg);
    void fmStartReverting(Message& msg);

    McuUpdateResult doMcusUpdate(ArtifactType artifactType,
                                 Vector<String> vPkgPath);
    void doAllMcusUpdate(Message& msg, McuUpdateType mcuUpdateType);

    /// Virtual destructor
    ~McuUpdater() override = default;
    void start() override;
    void stop() override;

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "MCUUpdater"; }

private:
    void getCurrentDate(UInt8& year, UInt8& month, UInt8& day) const;

private:
    ComponentParameterRef& m_paraRef;
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // MCU_UPDATER_MCUUPDATER_HPP__
