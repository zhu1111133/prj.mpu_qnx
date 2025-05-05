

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

/// @file         src/app/Recovery_Linux/Components/WebProvider/webprovider.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef WEBPROVIDER_HPP
#define WEBPROVIDER_HPP

#include <memory>
#include "poco/poco_net_includes.hpp"
#include "poco/poco_json_includes.hpp"
#include "poco/poco_foundation_includes.hpp"
#include "typesdefine.hpp"
#include "message_web.hpp"
#include "eventservice.hpp"
#include "message_fun.hpp"
#include "componentParameterRef.hpp"
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
using Poco::CountingInputStream;
using Poco::NullOutputStream;
using Poco::StreamCopier;
using Poco::Net::HTMLForm;
using Poco::Net::HTTPRequestHandler;
using Poco::Net::HTTPRequestHandlerFactory;
using Poco::Net::HTTPServer;
using Poco::Net::HTTPServerParams;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;
using Poco::Net::IPAddress;
using Poco::Net::MessageHeader;
using Poco::Net::NameValueCollection;
using Poco::Net::ServerSocket;
using Poco::Net::SocketAddress;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class WebProvider : public EventService, public std::enable_shared_from_this<WebProvider>
{
public:
    using Ptr = std::shared_ptr<WebProvider>;

    using DoPromiseType = Variant<Promise<MessageHttp>,
                                  Promise<void>>;  /// using ara::core::Variant
    /// Explicit parameterized constructor
    WebProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    WebProvider(const WebProvider&) = delete;
    /// Move Semantics
    WebProvider(WebProvider&& that) noexcept = delete;
    /// Copy Semantics
    WebProvider& operator=(const WebProvider& that) = delete;
    /// Move Semantics
    WebProvider& operator=(WebProvider&&) = delete;

    Future<GetResultOutput> daGetResult();
    Future<UpgradeStartOutput> daUpgradeStart(const String& jsonStr);

    /// Virtual destructor
    virtual ~WebProvider() = default;
    virtual void start() override;
    virtual void stop() override;

    void daGetResultRes(Message& msg);
    void daGetResultInd(Message& msg);

    void daUpgradeStartRes(Message& msg);

    void startServer();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "WebProvider"; }

private:
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

    Map<SeqId, DoPromiseType> m_promiseMap;  /// promise map of SeqId and DoPromiseType
    std::unique_ptr<HTTPServer> m_httpServer;
    std::mutex m_promiseMapMutex{};  /// protects m_promiseMap
    ComponentParameterRef& m_paraRef;

    WebGetResultInd::WebGetResultDef m_result{WebGetResultInd::WebGetResultDef::kConnecting};
    swupdate::com::ErrorCode m_errorCode{swupdate::com::ErrorCode::Ok};
    String m_detailInfo{""};
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //WEBPROVIDER_HPP
