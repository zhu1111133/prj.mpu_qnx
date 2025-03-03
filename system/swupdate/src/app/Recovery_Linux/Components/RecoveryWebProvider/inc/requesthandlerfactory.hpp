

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

/// @file         src/app/otaclient/Components/WebProvider/requesthandlerfactory.hpp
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
#include "webprovider.hpp"
#include "poco/poco_net_includes.hpp"
#include "poco/poco_foundation_includes.hpp"
#include "poco/poco_json_includes.hpp"
#include "fileUtility.hpp"
#include "requesthandlerfactory.hpp"
#include "debugrequesthandler.hpp"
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

using swupdate::com::Event;
using swupdate::log::Logger;

const static std::regex FILE_REX(R"(^/.+\..+$)");
const static std::regex ECUUPGRADERESULT_URI_REX(R"(^/ecuupgraderesult$)");
const static std::regex ECUUPGRADE_URI_REX(R"(^/ecuupgrade$)");
const static std::regex INDEX_URI_REX(R"(^/$)");
// this url only for debug
static const std::regex DEBUG_URI_REX(R"(^/debug$)");

class RequestCheck
{
protected:
    RequestCheck(Logger::Ptr logger)
        : m_logger(logger){

          };
    bool isDeviceParamOK(HTTPServerRequest& request, HTTPServerResponse& response);
    bool isMethodOK(const String& method, HTTPServerRequest& request, HTTPServerResponse& response);

private:
    Logger::Ptr m_logger;
};

class UnknownRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    UnknownRequestHandler(Logger::Ptr logger, WebProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    virtual void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    inline const Char* logComponentName() const { return "Unknown"; }

private:
    WebProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class FileRequesterHandler : public HTTPRequestHandler, RequestCheck
{
public:
    FileRequesterHandler(Logger::Ptr logger, WebProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
        m_root_path = +"/bin/www/";
    }
    virtual void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    inline const Char* logComponentName() const { return "Upgrade"; }

private:
    WebProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
    String m_root_path{""};
};

class UpgradeRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    UpgradeRequestHandler(Logger::Ptr logger, WebProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    virtual void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    inline const Char* logComponentName() const { return "Upgrade"; }

private:
    WebProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class ResultRequestHandler : public HTTPRequestHandler, RequestCheck
{
public:
    ResultRequestHandler(Logger::Ptr logger, WebProvider::Ptr providerPtr)
        : HTTPRequestHandler{}, RequestCheck{logger}, m_providerPtr(providerPtr), m_logger(logger)
    {
    }
    void handleRequest(HTTPServerRequest& request, HTTPServerResponse& response) override;

private:
    inline const Char* logComponentName() const { return "Result"; }

private:
    WebProvider::Ptr m_providerPtr;
    Logger::Ptr m_logger;
};

class RequestHandlerFactory : public HTTPRequestHandlerFactory
{
public:
    RequestHandlerFactory(ComponentParameterRef& paraRef, WebProvider::Ptr providerPtr)
        : HTTPRequestHandlerFactory{}, m_providerPtr(providerPtr), m_paraRef(paraRef)
    {
    }

private:
    inline const Char* logComponentName() const { return "RequestFactory"; }

private:
    HTTPRequestHandler* createRequestHandler(const HTTPServerRequest& request)
    {
        URI uri{"http://" + request.getHost() + request.getURI()};
        URI::QueryParameters parameters = uri.getQueryParameters();

        for (auto item : parameters) {
            Log_Info(m_paraRef.log) << item.first << " " << item.second << std::endl;
        }
        Log_Info(m_paraRef.log) << "request url:" << request.getURI();

        if (std::regex_match(request.getURI(), FILE_REX)) {
            Log_Info(m_paraRef.log) << "this is file";
            return new FileRequesterHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), ECUUPGRADERESULT_URI_REX)) {
            return new ResultRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), ECUUPGRADE_URI_REX)) {
            return new UpgradeRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), INDEX_URI_REX)) {
            return new FileRequesterHandler(m_paraRef.log, m_providerPtr);
        }
        else if (std::regex_match(request.getURI(), DEBUG_URI_REX)) {
            return new DebugRequestHandler(m_paraRef.log, m_providerPtr);
        }
        else {
            return new UnknownRequestHandler(m_paraRef.log, m_providerPtr);
        }
    }

private:
    WebProvider::Ptr m_providerPtr;
    ComponentParameterRef& m_paraRef;
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //REQUESTHANDLERFACTORY_HPP
