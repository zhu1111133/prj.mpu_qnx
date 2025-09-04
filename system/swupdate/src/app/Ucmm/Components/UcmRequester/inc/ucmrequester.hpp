

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Components/UcmRequester/inc/ucmrequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef UCMREQUESTER_HPP
#define UCMREQUESTER_HPP
#include "typesdefine.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/componentParameterRef.hpp
//#include "Ucmm/Common/componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_includes.h" /*PRQA S 1012 ++*/
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/message_fun.hpp
#include "Ucmm/Common/message_fun.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Components/UcmRequester/inc/proxymanager.hpp
//#include "Ucmm/Components/UcmRequester/inc/proxymanager.hpp"
#include "proxymanager.hpp"
///home/xbe3szh/Desktop/test/UT_SWupdate/src/app/Ucmm/Common/aratypes.hpp
#include "Ucmm/Common/aratypes.hpp"
namespace Executable
{
extern std::atomic<bool> stopMain;
}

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
using swupdate::log::Logger;
using swupdate::per::Persistence;

struct UcmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
};

class UCMRequester : public EventService
{
public:
    using Ptr = std::unique_ptr<UCMRequester>;

    /// Explicit parameterized constructor
    UCMRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const UcmId& uid, InstanceId sid, std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> proxy);

    void start() override;
    void stop() override;

    void init() const;

    /// Copy Semantics
    UCMRequester(const UCMRequester&) = delete;
    /// Move Semantics
    UCMRequester(UCMRequester&& that) noexcept = delete;
    /// Copy Semantics
    UCMRequester& operator=(const UCMRequester& that) = delete;
    /// Move Semantics
    UCMRequester& operator=(UCMRequester&&) = delete;

    /// Virtual destructor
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

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void logCnt();

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return m_ucmId.c_str(); }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    template <typename T>
    static T& downcastMessage(Message* msg)
    {
        T& new_msg = *dynamic_cast<T*>(msg);
        return new_msg;
    }
    void sendError(swupdate::com::MsgId msgId, swupdate::com::SeqId seqId, swupdate::com::DstEventId dstId, swupdate::com::ErrorCode code);

    std::shared_ptr<ara::ucm::pkgmgr::proxy::PackageManagementProxy> m_araproxy = nullptr;
    std::mutex m_mutex;
    ComponentParameterRef& m_paraRef;
    UcmId m_ucmId;
    InstanceId m_instanceId;
    UcmReqCounter m_reqCounter{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //UCMREQUESTER_HPP
