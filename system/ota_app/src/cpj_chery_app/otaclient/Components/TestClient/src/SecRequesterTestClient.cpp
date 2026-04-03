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
#include "security_app_rpmb_keyinjection.hpp"
#include <cstring>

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

// chery test signature
const std::vector<uint8_t> signature = {
    0x03, 0xDD, 0x1F, 0xE3, 0x1F, 0x98, 0x47, 0xFA, 0x4B, 0xFD, 0xA6, 0x55,
    0x4C, 0xEF, 0x93, 0x13, 0x8F, 0x2A, 0x61, 0xA6, 0xE6, 0x0D, 0x6C, 0x2C,
    0xB3, 0xF6, 0xBF, 0x70, 0x97, 0xD3, 0x98, 0x58, 0x95, 0x35, 0xDB, 0x68,
    0xB7, 0x37, 0xE6, 0xA8, 0xA6, 0xF7, 0x71, 0xFB, 0xC3, 0x78, 0xC9, 0xC3,
    0xE9, 0x33, 0x8B, 0xB1, 0x44, 0x01, 0x5B, 0x56, 0x64, 0xAF, 0x47, 0x1B,
    0x0B, 0xED, 0xF7, 0xBC, 0xC6, 0x40, 0x57, 0x0D, 0x9D, 0x1C, 0xBD, 0xD0,
    0x4E, 0xAF, 0x0F, 0xDC, 0x4C, 0x00, 0x14, 0xEA, 0xBA, 0x9B, 0x5A, 0xB5,
    0xD6, 0x21, 0x9F, 0xE3, 0x8B, 0xCC, 0xA7, 0xE0, 0xBC, 0x69, 0x2E, 0x86,
    0x7E, 0x2F, 0x8B, 0xA9, 0x43, 0xB0, 0x3B, 0x66, 0x8B, 0xC9, 0x60, 0xCB,
    0xD0, 0xE6, 0x34, 0x61, 0x2A, 0x08, 0x55, 0x28, 0x02, 0xFC, 0x15, 0xAE,
    0x7A, 0x21, 0x5A, 0x38, 0xD0, 0x61, 0x14, 0x4E, 0x71, 0x57, 0xC2, 0xF4,
    0x0D, 0x4D, 0xC8, 0x06, 0x29, 0x5D, 0x13, 0xB9, 0xBB, 0x0A, 0x4F, 0x38,
    0x1A, 0x92, 0x1A, 0x7F, 0xE2, 0x27, 0x8B, 0x27, 0xD3, 0x2B, 0xF6, 0x25,
    0x86, 0x4B, 0x23, 0x94, 0xE8, 0xBC, 0x18, 0x12, 0x78, 0xEC, 0x4C, 0x5B,
    0xFB, 0x49, 0xB0, 0x5B, 0x53, 0x4A, 0xBA, 0x05, 0xFF, 0x08, 0x57, 0xB4,
    0x7E, 0x83, 0x10, 0x4C, 0x80, 0xCF, 0xFB, 0x5B, 0x20, 0x63, 0xCD, 0xB5,
    0x02, 0xC0, 0xF7, 0x01, 0x65, 0x35, 0xFE, 0x3A, 0xFA, 0xFB, 0x1D, 0x33,
    0x2A, 0xA8, 0x6E, 0x50, 0xA1, 0xE4, 0x84, 0x2E, 0x06, 0xEA, 0x69, 0x5E,
    0x4C, 0xB5, 0xFB, 0xA6, 0x97, 0xA1, 0xDD, 0x6D, 0xAA, 0x7A, 0xB3, 0x3D,
    0x9C, 0x15, 0x26, 0x60, 0xF5, 0x28, 0xBB, 0xE8, 0xB2, 0x01, 0x01, 0x4F,
    0x92, 0x98, 0xC4, 0x11, 0xA6, 0xA0, 0x86, 0xE4, 0x62, 0x0B, 0x73, 0x4B,
    0x51, 0xCC, 0x5D, 0x77, 0xCF, 0xE1, 0x37, 0xFD, 0x14, 0xC1, 0x32, 0x85,
    0x4E, 0x4E, 0x08, 0xEB, 0x5C, 0x7B, 0x54, 0x43, 0x82, 0x67, 0x1E, 0xFD,
    0x4E, 0x31, 0x76, 0x99, 0x53, 0x70, 0x13, 0x7C, 0x2B, 0x3F, 0xF8, 0xA8,
    0x6D, 0x55, 0x3C, 0x00, 0xEE, 0x2D, 0x68, 0xC9, 0xBD, 0x9B, 0x7D, 0x80,
    0x1B, 0xED, 0x95, 0xCA, 0xF7, 0x5B, 0x69, 0x19, 0xD0, 0xD8, 0xF9, 0xD2,
    0x3D, 0x87, 0x5E, 0x9E, 0x09, 0xB8, 0x30, 0x0C, 0xA0, 0xB5, 0x3B, 0xC1,
    0xD9, 0x77, 0x5A, 0xAA, 0x70, 0x06, 0xF3, 0x0F, 0x3A, 0xD3, 0xFD, 0xB4,
    0xDA, 0x01, 0x23, 0xFB, 0x3E, 0xF5, 0x2E, 0xEE, 0x2D, 0xED, 0xD8, 0x72,
    0xFE, 0xA8, 0x66, 0xF2, 0x94, 0x40, 0x30, 0x7E, 0x49, 0x1D, 0x10, 0x03,
    0xB2, 0xDD, 0x7B, 0x72, 0x5E, 0x3A, 0xC4, 0xFE, 0x89, 0xEF, 0x64, 0xA7,
    0xF8, 0x7E, 0x7D, 0x6A, 0x22, 0xE5, 0xC8, 0x2A, 0x31, 0x5E, 0xB7, 0xA1
};

