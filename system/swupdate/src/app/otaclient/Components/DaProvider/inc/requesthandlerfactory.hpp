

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

/// @file         src/app/otaclient/Components/DaProvider/requesthandlerfactory.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef REQUESTHANDLERFACTORY_HPP
#define REQUESTHANDLERFACTORY_HPP

#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"
#include "event.hpp"
#include "daprovider.hpp"
#include "poco/poco_net_includes.hpp"
#include "poco/poco_foundation_includes.hpp"
#include "poco/poco_json_includes.hpp"
#include <regex>
#include "debugrequesthandler.hpp"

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

using swupdate::com::Event;
using swupdate::log::Logger;

static const std::regex READY_URI_REX(R"(^/ready$)");
static const std::regex ECUUPGRADE_URI_REX(R"(^/ecuupgrade$)");
static const std::regex ECUUPGRADEFINISH_URI_REX(R"(^/ecuupgradefinish$)");
static const std::regex PROGRESS_URI_REX(R"(^/upgradeprogressget$)");
static const std::regex RESULT_URI_REX(R"(^/upgraderesultget$)");
static const std::regex DIDREAD_URI_REX(R"(^/didread\?(.*))");
static const std::regex SLOTCHANGE_URI_REX(R"(^/sectionslotchange$)");
static const std::regex SLOTGET_URI_REX(R"(^/currentslotget$)");
static const std::regex REBOOT_URI_REX(R"(^/reboot$)");
static const std::regex NOTIFYRESULT_URI_REX(R"(^/notifyresult$)");

// this url only for debug
static const std::regex DEBUG_URI_REX(R"(^/debug$)");

class RequestCheck
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
protected:
    explicit RequestCheck(Logger::Ptr logger)
        : m_logger(std::move(logger)) {

        };
    bool isDeviceParamOK(HTTPServerRequest& request, HTTPServerResponse& response);
    bool isMethodOK(const String& method, HTTPServerRequest& request, HTTPServerResponse& response);

private:
    Logger::Ptr m_logger;
};

class FinishRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    FinishRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Finish"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class ReadyRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    ReadyRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Ready"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class ResultRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    ResultRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Result"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class UnknownRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    UnknownRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Unknown"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class UpgradeRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    UpgradeRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Upgrade"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class ProgressGetRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    ProgressGetRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Progress"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class DidReadRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    DidReadRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "DidRead"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class SlotChangeRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    SlotChangeRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "SlotChange"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class SlotGetRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    SlotGetRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "SlotGet"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class RebootRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    RebootRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "Reboot"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class NotifyResultRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    NotifyResultRequestHandler(Logger::Ptr logger, DaProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "NotifyResult"; }

private:
    DaProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class RequestHandlerFactory : public HTTPRequestHandlerFactory
{
public:
    RequestHandlerFactory(ComponentParameterRef& paraRef, DaProvider::Ptr providerPtr)
        : HTTPRequestHandlerFactory{}, m_providerPtr(providerPtr), m_paraRef(paraRef)
    {
    }

    HTTPRequestHandler* createRequestHandler(const HTTPServerRequest& request) override
    {
        const URI uri{"http://" + request.getHost() + request.getURI()};
        URI::QueryParameters parameters = uri.getQueryParameters();

        for (auto& item : parameters) {
            Log_Info(m_paraRef.log) << item.first << " " << item.second << std::endl;
        }

        // Not print log for get progress/result, too many
        if (!(std::regex_match(request.getURI(), PROGRESS_URI_REX) || std::regex_match(request.getURI(), RESULT_URI_REX))) {
            Log_Info(m_paraRef.log) << "request url:" << request.getURI();
        }

        if (std::regex_match(request.getURI(), READY_URI_REX)) {
            return new ReadyRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), ECUUPGRADE_URI_REX)) {
            return new UpgradeRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), ECUUPGRADEFINISH_URI_REX)) {
            return new FinishRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), DEBUG_URI_REX)) {
            return new DebugRequestHandler(m_paraRef, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), PROGRESS_URI_REX)) {
            return new ProgressGetRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), RESULT_URI_REX)) {
            return new ResultRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), DIDREAD_URI_REX)) {
            return new DidReadRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), SLOTCHANGE_URI_REX)) {
            return new SlotChangeRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), SLOTGET_URI_REX)) {
            return new SlotGetRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), REBOOT_URI_REX)) {
            return new RebootRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), NOTIFYRESULT_URI_REX)) {
            return new NotifyResultRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else {
            return new UnknownRequestHandler(m_paraRef.log, m_providerPtr);
        }
    }

private:
    inline const Char* logComponentName() const { return "RequestFactory"; }

private:
    DaProvider::Ptr m_providerPtr;
    ComponentParameterRef& m_paraRef;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //REQUESTHANDLERFACTORY_HPP
