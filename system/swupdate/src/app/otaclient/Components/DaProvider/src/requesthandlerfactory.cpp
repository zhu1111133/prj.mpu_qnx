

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

#include "requesthandlerfactory.hpp"
#include "jsonHelper.hpp"
#include "message_da.hpp"
#include <ostream>

using Poco::StreamCopier;
using Poco::Net::HTTPServerRequest;
using Poco::Net::HTTPServerResponse;

namespace
{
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
    out << "Reason: " << response.getReason() << "\n";
    return out.str();
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using Poco::StreamCopier;
using Poco::Dynamic::Var;
using Poco::JSON::Array;
using Poco::JSON::Object;
using Poco::JSON::ParseHandler;
using Poco::JSON::Parser;
using Poco::Net::HTTPRequest;

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
bool RequestCheck::isDeviceParamOK(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    const URI uri{"http://" + request.getHost() + request.getURI()};
    URI::QueryParameters parameters = uri.getQueryParameters();
    std::string devName;
    for (auto& it : parameters) {
        if (it.first == "dev") {
            devName = it.second;
            break;
        }
    }
    if (devName == "adcc") {
        return true;
    }

    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);
    Object out;
    std::ignore = out.set("error", "The request device name is error ");
    std::stringstream os;
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());

    return false;
}
bool RequestCheck::isMethodOK(const String& method, HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    if (request.getMethod() == method) {
        return true;
    }
    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_METHOD_NOT_ALLOWED);

    Object out;
    std::ignore = out.set("error", "Method Not Allowed ");
    std::stringstream os;
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());
    return false;
}

void FinishRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_POST, request, response)) {
        std::ostringstream buff;
        std::ignore = StreamCopier::copyStream(request.stream(), buff);
        Log_Info(m_logger) << "\n"
                           << buff.str();

        const Var result = swupdate::util::json::parse(buff.str());

        /* PRQA S 3401 EOF #RB_DEVIATION_PJ-W3_qacpp_3401 */
        if (result.type() == typeid(Object::Ptr)) {
            Object::Ptr object_ptr = swupdate::util::json::extract(result);

            Array::Ptr event = swupdate::util::json::getArray(object_ptr, "event");
            if (!event.isNull()) {
                String action = swupdate::util::json::toString(event->get(0));
                Log_Info(m_logger) << action;
                ActionVectorType actionVectorType;
                if (action == "cleardtc") {
                    actionVectorType.push_back(FinishAction::kCleanDTC);
                }
                const NotifyFinishOutput out = m_providerPtr->daNotifyFinish(actionVectorType).get(); /*PRQA S 0469 ++*/
                response.setStatusAndReason(out.status);
                std::stringstream os;
                out.data.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
            }
            else {
                Log_Error(m_logger) << "JsonCheck Check failed.not contain event ";
                response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);

                Object out;
                std::ignore = out.set("error", "JsonCheck Check failed.not contain event");
                std::stringstream os;
                out.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
            }
        }
        else {
            Log_Error(m_logger) << "JsonCheck Check failed.Body is not json ";
            response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_OK);

            Object out;
            std::ignore = out.set("error", "JsonCheck Check failed.Body is not json ");
            std::stringstream os;
            out.stringify(os);
            response.setChunkedTransferEncoding(false);
            response.setContentType("application/json");
            response.sendBuffer(os.str().data(), os.str().length());
        }
    }

    Log_Debug(m_logger) << toString(response);
}

void ReadyRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_GET, request, response)) {
        const GetReadyOutput out = m_providerPtr->daGetReady().get(); /*PRQA S 0469 ++*/

        response.setStatusAndReason(out.status);
        std::stringstream os;
        out.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }
    Log_Debug(m_logger) << toString(response);
}

void ResultRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Trace(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_GET, request, response)) {
        const GetResultOutput out = m_providerPtr->daGetResult().get(); /*PRQA S 0469 ++*/

        response.setStatusAndReason(out.status);

        std::stringstream os;
        out.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.setStatusAndReason(out.status);

        response.sendBuffer(os.str().c_str(), os.str().length());
    }
    Log_Trace(m_logger) << toString(response);
}

void UnknownRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    std::ignore = request;
    Log_Error(m_logger) << "Unknown Request";
    response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_NOT_FOUND);

    Object out;
    std::ignore = out.set("error", "URI Not find");
    std::stringstream os;
    out.stringify(os);
    response.setChunkedTransferEncoding(false);
    response.setContentType("application/json");
    response.sendBuffer(os.str().data(), os.str().length());

    Log_Debug(m_logger) << toString(response);
}

void UpgradeRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_POST, request, response)) {
        // read json body
        std::ostringstream jsonStr;
        std::ignore = StreamCopier::copyStream(request.stream(), jsonStr);
        Log_Info(m_logger) << "\n"
                           << jsonStr.str();

        // check json format
        String jsonErrorMsg;
        Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.str()));
        if (!objectPtr.isNull()) {
            std::string packagePath = swupdate::util::json::get(objectPtr, "image_path");
            Log_Info(m_logger) << "image_path: " << packagePath;
            std::string rsaPath = swupdate::util::json::get(objectPtr, "rsa_path");
            Log_Info(m_logger) << "rsa_path: " << rsaPath;
            std::string mode = swupdate::util::json::get(objectPtr, "mode");  // mode is optional
            Log_Info(m_logger) << "mode: " << mode;

            if (packagePath.empty()) {
                jsonErrorMsg = "JsonCheck Check failed. package path is empty";
            }
            if (rsaPath.empty()) {
                jsonErrorMsg = "JsonCheck Check failed. rsa path is empty";
            }
            if (jsonErrorMsg.empty()) {
                // daUpgradeStart() doesn't do any block action
                const UpgradeStartOutput out = m_providerPtr->daUpgradeStart(jsonStr.str()).get(); /*PRQA S 0469 ++*/

                response.setStatusAndReason(out.status);
                std::stringstream os;
                out.data.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
            }
            else {
                Log_Error(m_logger) << jsonErrorMsg;
                response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);

                Object out;
                std::ignore = out.set("error", jsonErrorMsg);
                std::stringstream os;
                out.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
            }
        }
        else {
            jsonErrorMsg = "JsonCheck Check failed.body is not json";
            Log_Error(m_logger) << jsonErrorMsg;
            response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);

            Object out;
            std::ignore = out.set("error", jsonErrorMsg);
            std::stringstream os;
            out.stringify(os);
            response.setChunkedTransferEncoding(false);
            response.setContentType("application/json");
            response.sendBuffer(os.str().data(), os.str().length());
        }
    }
    Log_Debug(m_logger) << toString(response);
}

void DidReadRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    if (isMethodOK(HTTPRequest::HTTP_GET, request, response)) {
        const URI uri{"http://" + request.getHost() + request.getURI()};
        URI::QueryParameters parameters = uri.getQueryParameters();
        std::string didKey;
        for (auto& it : parameters) {
            if (it.first == "didkey") {
                didKey = it.second;
                break;
            }
        }
        std::string errorMsg;
        // check didKey valid, example: 0xF190.
        // didKey should be 6 length, and starts with 0x
        if (didKey.length() != 6 || didKey[0] != '0' || didKey[1] != 'x' || !std::all_of(didKey.begin() + 2, didKey.end(), [](char c) -> bool { return std::isxdigit(static_cast<unsigned char>(c)); })) {
            response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);
            Object out;
            errorMsg = std::string("The request did key is error ") + didKey;
            Log_Error(m_logger) << errorMsg;
            std::ignore = out.set("error", errorMsg);
            std::stringstream os;
            out.stringify(os);
            response.setChunkedTransferEncoding(false);
            response.setContentType("application/json");
            response.sendBuffer(os.str().data(), os.str().length());
        }
        else {
            // convert didKey to number
            UInt16 didKeyHex{0};
            try {
                didKeyHex = static_cast<UInt16>(std::stoi(didKey, nullptr, 16));
            }
            catch (const std::exception& ex) {
                Log_Error(m_logger) << "invalid didkey, convert exception: " << ex.what();
                response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);
                Object out;
                std::ignore = out.set("error", "The request did key is error ");
                std::stringstream os;
                out.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
                Log_Debug(m_logger) << toString(response);
                return;
            }
            const DidReadOutput out = m_providerPtr->daDidRead(didKeyHex).get(); /*PRQA S 0469 ++*/
            response.setStatusAndReason(out.status);
            std::stringstream os;
            out.data.stringify(os);
            response.setChunkedTransferEncoding(false);
            response.setContentType("application/json");
            response.sendBuffer(os.str().data(), os.str().length());
        }
    }
    Log_Debug(m_logger) << toString(response);
}

void SlotChangeRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_POST, request, response)) {
        const ChangeBootChainOutput out = m_providerPtr->daChangeBootChain().get(); /*PRQA S 0469 ++*/
        response.setStatusAndReason(out.status);
        std::stringstream os;
        out.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }
    Log_Debug(m_logger) << toString(response);
}

void SlotGetRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_GET, request, response)) {
        const GetActiveBootChainOutput out = m_providerPtr->daGetActiveBootChain().get(); /*PRQA S 0469 ++*/
        response.setStatusAndReason(out.status);
        std::stringstream os;
        out.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }
    Log_Debug(m_logger) << toString(response);
}

void RebootRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_POST, request, response)) {
        const FinishAndRebootOutput out = m_providerPtr->daFinishAndReboot().get(); /*PRQA S 0469 ++*/
        response.setStatusAndReason(out.status);
        std::stringstream os;
        out.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }
    Log_Debug(m_logger) << toString(response);
}

void ProgressGetRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Trace(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_GET, request, response)) {
        const GetProgressOutput out = m_providerPtr->daGetProgress().get(); /*PRQA S 0469 ++*/
        response.setStatusAndReason(out.status);
        std::stringstream os;
        out.data.stringify(os);
        response.setChunkedTransferEncoding(false);
        response.setContentType("application/json");
        response.sendBuffer(os.str().data(), os.str().length());
    }
    Log_Trace(m_logger) << toString(response);
}

void NotifyResultRequestHandler::handleRequest(HTTPServerRequest& request, HTTPServerResponse& response)
{
    STUB;
    Log_Debug(m_logger) << toString(request);
    if (isMethodOK(HTTPRequest::HTTP_POST, request, response)) {
        // read json body
        std::ostringstream jsonStr;
        std::ignore = StreamCopier::copyStream(request.stream(), jsonStr);
        Log_Info(m_logger) << "\n"
                           << jsonStr.str();

        // check json format
        String jsonErrorMsg;
        Object::Ptr objectPtr = swupdate::util::json::extract(swupdate::util::json::parse(jsonStr.str()));
        if (!objectPtr.isNull()) {
            Int16 result = swupdate::util::json::getInt16(objectPtr, "notify_result");
            Log_Info(m_logger) << "notify_result: " << result;

            if (result <= static_cast<Int16>(DaGetResultInd::DaInstallErrorCode::kLastErrorCode)) {
                jsonErrorMsg = "JsonCheck Check failed. Invalid notify_result";
            }
            if (jsonErrorMsg.empty()) {
                const NotifyResultOutput out = m_providerPtr->daNotifyResult(result).get(); /*PRQA S 0469 ++*/
                response.setStatusAndReason(out.status);
                std::stringstream os;
                out.data.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
            }
            else {
                Log_Error(m_logger) << jsonErrorMsg;
                response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);

                Object out;
                std::ignore = out.set("error", jsonErrorMsg);
                std::stringstream os;
                out.stringify(os);
                response.setChunkedTransferEncoding(false);
                response.setContentType("application/json");
                response.sendBuffer(os.str().data(), os.str().length());
            }
        }
        else {
            jsonErrorMsg = "JsonCheck Check failed.body is not json";
            Log_Error(m_logger) << jsonErrorMsg;
            response.setStatusAndReason(Poco::Net::HTTPResponse::HTTP_INTERNAL_SERVER_ERROR);

            Object out;
            std::ignore = out.set("error", jsonErrorMsg);
            std::stringstream os;
            out.stringify(os);
            response.setChunkedTransferEncoding(false);
            response.setContentType("application/json");
            response.sendBuffer(os.str().data(), os.str().length());
        }
    }
    Log_Debug(m_logger) << toString(response);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
