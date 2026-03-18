#include <iostream>
#include <chrono>
#include <csignal>
#include <limits>

#include <ara/runtime.h>
#include "consolechannel.hpp"
#include "aralogchannel.hpp"
#include "logcontextcapturer.hpp"
#include "asynclogwriter.hpp"
#include "componentParameterRef.hpp"
#include "jsonpersistence.hpp"
#include "commonpath.hpp"
#include "executable.hpp"
#include "SecRequester.hpp"
#include "message_diag.hpp"
#include "security_otacontainer_signatureverify.hpp"
#include "security_otacontainer_decrypt.hpp"
#include "typesdefine.hpp"

using bosch::bsw::otaclient::ComponentParameterRef;
using bosch::bsw::otaclient::DataMgr;
using bosch::bsw::otaclient::SecRequester;
using bosch::bsw::otaclient::SignatureVerifyResult;
using bosch::bsw::otaclient::AesDecryptResult;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::log::AralogChannel;
using bosch::bsw::swupdate::log::AsyncLogWriter;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;
using bosch::bsw::Vector;
using bosch::bsw::UInt8;

namespace Executable
{
extern "C" {
static void signalHandler(std::int32_t signal)
{
    std::ignore = signal;
    Executable::stopMain.store(true);
}
}
}

// -----------------------------------------------------------------------
// 测试1：通过SecRequester消息链路触发（完整链路）
// -----------------------------------------------------------------------
void test_via_secrequester(SecRequester& secRequester)
{
    std::cout << "\n[Test] Triggering via SecRequester message callback..." << std::endl;

    // 构造一个DiagVerifyReq消息触发回调
    // SignatureVerification里不用msg内容，所以空消息就够了
    Vector<bosch::bsw::UInt8> dummySigValue{};
    auto msgPtr = std::make_unique<bosch::bsw::otaclient::DiagVerifyReq>(dummySigValue);

    // 直接调用回调，模拟EventService触发
    secRequester.SignatureVerification(*msgPtr);

    std::cout << "[Test] SecRequester callback completed, check logs for result." << std::endl;
}

// -----------------------------------------------------------------------
// 测试2：直接调用底层接口（绕过SecRequester）
// -----------------------------------------------------------------------
void test_signature_verify_direct(ComponentParameterRef& parameterRef)
{
    std::cout << "\n[Test] Direct Signature Verify..." << std::endl;

    const std::string encrypted_file_path = "/ota/update_encrypted.zip";
    const std::string ecdsa_file_path     = "/ota/update.ecdsa";

    const auto start = std::chrono::steady_clock::now();
    SignatureVerifyResult result = bosch::bsw::otaclient::Otacontainer_Signature_Verify(
        parameterRef, encrypted_file_path, ecdsa_file_path);
    const auto end = std::chrono::steady_clock::now();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "[Test] Result: " << static_cast<uint8_t>(result)
              << " | Time: " << ms.count() << "ms" << std::endl;
    std::cout << "[Test] " << (result == SignatureVerifyResult::E_SUCCESS ? "PASS" : "FAIL") << std::endl;
}

// -----------------------------------------------------------------------
// 测试3：直接调用解密接口
// -----------------------------------------------------------------------
void test_decrypt_direct(ComponentParameterRef& parameterRef)
{
    std::cout << "\n[Test] Direct AES Decrypt..." << std::endl;

    const std::string encrypted_file_path  = "/ota/update_encrypted.zip";
    const std::string decrypted_file_path  = "/ota/update_decrypted.zip";

    const uint8_t iv[16] = {
        0x3A, 0xA7, 0xD4, 0xE3, 0xE9, 0x9F, 0xA0, 0x0C,
        0x2E, 0xC8, 0xBE, 0x8A, 0x62, 0x01, 0xA4, 0x55
    };
    const uint8_t container_hash[32] = {
        0x28, 0x67, 0xc8, 0xb5, 0xbc, 0xdc, 0xa4, 0xea,
        0x6c, 0x40, 0x65, 0xf8, 0x48, 0x7f, 0xbf, 0x8a,
        0xe5, 0xcb, 0x73, 0xb4, 0x4f, 0xc8, 0x7a, 0x1a,
        0x30, 0x19, 0x66, 0x34, 0xd7, 0xf9, 0x97, 0x27
    };

    const auto start = std::chrono::steady_clock::now();
    AesDecryptResult result = bosch::bsw::otaclient::Otacontainer_Decrypt(
        parameterRef, encrypted_file_path, decrypted_file_path, &iv[0], &container_hash[0]);
    const auto end = std::chrono::steady_clock::now();
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "[Test] Result: " << static_cast<uint8_t>(result)
              << " | Time: " << ms.count() << "ms" << std::endl;
    std::cout << "[Test] " << (result == AesDecryptResult::E_SUCCESS ? "PASS" : "FAIL") << std::endl;
}

