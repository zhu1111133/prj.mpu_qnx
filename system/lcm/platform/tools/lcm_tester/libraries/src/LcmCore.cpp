#include <random>
#include <chrono>
#include <thread>
#include <iostream>
#include <ctime>
#include <iomanip>

#include "LcmCore.hpp"
#include "sysmode_helper.hpp"
#include "processconfig.hpp"

#define LOG_TAG "Lcm_Core"
#define LOG_ERROR stm::ScopedCout(LOG_TAG)
#define LOG_INFO stm::ScopedCout(LOG_TAG)
#define log_info stm::ScopedCout("")

namespace stm
{
namespace tester
{

LcmCore::LcmCore()
{
}

LcmCore::~LcmCore()
{
}

void LcmCore::InitReceivers()
{
    initHlAppStateUpdateReceiver();
    initPowerStateReceiver();
}

ara::core::Future<ara::sm::SysModeType> LcmCore::SetSocMode(ara::sm::SysModeType sys_mode)
{
    ara::core::Promise<ara::sm::SysModeType> promise;
    auto future = promise.get_future();
    if ((initSocModeSetProxy() == false)) {
        promise.set_value(ara::sm::SysModeType::kSysModeInvalid);
        return future;
    }

    future = _soc_mode_set_proxy->SysModeRequest.Set(sys_mode);
    return future;
}

ara::core::Future<ara::sm::OutputgetVMState> LcmCore::GetVMState()
{
    ara::core::Promise<ara::sm::OutputgetVMState> promise;
    auto future = promise.get_future();    
    if ((initVMStateGetProxy() == false)) {
        ara::sm::OutputgetVMState output_vm_state{ara::sm::VMStateType::NVDVMS_MAX};
        promise.set_value(output_vm_state);
        return future;
    }

    future = _vm_state_get_proxy->getVMState();
    return future;
}

ara::core::Future<ara::sm::EcuModeType> LcmCore::GetECUState()
{
    ara::core::Promise<ara::sm::EcuModeType> promise;
    auto future = promise.get_future(); 
    if ((initEcuStateGetProxy() == false)) {
        ara::sm::EcuModeType ecu_state{{ara::sm::SysModeType::kSysModeInvalid}};
        ecu_state.SysModes.push_back(ara::sm::SysModeType::kSysModeInvalid);

        promise.set_value(ecu_state);
        return future;
    }

    auto &field = _ecu_state_get_proxy->EcuModeTriggerOut;
    future = field.Get();

    return future;
}

ara::core::Future<ara::sm::update_request::OutputStartUpdateSession> LcmCore::RequestUpdateSessionForNextBoot()
{
    ara::core::Promise<ara::sm::update_request::OutputStartUpdateSession> promise;
    auto future = promise.get_future();

    log_info << " RequestUpdateSessionForNextBoot";

    future = _update_session_proxy->StartUpdateSession();
    return future;
}

ara::core::Future<ara::sm::CustomResetRequestDataType> LcmCore::CustomResetRequest()
{   
    ara::core::Promise<ara::sm::CustomResetRequestDataType> promise;
    auto future = promise.get_future();
    if ((initCustomResetProxy() == false)) {
        ara::sm::CustomResetRequestDataType data{ara::sm::CustomResetRequestType::RESET_NOW, std::numeric_limits<uint32_t>::max()};
        promise.set_value(data);
        return future;
    }

    ara::sm::CustomResetRequestDataType data{ara::sm::CustomResetRequestType::RESET_NOW, 10};
    future = _custom_reset_proxy->CustomResetRequest.Set(data);
    return future;
}

void LcmCore::DiagActiveRequest()
{
    log_info << " DiagActiveRequest";
    if ((initDiagActiveProxy() == false)) {
        return;
    }
    _diag_active_proxy->DiagActiveRequest();
}

ara::core::Future<ara::sm::OutputDiagResetRequest> LcmCore::DiagResetRequest(ara::sm::diagResetType f_reset_type)
{
    log_info << " Diag Reset Request>>>";
    if ((initDiagResetRequestProxy() == false)) {
        log_info << " DiagActiveRequest initDiagResetRequestProxy failed";
    }

    return _diag_reset_request_proxy->DiagResetRequest(f_reset_type);
}

#if 0
void LcmCore::DiagEcuResetRequest(bool hard)
{
    const std::string instance_id_string = STM_EXECUTABLE_SHORT_NAME 
        + "/" + ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME
        + "/" + SW_COMPONENT_PROTOTYPE_ECURESET_SHORT_NAME
        + "/PP_EcuResetRequest";

    log_info << " DiagEcuResetRequest";

    if ((initDiagEcuResetRequestProxy() == false)) {
        return;
    }
    log_info << " DiagEcuResetRequest2";

    using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;

    const ara::core::Vector<uint8_t> instance_id{instance_id_string.begin(), instance_id_string.end()};
    uint32_t request_id = 1U;
    auto future = _diag_ecu_reset_request_proxy->process(
        instance_id,
        request_id,
        UdsServiceRequestType::EcuResetRequest,
        {static_cast<uint8_t>(hard ? 1U : 3U) },
        {});
    future.wait();

    future = _diag_ecu_reset_request_proxy->process(
        instance_id,
        request_id,
        UdsServiceRequestType::ExecuteReset,
        {},
        {});
    future.wait();
}
#endif
bool LcmCore::initHlAppStateUpdateReceiver()
{
    bool result{true};

    if (nullptr == _hlapp_state_update_receiver) {
        ara::com::InstanceIdentifier instance_id{"1"};
        auto handler = [this] ()
        {
            receiveFgStateUpdateResult(_hlapp_state_update_receiver, "HlAppFg");
        };
        result = findAndSubscribeService(
            instance_id,
            _hlapp_state_update_receiver,
            handler);
    }

    return result;
}

bool LcmCore::initPowerStateReceiver()
{
    bool result{true};

    if (nullptr == _power_state_receiver) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findAndSubscribeService(
            instance_id,
            _power_state_receiver,
            std::bind(&LcmCore::receivePowerState, this));
    }

