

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

/// @file         src/app/otaclient/Components/DaProvider/debugrequesthandler.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DEBUGREQUESTHANDLER_HPP
#define DEBUGREQUESTHANDLER_HPP

#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"
#include "event.hpp"
#include "webprovider.hpp"
#include "poco/poco_net_includes.hpp"
#include "poco/poco_foundation_includes.hpp"
#include "poco/poco_json_includes.hpp"
#include <regex>

namespace bosch
{
namespace bsw
{
namespace recovery
{
using Poco::URI;
using Poco::Net::HTTPRequestHandler;
using Poco::Net::HTTPRequestHandlerFactory;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;

class DebugRequestHandler : public HTTPRequestHandler
{
public:
    using DoPromiseType = Variant<
        Promise<void>>;  /// using ara::core::Variant

    DebugRequestHandler(Logger::Ptr logger, WebProvider::Ptr providerPtr);

    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Debug"; }

    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);

private:
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    WebProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //DEBUGREQUESTHANDLER_HPP
