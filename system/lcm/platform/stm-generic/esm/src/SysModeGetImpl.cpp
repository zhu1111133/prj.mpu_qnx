#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "stringutils.hpp" /*PRQA S 1060*/

#include "SysModeGetImpl.hpp" /*PRQA S 1060*/
#include "global_config.hpp" /*PRQA S 1060*/
#include <memory>

namespace stm
{
namespace ecu
{
static ara::core::StringView TRIGGEROUT_SYSMODE_GET_INSTANCE = "1";

// ara::com::MethodCallProcessingMode::kEventSingleThread
SysModeGetImpl::SysModeGetImpl(std::shared_ptr<SysModeMgr> f_sysModeMgrPtr)
  : _skeleton{ara::com::InstanceIdentifier(TRIGGEROUT_SYSMODE_GET_INSTANCE)}
  , _event_helper{EventId::EventAnonymous}
  , _get_ongoing_flag{false}
  , _sysModeMgr{f_sysModeMgrPtr}
{
    LOG_DEBUG;

    std::ignore = _skeleton.EcuModeTriggerOut.Update({});
}

void SysModeGetImpl::rspGetSysMode(msg_loop::SeqId f_seq_id,ara::sm::EcuModeType&  f_modes)
{
    LOG_DEBUG;
    auto holder = _event_helper.Pop<ara::sm::EcuModeType>(f_seq_id);
    auto* const promise = holder.GetPromise();
    if (promise != nullptr) {
        promise->set_value(f_modes);
    } else {
        LOG_WARN << "GetSysMode promise nullptr, pls check";
        return;
    }
}

void SysModeGetImpl::Init()
{
    LOG_DEBUG;

    auto &field = _skeleton.EcuModeTriggerOut;

    std::ignore = field.RegisterGetHandler([this]() -> ara::core::Future<ara::sm::EcuModeType>
    { 
        return getSysMode();
    });

    const auto result = _skeleton.OfferService();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "OfferService service successfully";
    }
}

void SysModeGetImpl::DeInit()
{
    _skeleton.StopOfferService();
}

void SysModeGetImpl::Start() const
{
    _event_helper.Start();
}

void SysModeGetImpl::Stop() const
{
    _event_helper.Stop();
}

//sysmgr update sysmode
void SysModeGetImpl::sysModeUpdated(ara::sm::EcuModeType&  f_modes)
{
    //LOG_DEBUG;
    for (auto& requester : _ecu_state_requesters) {
        rspGetSysMode(requester, f_modes);
    }
    _ecu_state_requesters.clear();
    _get_ongoing_flag.store(false); //send rsp and clear get flag
}

void SysModeGetImpl::handleGetSysMode(msg_loop::SeqId f_seq_id)
{
    //LOG_DEBUG;

    std::ignore = _ecu_state_requesters.insert(f_seq_id);
    if (false == _get_ongoing_flag.load()) {
        _get_ongoing_flag.store(true);// get mode task is running
        if (_sysModeMgr)
        {
            _sysModeMgr->fillAllModes(SysModeType::Reserved);
            _sysModeMgr->getProxySysMode();
        }
    } else {
        LOG_INFO << "Get job is processing,just enqueue";
    }
}

ara::core::Future<ara::sm::EcuModeType> SysModeGetImpl::getSysMode()
{
    LOG_INFO;

    ara::core::Future<ara::sm::EcuModeType> future;
    _event_helper.HandleFutureTask(std::bind(&SysModeGetImpl::handleGetSysMode, this, std::placeholders::_1), future);

    return future;
}

}  // namespace ecu
}  // namespace stm

