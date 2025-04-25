#ifndef LCM_TESTER_LIBRARIES_INCLUDE_LCM_CORE_HPP
#define LCM_TESTER_LIBRARIES_INCLUDE_LCM_CORE_HPP

#include <csignal>
#include <cstdlib>
#include <cstdint>
#include <functional>

#include "ara/sm/triggerout_ecustatenotifier_proxy.h"
#include "ara/sm/sysmode_request/triggerinout_sysmoderequest_proxy.h"
#include "ara/sm/sysmode_fg/triggerinout_statesysmodefg_proxy.h"
#include "ara/sm/hlapp_fg/triggerinout_statehlappfg_proxy.h"
#include "ara/sm/triggerin_custom_reset_request_proxy.h"
#include "ara/sm/triggerin_diag_active_request_proxy.h"
#include "ara/sm/update_request/updaterequest_proxy.h"
#include "ara/sm/triggerinout_vmstate_proxy.h"
#include "ara/sm/impl_type_functiongroupstateresulttype.h"
#include "ara/sm/triggerout_power_state_proxy.h"
#include "ara/sm/triggerin_diag_reset_request_proxy.h"

#include "ara/diag/cancellation_handler.h"
#include "ara/diag/ecu_reset_request.h"
#include "ara/diag/meta_info.h"

//#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_proxy.h"



#include "utilitymacros.hpp"
#include "LcmCore.hpp"
#include "CommandSet.hpp"

#include "ecu_state/EcuState_Enum.hpp"
#include "logging.hpp"

namespace stm
{
namespace tester
{

class LcmCore
{
public:
    //using ServiceHandlerProxy = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy;

    //using UdsServiceRequestType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;
    LcmCore();
    ~LcmCore();
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(LcmCore);

    void InitReceivers();

    ara::core::Future<ara::sm::SysModeType> SetSocMode(ara::sm::SysModeType sys_mode);
    ara::core::Future<ara::sm::OutputgetVMState> GetVMState();
    ara::core::Future<ara::sm::EcuModeType> GetECUState();

    ara::core::Future<ara::sm::update_request::OutputStartUpdateSession> RequestUpdateSessionForNextBoot();
    ara::core::Future<ara::sm::CustomResetRequestDataType> CustomResetRequest();

    void DiagActiveRequest();
    ara::core::Future<ara::sm::OutputDiagResetRequest> DiagResetRequest(ara::sm::diagResetType f_reset_type);
    void DiagEcuResetRequest(bool hard);
private:
    bool initSocModeSetProxy();
    bool initHlAppStateUpdateReceiver();
    bool initVMStateGetProxy();
    bool initEcuStateGetProxy();
    bool initUpdateSessionProxy();
    bool initCustomResetProxy();
    bool initDiagActiveProxy();
    bool initDiagResetRequestProxy();
    bool initDiagEcuResetRequestProxy();

    bool initPowerStateReceiver();

    void handleFgStateUpdateResult(
        const std::string &fg_name,
        const string &fg_state,
        ara::sm::FunctionGroupStateErrorSet error_type);

    template<typename TProxy>
    void receiveFgStateUpdateResult(std::shared_ptr<TProxy> proxy, const std::string &fg_name)
    {
        auto result = proxy->Notifier.GetNewSamples(
        [this, fg_name] (const ara::com::SamplePtr<const ara::sm::FunctionGroupStateResultType> resource)
        {
            handleFgStateUpdateResult(fg_name, resource->FGStateinResult, resource->FGError);
        });
    }

    void receivePowerState();
    template<typename TProxy>
    bool findService(ara::com::InstanceIdentifier instance_id, std::shared_ptr<TProxy> &proxy)
    {
        auto result_find_service = TProxy::FindService(instance_id);
        if (not result_find_service.HasValue()) {
            std::cerr << "FindService failed" << std::endl;
            return false;
        }

        auto handles = result_find_service.Value();
        if (0 == handles.size()) {
            std::cerr << "handle number 0: failed" << std::endl;
            return false;
        }

        proxy = std::make_shared<TProxy>(handles[0]);

        return true;
    }

    template<typename TProxy>
    bool findSpecifiedService(std::shared_ptr<TProxy> &proxy, uint32_t magic_num)
    {
        auto result_find_service = TProxy::FindService();
        if (not result_find_service.HasValue()) {
            std::cerr << "findSpecifiedService failed" << std::endl;
            return false;
        }

        auto handles = result_find_service.Value();
        if (0 == handles.size()) {
            std::cerr << "findSpecifiedService handle number 0: failed" << std::endl;
            return false;
        }

        for (auto& handle : handles) {
            // std::cerr << "id: " << static_cast<uint32_t>(handle)
            // << ", deploy type: " << static_cast<uint32_t>(handle.getDeploymentType())
            // << ", str id: " << handle.ToString() << std::endl;
            if (static_cast<uint32_t>(handle) == magic_num) {
                proxy = std::make_shared<TProxy>(handle);
                return true;
            }
        }

        return false;
    }

    template<typename TProxy>
    bool findAndSubscribeService(
        ara::com::InstanceIdentifier instance_id,
        std::shared_ptr<TProxy> &proxy,
        ara::com::EventReceiveHandler handler)
    {
        bool result = findService(instance_id, proxy);
        if (not result) {
            std::cerr << "FindService failed" << std::endl;
            return false;
        }

        proxy->Notifier.Subscribe(1U);

        proxy->Notifier.SetReceiveHandler(handler);

        return true;
    }

private:
    std::shared_ptr<ara::sm::hlapp_fg::proxy::TriggerInOut_StateHlAppFGProxy> _hlapp_state_update_receiver;

    std::shared_ptr<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy> _soc_mode_set_proxy;
    std::shared_ptr<ara::sm::proxy::TriggerInOut_VmStateProxy> _vm_state_get_proxy;

    std::shared_ptr<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy> _ecu_state_get_proxy;
    std::shared_ptr<ara::sm::update_request::proxy::UpdateRequestProxy> _update_session_proxy;
    std::shared_ptr<ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy> _custom_reset_proxy;
    std::shared_ptr<ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy> _diag_reset_proxy;
    std::shared_ptr<ara::sm::proxy::TriggerIn_Diag_Active_RequestProxy> _diag_active_proxy;
    std::shared_ptr<ara::sm::proxy::TriggerOut_Power_StateProxy> _power_state_receiver;
    //std::shared_ptr<ServiceHandlerProxy> _diag_ecu_reset_request_proxy;
    std::shared_ptr<ara::sm::proxy::TriggerIn_Diag_Reset_RequestProxy> _diag_reset_request_proxy;
};

}  // namespace tester
}  // namespace stm

#endif // LCM_TESTER_LIBRARIES_INCLUDE_LCM_CORE_HPP
