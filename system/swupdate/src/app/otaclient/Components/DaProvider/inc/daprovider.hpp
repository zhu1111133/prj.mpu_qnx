

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/DaProvider/daprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DAPROVIDER_HPP
#define DAPROVIDER_HPP

#include "poco/poco_net_includes.hpp"
#include "typesdefine.hpp"
#include "message_da.hpp"
#include "eventservice.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using Poco::Net::HTTPRequestHandler;
using Poco::Net::HTTPRequestHandlerFactory;
using Poco::Net::HTTPServer;
using Poco::Net::HTTPServerParams;
using Poco::Net::HTTPServerRequest;
using Poco::Net::ServerSocket;
using Poco::Net::SocketAddress;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class DaProvider : public EventService, public std::enable_shared_from_this<DaProvider>
{
public:
    using Ptr = std::shared_ptr<DaProvider>;

    using DoPromiseType = Variant<
        Promise<GetReadyOutput>,
        Promise<void>>;  /// using ara::core::Variant

    DaProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    DaProvider(const DaProvider&) = delete;
    /// Move Semantics
    DaProvider(DaProvider&& that) noexcept = delete;
    /// Copy Semantics
    DaProvider& operator=(const DaProvider& that) = delete;
    /// Move Semantics
    DaProvider& operator=(DaProvider&&) = delete;

    /// Virtual destructor
    ~DaProvider() override = default;

    Future<GetReadyOutput> daGetReady();
    Future<DidReadOutput> daDidRead(UInt16 didKey);
    Future<GetResultOutput> daGetResult();
    Future<UpgradeStartOutput> daUpgradeStart(const String& jsonStr);
    Future<NotifyFinishOutput> daNotifyFinish(ActionVectorType actionList);
    Future<GetActiveBootChainOutput> daGetActiveBootChain();
    Future<ChangeBootChainOutput> daChangeBootChain();
    Future<FinishAndRebootOutput> daFinishAndReboot();
    Future<GetProgressOutput> daGetProgress();
    Future<NotifyResultOutput> daNotifyResult(Int16 result);

    void start() override;
    void stop() override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DaProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

    void startServer();

    void daGetReadyRes(const Message& msg);
    void daGetInfoRes(Message& msg);
    void daGetResultRes(const Message& msg);
    void daGetResultInd(Message& msg);
    void daGetProgressRes(const Message& msg);

    void daUpgradeStartRes(const Message& msg);
    void daNotifyFinishRes(const Message& msg);
    void daGetActiveBootChainRes(Message& msg);
    void daChangeBootChainRes(const Message& msg);
    void daFinishAndRebootRes(const Message& msg);
    void notifyResultRes(const Message& msg);

public:
    UpgradeResultType getDetailResultType() const;
    Percent getPercent() const;

private:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

private:
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    std::unique_ptr<HTTPServer> m_httpServer{nullptr};
    std::mutex m_promiseMapMutex{};  /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;

    DaGetResultInd::DaGetResultDef m_result{DaGetResultInd::DaGetResultDef::kInit};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
    String m_detailInfo{""};
    UpgradeResultType m_detailResultType{UpgradeResultType::kIdle};
    Percent m_percent{0};
    Bool m_needNotifyResult{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DAPROVIDER_HPP
