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

/// @file         src/app/otaclient/Components/SecRequester/src/SecRequester.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include <fstream>
#include "SecRequester.hpp"
#include "message_fun.hpp"
#include "message_da.hpp"
#include "message_diag.hpp"

#define PACKAGE_FILE_PATH "/ota/bsw/update.zip"
#define SECURITY_FILE_PATH "/ota/bsw/sign"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::log::Logger;
using swupdate::per::Persistence;

SecRequester::SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "SecRequester"}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create SecRequester";
    registerEventCallback(MsgId::kDiagVerifyCheck, std::bind(&SecRequester::SignatureVerification, this, std::placeholders::_1));
    registerEventCallback(MsgId::kDiagMd5Check, std::bind(&SecRequester::ComputeFileMd5Handler, this, std::placeholders::_1));
 }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::start()
{
    EventService::start();
    Log_Debug(m_paraRef.log) << "start";

}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::stop()
{
    EventService::stop();
    Log_Debug(m_paraRef.log) << "stop";
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::SignatureVerification([[maybe_unused]]const Message& msg) // PRQA S 4327 # This is a test code and will be adapted in upcoming implementation.
{
    /*===================================================================
    //Dummy testing code. It shall be removed once original code updated
    const std::string package_file_path ="/ota/update.zip";
    const std::string update_encrypted_file_path ="/ota/update_encrypted.zip";
    const std::string ecdsa_file_path ="/ota/update.ecdsa";
    const uint8_t iv[16] = {0x3A, 0xA7, 0xD4, 0xE3, 0xE9, 0x9F, 0xA0, 0x0C, 0x2E, 0xC8, 0xBE, 0x8A, 0x62, 0x01, 0xA4, 0x55};

    const uint8_t container_hash[32] = {0x28, 0x67, 0xc8, 0xb5, 0xbc, 0xdc, 0xa4, 0xea, 0x6c, 0x40, 0x65, 0xf8, 0x48, 0x7f, 0xbf, 0x8a,
        0xe5, 0xcb, 0x73, 0xb4, 0x4f, 0xc8, 0x7a, 0x1a, 0x30, 0x19, 0x66, 0x34, 0xd7, 0xf9, 0x97, 0x27};

    // auto msgPtr = std::make_unique<DiagVerifyRes>(bool(uint8_t(0)));
    // m_event.sendEvent(EventId::EventDiagProvider, std::move(msgPtr));

    //ComponentParameterRef& m_paraRef;
    const auto startTime_sign = std::chrono::steady_clock::now();
    SignatureVerifyResult sign_result = SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    sign_result = Otacontainer_Signature_Verify(m_paraRef, update_encrypted_file_path, ecdsa_file_path);
    const auto endTime_sign = std::chrono::steady_clock::now();
    const auto duration_sign = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime_sign - startTime_sign);
    Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration_sign.count()
            << " milliseconds\n";
    Log_Debug(m_paraRef.log) <<"verify signature return value"<<static_cast<uint8_t>(sign_result);

    const auto startTime_decrypt = std::chrono::steady_clock::now();
    AesDecryptResult DecryptResult = AesDecryptResult::E_KEY_INIT_FAIL;
    if(static_cast<uint8_t>(sign_result) == 0U){
        DecryptResult = Otacontainer_Decrypt(m_paraRef, update_encrypted_file_path, "/ota/update_decrypted.zip", &iv[0], &container_hash[0]);
        const auto endTime_decrypt = std::chrono::steady_clock::now();
        const auto duration_decrypt = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime_decrypt - startTime_decrypt);
        Log_Debug(m_paraRef.log)  << "Time taken for decryption:" << std::dec << duration_decrypt.count() << " milliseconds\n";
        Log_Debug(m_paraRef.log) <<"decrypt file return value"<<static_cast<uint8_t>(DecryptResult);
    }
    ========================================================================*/
    const std::string package_file_path = PACKAGE_FILE_PATH;
    const std::string security_file_path = SECURITY_FILE_PATH;
    const auto startTime_sign = std::chrono::steady_clock::now();
    SignatureVerifyResult sign_result = SignatureVerifyResult::E_CERT_SIGNATURE_VERIFY_FAIL;
    sign_result = Otacontainer_OEM_Signature_Verify(m_paraRef, package_file_path, security_file_path);
    const auto endTime_sign = std::chrono::steady_clock::now();
    const auto duration_sign = std::chrono::duration_cast<std::chrono::milliseconds>(
        endTime_sign - startTime_sign);
    Log_Debug(m_paraRef.log) << "Time taken:" << std::dec << duration_sign.count()
            << " milliseconds\n";
    Log_Debug(m_paraRef.log) << "verify signature return value" << static_cast<uint8_t>(sign_result);

    //Dummy return true
    bool verifyResult = (sign_result == SignatureVerifyResult::E_SUCCESS);
    //bool verifyResult = true;
    auto resMsg = std::make_unique<DiagVerifyRes>(verifyResult);
    m_event.sendEvent(msg.getSeqId(),
                      EventId::EventDiagProvider,
                      std::move(resMsg));
}

void SecRequester::ComputeFileMd5Handler(const Message& msg)
{
    const auto* req = dynamic_cast<const DiagMd5Req*>(&msg);
    if (req == nullptr) {
        Log_Error(m_paraRef.log) << "ComputeFileMd5Handler: invalid msg";
        return;
    }

    const std::vector<uint8_t> md5_result = ComputeFileMd5(req->getFilePath());

    auto resMsg = std::make_unique<DiagMd5Res>(md5_result);
    m_event.sendEvent(msg.getSeqId(),
                      EventId::EventDiagProvider,
                      std::move(resMsg));
}

std::vector<uint8_t> SecRequester::ComputeFileMd5(const std::string& file_path) {
    return bosch::bsw::otaclient::calculateFileMd5(m_paraRef, file_path);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch