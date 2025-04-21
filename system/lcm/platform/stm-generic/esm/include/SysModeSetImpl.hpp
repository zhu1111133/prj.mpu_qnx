#ifndef SYSMODE_SET_IMPL_HPP
#define SYSMODE_SET_IMPL_HPP

#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_skeleton.h"
#include "FutureEventHelper.hpp"
#include "SysModeMgr.hpp"

#include <atomic>
namespace stm
{

namespace ecu
{
class SysModeSetImpl
{
public:
    explicit SysModeSetImpl(std::shared_ptr<SysModeMgr> f_sysModeMgrPtr);
    ~SysModeSetImpl() noexcept;

    SysModeSetImpl(const SysModeSetImpl&) = delete;
    SysModeSetImpl(SysModeSetImpl&& that) = delete;
    SysModeSetImpl& operator=(const SysModeSetImpl& that) = delete;
    SysModeSetImpl& operator=(SysModeSetImpl&&) = delete;

    void Init();
    void DeInit(); 
    void Start() const;
    void Stop() const;
private:

    void handleSetSysMode(ara::sm::SysModeType f_sys_mode, msg_loop::SeqId f_seq_id);

    ara::core::Future<ara::sm::SysModeInfo> getSocMode();
    ara::core::Future<ara::sm::SysModeType> setSysMode(ara::sm::SysModeType f_sys_mode);
    void sysModeDefaultVal();
private:
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<ara::sm::SysModeType>>;
    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;

    ara::sm::sysmode_request::skeleton::TriggerInOut_SysModeRequestSkeleton _sysmode_set_skeleton;

    std::shared_ptr<SysModeMgr> _sysModeMgr{nullptr};
};

}  // namespace ecu
}  // namespace stm

#endif  // SYSMODE_SET_IMPL_HPP
