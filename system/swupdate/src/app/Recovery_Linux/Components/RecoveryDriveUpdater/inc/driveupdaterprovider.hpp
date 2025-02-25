/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryDriveUpdater/inc/driveupdaterprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef DRIVEUPDATERPROVIDER_HPP
#define DRIVEUPDATERPROVIDER_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#include "driveupdate.hpp"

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

class DriveUpdaterProvider : public EventService, public std::enable_shared_from_this<DriveUpdaterProvider>
{
public:
    using DoPromiseType = Variant<Promise<void>>;  /// using ara::core::Variant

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

    void notifyProgress();
    void stopUpgradeThread();

    inline const Char* logComponentName() const { return "DriveUpdaterProvider"; }

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;
    DriveUpdate m_driveUpdate;
    std::thread m_upgrading{};
    Bool m_endPercent;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //DRIVEUPDATERPROVIDER_HPP
