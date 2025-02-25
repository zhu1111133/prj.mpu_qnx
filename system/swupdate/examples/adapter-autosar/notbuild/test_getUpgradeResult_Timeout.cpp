/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         swupdate/examples/adapter-autosar/test_getUpgradeResult_Timeout.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
#include "ara/ucm/pkgmgr/packagemanagement_common.h"
#include "ara/ucm/pkgmgr/packagemanagement_skeleton.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_proxy.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "filechannel.hpp"
#include "aralogchannel.hpp"
#include "mpfilechannel.hpp"
#include "timehelper.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include <sys/param.h>
#include <stdlib.h>
#include <libgen.h>
#include <chrono>

using namespace std;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::com;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::FileChannel;
using bosch::bsw::swupdate::log::LogChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::log::MPFileChannel;
using Proxy = ara::ucm::pkgmgr::proxy::PackageManagementProxy;
using Handle = ara::ucm::pkgmgr::proxy::PackageManagementProxy::HandleType;
using InstanceId = UInt32;
using PortPath = ara::core::StringView;

using VpmGetUpgradeResultOutput = ara::ucm::vpkgmgr::OutputGetUpgradeResult;

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class MessageVpm : public Message
{
public:
    /// Parameterized constructor.
    explicit MessageVpm(const MessageInfo& msgInfo)
        : Message(msgInfo)
    {
    }
};

///  Vpm GetUpgradeResult req MessageVpm
class VpmGetUpgradeResultReq : public MessageVpm
{
public:
    /// Parameterized constructor.
    explicit VpmGetUpgradeResultReq()
        : MessageVpm(MessageInfo(MsgType::kPrcReq, MsgId::kVpmGetUpgradeResult))
    {
    }
};

struct UcmmReqCounter
{
    std::atomic<UInt64> transferDataCnt{0};
    std::atomic<UInt64> upgradeResultCnt{0};

    void incTransferDataCnt() { transferDataCnt++; }
    void incUpgradeResultCnt() { upgradeResultCnt++; }
};

class UCMMProvider
{
public:
    using Ptr = std::unique_ptr<UCMMProvider>;

    /// Explicit parameterized constructor
    UCMMProvider(){};

    /// Copy Semantics
    UCMMProvider(const UCMMProvider&) = delete;
    /// Move Semantics
    UCMMProvider(UCMMProvider&& that) noexcept = delete;
    /// Copy Semantics
    UCMMProvider& operator=(const UCMMProvider& that) = delete;
    /// Move Semantics
    UCMMProvider& operator=(UCMMProvider&&) = delete;
    ~UCMMProvider() { logCnt(); };

    Future<VpmGetUpgradeResultOutput> GetUpgradeResult();

    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    void incTransferDataCnt() { m_reqCounter.incTransferDataCnt(); }
    void incUpgradeResultCnt() { m_reqCounter.incUpgradeResultCnt(); }
    void logCnt()
    {
        STUB;
        Log_Debug(Logger::get()) << "called TransferData cnt: " << m_reqCounter.transferDataCnt;
        Log_Debug(Logger::get()) << "called GetUpgradeResult cnt: " << m_reqCounter.upgradeResultCnt;
    }

private:
    inline const Char* logComponentName() const { return "UCMMProvider"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724
    UcmmReqCounter m_reqCounter{};
};

Future<VpmGetUpgradeResultOutput> UCMMProvider::GetUpgradeResult()
{
    UInt64 timeoutSeconds = 20;
    //UInt64 startTimestamp = swupdate::utl::TimeHelper::Instance().getCurrentSecond();

    // 获取第一个时间点的秒数
    std::chrono::system_clock::time_point start = std::chrono::system_clock::now();
    std::chrono::duration<double> start_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(start.time_since_epoch());
    double start_seconds_count = start_seconds.count();

    // test code
    STUB;
    incUpgradeResultCnt();
    ara::core::Promise<VpmGetUpgradeResultOutput> p;
    ara::core::Future<VpmGetUpgradeResultOutput> f = p.get_future();
    auto msgPtr = std::make_unique<VpmGetUpgradeResultReq>();
    Log_Trace(Logger::get()) << "setMsgId for GetUpgradeResult";
    // end test code

    // UInt64 endTimestamp = swupdate::utl::TimeHelper::Instance().getCurrentSecond();
    // 获取第二个时间点的秒数
    std::chrono::system_clock::time_point end = std::chrono::system_clock::now();
    std::chrono::duration<double> end_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(end.time_since_epoch());
    double end_seconds_count = end_seconds.count();

    if (end_seconds_count - start_seconds_count > timeoutSeconds) {
        Log_Trace(Logger::get()) << "start time " << start_seconds_count << ", end time " << end_seconds_count;
        Log_Error(Logger::get()) << " timeout";
        exit(0);
    }
    return f;
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

int main(int argc, char* argv[])
{
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        return -1;
    }

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LTrace);

    AralogChannel::Ptr aralogChannel = std::make_shared<AralogChannel>("PKG", "test_getUpgradeResult_Timeout", LogLevel::LInfo);
    ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
    FileChannel::Ptr fileChannel = std::make_shared<FileChannel>(String("FileChannel"), "/cache/update/bsw/log/test_getUpgradeResult_Timeout.log", LogLevel::LInfo);
    //MPFileChannel::Ptr mpfileChannel = std::make_shared<MPFileChannel>(bosch::bsw::ota_paths::ERROR_LOG_LOCK_FILE, String("PKG"), String("MPFileChannel"), bosch::bsw::ota_paths::ERROR_LOG_FILE);
    Logger::Ptr logger = Logger::get();
    logger->add(aralogChannel);
    logger->add(consoleChannel);
    logger->add(fileChannel);
    //logger->add(mpfileChannel);
    logger->setLevel(LogLevel::LTrace);

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_client-4_24"));  // This function initialises COM-Runtime

    {
        bosch::bsw::ucmm::UCMMProvider provider;
        while (1) {
            provider.GetUpgradeResult();
            sleep(3);
        }
    }

    ErrorL << "no value";
    return 0;
}
