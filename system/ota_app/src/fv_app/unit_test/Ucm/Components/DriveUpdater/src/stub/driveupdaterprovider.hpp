#ifndef DRIVEUPDATERPROVIDER_HPP
#define DRIVEUPDATERPROVIDER_HPP

#include <mutex>

#include "driveupdate.hpp"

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
    using DoPromiseType = ara::core::Variant<Promise<void>>;
    using Ptr = std::unique_ptr<DriveUpdaterProvider>;

    DriveUpdaterProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    DriveUpdaterProvider(const DriveUpdaterProvider&) = delete;
    DriveUpdaterProvider(DriveUpdaterProvider&& that) noexcept = delete;
    DriveUpdaterProvider& operator=(const DriveUpdaterProvider& that) = delete;
    DriveUpdaterProvider& operator=(DriveUpdaterProvider&&) = delete;
    ~DriveUpdaterProvider() override = default;

    void start() override;
    void stop() override;
    void fmProcessSwPackage(Message& msg);
    void fmStartActivating(Message& msg);
    void fmStartFinishing(Message& msg);
    void fmRevert(Message& msg);
    void fmRollback(Message& msg);
    bool isCloneRequired() const;
    bool isRollbackEnable() const;
    void notifyProgress();
    void stopUpgradeThread();
    void createInactiveBootChainUnavailableFile() const;
    void removeInactiveBootChainUnavailableFileIfExists() const;
    inline const Char* logComponentName() const { return "DriveUpdaterProvider"; }

    Map<SeqId, DoPromiseType> m_promiseMap{};
    std::mutex m_promiseMapMutex{};
    ComponentParameterRef& m_paraRef;
    DriveUpdate m_driveUpdate;
    std::thread m_upgrading{};
    Bool m_endPercent;
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
