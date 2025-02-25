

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

/// @file         examples/linux/test_httpclient.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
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

/// @file         src/app/otaclient/main.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include <algorithm>

#include <iostream>
#include <sstream>
#include <thread>

#include <atomic>

#include "logger.hpp"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "executable.hpp"

#include "Poco/Net/HTTPClientSession.h"
#include "Poco/Net/HTTPRequest.h"
#include "Poco/Net/HTTPResponse.h"
#include "Poco/Net/HTTPCredentials.h"
#include "Poco/StreamCopier.h"
#include "Poco/NullStream.h"
#include "Poco/Path.h"
#include "Poco/URI.h"
#include "Poco/Exception.h"
#include "Poco/ActiveMethod.h"
#include "Poco/ActiveResult.h"
#include "Poco/JSON/Parser.h"

using Poco::Exception;
using Poco::Path;
using Poco::StreamCopier;
using Poco::URI;
using Poco::Net::HTTPClientSession;
using Poco::Net::HTTPMessage;
using Poco::Net::HTTPRequest;
using Poco::Net::HTTPResponse;

using Poco::ActiveMethod;
using Poco::ActiveResult;

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

namespace Executable
{
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}  // namespace Executable

class CMDHandler
{
public:
    struct RequestArgs
    {
        URI uri{"http://127.0.0.1:20003"};
    };

    CMDHandler()
        : readyRequest(this, &CMDHandler::readyRequestImp)
        , getinfoRequest(this, &CMDHandler::getinfoRequestImp)
        , ecuupgradeRequest(this, &CMDHandler::ecuupgradeRequestImp)
        , ecuupgraderesultRequest(this, &CMDHandler::ecuupgraderesultRequestImp)
    {
    }

    ActiveMethod<int, RequestArgs, CMDHandler> readyRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> getinfoRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> ecuupgradeRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> ecuupgraderesultRequest;

private:
    // 一、	查询ECU信息
    int readyRequestImp(const RequestArgs& args)
    {
        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_GET, "/ready", HTTPMessage::HTTP_1_1);
        HTTPResponse response;
        doGetRequest(session, request, response);
        this_thread::sleep_for(chrono::seconds(5));
        return 0;
    };
    // 四、	检测adcc环境状态
    int getinfoRequestImp(const RequestArgs& args)
    {
        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_GET, "/getinfo?dev=adcc", HTTPMessage::HTTP_1_1);
        HTTPResponse response;
        doGetRequest(session, request, response);
        return 0;
    };

    // 二、	升级ECU
    int ecuupgradeRequestImp(const RequestArgs& args)
    {
        Poco::JSON::Object bodyObj;
        bodyObj.set("config", "/update");

        std::ostringstream ss;
        bodyObj.stringify(ss);

        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_POST, "/ecuupgrade?dev=adcc", HTTPMessage::HTTP_1_1);
        request.setContentType("application/json");
        HTTPResponse response;
        doPostRequest(session, request, response, ss.str());
        return 0;
    };

    // 三、	查询ECU升级结果
    int ecuupgraderesultRequestImp(const RequestArgs& args)
    {
        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_GET, "/ecuupgraderesult?dev=adcc", HTTPMessage::HTTP_1_1);
        HTTPResponse response;
        doGetRequest(session, request, response);
        return 0;
    };

    bool doPostRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request, Poco::Net::HTTPResponse& response, std::string body)
    {
        try {
            TraceL << request.getMethod() << " http://" << session.getHost() << ":" << session.getPort() << request.getURI() << std::endl;
            session.sendRequest(request) << body;
            std::istream& rs = session.receiveResponse(response);
            WarnL << "Respone:" << std::endl;
            WarnL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
            StreamCopier::copyStream(rs, std::cout);
            std::cout << std::endl;
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }
        return true;
    }

    bool doGetRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request, Poco::Net::HTTPResponse& response)
    {
        try {
            TraceL << request.getMethod() << " http://" << session.getHost() << ":" << session.getPort() << request.getURI() << std::endl;
            session.sendRequest(request);
            std::istream& rs = session.receiveResponse(response);
            WarnL << "Respone:" << std::endl;
            WarnL << "Code:" << response.getStatus() << " Reason:" << response.getReason() << std::endl;
            StreamCopier::copyStream(rs, std::cout);
            std::cout << std::endl;
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }
        return true;
    }
};

int main(int argc, char* argv[])
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("ConsoleChannel", LogLevel::LInfo);
    Logger::get()->add(logChannel);
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    string cmd_line;
    while (Executable::stopMain.load() == false && cin.good()) {
        InfoL << "1.检测adcc环境状态		/ready" << endl;
        InfoL << "2.查询ECU信息			/getinfo?dev=adcc" << endl;
        InfoL << "3.升级ECU				/ecuupgrade?dev=adcc" << endl;
        InfoL << "4.查询ECU升级结果		/ecuupgraderesult?dev=adcc" << endl;
        InfoL << "0.退出" << endl;

        DebugL << "> please input action number:" << endl;
        try {
            cout << "> ";
            getline(cin, cmd_line);
            CMDHandler req;
            CMDHandler::RequestArgs args;

            if (cmd_line == "1") {
                ActiveResult<int> result = req.readyRequest(args);
                while (!result.available()) {
                    result.tryWait(250);
                    cout << "." << flush;
                }
            }
            else if (cmd_line == "2") {
                ActiveResult<int> result = req.getinfoRequest(args);
                while (!result.available()) {
                    result.tryWait(250);
                    cout << "." << flush;
                }
            }
            else if (cmd_line == "3") {
                ActiveResult<int> result = req.ecuupgradeRequest(args);
                while (!result.available()) {
                    result.tryWait(250);
                    cout << "." << flush;
                }
            }
            else if (cmd_line == "4") {
                ActiveResult<int> result = req.ecuupgraderesultRequest(args);
                while (!result.available()) {
                    result.tryWait(250);
                    cout << "." << flush;
                }
            }
            else if (cmd_line == "0") {
                Executable::stopMain = true;
            }
            else {
                ErrorL << "Action error" << std::endl;
            }
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }

        std::cout << "\n---------------------------------------------------------------" << std::endl;
    }
    return (0);
}