// -----------------------------------------------------------------------
// main
// -----------------------------------------------------------------------
int main(int argc, char* argv[])
{
    std::ignore = argc;
    std::ignore = argv;

    try {
        const std::string APP_NAME{"/sec_test_client"};
        std::ignore = std::signal(SIGINT,  &Executable::signalHandler);
        std::ignore = std::signal(SIGTERM, &Executable::signalHandler);

        // const ara::core::Result<void> rt{ara::core::Initialize()};
        // if (!rt.HasValue()) {
        //     std::cerr << "ara::core init failed: " << rt.Error().Message() << std::endl;
        //     return EXIT_FAILURE;
        // }

        // const AralogChannel::Ptr aralogChannel = std::make_shared<AralogChannel>(
        //     "SEC", "SecTestClient", LogLevel::LTrace);
        const ConsoleChannel::Ptr consoleChannel = std::make_shared<ConsoleChannel>(
            "ConsoleChannel", LogLevel::LTrace);

        Logger::Ptr logger = Logger::get();
        //logger->add(aralogChannel);
        logger->add(consoleChannel);
        AsyncLogWriter::Ptr logWriter = std::make_shared<AsyncLogWriter>();
        logger->setWriter(logWriter);

        {
            Persistence::Ptr persistence = std::make_shared<JsonPersistence>(
                bosch::bsw::ota_paths::BASE_DIR + "/persist/ota.db");
            DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger, persistence);
            ComponentParameterRef parameterRef(logger, persistence, dataMgr);
            //std::ignore = ara::Runtime::GetInstance(APP_NAME);

            // 构造SecRequester实例
            auto secRequester = std::make_unique<SecRequester>(
                parameterRef,
                std::make_unique<Event>(EventId::EventSecRequester));
            secRequester->start();

            // 交互式菜单
            while (!Executable::stopMain.load()) {
                std::cout << "\n========================================" << std::endl;
                std::cout << "  SecRequester Test Client" << std::endl;
                std::cout << "========================================" << std::endl;
                std::cout << "  1. Test via SecRequester (full callback chain)" << std::endl;
                std::cout << "  2. Test Signature Verify (direct)" << std::endl;
                std::cout << "  3. Test AES Decrypt (direct)" << std::endl;
                std::cout << "  4. Full Flow (direct: verify + decrypt)" << std::endl;
                std::cout << "  5. Test MD5 calculation via SecRequester" << std::endl;
                std::cout << "  0. Exit" << std::endl;
                std::cout << "========================================" << std::endl;
                std::cout << "Please select: ";

                int choice = -1;
                std::cin >> choice;

                if (std::cin.fail()) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Invalid input, please try again." << std::endl;
                    continue;
                }

                switch (choice) {
                    case 1:
                        test_via_secrequester(*secRequester);
                        std::this_thread::sleep_for(std::chrono::milliseconds(500));
                        std::cout << "\n[Result] check above logs for details" << std::endl;
                        break;
                    case 2:
                        test_signature_verify_direct(parameterRef);
                        break;
                    case 3:
                        test_decrypt_direct(parameterRef);
                        break;
                    case 4:
                        test_signature_verify_direct(parameterRef);
                        test_decrypt_direct(parameterRef);
                        break;
                    case 5: {
                        std::string file_path;
                        std::cout << "Enter file path: ";
                        std::cin >> file_path;

                        auto md5_result = secRequester->ComputeFileMd5(file_path);

                        if (md5_result.empty()) {
                            std::cout << "[Test] MD5 calculation failed\n";
                            } else {
                                std::cout << "[Test] MD5: ";
                                for (auto byte : md5_result) {
                                printf("%02x", byte);
                            }
                        std::cout << std::endl;
                        std::this_thread::sleep_for(std::chrono::milliseconds(500));
                        std::cout << "\n[Result] check above logs for details" << std::endl;
                        }
                        break;
                    }
                    case 0:
                        Executable::stopMain.store(true);
                        break;
                    default:
                        std::cout << "Invalid option." << std::endl;
                        break;
                }
            }

            secRequester->stop();
            Log_Info(logger) << "SecTestClient Exit";
        }

        logger->fini();
        logWriter.reset();
        //std::ignore = ara::core::Deinitialize();
    }
    catch (const std::exception& ex) {
        std::cerr << "Exception: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch (...) {
        return EXIT_FAILURE;
    }
    return 0;
}