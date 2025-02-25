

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

/// @file         examples/adapter-autosar/test_ucmm_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <cstdlib>
#include "Poco/URI.h"
#include "Poco/Net/HTTPClientSession.h"
#include "Poco/Net/HTTPRequest.h"
#include "Poco/Net/HTTPResponse.h"
#include "Poco/StreamCopier.h"
#include <iostream>
#include <string>


int main()
{
    const char*  envVarName = "SOCK";
    const char*  envVarValue = "/sock4";
    int result = setenv(envVarName, envVarValue, 1);
    if (result == 0) {
        try {
            // 设置请求的URL
            Poco::URI uri("http://127.0.0.1:20003/ecuupgrade?dev=adcc");

            // 创建HTTP客户端会话
            Poco::Net::HTTPClientSession session(uri.getHost(), uri.getPort());

            // 设置请求路径
            std::string path(uri.getPathAndQuery());

            // 创建HTTP请求
            Poco::Net::HTTPRequest request(Poco::Net::HTTPRequest::HTTP_POST, path);
            request.setContentType("application/json");

            // 设置请求体数据
            std::string jsonData = "{\"cdts\":[], \"config\":\"/cache/update/update.zip\", \"rsa\":\"/cache/update/update.rsa\" }";
            request.setContentLength(jsonData.length());

            // 发送请求
            std::ostream& os = session.sendRequest(request);
            os << jsonData;

            // 获取响应
            Poco::Net::HTTPResponse response;
            std::istream& is = session.receiveResponse(response);

            // 读取响应内容
            std::string responseData;
            Poco::StreamCopier::copyToString(is, responseData);

            // 打印响应
            std::cout << "Response Status: " << response.getStatus() << std::endl;
            std::cout << "Response Content: " << responseData << std::endl;
        }
        catch (Poco::Exception& ex) {
            std::cerr << "Error: " << ex.displayText() << std::endl;
            return 1;
        }
    } else {
        std::cerr << "Error: export SOCK=/sock4 failed!" << std::endl;
    }

    return 0;
}
