#include "SecManagerClient.hpp"
#include "CCmdLineParser.hpp"

namespace Executable {
static std::atomic<bool> stopMain{false};
static void signalHandler(std::int32_t signal) {
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}  // namespace Executable
namespace handleCMD {
static int32_t handleSecManagerCmd(CCmdLineParser &parser) {
    // ara::log::Logger &myLogger{ara::log::CreateLogger(
    //     "SecM", "SecManagerClient", ara::log::LogLevel::kVerbose)};
    SecManagerTestClient t_client;
    auto startTime = std::chrono::high_resolution_clock::now();
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime - startTime);
    switch (parser.m_cmd) {
    case CCmdLineParser::GetLifecycleState:
        SECM_LOG_I() << "test GetLifecycleState";
        t_client.GetLifecycleState();
        break;
    case CCmdLineParser::GetSignatureKeyType:
        SECM_LOG_I() << "test GetSignatureKeyType";
        t_client.GetSignatureKeyType();
        break;
    case CCmdLineParser::GetSeed:
        SECM_LOG_I() << "test GetSeed";
        t_client.getseed(parser.m_seed_len);
        break;
    case CCmdLineParser::SecAccVerify:
        SECM_LOG_I() << "test SecAccVerify";
        t_client.secaccverify(parser.m_sec_level, parser.m_cmac_str,
                              parser.m_cmac_len);
        break;
    case CCmdLineParser::GetHash:
        SECM_LOG_I() << "test GetHash";
        startTime = std::chrono::high_resolution_clock::now();
        t_client.gethash(parser.m_hash_alg, parser.m_pkg_path);
        endTime = std::chrono::high_resolution_clock::now();
        duration = std::chrono::duration_cast<std::chrono::milliseconds>(
            endTime - startTime);
        SECM_LOG_I() << "Time taken: " << duration.count() << " milliseconds";
        break;
    case CCmdLineParser::RsaVerify:
        SECM_LOG_I() << "test RsaVerify";
        t_client.rsaverify(parser.m_oem_rsa_key_id, parser.m_sig_alg,
                           parser.m_hash_str, parser.m_hash_len,
                           parser.m_sig_str, parser.m_sig_len);
        break;
    case CCmdLineParser::signature_verify:
        SECM_LOG_I() << "test signature_verify";
        t_client.signature_verify(parser.m_rsa_pub_key_id, parser.m_hash_alg,
                                  parser.m_pkg_path, parser.m_rsa_path);
        break;
    case CCmdLineParser::InjectKey:
        SECM_LOG_I() << "test InjectKey";
        t_client.InjectKey(parser.m_key_id, parser.m_payload_path);
        break;
    case CCmdLineParser::GetKeyInjectResult:
        SECM_LOG_I() << "test GetKeyInjectResult";
        t_client.GetKeyInjectResult(parser.m_key_id, parser.m_storage_location);
        break;
    case CCmdLineParser::GetAllKeyInjectResult:
        SECM_LOG_I() << "test GetAllKeyInjectResult";
        t_client.GetAllKeyInjectResult(key_list);
        break;
    case CCmdLineParser::SetLifecycle:
        SECM_LOG_I() << "test SetLifecycle";
        t_client.SetLifecycle(parser.m_life_cycle_req_path);
        break;
    case CCmdLineParser::GetRBChallenge:
        SECM_LOG_I() << "test GetRBChallenge";
        t_client.GetRBChallenge();
        break;
    case CCmdLineParser::VerifyRBResponse:
        SECM_LOG_I() << "test GetRBChallenge";
        t_client.VerifyRBResponse(parser.m_payload_path);
        break;
    case CCmdLineParser::SetSecureFlag:
        SECM_LOG_I() << "test SetSecureFlag";
        t_client.SetSecureFlag(parser.m_flag);
        break;
    case CCmdLineParser::GetSecureFlag:
        SECM_LOG_I() << "test GetSecureFlag";
        t_client.GetSecureFlag();
        break;
    case CCmdLineParser::AutoTest:
        SECM_LOG_I() << "Auto Test";
        t_client.AutoTest(parser.m_rounds);
        break;
    case CCmdLineParser::InjectOemKey:
        SECM_LOG_I() << "Inject Oem Key";
        t_client.InjectOEMKey(parser.m_key_id, parser.m_payload_path);
        break;
    case CCmdLineParser::InjectSWK1K2:
        SECM_LOG_I() << "Inject swk1 swk2";
        t_client.InjectSWK1K2(parser.m_swk1_path, parser.m_swk2_path);
        break;
    case CCmdLineParser::GetKeyStatus:
        SECM_LOG_I() << "Get Key Status";
        t_client.GetKeyStatus(parser.m_key_id);
        break;
    case CCmdLineParser::GetPublicKeyCheckSum:
        SECM_LOG_I() << "Get public key checksum";
        t_client.GetPublicKeyCheckSum();
        break;
    case CCmdLineParser::ResetRPAKey:
        SECM_LOG_I() << "Reset RPA Key";
        t_client.ResetRPAKey(parser.m_payload_path);
        break;
    case CCmdLineParser::GetOemData:
        SECM_LOG_I() << "Get Key Data";
        t_client.GetOemData(parser.m_key_id);
        break;
    case CCmdLineParser::GetTC377Lifecycle:
        SECM_LOG_I() << "Get TC377 Lifecycle";
        t_client.GetTC377Lifecycle();
        break;
    case CCmdLineParser::SetJtagPflashPassword:
        SECM_LOG_I() << "Set Jtag and Pflash Password";
        t_client.SetJtagPflashPassword(parser.m_jtag_hex, parser.m_pflash_hex,
                                       0x01);
        break;
    case CCmdLineParser::EraseJtagPflashPassword:
        SECM_LOG_I() << "Erase Jtag and Pflash Password";
        t_client.SetJtagPflashPassword(parser.m_jtag_hex, parser.m_pflash_hex,
                                       0x00);
        break;
    case CCmdLineParser::GetJtagPflashProtectionStatus:
        SECM_LOG_I() << "Get Jtag and Pflash Protection Status";
        t_client.GetJtagPflashProtectionStatus();
        break;
    case CCmdLineParser::GetHSMStatus:
        SECM_LOG_I() << "Get HSM Status";
        t_client.GetHSMStatus();
        break;
    default:
        break;
    }
    return 0;
}
}  // namespace handleCMD

int main(int argc, char *argv[]) {
    try { /* Initalize adaptive AUTOSAR middleware components */
          /* the Persistency shall read in the manifest information and prepare
             the access structures to all Key- Value Storages and File Storages
             that are defined in the manifest */
          // ara::log::Logger &myLogger{ara::log::CreateLogger(
          //     "SecM", "SecManagerClient", ara::log::LogLevel::kVerbose)};
        SecMLogInit();
        ara::core::Result<void> rt{ara::core::Initialize()};
        if (rt.HasValue() == false) {
            ara::core::ErrorCode ec{rt.Error()};
            return EXIT_FAILURE;
        }

        const std::string APP_NAME{
            "/Exe_Proc_SecManagerClient"};  // unique identifier
        // This function initialises COM-Runtime
        static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

        std::signal(SIGINT, &Executable::signalHandler);
        std::signal(SIGTERM, &Executable::signalHandler);

        SECM_LOG_D() << "hello SecManagerClient v1.0 OK?";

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
