#include "SecManagerClient.hpp"
#include "CCmdLineParser.hpp"

namespace Executable {
static std::atomic<bool> stopMain{false};
static void signalHandler(std::int32_t signal) {
    static_cast<void>(signal);
    Executable::stopMain = true;
}
} // namespace Executable
namespace handleCMD {
static int32_t handleSecManagerCmd(CCmdLineParser &parser) {
    ara::log::Logger &myLogger{ara::log::CreateLogger(
        "SecM", "SecManagerClient", ara::log::LogLevel::kVerbose)};
    SecManagerTestClient t_client;
    auto startTime = std::chrono::high_resolution_clock::now();
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    switch (parser.m_cmd) {
    case CCmdLineParser::GetLifecycleState:
        myLogger.LogInfo() << "test GetLifecycleState";
        t_client.GetLifecycleState();
        break;
    case CCmdLineParser::GetSignatureKeyType:
        myLogger.LogInfo() << "test GetSignatureKeyType";
        t_client.GetSignatureKeyType();
        break;
    case CCmdLineParser::GetSeed:
        myLogger.LogInfo() << "test GetSeed";
        t_client.getseed(parser.m_seed_len);
        break;
    case CCmdLineParser::SecAccVerify:
        myLogger.LogInfo() << "test SecAccVerify";
        t_client.secaccverify(parser.m_sec_level, parser.m_cmac_str,
                              parser.m_cmac_len);
        break;
    case CCmdLineParser::GetHash:
        myLogger.LogInfo() << "test GetHash";
        startTime = std::chrono::high_resolution_clock::now();
        t_client.gethash(parser.m_hash_alg, parser.m_pkg_path);
        endTime = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            endTime - startTime);
        myLogger.LogInfo() << "Time taken: " << duration.count()
                           << " milliseconds";
        break;
    case CCmdLineParser::RsaVerify:
        myLogger.LogInfo() << "test RsaVerify";
        t_client.rsaverify(parser.m_oem_rsa_key_id, parser.m_sig_alg,
                           parser.m_hash_str, parser.m_hash_len,
                           parser.m_sig_str, parser.m_sig_len);
        break;
    case CCmdLineParser::signature_verify:
        myLogger.LogInfo() << "test signature_verify";
        t_client.signature_verify(parser.m_rsa_pub_key_id, parser.m_hash_alg,
                                  parser.m_pkg_path, parser.m_rsa_path);
        break;
    case CCmdLineParser::InjectKey:
        myLogger.LogInfo() << "test InjectKey";
        t_client.InjectKey(parser.m_key_id, parser.m_payload_path);
        break;
    case CCmdLineParser::GetKeyInjectResult:
        myLogger.LogInfo() << "test GetKeyInjectResult";
        t_client.GetKeyInjectResult(parser.m_key_id, parser.m_storage_location);
        break;
    case CCmdLineParser::GetAllKeyInjectResult:
        myLogger.LogInfo() << "test GetAllKeyInjectResult";
        t_client.GetAllKeyInjectResult(key_list);
        break;
    case CCmdLineParser::SetLifecycle:
        myLogger.LogInfo() << "test SetLifecycle";
        t_client.SetLifecycle(parser.m_life_cycle_req_path);
        break;
    case CCmdLineParser::GetRBChallenge:
        myLogger.LogInfo() << "test GetRBChallenge";
        t_client.GetRBChallenge();
        break;
    case CCmdLineParser::VerifyRBResponse:
        myLogger.LogInfo() << "test GetRBChallenge";
        t_client.VerifyRBResponse(parser.m_payload_path);
        break;
    case CCmdLineParser::SetSecureFlag:
        myLogger.LogInfo() << "test SetSecureFlag";
        t_client.SetSecureFlag(parser.m_flag);
        break;
    case CCmdLineParser::GetSecureFlag:
        myLogger.LogInfo() << "test GetSecureFlag";
        t_client.GetSecureFlag();
        break;
    case CCmdLineParser::AutoTest:
        myLogger.LogInfo() << "Auto Test";
        t_client.AutoTest(parser.m_rounds);
        break;
    default:
        break;
    }
    return 0;
}
} // namespace handleCMD

int main(int argc, char *argv[]) {
    try { /* Initalize adaptive AUTOSAR middleware components */
        /* the Persistency shall read in the manifest information and prepare
           the access structures to all Key- Value Storages and File Storages
           that are defined in the manifest */
        ara::log::Logger &myLogger{ara::log::CreateLogger(
            "SecM", "SecManagerClient", ara::log::LogLevel::kVerbose)};
        ara::core::Result<void> rt{ara::core::Initialize()};
        if (rt.HasValue() == false) {
            ara::core::ErrorCode ec{rt.Error()};
            return EXIT_FAILURE;
        }

        const std::string APP_NAME{
            "/Exe_Proc_SecManagerClient"}; // unique identifier
        // This function initialises COM-Runtime
        static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

        std::signal(SIGINT, &Executable::signalHandler);
        std::signal(SIGTERM, &Executable::signalHandler);

        myLogger.LogDebug() << "hello SecManagerClient v1.0 OK?";

        ara::exec::ExecutionClient exec_client;
        exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
        CCmdLineParser parser;
        parser.Parse(argc, argv);
        handleCMD::handleSecManagerCmd(parser);
        ara::core::Deinitialize();
    } catch (...) {
        std::cout << "ara::com::ComErrorDomain::Exception!";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
