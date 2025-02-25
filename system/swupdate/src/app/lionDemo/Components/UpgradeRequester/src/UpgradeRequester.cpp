//
// Created by xqu7sgh on 6/21/24.
//

#include <memory>
#include <mutex>
#include "version.h"
#include "UpgradeRequester.h"
#include "consolechannel.hpp"
#include "filechannel.hpp"
#include "commonpath.hpp"
#include "logcontextcapturer.hpp"

#include "OtaHttpClient.h"
// #include "debug/debug.h"

using bosch::bsw::Char;
using bosch::bsw::Int16;
using bosch::bsw::Int32;
using bosch::bsw::String;
using bosch::bsw::UInt16;
using bosch::bsw::UInt32;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;

using namespace bosch::bsw::lionliteapp;

namespace
{
inline std::string result2Str(int32_t result)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const std::map<int32_t, std::string> result2StrMap{
        {0, "SUCCEED"},
        {1, "IDLE"},
        {2, "UPGRADING"},
        {3, "WRITEDONE"},
        {4, "BACKUP"},
        {-1, "FAILED"},
        {-2, "PATH_NOT_EXIST"},
        {-3, "PACKAGE_SIGN_FAILED"},
        {-4, "PACKAGE_UNZIP_FAILED"},
        {-5, "SPACE_NOT_ENOUGH"},
        {-6, "SET_PARTITION_FAILED"},
        {-7, "PATCH_FAILED"},
        {-8, "CONDITION_NOT_ENOUGH"},
        {-9, "CONGIF_FAILED"},
        {-10, "INTER_LOGIC_ERROR"},
        {-11, "ENTER_UPGRADE_FAILED"},
        {-12, "PACKAGE_TRANSFER_FAILED"},
        {-13, "ACTIVE_FAILED"},
        {-14, "ROLLBACK_FAILED"},
        {-15, "ROLLBACK_SUCCESS"},
        {-16, "EXIT_UPGRADE_FAILED"},

    };
    const auto& it = result2StrMap.find(result);
    if (it != result2StrMap.end()) {
        return it->second;
    }
    return "Unknown";
}
}  // namespace

namespace bosch
{
namespace bsw
{
namespace lionliteapp
{
ErrorCode UpgradeRequester::init()
{
    STUB;
    if (m_running.load() == true) {
        WarnL << "Already initialized" << std::endl;
        return ErrorCode::Ok;
    }

    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        OtaHttpClient req;
        OtaHttpClient::RequestArgs args;
        UInt32 request_retry_count{0};
        UInt32 retry_count{0};

        do {
            ActiveResult<OtaHttpClient::ResponseData> result = req.readyRequest(args);
            while (!result.available() && (request_retry_count++ < m_MaxRetryCount)) {
                result.tryWait(250);
            }
            if (!result.available()) {
                ErrorL << "Init Failed, " << std::endl;
                return ErrorCode::InitFailed;
            }
            code = result.data().code;
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        } while ((m_running.load() == false) && (retry_count++ < m_MaxRetryCount) && (code != ErrorCode::Ok));

        if (code != ErrorCode::Ok) {
            ErrorL << "Init Failed, " << code << std::endl;
            return ErrorCode::InitFailed;
        }
        m_running.store(true);
        InfoL << "Init Success";

        ADM_SYSI4UCL_OEM_ECU_ID_T ecuId{0, 0, 0, 0};
        getUpgradeProgress(&ecuId, &m_lastProgress);

        if (code == ErrorCode::Ok) {
            m_monitorThread = std::thread(&UpgradeRequester::progressAndResultMonitor, this);
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "init exception: " << ex.what();
        if (code == ErrorCode::Ok) {
            ErrorCode::InitFailed;
        }
        m_running.store(false);
    }

    return code;
}

void UpgradeRequester::progressAndResultMonitor()
{
    InfoL << "running monitor thread";
    try {
        ThreadHelper::setThreadName("lib");
        while (m_running.load() == true) {
            Int32 currentProgress{0};
            Int32 result{0};

            // Fetch progress and result
            ADM_SYSI4UCL_OEM_ECU_ID_T upgradeProgressEcuId{0, 0, 0, 0};
            ADM_SYSI4UCL_OEM_ECU_ID_T callbackProgressEcuId{0, 0, 0, 0};
            ErrorCode progressCode = getUpgradeProgress(&upgradeProgressEcuId, &currentProgress, &callbackProgressEcuId);

            ADM_SYSI4UCL_OEM_ECU_ID_T upgradeResultEcuId{0, 0, 0, 0};
            ADM_SYSI4UCL_OEM_ECU_ID_T callbackResultEcuId{0, 0, 0, 0};
            ErrorCode resultCode = getUpgradeResult(&upgradeResultEcuId, &result, &callbackResultEcuId);

            {
                const std::lock_guard<std::mutex> lock(m_callbackMutex);
                if (m_progressCallback != nullptr && currentProgress != m_lastProgress && progressCode == ErrorCode::Ok) {
                    try {
                        InfoL << "call progress callback: " << currentProgress << "%";
                        m_progressCallback(&callbackProgressEcuId, currentProgress);
                    }
                    catch (const std::exception& ex) {
                        ErrorL << "progressCallback exception: " << ex.what();
                    }
                    catch (...) {
                        ErrorL << "progressCallback Unknown exception";
                    }
                }
                m_lastProgress = currentProgress;
                if (m_resultCallback != nullptr && m_notify == 1 && resultCode == ErrorCode::Ok) {
                    try {
                        InfoL << "call upgrade result callback: " << result << "(" << result2Str(result) << ")";
                        m_resultCallback(&callbackResultEcuId, result);
                        notifyResult(result);
                    }
                    catch (const std::exception& ex) {
                        ErrorL << "resultCallback exception: " << ex.what();
                    }
                    catch (...) {
                        ErrorL << "resultCallback Unknown exception";
                    }
                }
                m_lastResult = result;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "progressAndResultMonitor exception: " << ex.what();
    }
    InfoL << "progressAndResultMonitor thread exit";
}

void UpgradeRequester::notifyResult(Int32 res)
{
    InfoL << "notify result";
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            OtaHttpClient req;
            OtaHttpClient::RequestArgs args;
            args.notifyResult = res;
            ActiveResult<OtaHttpClient::ResponseData> result = req.notifyResultRequest(args);
            UInt32 retryCount{0};
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }
            if (!result.available()) {
                ErrorL << "Notify result Failed, result not available" << std::endl;
                return;
            }
            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "Notify result failed " << code << std::endl;
                return;
            }
            TraceL << "Notify result success" << std::endl;
            return;
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "notifyResult exception: " << ex.what();
        if (code == ErrorCode::Ok) {
            code = ErrorCode::ServiceNotReady;
        }
    }

