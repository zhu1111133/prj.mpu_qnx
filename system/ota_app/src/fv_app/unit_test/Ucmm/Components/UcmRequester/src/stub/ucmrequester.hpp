#ifndef UCMREQUESTER_HPP
#define UCMREQUESTER_HPP

#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_includes.h"
#include "message_fun.hpp"
#include "proxymanager.hpp"
#include "aratypes.hpp"
#include "executable.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
extern const UInt64 comApiTimeoutMicroSec;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::com::MessageInfo;

struct UcmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    void incTransferDataCnt() { transferDataCnt++; }
};

class UCMRequester : public EventService
{
public:
    using Ptr = std::unique_ptr<UCMRequester>;

    UCMRequester(ComponentParameterRef& paraRef,
                 Event::Ptr eventPtr,
                 const UcmId& uid,
                 InstanceId sid,
                 std::shared_ptr<::ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy);

    void start() override;
    void stop() override;
    void init() const;
    ~UCMRequester() override;

private:
    void reqTransferStart(Message& msg);
    void reqTransferData(Message& msg);
    void reqTransferExit(Message& msg);
    void reqProcessSwPackage(Message& msg);
    void reqRevertProcessedSwPackages(Message& msg);
    void reqRollback(Message& msg);
    void reqActivate(Message& msg);
    void reqFinish(Message& msg);

    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void logCnt();

    void sendError(swupdate::com::MsgId msgId,
                   swupdate::com::SeqId seqId,
                   swupdate::com::DstEventId dstId,
                   swupdate::com::ErrorCode code);

    std::shared_ptr<::ara::ucm::pkgmgr::proxy::PackageManagementProxy> m_araproxy{nullptr};
    std::mutex m_mutex{};
    ComponentParameterRef& m_paraRef;
    UcmId m_ucmId;
    InstanceId m_instanceId;
    UcmReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
