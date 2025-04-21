#include "ShadowLogServer.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

#include <memory>
#include <string>
#include <unistd.h>
#include <dirent.h>
// #include <cstdlib>
#include <cstring>

using namespace ara::core; /*PRQA S 2519 EOF*/
namespace rb
{
namespace vrte
{

ShadowLogServer::ShadowLogServer(const ara::com::InstanceIdentifier& f_instance, const ara::com::MethodCallProcessingMode& mode)
    : skeleton::ShadowmodelogtransferSkeleton(f_instance, mode) /*PRQA S 4050 EOF*/
    , m_logger(ara::log::CreateLogger("LGSV", "ShadowLogServer SoftwareComponent", ara::log::LogLevel::kVerbose))
    , m_thread()
    , m_promise()
{
    m_logger.LogInfo() << "ShadowLogServer::ShadowLogServer";
}

void ShadowLogServer::ThreadTx(std::future<std::int32_t>&& future)  // TODO: MISRA A8-4-8
{
    while (true) {
        // Get a timestamp for the beginning of this iteration
        auto const start{std::chrono::high_resolution_clock::now()}; /*PRQA S 2325 EOF*/
#if defined(__LOG_SERVER_UT__)
        const int64_t wait_time_ms = 1000;
#else
        constexpr int64_t wait_time_ms = 10000; /*PRQA S 1800 EOF*/
#endif
        if (future.wait_until(start + std::chrono::milliseconds(wait_time_ms)) == std::future_status::ready) {
            m_logger.LogInfo() << "[ShadowLogServer] ThreadTx(): reason for stopping: " << future.get();
            break;
        }

        // publishBuildInfo();
    }
    m_logger.LogInfo() << "[ShadowLogServer] ThreadTx(): Event tx thread stopping...";
}

bool myCompare(const std::string& str1, const std::string& str2) /*PRQA S 2642 EOF*/
{
    if (str1.length() == str2.length()) {
        return (str1 < str2);
    }
    else {
        return str1.length() < str2.length();
    }
}

void ShadowLogServer::addLast2LogstoTarget(std::vector<std::string>& v_target, const std::vector<std::string>& v) /* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
{
    if (v.empty()) {
        return;
    }

    if (1 == v.size()) {
        v_target.push_back(v.back());
    }
    else {
        v_target.push_back(v[v.size() - 2]);
        v_target.push_back(v[v.size() - 1]);
    }
    return;
}
void ShadowLogServer::addLastNLogstoTarget(std::vector<std::string>& v_target, const std::vector<std::string>& v, uint32_t n)
{
    if (v.empty()) {
        return;
    }
    if (v.size() < n) {
        v_target.insert(v_target.end(), v.begin(), v.end()); /*PRQA S 3803 EOF*/
    }
    else {
        v_target.insert(v_target.end(), v.end() - n, v.end());
    }
}