    ErrorL << "notifyResult failed, not running status " << code << std::endl;
    return;
}

ErrorCode UpgradeRequester::deinit()
{
    STUB;
    m_running.store(false);
    if (m_monitorThread.joinable()) {
        m_monitorThread.join();
    }
    return ErrorCode::Ok;
}

ErrorCode UpgradeRequester::registerUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb)
{
    InfoL << "register upgrade progress callback";
    const std::lock_guard<std::mutex> lock(m_callbackMutex);
    m_progressCallback = upgradeProgressCb;
    return ErrorCode::Ok;
}

ErrorCode UpgradeRequester::unregisterUpgradeProgressCallback(const ADM_SYSI4UCL_UPGRADE_PROGRESS_CB_F upgradeProgressCb)
{
    InfoL << "unregister upgrade progress callback";
    std::ignore = upgradeProgressCb;
    const std::lock_guard<std::mutex> lock(m_callbackMutex);
    m_progressCallback = nullptr;
    return ErrorCode::Ok;
}

ErrorCode UpgradeRequester::registerUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb)
{
    InfoL << "register upgrade result callback";
    const std::lock_guard<std::mutex> lock(m_callbackMutex);
    m_resultCallback = upgradeResultCb;
    return ErrorCode::Ok;
}

ErrorCode UpgradeRequester::unregisterUpgradeResultCallback(const ADM_SYSI4UCL_UPGRADE_RESULT_CB_F upgradeResultCb)
{
    InfoL << "unregister upgrade result callback";
    std::ignore = upgradeResultCb;
    const std::lock_guard<std::mutex> lock(m_callbackMutex);
    m_resultCallback = nullptr;
    return ErrorCode::Ok;
}