// ============================================================
// Default test keys — 可按需替换为真实密钥
// ============================================================

// AES-256 plaintext key (keyid=0x01, 32 bytes)
static const uint8_t g_default_aes_key[32] = {
    0x7A, 0xB6, 0xB6, 0x55, 0xA8, 0xB1, 0x9F, 0xA1,
    0xBC, 0xC1, 0x1B, 0x2E, 0x77, 0x3A, 0x32, 0xFF,
    0x57, 0x6C, 0xA2, 0x4A, 0x58, 0xCD, 0xFC, 0x2C,
    0x09, 0xE4, 0x05, 0x4F, 0x6E, 0xDC, 0x94, 0x49
};

// ECDSA P-256 public key PEM encoded (keyid=0x02, 178 bytes)
static const uint8_t g_default_ecdsa_key[178] = {
  0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x42, 0x45, 0x47, 0x49, 0x4e, 0x20, 0x50,
  0x55, 0x42, 0x4c, 0x49, 0x43, 0x20, 0x4b, 0x45, 0x59, 0x2d, 0x2d, 0x2d,
  0x2d, 0x2d, 0x0a, 0x4d, 0x46, 0x6b, 0x77, 0x45, 0x77, 0x59, 0x48, 0x4b,
  0x6f, 0x5a, 0x49, 0x7a, 0x6a, 0x30, 0x43, 0x41, 0x51, 0x59, 0x49, 0x4b,
  0x6f, 0x5a, 0x49, 0x7a, 0x6a, 0x30, 0x44, 0x41, 0x51, 0x63, 0x44, 0x51,
  0x67, 0x41, 0x45, 0x78, 0x47, 0x74, 0x54, 0x2b, 0x42, 0x36, 0x51, 0x4e,
  0x38, 0x4c, 0x77, 0x50, 0x39, 0x56, 0x2b, 0x57, 0x56, 0x77, 0x31, 0x75,
  0x58, 0x75, 0x45, 0x42, 0x79, 0x73, 0x67, 0x0a, 0x30, 0x52, 0x6f, 0x34,
  0x33, 0x52, 0x67, 0x46, 0x72, 0x49, 0x34, 0x6a, 0x63, 0x4a, 0x53, 0x43,
  0x6f, 0x52, 0x69, 0x7a, 0x65, 0x42, 0x41, 0x37, 0x43, 0x53, 0x6f, 0x77,
  0x6e, 0x58, 0x65, 0x44, 0x56, 0x44, 0x68, 0x64, 0x55, 0x6e, 0x43, 0x68,
  0x4c, 0x6a, 0x58, 0x37, 0x57, 0x31, 0x46, 0x39, 0x44, 0x65, 0x6a, 0x42,
  0x70, 0x6b, 0x45, 0x77, 0x52, 0x67, 0x3d, 0x3d, 0x0a, 0x2d, 0x2d, 0x2d,
  0x2d, 0x2d, 0x45, 0x4e, 0x44, 0x20, 0x50, 0x55, 0x42, 0x4c, 0x49, 0x43,
  0x20, 0x4b, 0x45, 0x59, 0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x0a
};


