#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "SysModeSetImpl.hpp" /*PRQA S 1060*/

namespace stm
{
namespace ecu
{
static ara::core::StringView TRIGGERINOUT_SYSMODE_SET_INSTANCE = "1";

SysModeSetImpl::SysModeSetImpl(std::shared_ptr<SysModeMgr> f_sysModeMgrPtr)
  : _event_helper{EventId::EventAnonymous}
  , _sysmode_set_skeleton(ara::com::InstanceIdentifier(TRIGGERINOUT_SYSMODE_SET_INSTANCE))
  , _sysModeMgr{f_sysModeMgrPtr}
{
    LOG_DEBUG;
}

SysModeSetImpl::~SysModeSetImpl()
{
    //LOG_DEBUG;
    constexpr uint32_t unused = 0;
    if (unused >= 0)
    {
    }
}

void SysModeSetImpl::Start() const
{
    _event_helper.Start();
}

void SysModeSetImpl::Stop() const
{
    _event_helper.Stop();
}

void SysModeSetImpl::Init()
{
    LOG_DEBUG;

    sysModeDefaultVal();

    const auto res1 = _sysmode_set_skeleton.SysModeRequestResult.RegisterGetHandler([this]() -> ara::core::Future<ara::sm::SysModeInfo>
    { 
        return getSocMode(); 
    });

    if (res1.HasValue() == false) {
        const ara::core::ErrorCode error{res1.Error()};
        LOG_ERROR << "SysModeSetImpl RegisterSetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    const auto res2 = _sysmode_set_skeleton.SysModeRequest.RegisterSetHandler([this](ara::sm::SysModeType const type) -> ara::core::Future<ara::sm::SysModeType>
    { 
        return setSysMode(type);
    });
    if (res2.HasValue() == false) {
        const ara::core::ErrorCode error{res2.Error()};
        LOG_ERROR << "SysModeSetImpl RegisterSetHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    
    const auto result = _sysmode_set_skeleton.OfferService();
    if (!result.HasValue()) {
        const ara::core::ErrorCode error = result.Error();
        LOG_ERROR << "Sysmode request offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    } else {
        LOG_INFO << "Sysmode request offer service successfully";
    }
}

void SysModeSetImpl::DeInit()
{
    _sysmode_set_skeleton.StopOfferService();
}

// ERROR: this interface is obsolete, not valid values will be returned
ara::core::Future<ara::sm::SysModeInfo> SysModeSetImpl::getSocMode()
{
    LOG_INFO;
    ara::core::Promise<ara::sm::SysModeInfo> promise;
    auto future = promise.get_future();
    ara::sm::SysModeInfo info{};
    info.SysModeSetError = ara::sm::SysModeErrorSet::kInvalid;
    info.SysModeSetCurVal = ara::sm::SysModeType::kSysModeInvalid;
    info.SysModeSetPerVal = ara::sm::SysModeType::kSysModeInvalid;

    promise.set_value(info);

    return future;
}

void SysModeSetImpl::handleSetSysMode(ara::sm::SysModeType f_sys_mode, msg_loop::SeqId f_seq_id)
{
    LOG_DEBUG;

    auto holder = _event_helper.Pop<ara::sm::SysModeType>(f_seq_id);
    auto* const promise = holder.GetPromise();
    if (promise != nullptr) {
        const auto sys_mode = static_cast<ecu::SysModeType>(f_sys_mode);  /*PRQA S  4899*/

        // async: always true
        if(_sysModeMgr)
        {
            _sysModeMgr->setProxySysMode(sys_mode); 
        }

        promise->set_value(f_sys_mode);
    } else {
        LOG_WARN << "handleSetSysMode promise nullptr, pls check";
        return;
    }
}

//        kSysModeNormal          = 0, // SysMode Normal
//        kSysModeHOL             = 1, // SysMode HOL
//        kSysModeHIL             = 2, // SysMode HIL
//        kSysModeSWUpdate        = 3, // SysMode SWUpdate
//        kSysModeDV              = 4, // SysMode DV
//        kSysModeCF              = 5, // SysMode CF
//        kSysModeEOL             = 6, // SysMode EOL
//        kSysModeRCM             = 7, // SysMode RCM
//        kSysModeReserved        = 0xFF// SysMode Reserved
ara::core::Future<ara::sm::SysModeType> SysModeSetImpl::setSysMode(ara::sm::SysModeType f_sys_mode)
{
    LOG_INFO;

    ara::core::Future<ara::sm::SysModeType> future;
    _event_helper.HandleFutureTask(std::bind(&SysModeSetImpl::handleSetSysMode, this, f_sys_mode, std::placeholders::_1), future);  /*PRQA S  4126*/

    return future;
}

void SysModeSetImpl::sysModeDefaultVal()
{
    ara::sm::SysModeInfo info{};
    info.SysModeSetError = ara::sm::SysModeErrorSet::kInvalid;
    info.SysModeSetCurVal = ara::sm::SysModeType::kSysModeReserved;
    info.SysModeSetPerVal = ara::sm::SysModeType::kSysModeReserved;

    // Assign default values at the field before offering the service, this is required due to change in the com
    // framework. Without the update, the application will crash because it won't have a value in the field
    const auto res = _sysmode_set_skeleton.SysModeRequestResult.Update(info);
    if ((!res.HasValue()) && (res.Error() != ara::com::ComErrc::kServiceNotOffered))
    {
        const ara::core::ErrorCode error = res.Error();
        LOG_ERROR << "Update failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}
}  // namespace ecu
}  // namespace stm