ErrorCode UpgradeRequester::doUpgrade(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const ADM_SYSI4UCL_IMAGE_INFO_T* pstImageInfo, const int32_t iImageInfoCount)
{
    InfoL << "trigger upgrade";
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            String imagePath{""};
            String rsaPath{""};
            for (UInt32 i{0}; i < static_cast<UInt32>(iImageInfoCount); i++) {
                if (pstImageInfo) {
                    if (pstImageInfo[i].eType == ADM_SYSI4UCL_IMAGE_TYPE_E::ADM_SYSI4UCL_IMAGE_TYPE_ZIP) {
                        imagePath = reinterpret_cast<char*>(pstImageInfo[i].imagePath);
                    }
                    if (pstImageInfo[i].eType == ADM_SYSI4UCL_IMAGE_TYPE_E::ADM_SYSI4UCL_IMAGE_TYPE_RSA) {
                        rsaPath = reinterpret_cast<char*>(pstImageInfo[i].imagePath);
                    }
                }
                else {
                    ErrorL << "doUpgrade failed, imageInfo is null" << std::endl;
                    return ErrorCode::InvalidParameter;
                }
            }
            OtaHttpClient req;
            OtaHttpClient::UpGradeRequestArgs args;

            if (pstEcuId) {
                args.ecuId = *pstEcuId;
            }
            else {
                ErrorL << "doUpgrade failed, ecuId is null" << std::endl;
            }
            args.imagePath = imagePath;
            args.rsaPath = rsaPath;

            UInt32 retryCount{0};
            ActiveResult<OtaHttpClient::ResponseData> result = req.doUpgradeRequest(args);
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }

            if (!result.available()) {
                ErrorL << "Upgrade Failed, result not available" << std::endl;
                return ErrorCode::UpgradeFailed;
            }
            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "Upgrade Failed, " << code << std::endl;
                return ErrorCode::UpgradeFailed;
            }

            return code;
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "doUpgrade exception: " << ex.what();
        if (code == ErrorCode::Ok) {
            code = ErrorCode::UpgradeFailed;
        }
    }

    ErrorL << "doUpgrade failed, not running status " << code << std::endl;
    return code;
}

ErrorCode UpgradeRequester::getUpgradeProgress(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, Int32* iProgress, ADM_SYSI4UCL_OEM_ECU_ID_T* outEcuId)
{
    STUB;
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            OtaHttpClient req;
            OtaHttpClient::RequestArgs args;
            if (pstEcuId) {
                args.ecuId = *pstEcuId;
            }
            else {
                ErrorL << "getUpgradeProgress failed, ecuId is null" << std::endl;
            }

            ActiveResult<OtaHttpClient::ResponseData> result = req.getUpgradeProcessRequest(args);
            UInt32 retryCount{0};
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }

            if (!result.available()) {
                ErrorL << "Get Upgrade Progress Failed, result not available" << std::endl;
                return ErrorCode::GetUpgradeProgressFailed;
            }

            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "Get Upgrade Progress Failed, " << code << std::endl;
                return ErrorCode::GetUpgradeProgressFailed;
            }

            Poco::JSON::Parser jsonParser;
            Poco::JSON::Object::Ptr objectPtr = jsonParser.parse(result.data().stream.str()).extract<Poco::JSON::Object::Ptr>();
            if (!objectPtr.isNull()) {
                try {
                    *iProgress = objectPtr->get("progress");
                    if (*iProgress != m_lastProgress) {
                        InfoL << "progress : " << *iProgress << std::endl;
                    }
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key progress" << std::endl;
                    ErrorL << e.what() << std::endl;
                }

                if (!outEcuId) {
                    WarnL << "No need to pass out the value of EcuId" << std::endl;
                    return code;
                }

                try {
                    outEcuId->requestId = objectPtr->get("request_id");
                    //InfoL << "request_id : " << outEcuId->requestId << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key request_id" << std::endl;
                }

                try {
                    outEcuId->responseId = objectPtr->get("response_id");
                    //InfoL << "response_id : " << outEcuId->responseId << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key response_id" << std::endl;
                }

                try {
                    outEcuId->functionId = objectPtr->get("function_id");
                    //InfoL << "function_id : " << outEcuId->functionId << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key function_id" << std::endl;
                }

                try {
                    outEcuId->swDid = objectPtr->get("sw_did");
                    //InfoL << "sw_did : " << outEcuId->swDid << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key sw_did" << std::endl;
                }
            }

            return code;
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "getUpgradeProgress exception: " << ex.what();
        if (code == ErrorCode::Ok) {
            code = ErrorCode::GetUpgradeProgressFailed;
        }
    }

    ErrorL << "getUpgradeProgress failed, not running status " << code << std::endl;
    return code;
}

