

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

/// @file         examples/linux/test_ota_debug_tool.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include "typesdefine.hpp"

#include "Poco/Net/DatagramSocket.h"
#include "Poco/Net/SocketAddress.h"
#include "Poco/Timestamp.h"
#include "Poco/DateTimeFormatter.h"

#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"
#include "filechannel.hpp"
#include "serialzers.hpp"
#include "event.hpp"
#include "jsonpersistence.hpp"
#include <cstdlib>
#include "Poco/URI.h"
#include "Poco/Net/HTTPClientSession.h"
#include "Poco/Net/HTTPRequest.h"
#include "Poco/Net/HTTPResponse.h"
#include "Poco/StreamCopier.h"
#include <iostream>
#include <string>
#include "fileUtility.hpp"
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
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

using bosch::bsw::swupdate::com::SeqId;
using DatagramSocket = Poco::Net::DatagramSocket;
using SocketAddress = Poco::Net::SocketAddress;
using Timespan = Poco::Timespan;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;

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
        , ecuupgradeFinishRequest(this, &CMDHandler::ecuupgradeFinishRequestImp)
        , ecuupgradeDetailRequest(this, &CMDHandler::ecuupgradeDetailRequestImp)
    {
    }

    bool doPostRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request, Poco::Net::HTTPResponse& response, std::string body)
    {
        try {
            TraceL << request.getMethod() << " http://" << session.getHost() << ":" << session.getPort() << request.getURI() << std::endl;
            session.sendRequest(request) << body;
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }
        return true;
    }

    bool doGetRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request, Poco::Net::HTTPResponse& response)
    {
        bool ret = false;
        try {
            TraceL << request.getMethod() << " http://" << session.getHost() << ":" << session.getPort() << request.getURI() << std::endl;
            session.sendRequest(request);
            ret = (response.getStatus() == HTTPResponse::HTTPStatus::HTTP_OK);
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }
        return ret;
    }

    ActiveMethod<int, RequestArgs, CMDHandler> readyRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> getinfoRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> ecuupgradeRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> ecuupgraderesultRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> ecuupgradeFinishRequest;
    ActiveMethod<int, RequestArgs, CMDHandler> ecuupgradeDetailRequest;

private:
    // 一、	检测ADCC环境
    int readyRequestImp(const RequestArgs& args)
    {
        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_GET, "/ready", HTTPMessage::HTTP_1_1);
        HTTPResponse response;
        while (!doGetRequest(session, request, response)) {
            this_thread::sleep_for(chrono::seconds(5));
        }
        return 0;
    };
    // 四、	查询ECU信息
    int getinfoRequestImp(const RequestArgs& args)
    {
        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_GET, "/getinfo?dev=adcc", HTTPMessage::HTTP_1_1);
        HTTPResponse response;
        if (doGetRequest(session, request, response)) {
            std::istream& rs = session.receiveResponse(response);
            StreamCopier::copyStream(rs, std::cout);
            std::cout << std::endl;
        }
        else {
            ErrorL << "获取ECU信息";
        }

        if (response.getStatus() == HTTPResponse::HTTPStatus::HTTP_OK) {
            return 0;
        }
        return -1;
    };

    // 二、	升级ECU
    int ecuupgradeRequestImp(const RequestArgs& args)
    {
        Poco::JSON::Object bodyObj;
        bodyObj.set("config", "/cache/update/update.zip");
        bodyObj.set("rsa", "/cache/update/update.rsa");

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
        std::istream& rs = session.receiveResponse(response);
        StreamCopier::copyStream(rs, std::cout);

        std::cout << std::endl;
        return 0;
    };

    // 通知机器重启
    int ecuupgradeFinishRequestImp(const RequestArgs& args)
    {
        Poco::JSON::Object bodyObj;

        Poco::JSON::Array eventArray;  // 创建一个数组
        eventArray.add("cleardtc");    // 向数组中添加元素

        bodyObj.set("event", eventArray);  // 将数组添加到根 JSON 对象

        std::ostringstream ss;
        bodyObj.stringify(ss);

        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_POST, "/ecuupgradefinish", HTTPMessage::HTTP_1_1);
        request.setContentType("application/json");
        HTTPResponse response;
        doPostRequest(session, request, response, ss.str());
        return 0;
    };

    int ecuupgradeDetailRequestImp(const RequestArgs& args)
    {
        Poco::JSON::Object bodyObj;

        bodyObj.set("action", "read");
        bodyObj.set("value", "result");

        std::ostringstream ss;
        bodyObj.stringify(ss);

        HTTPClientSession session(args.uri.getHost(), args.uri.getPort());
        HTTPRequest request(HTTPRequest::HTTP_POST, "/debug", HTTPMessage::HTTP_1_1);
        request.setContentType("application/json");
        HTTPResponse response;
        doPostRequest(session, request, response, ss.str());

        std::istream& rs = session.receiveResponse(response);
        StreamCopier::copyStream(rs, std::cout);
        return 0;
    };
};

