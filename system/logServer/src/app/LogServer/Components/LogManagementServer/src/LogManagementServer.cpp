#include "LogManagementServer.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

#include <memory>
#include <string>
#include <unistd.h>
#include <dirent.h>
#include <cstdlib>
#include <cstring>
#include "ziparchive.hpp"

using namespace ara::core; /*PRQA S 2519 EOF*/
using namespace bosch::bsw;

namespace rb
{
namespace vrte
{

LogManagementServer::LogManagementServer(const ara::com::InstanceIdentifier& f_instance, const ara::com::MethodCallProcessingMode& mode)
    : com::bosch::wave3::logserver::skeleton::LogServerInterfaceSkeleton(f_instance, mode) /*PRQA S 4050 EOF*/
    , m_logger(ara::log::CreateLogger("LGSV", "LogManagementServer SoftwareComponent", ara::log::LogLevel::kVerbose))
    , m_thread()
    , m_promise()
    , m_gatherLogOngoing(false)
    , m_clearResult(operationResult::E_ERROR)
    , m_gatherLogResult(operationResult::E_ERROR)
    , m_logfile("")
{
    m_logger.LogInfo() << "LogManagementServer::LogManagementServer";
}

void LogManagementServer::ThreadTx(std::future<std::int32_t>&& future)  // TODO: MISRA A8-4-8
{
    while (true) {
        // Get a timestamp for the beginning of this iteration
        auto const start{std::chrono::high_resolution_clock::now()}; /*PRQA S 2325 EOF*/
#if defined(__LOG_SERVER_UT__)
        const int64_t wait_time_ms = 1000; /*PRQA S 1800 EOF*/
#else
        constexpr int64_t wait_time_ms = 10000;
#endif
        if (future.wait_until(start + std::chrono::milliseconds(wait_time_ms)) == std::future_status::ready) {
            m_logger.LogInfo() << "[LogManagementServer] ThreadTx(): reason for stopping: " << future.get();
            break;
        }

        // publishBuildInfo();
    }
    m_logger.LogInfo() << "[LogManagementServer] ThreadTx(): Event tx thread stopping...";
}

int32_t LogManagementServer::Init()
{
    m_logger.LogInfo() << "LogManagementServer::Init";
    const std::string APP_NAME{"/LogManagementServer"};  // unique identifier
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));
#ifdef UNIT_TEST
    const std::string src("/tmp/dlt_logstorage1.conf");
    const std::string dest("/tmp/dlt_logstorage2.conf");
#else
    const std::string src("/opt/app/logServer/dlt_logstorage.conf");
    const std::string dest("/log/ASW/dlt_logstorage.conf");
#endif
    if (!areFilesEqual(dest, src)) {
        m_logger.LogInfo() << "copying dlt_logstorage.conf";
        std::ignore = copyfile(src, dest);
    }

    std::ignore = this->OfferService();
    return 0;
}

int32_t LogManagementServer::Run()
{
    m_logger.LogInfo() << "LogManagementServer::Run";
    // start thread
    if (m_thread.joinable() == false) {
        m_thread = std::thread(&LogManagementServer::ThreadTx, this, std::move(m_promise.get_future()));
        m_logger.LogInfo() << "[LogManagementServer] Run(): ThreadTx created";
    }
    // auto fp = popen("/opt/app/LogServer/logCore.sh > /dev/null 2>&1 &", "r");
    // if(nullptr != fp)
    // {
    //     pclose(fp);
    // }
    return 0;
}

int32_t LogManagementServer::Shutdown()
{
    // Stop offer server
    m_logger.LogInfo() << "[LogManagementServer] Shutdown(): Stop offering Service";
    this->StopOfferService();
    // join thread // Wait for shutdown
    //#todo: add reason for shutdown
    if (m_thread.joinable() == true) {
        m_promise.set_value(1U);  // will cause MISRA errors
        m_thread.join();
    }
    return 0;
}