ErrorCode UpgradeRequester::getUpgradeResult(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, int32_t* iResult, ADM_SYSI4UCL_OEM_ECU_ID_T* outEcuId)
{
    STUB;
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            OtaHttpClient req;
            OtaHttpClient::RequestArgs args;
            if (pstEcuId) {
                args.ecuId = *pstEcuId;
            }
            else {
                ErrorL << "getUpgradeResult failed, ecuId is null" << std::endl;
            }

            ActiveResult<OtaHttpClient::ResponseData> result = req.getUpgradeResultRequest(args);
            UInt32 retryCount{0};
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }

            if (!result.available()) {
                ErrorL << "Get Upgrade Result Failed, result not available" << std::endl;
                return ErrorCode::GetUpgradeProgressFailed;
            }

            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "Get Upgrade Result Failed, " << code << std::endl;
                return ErrorCode::GetUpgradeResultFailed;
            }

            Poco::JSON::Parser jsonParser;
            Poco::JSON::Object::Ptr objectPtr = jsonParser.parse(result.data().stream.str()).extract<Poco::JSON::Object::Ptr>();
            if (!objectPtr.isNull()) {
                try {
                    *iResult = objectPtr->get("result");
                    if (*iResult != m_lastResult) {
                        InfoL << "upgrade result : " << *iResult << std::endl;
                    }
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key result" << std::endl;
                }

                if (!outEcuId) {
                    WarnL << "No need to pass out the value of EcuId" << std::endl;
                    return code;
                }

                try {
                    outEcuId->requestId = objectPtr->get("request_id");
                    //InfoL << "request_id : " << outEcuId->requestId << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key request_id" << std::endl;
                }

                try {
                    outEcuId->responseId = objectPtr->get("response_id");
                    //InfoL << "response_id : " << outEcuId->responseId << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key response_id" << std::endl;
                }

                try {
                    outEcuId->functionId = objectPtr->get("function_id");
                    //InfoL << "function_id : " << outEcuId->functionId << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key function_id" << std::endl;
                }

                try {
                    outEcuId->swDid = objectPtr->get("sw_did");
                    //InfoL << "sw_did : " << outEcuId->swDid << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key sw_did" << std::endl;
                }

                try {
                    Int32 notify = objectPtr->get("notify");
                    m_notify = notify;
                    //InfoL << "notify : " << notify << std::endl;
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key notify" << std::endl;
                }
            }
            return code;
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "getUpgradeResult exception: " << ex.what();
        if (code == ErrorCode::Ok) {
            code = ErrorCode::GetUpgradeResultFailed;
        }
    }

    ErrorL << "getUpgradeResult failed, not running status " << code << std::endl;
    return code;
}

SlotMode UpgradeRequester::getCurrentSlot()
{
    InfoL << "get current slot";
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            OtaHttpClient req;
            OtaHttpClient::RequestArgs args;
            ActiveResult<OtaHttpClient::ResponseData> result = req.getCurrentSlotRequest(args);
            UInt32 retryCount{0};
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }
            if (!result.available()) {
                ErrorL << "Get Current Slot Failed, result not available" << std::endl;
                return SlotMode::SLOT_MAX;  // Return an invalid mode to indicate failure.
            }
            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "Get Current Slot Failed, " << code << std::endl;
                return SlotMode::SLOT_MAX;  // Return an invalid mode to indicate failure.
            }

            Poco::JSON::Parser jsonParser;
            Poco::JSON::Object::Ptr objectPtr = jsonParser.parse(result.data().stream.str()).extract<Poco::JSON::Object::Ptr>();
            if (!objectPtr.isNull()) {
                try {
                    std::string currentSlot = objectPtr->get("current_slot").toString();
                    if (currentSlot == "A") {
                        InfoL << "current slot is A" << std::endl;
                        return SlotMode::SLOT_A;
                    }
                    else if (currentSlot == "B") {
                        InfoL << "current slot is B" << std::endl;
                        return SlotMode::SLOT_B;
                    }
                    else {
                        ErrorL << "Invalid current slot : " << currentSlot << std::endl;
                        return SlotMode::SLOT_MAX;
                    }
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key current_slot" << std::endl;
                }
            }

            return SlotMode::SLOT_MAX;
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "getCurrentSlot exception: " << ex.what();
    }

    ErrorL << "getCurrentSlot failed, not running status " << code << std::endl;
    return SlotMode::SLOT_MAX;
}

bool UpgradeRequester::setChangeSectionSlot()
{
    InfoL << "rollback and change slot";
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            OtaHttpClient req;
            OtaHttpClient::RequestArgs args;
            ActiveResult<OtaHttpClient::ResponseData> result = req.setChangeSectionSlotRequest(args);
            UInt32 retryCount{0};
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }
            if (!result.available()) {
                ErrorL << "Set Change Section Slot Failed, result not available" << std::endl;
                return false;
            }
            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "Set Change Section Slot Failed, " << code << std::endl;
                return false;
            }

            InfoL << "Set change section slot success" << std::endl;
            return true;
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "setChangeSectionSlot exception: " << ex.what();
    }

    ErrorL << "setChangeSectionSlot failed, not running status " << code << std::endl;
    return false;
}