// RSA-2048 public key PEM encoded (keyid=0x03, 460 bytes)
static const uint8_t g_default_rsa_key[460] = {
  0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x42, 0x45, 0x47, 0x49, 0x4e, 0x20, 0x50,
  0x55, 0x42, 0x4c, 0x49, 0x43, 0x20, 0x4b, 0x45, 0x59, 0x2d, 0x2d, 0x2d,
  0x2d, 0x2d, 0x0a, 0x4d, 0x49, 0x49, 0x42, 0x49, 0x6a, 0x41, 0x4e, 0x42,
  0x67, 0x6b, 0x71, 0x68, 0x6b, 0x69, 0x47, 0x39, 0x77, 0x30, 0x42, 0x41,
  0x51, 0x45, 0x46, 0x41, 0x41, 0x4f, 0x43, 0x41, 0x51, 0x38, 0x41, 0x4d,
  0x49, 0x49, 0x42, 0x43, 0x67, 0x4b, 0x43, 0x41, 0x51, 0x45, 0x41, 0x6c,
  0x36, 0x64, 0x36, 0x78, 0x36, 0x58, 0x50, 0x55, 0x45, 0x4b, 0x6c, 0x38,
  0x63, 0x54, 0x64, 0x6e, 0x6d, 0x52, 0x38, 0x0a, 0x51, 0x64, 0x34, 0x7a,
  0x73, 0x64, 0x72, 0x46, 0x35, 0x33, 0x6b, 0x48, 0x78, 0x51, 0x77, 0x35,
  0x75, 0x52, 0x46, 0x41, 0x61, 0x4b, 0x43, 0x62, 0x2f, 0x64, 0x44, 0x38,
  0x70, 0x58, 0x39, 0x37, 0x76, 0x53, 0x79, 0x6a, 0x77, 0x4c, 0x4b, 0x38,
  0x53, 0x58, 0x73, 0x31, 0x37, 0x34, 0x43, 0x43, 0x4a, 0x62, 0x4f, 0x2f,
  0x55, 0x50, 0x6a, 0x2b, 0x4d, 0x75, 0x73, 0x75, 0x41, 0x79, 0x4a, 0x6a,
  0x0a, 0x59, 0x53, 0x32, 0x2f, 0x46, 0x59, 0x39, 0x6c, 0x31, 0x58, 0x6a,
  0x5a, 0x34, 0x74, 0x46, 0x36, 0x44, 0x6d, 0x71, 0x6a, 0x46, 0x63, 0x79,
  0x78, 0x41, 0x6f, 0x78, 0x47, 0x73, 0x6c, 0x75, 0x6d, 0x5a, 0x7a, 0x48,
  0x51, 0x62, 0x75, 0x2f, 0x38, 0x6d, 0x5a, 0x49, 0x77, 0x33, 0x73, 0x64,
  0x70, 0x43, 0x76, 0x31, 0x5a, 0x49, 0x35, 0x78, 0x34, 0x54, 0x73, 0x2b,
  0x58, 0x71, 0x6c, 0x30, 0x57, 0x0a, 0x35, 0x7a, 0x73, 0x66, 0x34, 0x77,
  0x6a, 0x64, 0x34, 0x6c, 0x41, 0x43, 0x66, 0x31, 0x36, 0x50, 0x55, 0x6a,
  0x67, 0x43, 0x65, 0x47, 0x4e, 0x6b, 0x63, 0x2f, 0x58, 0x31, 0x4d, 0x31,
  0x58, 0x53, 0x35, 0x35, 0x69, 0x37, 0x67, 0x6f, 0x54, 0x4b, 0x77, 0x43,
  0x2b, 0x76, 0x52, 0x4b, 0x4d, 0x70, 0x7a, 0x75, 0x39, 0x43, 0x74, 0x6d,
  0x76, 0x30, 0x46, 0x4c, 0x42, 0x55, 0x78, 0x53, 0x4b, 0x74, 0x0a, 0x64,
  0x33, 0x47, 0x34, 0x44, 0x5a, 0x4b, 0x2f, 0x6b, 0x66, 0x77, 0x67, 0x35,
  0x38, 0x6a, 0x66, 0x2b, 0x34, 0x2f, 0x47, 0x7a, 0x56, 0x5a, 0x33, 0x64,
  0x74, 0x34, 0x4a, 0x4f, 0x6d, 0x63, 0x47, 0x2b, 0x6f, 0x47, 0x68, 0x36,
  0x65, 0x73, 0x73, 0x54, 0x59, 0x67, 0x6d, 0x58, 0x66, 0x57, 0x4c, 0x78,
  0x5a, 0x69, 0x43, 0x48, 0x59, 0x54, 0x69, 0x39, 0x66, 0x54, 0x56, 0x71,
  0x41, 0x50, 0x6e, 0x0a, 0x43, 0x41, 0x46, 0x46, 0x57, 0x43, 0x52, 0x68,
  0x45, 0x6a, 0x44, 0x69, 0x48, 0x62, 0x50, 0x32, 0x37, 0x5a, 0x37, 0x66,
  0x42, 0x73, 0x6d, 0x63, 0x55, 0x47, 0x53, 0x44, 0x57, 0x4a, 0x46, 0x44,
  0x69, 0x48, 0x46, 0x4c, 0x73, 0x49, 0x42, 0x43, 0x42, 0x61, 0x35, 0x49,
  0x2f, 0x45, 0x57, 0x2b, 0x4b, 0x54, 0x76, 0x4f, 0x64, 0x52, 0x6e, 0x49,
  0x76, 0x32, 0x6b, 0x46, 0x47, 0x6e, 0x39, 0x30, 0x0a, 0x59, 0x51, 0x49,
  0x44, 0x41, 0x51, 0x41, 0x42, 0x0a, 0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x45,
  0x4e, 0x44, 0x20, 0x50, 0x55, 0x42, 0x4c, 0x49, 0x43, 0x20, 0x4b, 0x45,
  0x59, 0x2d, 0x2d, 0x2d, 0x2d, 0x2d, 0x0a
};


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
    Vector<bosch::bsw::UInt8> sigValue(signature.begin(), signature.end());
    auto msgPtr = std::make_unique<bosch::bsw::otaclient::DiagVerifyReq>(sigValue);

    // 直接调用回调，模拟EventService触发
    secRequester.SecureVerification(*msgPtr);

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

