#ifndef SYSMODE_GET_IMPL_HPP
#define SYSMODE_GET_IMPL_HPP

#include <set>
#include "FutureEventHelper.hpp"

#include "ecu_state/EcuState_Enum.hpp"
#include "SysModeMgr.hpp"
#include "ara/sm/triggerout_ecustatenotifier_skeleton.h"

namespace stm
{
namespace ecu
{
class SysModeMgr;
class SysModeGetImpl : public std::enable_shared_from_this<SysModeGetImpl>
{
public:
    explicit SysModeGetImpl(std::shared_ptr<SysModeMgr> f_sysModeMgrPtr);
    ~SysModeGetImpl() noexcept
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    void initialize() {
        _sysModeMgr->registerSysModeGetImpl(shared_from_this());
    }

    SysModeGetImpl(const SysModeGetImpl&) = delete;
    SysModeGetImpl(const SysModeGetImpl&&) = delete;
    SysModeGetImpl& operator=(const SysModeGetImpl&) = delete;
    SysModeGetImpl& operator=(SysModeGetImpl&&) = delete;

    void Init();
    void DeInit();
    void Start() const;
    void Stop() const;

    void sysModeUpdated(ara::sm::EcuModeType&  f_modes);
private:
    ara::core::Future<ara::sm::EcuModeType> getSysMode();

    /// @brief handle query request from other apps
    void handleGetSysMode(msg_loop::SeqId f_seq_id);

    void rspGetSysMode(msg_loop::SeqId f_seq_id, ara::sm::EcuModeType&  f_modes);

private:
    ara::sm::skeleton::TriggerOut_EcuStateNotifierSkeleton _skeleton;

    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<ara::sm::EcuModeType>>;
    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;

    std::set<msg_loop::SeqId> _ecu_state_requesters{};
    std::atomic<bool> _get_ongoing_flag;
    std::shared_ptr<ecu::SysModeMgr> _sysModeMgr{nullptr};

};

}  // namespace ecu
}  // namespace stm

#endif  // SYSMODE_GET_IMPL_HPP