    return result;
}

void LcmCore::handleFgStateUpdateResult(
    const std::string &fg_name,
    const string &fg_state,
    ara::sm::FunctionGroupStateErrorSet error_type)
{
    LOG_INFO << fg_name << " in " << "[" << fg_state << "]";
    switch (error_type)
    {
    case ara::sm::FunctionGroupStateErrorSet::kSuccess:
    {
        LOG_INFO << "FunctionGroup State change request was executed successfully";
    }
    break;
    case ara::sm::FunctionGroupStateErrorSet::kInvalid:
    {
        LOG_INFO << "FunctionGroup State change request was invalid e,g, unknown state";
    }
    break;
    case ara::sm::FunctionGroupStateErrorSet::kFailed:
    {
        LOG_INFO << "FunctionGroup State change request failed due to other reason";
    }
    break;
    default:
    {
        LOG_ERROR << "FunctionGroup State change UNKNOWN error";
    }
    break;
    }
}

void LcmCore::receivePowerState()
{
    auto result = _power_state_receiver->Notifier.GetNewSamples(
    [] (const ara::com::SamplePtr<const ara::sm::PowerStateType> osm_state)
    {
        std::time_t currentTime = std::time(nullptr);
        std::tm* localTime = std::localtime(&currentTime);
        switch (*osm_state)
        {
        case ara::sm::PowerStateType::kPowerStatePrepareShutdownEntered:
        {
            log_info << "kPowerStatePrepareShutdownEntered time      :" 
                << std::put_time(localTime, "%F %T") << "." 
                << std::setfill('0') << std::setw(6) << (currentTime % 1000000) / 1000;
        }
        break;
        case ara::sm::PowerStateType::kPowerStatePrepareShutdownReached:
        {
            log_info << "kPowerStatePrepareShutdownReached time      :"
                << std::put_time(localTime, "%F %T") << "."
                << std::setfill('0') << std::setw(6) << (currentTime % 1000000) / 1000;
            
        }
        break;
        default:
        break;
        }
    });
}

bool LcmCore::initSocModeSetProxy()
{
    bool result{true};

    if (nullptr == _soc_mode_set_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _soc_mode_set_proxy);
    }

    return result;
}

bool LcmCore::initVMStateGetProxy()
{
    bool result{true};

    if (nullptr == _vm_state_get_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _vm_state_get_proxy);
    }

    return result;
}

bool LcmCore::initEcuStateGetProxy()
{
    bool result{true};

    if (nullptr == _ecu_state_get_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _ecu_state_get_proxy);
    }

    return result;
}

bool LcmCore::initUpdateSessionProxy()
{
    bool result{true};

    if (nullptr == _update_session_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _update_session_proxy);
    }

    return result;
}

bool LcmCore::initCustomResetProxy()
{
    bool result{true};

    if (nullptr == _custom_reset_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _custom_reset_proxy);
    }

    return result;
}

bool LcmCore::initDiagActiveProxy()
{
    bool result{true};

    if (nullptr == _diag_active_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _diag_active_proxy);
    }

    return result;
}

bool LcmCore::initDiagResetRequestProxy()
{
    bool result{true};

    if (nullptr == _diag_reset_request_proxy) {
        ara::com::InstanceIdentifier instance_id{"1"};
        result = findService(instance_id, _diag_reset_request_proxy);
    }

    return result;
}

#if 0
bool LcmCore::initDiagEcuResetRequestProxy()
{
    bool result{true};

    if (nullptr == _diag_ecu_reset_request_proxy) {
        const uint32_t magic_num = 4158012003u;
        result = findSpecifiedService(_diag_ecu_reset_request_proxy, magic_num);
    }
    return result;
}
#endif

}  // namespace tester
}  // namespace stm
