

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

/// @file         src/app/Ucm/Components/DriveUpdater/driveupdaterprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DRIVEUPDATERPROVIDER_HPP
#define DRIVEUPDATERPROVIDER_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#include "driveupdate.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2502, 2524, 4212, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class DriveUpdaterProvider : public EventService, public std::enable_shared_from_this<DriveUpdaterProvider>
{
public:
    using DoPromiseType = ara::core::Variant<Promise<void>>;  /// using ara::core::Variant

    using Ptr = std::unique_ptr<DriveUpdaterProvider>;

    /// Explicit parameterized constructor
    DriveUpdaterProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    DriveUpdaterProvider(const DriveUpdaterProvider&) = delete;
    /// Move Semantics
    DriveUpdaterProvider(DriveUpdaterProvider&& that) noexcept = delete;
    /// Copy Semantics
    DriveUpdaterProvider& operator=(const DriveUpdaterProvider& that) = delete;
    /// Move Semantics
    DriveUpdaterProvider& operator=(DriveUpdaterProvider&&) = delete;

    void start() override;
    void stop() override;

    /// Virtual destructor
    ~DriveUpdaterProvider() override = default;

private:
    void fmProcessSwPackage(Message& msg);
    void fmStartActivating(Message& msg);
    void fmStartFinishing(Message& msg);
    void fmRevert(Message& msg);
    void fmRollback(Message& msg);
    // void vmStateInit(Message& msg);
    // void vmStateDeinit(Message& msg);

    /// @brief used to check if clone action in manifest or not
    bool isCloneRequired() noexcept;

    bool isRollbackEnable() noexcept;

    void notifyProgress();
    void stopUpgradeThread();

    void createInactiveBootChainUnavailableFile() const;
    void removeInactiveBootChainUnavailableFileIfExists() const;

    inline const Char* logComponentName() const { return "DriveUpdaterProvider"; }

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    DriveUpdate m_driveUpdate;
    std::thread m_upgrading{};
    Bool m_endPercent;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //DRIVEUPDATERPROVIDER_HPP
