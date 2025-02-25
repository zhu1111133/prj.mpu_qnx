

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
#include "daprovider.hpp"
#include "poco/poco_net_includes.hpp"
#include "poco/poco_foundation_includes.hpp"
#include "poco/poco_json_includes.hpp"
#include <regex>

namespace bosch
{
namespace bsw
{
namespace otaclient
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
        Promise<GetReadyOutput>,
        Promise<void>>;  /// using ara::core::Variant

    DebugRequestHandler(ComponentParameterRef& paraRef, DaProvider::Ptr providerPtr);

    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Debug"; }

#if 0
    void safeMapEmplace(SeqId seqId, DoPromiseType&& pr);
    DoPromiseType&& safeMapAt(SeqId seqId);
    void safeMapErase(SeqId seqId);
#endif

private:
    std::mutex m_promiseMapMutex{};            /// protects m_promiseMap
    Map<SeqId, DoPromiseType> m_promiseMap{};  /// promise map of SeqId and DoPromiseType
    DaProvider::Ptr m_providerPtr;
    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DEBUGREQUESTHANDLER_HPP