std::vector<std::string> ShadowLogServer::gatherLogs(const std::string& path) /* PRQA S 2755 EOF #RB_DEVIATION_PJ-W3_qacpp_2755 */
{
    std::vector<std::string> files;

    DIR* dir = nullptr;
    struct dirent* ptr = nullptr;

    if ((dir = opendir(path.c_str())) == nullptr) /*PRQA S 3902, 4074 EOF*/
    {
        perror("Open dir error...");
        return files;
    }
    /*PRQA S 4290 EOF #RB_DEVIATION_PJ-W3_qacpp_4290*/
    while ((ptr = readdir(dir)) != nullptr) /*PRQA S 4741 EOF*/
    {
        /* PRQA S 5017 EOF #RB_DEVIATION_PJ-W3_certcppcm_5017 */
        if (strcmp(ptr->d_name, ".") == 0 || strcmp(ptr->d_name, "..") == 0) /*PRQA S 2839, 4060, 4061, 3840 EOF*/
            continue;
        else
            files.push_back(path + ptr->d_name);
    }
    std::ignore = closedir(dir);
    sort(files.begin(), files.end());
    /* PRQA S 4107 EOF #RB_DEVIATION_PJ-W3_qacpp_4107 */
    std::vector<std::string> v_EINC, v_ESM, v_EXM, v_EvM, v_FLA, v_HWMO, v_LGSV, v_MDIA, v_SDIA, v_OTA, v_PKG, v_PRD, v_PHM, v_STM, v_SecM, v_THER, v_TSYN, v_VAR, v_VPKG, v_ASW, v_SLOG, v_FDBS, v_APPM, v_SWGD;

    for (const auto &i : files) {
        if (i.find("EINC") != std::string::npos)
            v_EINC.push_back(i);
        else if (i.find("ESM") != std::string::npos)
            v_ESM.push_back(i);
        else if (i.find("EXM") != std::string::npos)
            v_EXM.push_back(i);
        else if (i.find("EvM") != std::string::npos)
            v_EvM.push_back(i);
        else if (i.find("FLA") != std::string::npos)
            v_FLA.push_back(i);
        else if (i.find("HWMO") != std::string::npos)
            v_HWMO.push_back(i);
        else if (i.find("LGSV") != std::string::npos)
            v_LGSV.push_back(i);
        else if (i.find("MDIA") != std::string::npos)
            v_MDIA.push_back(i);
        else if (i.find("SDIA") != std::string::npos)
            v_SDIA.push_back(i);
        else if (i.find("OTA") != std::string::npos)
            v_OTA.push_back(i);
        else if (i.find("PKG") != std::string::npos && i.find("VPKG") == std::string::npos)
            v_PKG.push_back(i);
        else if (i.find("VPKG") != std::string::npos)
            v_VPKG.push_back(i);
        else if (i.find("PRD") != std::string::npos)
            v_PRD.push_back(i);
        else if (i.find("PHM") != std::string::npos)
            v_PHM.push_back(i);
        else if (i.find("STM") != std::string::npos)
            v_STM.push_back(i);
        else if (i.find("SecM") != std::string::npos)
            v_SecM.push_back(i);
        else if (i.find("THER") != std::string::npos)
            v_THER.push_back(i);
        else if (i.find("TSYN") != std::string::npos)
            v_TSYN.push_back(i);
        else if (i.find("ASW_") != std::string::npos)
            v_ASW.push_back(i);
        else if (i.find("SLOG") != std::string::npos)
            v_SLOG.push_back(i);
        else if (i.find("FDBS") != std::string::npos)
            v_FDBS.push_back(i);
        else if (i.find("APPM") != std::string::npos)
            v_APPM.push_back(i);
        else if (i.find("SWGD") != std::string::npos)
            v_SWGD.push_back(i);
        else if (i.find("VAR") != std::string::npos)
            v_VAR.push_back(i); /*PRQA S 4070 EOF*/
    }
    sort(v_EINC.begin(), v_EINC.end(), myCompare); /*PRQA S 3116 EOF*/
    sort(v_ESM.begin(), v_ESM.end(), myCompare);
    sort(v_EXM.begin(), v_EXM.end(), myCompare);
    sort(v_EvM.begin(), v_EvM.end(), myCompare);
    sort(v_FLA.begin(), v_FLA.end(), myCompare);
    sort(v_HWMO.begin(), v_HWMO.end(), myCompare);
    sort(v_LGSV.begin(), v_LGSV.end(), myCompare);
    sort(v_MDIA.begin(), v_MDIA.end(), myCompare);
    sort(v_SDIA.begin(), v_SDIA.end(), myCompare);
    sort(v_OTA.begin(), v_OTA.end(), myCompare);
    sort(v_PKG.begin(), v_PKG.end(), myCompare);
    sort(v_VPKG.begin(), v_VPKG.end(), myCompare);
    sort(v_PRD.begin(), v_PRD.end(), myCompare);
    sort(v_PHM.begin(), v_PHM.end(), myCompare);
    sort(v_STM.begin(), v_STM.end(), myCompare);
    sort(v_SecM.begin(), v_SecM.end(), myCompare);
    sort(v_THER.begin(), v_THER.end(), myCompare);
    sort(v_TSYN.begin(), v_TSYN.end(), myCompare);
    sort(v_ASW.begin(), v_ASW.end(), myCompare);
    sort(v_SLOG.begin(), v_SLOG.end(), myCompare);
    sort(v_FDBS.begin(), v_FDBS.end(), myCompare);
    sort(v_APPM.begin(), v_APPM.end(), myCompare);
    sort(v_SWGD.begin(), v_SWGD.end(), myCompare);
    sort(v_VAR.begin(), v_VAR.end(), myCompare);

    std::vector<std::string> final_files;
    if (!v_EINC.empty()) addLast2LogstoTarget(final_files, v_EINC);
    if (!v_ESM.empty()) addLast2LogstoTarget(final_files, v_ESM);
    if (!v_EXM.empty()) addLast2LogstoTarget(final_files, v_EXM);
    if (!v_EvM.empty()) addLast2LogstoTarget(final_files, v_EvM);
    if (!v_FLA.empty()) addLast2LogstoTarget(final_files, v_FLA);
    if (!v_HWMO.empty()) addLast2LogstoTarget(final_files, v_HWMO);
    if (!v_LGSV.empty()) addLast2LogstoTarget(final_files, v_LGSV);
    if (!v_MDIA.empty()) addLast2LogstoTarget(final_files, v_MDIA);
    if (!v_SDIA.empty()) addLast2LogstoTarget(final_files, v_SDIA);
    if (!v_OTA.empty()) addLast2LogstoTarget(final_files, v_OTA);
    if (!v_PKG.empty()) addLast2LogstoTarget(final_files, v_PKG);
    if (!v_VPKG.empty()) addLast2LogstoTarget(final_files, v_VPKG);
    if (!v_PRD.empty()) addLast2LogstoTarget(final_files, v_PRD);
    if (!v_PHM.empty()) addLast2LogstoTarget(final_files, v_PHM);
    if (!v_STM.empty()) addLast2LogstoTarget(final_files, v_STM);
    if (!v_SecM.empty()) addLast2LogstoTarget(final_files, v_SecM);
    if (!v_THER.empty()) addLast2LogstoTarget(final_files, v_THER);
    if (!v_TSYN.empty()) addLast2LogstoTarget(final_files, v_TSYN);
    if (!v_ASW.empty()) addLastNLogstoTarget(final_files, v_ASW, 4);
    if (!v_SLOG.empty()) addLast2LogstoTarget(final_files, v_SLOG);
    if (!v_FDBS.empty()) addLast2LogstoTarget(final_files, v_FDBS);
    if (!v_APPM.empty()) addLast2LogstoTarget(final_files, v_APPM);
    if (!v_SWGD.empty()) addLast2LogstoTarget(final_files, v_SWGD);
    if (!v_VAR.empty()) addLast2LogstoTarget(final_files, v_VAR);
    return final_files;
}