void UpgradeRequester::updateAndReboot()
{
    InfoL << "update and reboot";
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        OtaHttpClient req;
        OtaHttpClient::RequestArgs args;
        ActiveResult<OtaHttpClient::ResponseData> result = req.updateAndRebootRequest(args);
        UInt32 retryCount{0};
        while (!result.available() && retryCount++ < m_MaxRetryCount) {
            result.tryWait(250);
            // WarnL << "." << flush;
        }
        if (!result.available()) {
            ErrorL << "Update and reboot Failed, result not available" << std::endl;
            return;
        }
        code = result.data().code;
        if (code != ErrorCode::Ok) {
            ErrorL << "Update and reboot failed " << code << std::endl;
            return;
        }
        InfoL << "Update and reboot success" << std::endl;
    }
    catch (const std::exception& ex) {
        ErrorL << "updateAndReboot exception: " << ex.what();
    }
    return;
}

ErrorCode UpgradeRequester::didRead(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const Int32 did, Int8* data, const UInt32 dataLen)
{
    InfoL << "read did: " << std::hex << static_cast<UInt32>(did);
    ErrorCode code{ErrorCode::ServiceNotReady};
    try {
        if (m_running.load() == true) {
            OtaHttpClient req;
            OtaHttpClient::RequestArgs args;
            if (pstEcuId) {
                args.ecuId = *pstEcuId;
            }
            else {
                ErrorL << "didRead failed, ecuId is null" << std::endl;
            }
            args.did = did;
            UInt32 retryCount{0};
            ActiveResult<OtaHttpClient::ResponseData> result = req.getinfoRequest(args);
            while (!result.available() && retryCount++ < m_MaxRetryCount) {
                result.tryWait(250);
                // WarnL << "." << flush;
            }
            if (!result.available()) {
                ErrorL << "didRead Failed, result not available" << std::endl;
                return ErrorCode::DidReadFailed;
            }
            code = result.data().code;
            if (code != ErrorCode::Ok) {
                ErrorL << "didRead Failed, " << code << std::endl;
                return ErrorCode::DidReadFailed;
            }

            String jsonStr = result.data().stream.str();
            Poco::JSON::Parser jsonParser;
            Poco::JSON::Object::Ptr objectPtr = jsonParser.parse(jsonStr).extract<Poco::JSON::Object::Ptr>();
            if (!objectPtr.isNull()) {
                try {
                    if (!objectPtr->has("did_value")) {
                        ErrorL << "didRead Failed, did_value KEY NOT FOUND";
                        return ErrorCode::DidReadFailed;
                    }
                    String did_value = objectPtr->get("did_value").toString();
                    InfoL << "did_value : " << did_value;
                    UInt32 valueLen = static_cast<UInt32>(did_value.size());
                    if (valueLen + 1 <= dataLen) {
                        std::memcpy(data, did_value.data(), valueLen + 1);
                        return code;
                    }
                    else {
                        ErrorL << "didRead Failed, dataLen is too small, dataLen: " << dataLen << ", did_value length: " << valueLen;
                        return ErrorCode::DidReadFailed;
                    }
                }
                catch (const std::exception& e) {
                    ErrorL << "Invalid key did_value";
                }
            }
            else {
                ErrorL << "didRead Failed, objectPtr is null";
                return ErrorCode::DidReadFailed;
            }
        }
    }
    catch (const std::exception& ex) {
        ErrorL << "didRead exception: " << ex.what();
        if (code == ErrorCode::Ok) {
            code = ErrorCode::DidReadFailed;
        }
    }

    ErrorL << "didRead failed, not running status " << code << std::endl;
    return code;
}

UpgradeRequester::UpgradeRequester()
{
    ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
    FileChannel::Ptr fileChannel = std::make_shared<FileChannel>(String("FileChannel"), bosch::bsw::ota_paths::LOG_DIR + "/liteapp.log", LogLevel::LInfo);
    Logger::Ptr logger = Logger::get();
    logger->add(consoleChannel);
    logger->add(fileChannel);
    // use error log for printing out these info in mpfileChannel
    Log_Error(logger) << "***********************************************************************";
    Log_Error(logger) << bosch::bsw::lionliteapp::project_buildid();
    Log_Error(logger) << "CommitID :" << bosch::bsw::lionliteapp::commitid_string();
    Log_Error(logger) << "***********************************************************************";
}

}  // namespace lionliteapp
}  // namespace bsw
}  // namespace bosch