ara::core::Future<OutputclearLog> LogManagementServer::clearLog(void)
{
    ara::core::Promise<OutputclearLog> promise;
    OutputclearLog info;
    auto const fp = popen("slay rb-dltd", "r");
    if (fp == nullptr) {
        info.result = operationResult::E_ERROR;
        m_clearResult = operationResult::E_ERROR;
        promise.set_value(info);
        return promise.get_future();
    }
    std::ignore = pclose(fp);
    auto const fp2 = popen("rm -rf /log/ASW/*.dlt /log/BSW/*", "r");
    if (fp2 == nullptr) {
        info.result = operationResult::E_ERROR;
        m_clearResult = operationResult::E_ERROR;
        promise.set_value(info);
        return promise.get_future();
    }
    std::ignore = pclose(fp2);
    info.result = operationResult::E_SUCCESS;
    m_clearResult = operationResult::E_SUCCESS;
    promise.set_value(info);
    return promise.get_future();
}
ara::core::Future<OutputgetClearLogResult> LogManagementServer::getClearLogResult(void)
{
    ara::core::Promise<OutputgetClearLogResult> promise;
    OutputgetClearLogResult info;
    info.result = m_clearResult;
    promise.set_value(info);
    return promise.get_future();
}

void LogManagementServer::ThreadPackLog()
{
    m_gatherLogOngoing = true;
    Archive::Ptr const archive = std::make_unique<ZipArchive>();
    if (!archive->open(m_logfile.c_str(), 'w')) {
        m_logger.LogError() << "error create zip file";
        m_gatherLogResult = operationResult::E_ERROR;
        return;
    }
    archive->add_folder_to_archive("/log/ASW");
    archive->add_folder_to_archive("/log/BSW");
    archive->add_folder_to_archive("/cache/update/carota/dalogs");
    archive->close(); /*PRQA S 4741 EOF*/
    m_gatherLogOngoing = false;
    m_gatherLogResult = operationResult::E_SUCCESS;
    m_logger.LogInfo() << "zip finished";
}

/*PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212*/
bool LogManagementServer::areFilesEqual(const std::string& file1, const std::string& file2)
{
    std::ifstream f1(file1, std::ios::binary | std::ios::ate);
    std::ifstream f2(file2, std::ios::binary | std::ios::ate);

    if (f1.fail() || f2.fail()) {
        std::cerr << "Failed to open one of the files." << std::endl;
        return false;
    }

    if (f1.tellg() != f2.tellg()) {
        return false;  // size not same
    }

    std::ignore = f1.seekg(0, std::ios::beg);
    std::ignore = f2.seekg(0, std::ios::beg);

    std::istreambuf_iterator<char> it1(f1);
    std::istreambuf_iterator<char> it2(f2);

    constexpr std::istreambuf_iterator<char> end;

    while (it1 != end && it2 != end) {
        if (*it1 != *it2) {
            return false;  //not same
        }

        ++it1;
        ++it2;
    }

    return true;  //same
}

bool LogManagementServer::copyfile(const std::string& src, const std::string& dest)
{
    std::ifstream sourceFile(src, std::ios::binary);
    std::ofstream destinationFile(dest, std::ios::binary | std::ios::trunc);

    if (sourceFile.is_open() && destinationFile.is_open()) {
        destinationFile << sourceFile.rdbuf();
        m_logger.LogInfo() << "success copying file from " << src << " to " << dest;
    }
    else {
        m_logger.LogInfo() << "error copying file from " << src << " to " << dest;
    }

    sourceFile.close();
    destinationFile.close();
    return 0;
}

ara::core::Future<OutputgatherLog> LogManagementServer::gatherLog(const orinInfo input0)
{
    m_logger.LogInfo() << "enter gatherLog";
    ara::core::Promise<OutputgatherLog> promise;
    OutputgatherLog output;
    output.result = operationResult::E_SUCCESS;

    if (orinInfo::E_MASTER == input0) {
        m_logfile = "/log/MASTER_LOG.zip";
    }
    else if (orinInfo::E_SLAVE == input0) {
        m_logfile = "/log/SLAVE_LOG.zip";
    }
    else {
        output.result = operationResult::E_ERROR;
        promise.set_value(output);
        return promise.get_future();
    }

    if (true == m_gatherLogOngoing) {
        output.result = operationResult::E_ERROR;
    }
    else {
        m_gatherLogResult = operationResult::E_ONGOING;
        std::thread th(&LogManagementServer::ThreadPackLog, this);
        th.detach();
    }
    promise.set_value(output);
    return promise.get_future();
}

ara::core::Future<OutputgetGatherLogResult> LogManagementServer::getGatherLogResult(void)
{
    ara::core::Promise<OutputgetGatherLogResult> promise;
    OutputgetGatherLogResult output;
    output.res.result = m_gatherLogResult;
    output.res.path = m_logfile;
    promise.set_value(output); /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    return promise.get_future();
}

}  // namespace vrte
}  // namespace rb
