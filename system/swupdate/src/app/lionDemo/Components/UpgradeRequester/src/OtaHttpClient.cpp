//
// Created by xqu7sgh on 6/21/24.
//

#include "OtaHttpClient.h"
#include <iostream>
#include <iomanip>
#include <sstream>

namespace bosch
{
namespace bsw
{
namespace lionliteapp
{
OtaHttpClient::ResponseData OtaHttpClient::executeRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request)
{
    ResponseData data{};
    Poco::Net::HTTPResponse response;
    if (doGetRequest(session, request, response)) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
        else if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_INTERNAL_SERVER_ERROR) {
            data.code = ErrorCode::ServiceNotReady;
        }
        else {
            ErrorL << "http code is not 200 or 500";
            data.code = ErrorCode::ServiceNotReady;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }
    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::readyRequestImp(const OtaHttpClient::RequestArgs& args)
{
    STUB;
    ResponseData data{};
    Poco::Net::HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    Poco::Net::HTTPRequest request(Poco::Net::HTTPRequest::HTTP_GET, "/ready", Poco::Net::HTTPMessage::HTTP_1_1);
    return executeRequest(session, request);
}

OtaHttpClient::ResponseData OtaHttpClient::getinfoRequestImp(const OtaHttpClient::RequestArgs& args)
{
    STUB;
    ResponseData data{};
    Poco::Net::HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    std::stringstream ss;
    ss << "0x" << std::setfill('0') << std::setw(4) << std::uppercase << std::hex << args.did;
    Poco::Net::HTTPRequest request(Poco::Net::HTTPRequest::HTTP_GET, "/didread?didkey=" + ss.str(), Poco::Net::HTTPMessage::HTTP_1_1);
    return executeRequest(session, request);
}

OtaHttpClient::ResponseData OtaHttpClient::doUpgradeRequestImp(const OtaHttpClient::UpGradeRequestArgs& args)
{
    STUB;
    ResponseData data{};
    String imagePath = args.imagePath;
    String rsaPath = args.rsaPath;
    Poco::JSON::Object bodyObj;
    // bodyObj.set("config", "/update");
    bodyObj.set("request_id", args.ecuId.requestId);
    bodyObj.set("response_id", args.ecuId.responseId);
    bodyObj.set("function_id", args.ecuId.functionId);
    bodyObj.set("sw_did", args.ecuId.swDid);
    bodyObj.set("image_path", imagePath);
    bodyObj.set("rsa_path", rsaPath);

    std::ostringstream ss;
    bodyObj.stringify(ss);

    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_POST, "/ecuupgrade", HTTPMessage::HTTP_1_1);
    request.setContentType("application/json");
    HTTPResponse response;

    if (doPostRequest(session, request, response, ss.str())) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::setChangeSectionSlotRequestImp(const OtaHttpClient::RequestArgs& args)
{
    STUB;
    ResponseData data{};
    Poco::JSON::Object bodyObj;
    bodyObj.set("config", "/update");

    std::ostringstream ss;
    bodyObj.stringify(ss);
    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_POST, "/sectionslotchange", HTTPMessage::HTTP_1_1);
    HTTPResponse response;
    if (doPostRequest(session, request, response, ss.str())) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::updateAndRebootRequestImp(const OtaHttpClient::RequestArgs& args)
{
    STUB;
    ResponseData data{};
    Poco::JSON::Object bodyObj;
    // bodyObj.set("config", "/update");

    std::ostringstream ss;
    bodyObj.stringify(ss);
    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_POST, "/reboot", HTTPMessage::HTTP_1_1);
    HTTPResponse response;
    if (doPostRequest(session, request, response, ss.str())) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::notifyResultRequestImp(const OtaHttpClient::RequestArgs& args)
{
    STUB;
    ResponseData data{};
    Poco::JSON::Object bodyObj;
    bodyObj.set("notify_result", args.notifyResult);

    std::ostringstream ss;
    bodyObj.stringify(ss);
    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_POST, "/notifyresult", HTTPMessage::HTTP_1_1);
    HTTPResponse response;
    if (doPostRequest(session, request, response, ss.str())) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::getUpgradeProcessRequestImp(const OtaHttpClient::RequestArgs& args)
{
    //STUB;
    ResponseData data{};
    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_GET, "/upgradeprogressget", HTTPMessage::HTTP_1_1);
    HTTPResponse response;
    if (doGetRequest(session, request, response)) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::getUpgradeResultRequestImp(const OtaHttpClient::RequestArgs& args)
{
    //STUB;
    ResponseData data{};
    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_GET, "/upgraderesultget", HTTPMessage::HTTP_1_1);
    HTTPResponse response;
    if (doGetRequest(session, request, response)) {
        std::istream& rs = session.receiveResponse(response);
        // InfoL << "Response:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

OtaHttpClient::ResponseData OtaHttpClient::getCurrentSlotRequestImp(const OtaHttpClient::RequestArgs& args)
{
    STUB;
    ResponseData data{};
    HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
    HTTPRequest request(HTTPRequest::HTTP_GET, "/currentslotget", HTTPMessage::HTTP_1_1);
    HTTPResponse response;
    if (doGetRequest(session, request, response)) {
        std::istream& rs = session.receiveResponse(response);
        InfoL << "Response:" << std::endl;
        InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        Poco::StreamCopier::copyStream(rs, data.stream);

        if (response.getStatus() == Poco::Net::HTTPResponse::HTTPStatus::HTTP_OK) {
            data.code = ErrorCode::Ok;
        }
    }
    else {
        data.code = ErrorCode::ConnectionRefused;
    }

    return data;
}

bool OtaHttpClient::doPostRequest(HTTPClientSession& session,
                                  HTTPRequest& request,
                                  HTTPResponse& response,
                                  std::string body)
{
    std::ignore = response;
    //STUB;
    try {
        //TraceL << request.getMethod() << " http://" << session.getHost() << ":" << session.getPort()
        //       << request.getURI() << std::endl;
        session.sendRequest(request) << body;
        // std::istream &rs = session.receiveResponse(response);
        // InfoL << "Respone:" << std::endl;
        // InfoL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
        // StreamCopier::copyStream(rs, std::cout);
        // std::cout << std::endl;
    }
    catch (std::exception& ex) {
        ErrorL << ex.what() << endl;
    }
    return true;
}

bool OtaHttpClient::doGetRequest(HTTPClientSession& session, HTTPRequest& request, HTTPResponse& response)
{
    std::ignore = response;
    //STUB;
    try {
        //TraceL << request.getMethod() << " http://" << session.getHost() << ":" << session.getPort()
        //       << request.getURI() << std::endl;
        session.sendRequest(request);
    }
    catch (std::exception& ex) {
        ErrorL << ex.what() << endl;
        return false;
    }
    return true;
}

}  // namespace lionliteapp
}  // namespace bsw
}  // namespace bosch