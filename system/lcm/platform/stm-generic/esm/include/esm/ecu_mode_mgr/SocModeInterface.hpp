#ifndef ESM_INCLUDE_ESM_SOC_MODE_INTERFACE_HPP
#define ESM_INCLUDE_ESM_SOC_MODE_INTERFACE_HPP

#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_skeleton.h"
#include "FutureEventHelper.hpp"
#include "McuProxy.hpp"

namespace stm
{

namespace ecu
{
class EcuModeMgrInternal;
class SocModeInterface
{
public:
    explicit SocModeInterface();
    ~SocModeInterface() noexcept;

    SocModeInterface(const SocModeInterface&) = delete;
    SocModeInterface(SocModeInterface&& that) = delete;
    SocModeInterface& operator=(const SocModeInterface& that) = delete;
    SocModeInterface& operator=(SocModeInterface&&) = delete;

    void Init();
    void DeInit(); 

    msg_loop::EventHelper& _getEventHelper()
    {
        return _event_helper;   /*PRQA S 4024 */
    }
    void SetSysModeReceiver(mcu::McuProxy *mcu_proxy)
    {
        _mcu_proxy = mcu_proxy;
    }
private:

    void handleSetSocMode(ara::sm::SysModeType vrte_soc_mode, msg_loop::SeqId seq_id);

    ara::core::Future<ara::sm::SysModeInfo> getSocMode();
    ara::core::Future<ara::sm::SysModeType> setSocMode(ara::sm::SysModeType sys_mode);
    void setDefault();
private:
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<ara::sm::SysModeType>>;

    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;

    mcu::McuProxy *_mcu_proxy{nullptr};
    ara::sm::sysmode_request::skeleton::TriggerInOut_SysModeRequestSkeleton _soc_mode_request_skeleton;
};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_SOC_MODE_INTERFACE_HPP