static void run_injection(const char* test_name, uint8_t* payload, size_t payload_size)
{
    std::cout << "\n[Test] === " << test_name << " ===" << std::endl;
    std::cout << "[Test] keyid=0x" << std::hex << (int)payload[0]
              << " key_len=" << std::dec
              << ((static_cast<uint16_t>(payload[1]) << 8) | payload[2])
              << std::endl;

    security_app::KeyInjectHandle handle;

    // Step1: 校验 keyid / key_len，初始化 key store
    uint8_t ret = handle.security_app_subfunc01(payload);
    std::cout << "[Test] subfunc01 result: 0x" << std::hex << (int)ret << std::dec;
    if (ret == 0x00) {
        std::cout << " (OK)" << std::endl;
    } else {
        std::cout << " (FAIL)" << std::endl;
        return;
    }

    // Step2: 执行注入
    handle.security_app_injection(payload);

    // Step3: 查询注入结果
    uint8_t status = handle.security_app_subfunc03();
    std::cout << "[Test] subfunc03 result: 0x" << std::hex << (int)status << std::dec << std::endl;
    std::cout << "[Test] " << test_name << ": " << (status == 0x00 ? "PASS" : "FAIL") << std::endl;
}

void test_verify_all_keys_exist()
{
    std::cout << "\n[Test] === Verify All Keys Exist ===" << std::endl;

    const std::vector<std::pair<uint8_t, std::string>> key_list = {
        {0x01, "AES-256      "},
        {0x02, "ECDSA P-256  "},
        {0x03, "RSA-2048     "}
    };

    int64_t hb_res = hb_st_key_init(nullptr, nullptr);
    if (hb_res != HBST_OK) {
        std::cout << "[Test] hb_st_key_init failed: 0x" << std::hex << hb_res << std::endl;
        return;
    }

    for (const auto& entry : key_list)
    {
        const uint8_t keyid    = entry.first;
        const std::string name = entry.second;
        const std::string key_path = "/storage/secure/RB_SEC_STORAGE_" + std::to_string(keyid);

        int64_t key_id = hb_st_key_import(key_path.c_str(), nullptr);

        std::cout << "[Test] keyid=0x" << std::hex << (int)keyid
                  << " [" << name << "] path=" << key_path << " -> ";
        if (key_id >= 0) {
            std::cout << "EXISTS   (key_id=" << std::dec << key_id << ") [PASS]" << std::endl;
        } else {
            std::cout << "NOT FOUND (err=0x" << std::hex << key_id << ") [FAIL]" << std::endl;
        }
    }

    hb_st_key_deinit();
    std::cout << "[Test] === Verify Done ===" << std::endl;
}