int32_t ShadowLogServer::Init()
{
    m_logger.LogInfo() << "ShadowLogServer::Init";
    const std::string APP_NAME{"/ShadowLogServer"};  // unique identifier
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    std::ignore = this->OfferService();
    return 0;
}

int32_t ShadowLogServer::Run()
{
    m_logger.LogInfo() << "ShadowLogServer::Run";
    // start thread
    if (m_thread.joinable() == false) {
        m_thread = std::thread(&ShadowLogServer::ThreadTx, this, std::move(m_promise.get_future()));
        m_logger.LogInfo() << "[ShadowLogServer] Run(): ThreadTx created";
    }
    return 0;
}

int32_t ShadowLogServer::Shutdown()
{
    // Stop offer server
    m_logger.LogInfo() << "[ShadowLogServer] Shutdown(): Stop offering Service";
    this->StopOfferService();
    // join thread // Wait for shutdown
    //#todo: add reason for shutdown
    if (m_thread.joinable() == true) {
        m_promise.set_value(1U);  // will cause MISRA errors
        m_thread.join();
    }
    return 0;
}

ara::core::Future<OutputgetShadowLogInfo> ShadowLogServer::getShadowLogInfo(const string input0) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
#ifdef __LOG_SERVER_ORIN__
    std::string shadow_log_string = R"json(
    {
        "ts": 0,
        "tid": ,
        "inf": "LOG File Information ",
        "ext":{
            "files": []
        }
    }
    )json";
#else
std::string shadow_log_string = R"json(
    {
        "timestamp": 0,
        "tid": ,
        "inf": "LOG File Information ",
        "extra":{
            "files": []
        }
    }
    )json";    
#endif
#if defined(__LOG_SERVER_UT__)
    const std::string LOGPATH = "/tmp/";
    const std::string LOGPATH_ASW = "/tmp/";
#else
    const std::string LOGPATH = "/log/BSW/";
    const std::string LOGPATH_ASW = "/log/ASW/";
#endif
    std::vector<std::string> ss = gatherLogs(LOGPATH);
    std::vector<std::string> ss_asw = gatherLogs(LOGPATH_ASW);
    std::ignore = ss.insert(ss.end(), ss_asw.begin(), ss_asw.end());
    std::string logstring;
    for (auto& i : ss) {
        logstring += "\"";
        logstring += i;
        logstring += "\",\n";
    }
    logstring = logstring.substr(0, logstring.length() - 2);
    /*PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
    std::ignore = shadow_log_string.insert(shadow_log_string.cbegin() + shadow_log_string.find_first_of('d') + 4, std::begin(input0), std::end(input0));
    std::ignore = shadow_log_string.insert(shadow_log_string.cbegin() + shadow_log_string.find_first_of('[') + 1, std::begin(logstring), std::end(logstring));

    m_logger.LogInfo() << "shadow string: " + shadow_log_string;

    ara::core::Promise<OutputgetShadowLogInfo> promise;
    OutputgetShadowLogInfo info;
    info.data = shadow_log_string;
    promise.set_value(info);
    return promise.get_future();
}

}  // namespace vrte
}  // namespace rb
