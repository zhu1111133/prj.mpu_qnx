#ifndef UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
#define UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED

#include "ara/sm/update_request/updaterequest_skeleton.h"


#include "updatepersistency.hpp"

#include "EventHelper.hpp"
#include "utilitymacros.hpp"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>

namespace stm
{

namespace ecucfg
{
class CIConfigManager;
}

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

class UpdateRequestSkeletonImpl : public ara::sm::update_request::skeleton::UpdateRequestSkeleton
{
public:

    explicit UpdateRequestSkeletonImpl(persistency::CIPersistencyHandler &persistency);

    ~UpdateRequestSkeletonImpl() override; 
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(UpdateRequestSkeletonImpl);

    bool IsUpdateSessionActive() const { return _is_update_session_active; }

    void Start();
    void Stop();
#ifndef VRTE_R2408
    /// @brief used by swupdate module to set clone flag for next boot
    /// @return 
    ara::core::Future<ara::sm::update_request::OutputStartUpdateSession> StartUpdateSession() override;
    ara::core::Future<ara::sm::update_request::OutputStopUpdateSession> StopUpdateSession() override;
#else
    /// @brief used by swupdate module to set clone flag for next boot
    /// @return 
    ara::core::Future<ara::sm::update_request::OutputStartUpdateSession>
    StartUpdateSession() override;

    ara::core::Future<ara::sm::update_request::OutputStopUpdateSession>
    StopUpdateSession() override;
#endif
private:
    void readDB();

    void handleAliveTokenReqMsg(const Message &msg) const;

private:
    msg_loop::EventHelper _event_helper;
    CUpdatePersistency _persistency;

    bool _is_update_session_active;
};

}  // namespace eh
}  // namespace stm


#endif  // UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
