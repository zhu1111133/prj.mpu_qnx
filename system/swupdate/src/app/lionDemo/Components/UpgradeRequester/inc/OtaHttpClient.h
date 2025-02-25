//
// Created by xqu7sgh on 6/21/24.
//
#ifndef SWUPDATE_HTTPCLIENT_H
#define SWUPDATE_HTTPCLIENT_H

#include <iostream>
#include <sstream>
#include <thread>

#include <atomic>

#include "logger.hpp"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "lion_ota_oemUpgrade_if.h"

#include "poco/poco_net_includes.hpp"
#include "poco/poco_foundation_includes.hpp"
#include "poco/poco_json_includes.hpp"

#include "jsonHelper.hpp"
#include "errorcode.hpp"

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

namespace bosch
{
namespace bsw
{
namespace lionliteapp
{
using swupdate::com::ErrorCode;

class OtaHttpClient
{
public:
    class RequestArgs
    {
    public:
        URI uri{"http://127.0.0.1:20003"};
        ADM_SYSI4UCL_OEM_ECU_ID_T ecuId{0,0,0,0};

        Int32 notifyResult{-1};
        Int32 did{-1};
    };
    class UpGradeRequestArgs : public RequestArgs
    {
    public:
        String imagePath{""};
        String rsaPath{""};
    };

    struct ResponseData
    {
        ResponseData()
            : code{ErrorCode::ServiceNotReady}
        {
        }
        std::stringstream stream;
        ErrorCode code;
    };

    OtaHttpClient()
        :
        readyRequest(this, &OtaHttpClient::readyRequestImp),
        getinfoRequest(this, &OtaHttpClient::getinfoRequestImp),
        getUpgradeProcessRequest(this, &OtaHttpClient::getUpgradeProcessRequestImp),
        getUpgradeResultRequest(this, &OtaHttpClient::getUpgradeResultRequestImp),
        doUpgradeRequest(this, &OtaHttpClient::doUpgradeRequestImp),
        getCurrentSlotRequest(this, &OtaHttpClient::getCurrentSlotRequestImp),
        setChangeSectionSlotRequest(this, &OtaHttpClient::setChangeSectionSlotRequestImp),
        updateAndRebootRequest(this, &OtaHttpClient::updateAndRebootRequestImp),
        notifyResultRequest(this, &OtaHttpClient::notifyResultRequestImp)
    {
    }

    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> readyRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> getinfoRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> getUpgradeProcessRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> getUpgradeResultRequest;
    ActiveMethod<ResponseData, UpGradeRequestArgs, OtaHttpClient> doUpgradeRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> getCurrentSlotRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> setChangeSectionSlotRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> updateAndRebootRequest;
    ActiveMethod<ResponseData, RequestArgs, OtaHttpClient> notifyResultRequest;

    inline const char* logComponentName() const { return "OtaHttpClient"; }
private:
    // 一、	检测adcc环境状态
    ResponseData readyRequestImp(const RequestArgs& args);
    // 四、	查询ECU信息
    ResponseData getinfoRequestImp(const RequestArgs& args);
    // 二、	升级ECU
    ResponseData doUpgradeRequestImp(const UpGradeRequestArgs &args);

    // 二、查询ECU升级进度
    ResponseData getUpgradeProcessRequestImp(const RequestArgs &args);
    // 三、	查询ECU升级结果
    ResponseData getUpgradeResultRequestImp(const RequestArgs &args);
    // ResponseData ecuupgraderesultRequestImp(const RequestArgs &args);

    // 五、	查询ECU当前处于哪个SLOT 0:A_SLOT,1:B_SLOT,other:Failed
    ResponseData getCurrentSlotRequestImp(const RequestArgs &args);

    // 六、	设置切换分区标志位
    ResponseData setChangeSectionSlotRequestImp(const RequestArgs &args);

    // 七、	重启切换分区
    ResponseData updateAndRebootRequestImp(const RequestArgs &args);

    ResponseData notifyResultRequestImp(const RequestArgs &args);

    bool doGetRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request, Poco::Net::HTTPResponse& response);

    bool doPostRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request, Poco::Net::HTTPResponse& response, std::string body);
    ResponseData executeRequest(Poco::Net::HTTPClientSession& session, Poco::Net::HTTPRequest& request);
};
}  // namespace lionliteapp
}  // namespace bsw
}  // namespace bosch

#endif  //SWUPDATE_HTTPCLIENT_H