int main()
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("ConsoleChannel", LogLevel::LInfo);
    Logger::get()->add(logChannel);
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    Persistence::Ptr otaClientPer = std::make_shared<JsonPersistence>(String("/cache/update/bsw/persist/ota.db"));

    std::string cmd_line;

    bool debug = false;

    while (cin.good() && Executable::stopMain.load() == false) {
        InfoL << "1.切换检查车辆条件检测" << endl;
        InfoL << "2.切换升级后不删除包功能" << endl;
        InfoL << "3.触发升级" << endl;
        InfoL << "4.查看升级结果" << endl;
        InfoL << "5.重启设备" << endl;

        if (debug) {
            InfoL << "7.跳过签名校验" << endl;
            InfoL << "8.手动切换AB面" << endl;
            InfoL << "9.只升级app_1,需要把app_1 放到master soc的 /cache/update/app_1" << endl;
            InfoL << "10.只升级app_2,需要把app_2 放到slave soc的 /cache/update/app_2" << endl;
            InfoL << "11.只升级app_3,需要把app_3 放到slave soc的 /cache/update/app_3" << endl;
        }
        else {
            InfoL << "6.隐藏功能" << endl;
        }
        InfoL << "0.退出" << endl;

        DebugL << "> 请输入你的选择:" << endl;
        try {
            CMDHandler req;
            CMDHandler::RequestArgs args;

            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                const String FLAG{"SkipCheckVehicleConditionForTestField"};

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));
                if (value) {
                    otaClientPer->StoreValue(FLAG, static_cast<UInt16>(0));
                    WarnL << "修改为: 不能跳过车辆检查,必须有车速,挡位(重启设备后生效)" << endl;
                }
                else {
                    otaClientPer->StoreValue(FLAG, static_cast<UInt16>(1));
                    WarnL << "修改为:跳过车辆检查(重启设备后生效)" << endl;
                }
                WarnL << "如果需要切换，请继续输入1" << endl;
            }
            if (cmd_line == "2") {
                const String FLAG{"AutoDeletePackage"};

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));
                if (value) {
                    otaClientPer->StoreValue(FLAG, static_cast<UInt16>(0));
                    WarnL << "修改为: 不删除升级包" << endl;
                }
                else {
                    otaClientPer->StoreValue(FLAG, static_cast<UInt16>(1));
                    WarnL << "修改为:删除升级包" << endl;
                }
                WarnL << "如果需要切换，请继续输入2" << endl;
            }
            else if (cmd_line == "3") {
                const char* envVarName = "SOCK";
                const char* envVarValue = "/sock4";
                int result = setenv(envVarName, envVarValue, 1);
                InfoL << "设置环境 /sock4";
                if (result == 0) {
                    InfoL << "检查是否具备升级的条件 ";

                    if (!fileExists("/cache/update/update.zip")) {
                        ErrorL << "升级包没有找到/cache/update/update.zip";
                        continue;
                    }

                    if (!fileExists("/cache/update/update.rsa")) {
                        ErrorL << "签名文件没有找到/cache/update/update.rsa";
                        continue;
                    }

                    ActiveResult<int> resultready = req.readyRequest(args);
                    while (!resultready.available()) {
                        resultready.tryWait(500);
                        cout << "." << flush;
                    }
                    cout << endl;

                    ActiveResult<int> resultecuupgrade = req.ecuupgraderesultRequest(args);
                    while (!resultecuupgrade.available()) {
                        resultecuupgrade.tryWait(250);
                        cout << "." << flush;
                    }
                    cout << endl;
                    InfoL << "已经具备升级条件，准备升级..";

                    InfoL << "查询版本信息:";
                    ActiveResult<int> resulttinfo = req.getinfoRequest(args);
                    while (!resulttinfo.available()) {
                        resulttinfo.tryWait(250);
                        cout << "." << flush;
                    }

                    InfoL << "触发升级";
                    ActiveResult<int> resulttrigger = req.ecuupgradeRequest(args);
                    while (!resulttrigger.available()) {
                        resulttrigger.tryWait(250);
                        cout << "." << flush;
                    }
                }
            }
            else if (cmd_line == "4") {
                while (!Executable::stopMain) {
                    ActiveResult<int> resultDetail = req.ecuupgradeDetailRequest(args);
                    while (!resultDetail.available()) {
                        resultDetail.tryWait(250);
                        cout << "." << flush;
                    }
                    sleep(5);
                }
            }
            else if (cmd_line == "5") {
                InfoL << "触发重启";
                ActiveResult<int> resultfinish = req.ecuupgradeFinishRequest(args);
                while (!resultfinish.available()) {
                    resultfinish.tryWait(250);
                    cout << "." << flush;
                }
            }
            else if (cmd_line == "6") {
                string password;
                WarnL << "请输入密码:";

                getline(cin, password);

                if (password == "esw5ota") {
                    InfoL << "密码正确";
                    debug = true;
                }
                else {
                    ErrorL << "密码错误";
                    ErrorL << "--------------------------------";
                    ErrorL << "不让你知道肯定是有理由的(*^_^*)";
                    ErrorL << "--------------------------------";
                }
            }
            else if (cmd_line == "7") {
                const String FLAG{"SecurityCheckSwitchFlagField"};

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));
                if (value) {
                    otaClientPer->StoreValue(FLAG, static_cast<UInt16>(0));
                    WarnL << "修改为: 跳过签名校验，可以不用放rsa文件(重启设备后生效)" << endl;
                }
                else {
                    otaClientPer->StoreValue(FLAG, static_cast<UInt16>(1));
                    WarnL << "修改为:不能跳过签名校验(重启设备后生效)" << endl;
                }
                WarnL << "如果需要切换，请继续输入6" << endl;
            }
            else if (cmd_line == "0") {
                return 0;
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

    std::cout << "Main: Stopped!" << std::endl;
    return (0);
}  //main