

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

/// @file         src/app/otaclient/Components/DaProvider/requesthandlerfactory.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <fstream>
#include "requesthandlerfactory.hpp"
#include "jsonHelper.hpp"

using Poco::StreamCopier;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;

inline std::string toString(HTTPServerRequest& request)
{
    std::ostringstream out;
    out << request.getMethod() << " " << request.getURI();
    return out.str();
}

inline std::string toString(HTTPServerResponse& response)
{
    std::ostringstream out;

    out << "Code: " << static_cast<bosch::bsw::UInt32>(response.getStatus()) << " ";
    out << "Reason: " << response.getReason();
    return out.str();
}

namespace bosch
{
namespace bsw
{
namespace recovery
{
using Poco::StreamCopier;
using Poco::Dynamic::Var;
using Poco::JSON::Array;
using Poco::JSON::Object;
using Poco::JSON::ParseHandler;
using Poco::JSON::Parser;
using Poco::Net::HTTPRequest;

bool RequestCheck::isMethodOK(const String& method, HTTPServerRequest& request, HTTPServerResponse& response)
{
    if (request.getMethod() == method) {
        return true;
    }
    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_METHOD_NOT_ALLOWED);

    Object out;
    out.set("error", "Method Not Allowed ");
    std::stringstream os;
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());
    return false;
}

void UnknownRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    //Log_Debug(m_logger) << request;
    (void)request;
    Log_Error(m_logger) << "Unknown Request";
    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_NOT_FOUND);

    Object out;
    out.set("error", "URI Not find");
    std::stringstream os;
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());

    //Log_Debug(m_logger) << response;
}

void FileRequesterHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    //Log_Debug(m_logger) << request;
    (void)request;
    Log_Error(m_logger) << "FileRequesterHandler" << m_root_path + request.getURI();

    String fullpath = m_root_path + request.getURI();
    if (swupdate::utl::fileExists(fullpath)) {
        response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);
        response.setChunkedTransferEncoding(false);
        String uri = request.getURI();
        if (fullpath.find(".html") != String::npos) {
            response.setContentType("text/html");
        }
        else if (fullpath.find(".js") != String::npos) {
            response.setContentType("text/javascript");
        }
        else if (fullpath.find(".css") != String::npos) {
            response.setContentType("text/css");
        }
        else if (fullpath.find(".ico") != String::npos) {
            response.setContentType("image/x-icon");
        }
        else if (fullpath.find(".svg") != String::npos) {
            response.setContentType("image/svg+xml");
        }
        else {
            response.setContentType("text/html");
            uri = "index.html";
        }
        std::ostream& ostr = response.send();

        String html = "";

        InfoL << uri;
        std::ifstream is(m_root_path + uri, std::ifstream::in);
        if (is) {
            // get length of file:
            is.seekg(0, is.end);
            Int32 length = is.tellg();
            is.seekg(0, is.beg);
            char* buffer = new char[length];
            std::cout << "Reading " << length << " characters... ";
            // read data as a block:
            is.read(buffer, length);
            if (is)
                std::cout << "all characters read successfully.";
            else
                std::cout << "error: only " << is.gcount() << " could be read";
            is.close();

            html.assign(buffer, length);
            delete[] buffer;
        }

        ostr << html.c_str();
    }
    else {
        Object out;
        out.set("error", "URI Not find");
        std::stringstream os;
        out.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }

    //Log_Debug(m_logger) << response;
}

void UpgradeRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    if (isMethodOK(HTTPRequest::HTTP_POST, request, response)) {
        std::ostringstream jsonStr;
        StreamCopier::copyStream(request.stream(), jsonStr);

        // daUpgradeStart() doesn't do any block action
        auto upgradeStartOutput = m_providerPtr->daUpgradeStart(jsonStr.str()).get();

        response.setStatusAndReason(upgradeStartOutput.status);
        std::stringstream os;
        upgradeStartOutput.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }
}

void ResultRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    if (isMethodOK(HTTPRequest::HTTP_GET, request, response)) {
        auto getResultOutput = m_providerPtr->daGetResult().get();

        response.setStatusAndReason(getResultOutput.status);

        std::stringstream os;
        getResultOutput.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.setStatusAndReason(getResultOutput.status);

        response.sendBuffer(os.str().c_str(), os.str().length());
    }
}
}  // namespace recovery
}  // namespace bsw
}  // namespace bosch