// -----------------------------------------------------------------------
// AES-256 key 注入 (keyid=0x01, keylen=32)
// -----------------------------------------------------------------------
void test_inject_aes_key()
{
    constexpr uint16_t KEY_LEN = 32;
    uint8_t payload[3 + KEY_LEN] = {0};
    payload[0] = 0x01;                          // keyid
    payload[1] = static_cast<uint8_t>(KEY_LEN >> 8);   // key_len 高位
    payload[2] = static_cast<uint8_t>(KEY_LEN & 0xFF); // key_len 低位
    memcpy(payload + 3, g_default_aes_key, KEY_LEN);

    run_injection("AES-256 Key Injection (keyid=0x01)", payload, sizeof(payload));
}

// -----------------------------------------------------------------------
// ECDSA public key 注入 (keyid=0x02, keylen=178)
// ECDSA P-256 public key, DER encoded, 178 bytes
// -----------------------------------------------------------------------
void test_inject_ecdsa_key()
{
    constexpr uint16_t KEY_LEN = 178;
    uint8_t payload[3 + KEY_LEN] = {0};
    payload[0] = 0x02;                          // keyid
    payload[1] = static_cast<uint8_t>(KEY_LEN >> 8);
    payload[2] = static_cast<uint8_t>(KEY_LEN & 0xFF);
    memcpy(payload + 3, g_default_ecdsa_key, KEY_LEN);

    run_injection("ECDSA P-256 Public Key Injection (keyid=0x02)", payload, sizeof(payload));
}

// -----------------------------------------------------------------------
// RSA-2048 public key 注入 (keyid=0x03, keylen=460)
// RSA-2048 public key DER encoded, 460 bytes
// -----------------------------------------------------------------------
void test_inject_rsa_key()
{
    constexpr uint16_t KEY_LEN = 460;
    uint8_t payload[3 + KEY_LEN] = {0};
    payload[0] = 0x03;                          // keyid
    payload[1] = static_cast<uint8_t>(KEY_LEN >> 8);
    payload[2] = static_cast<uint8_t>(KEY_LEN & 0xFF);
    memcpy(payload + 3, g_default_rsa_key, KEY_LEN);

    run_injection("RSA-2048 Public Key Injection (keyid=0x03)", payload, sizeof(payload));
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
                std::cout << "  6. Inject AES-256 Key       (keyid=0x01, len=32)" << std::endl;
                std::cout << "  7. Inject ECDSA P-256 Key   (keyid=0x02, len=178)" << std::endl;
                std::cout << "  8. Inject RSA-2048 Key      (keyid=0x03, len=460)" << std::endl;
                std::cout << "  9. Verify All Keys Exist" << std::endl;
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
                    case 6:
                        test_inject_aes_key();
                        break;
                    case 7:
                        test_inject_ecdsa_key();
                        break;
                    case 8:
                        test_inject_rsa_key();
                        break;
                    case 9:
                        test_verify_all_keys_exist();
                        break;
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