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
#include <zlib.h>
#include "SecRequester.hpp"
#include "otaclientpath.hpp"
#include "message_fun.hpp"
#include "message_da.hpp"
#include "message_diag.hpp"

#define PACKAGE_FILE_PATH "/ota/bsw/update.zip"
#define RSA_PUBKEY_FILE_PATH "/opt/app/ota_app/ota_client/bin/rsa_pubkey.pem"
#define USE_DIAG_SIGNATURE true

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
using swupdate::utl::deleteFile;

SecRequester::SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
    : EventService{std::move(eventPtr), "SecRequester"}
    , m_paraRef{paraRef}
{
    Log_Debug(m_paraRef.log) << "create SecRequester";
    registerEventCallback(MsgId::kDiagSecurityVerify, std::bind(&SecRequester::SecureVerification, this, std::placeholders::_1));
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

bool SecRequester::ProcessSecureContainerHeader(const String& secureContainerPath,
                                                const String& headerPath,
                                                const String& encryptedContainerPath)
{
    constexpr auto kHeaderSize = static_cast<std::streamsize>(kSecureHeaderSizeBytes);
    constexpr auto kCopyBufferSize = static_cast<std::streamsize>(kSecurePayloadCopyBufferSizeBytes);
    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ifstream secureContainer(secureContainerPath.c_str(), std::ios::binary);
    if (!secureContainer.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open secure container: " << secureContainerPath;
        return false;
    }

    Array<Char, static_cast<std::size_t>(kHeaderSize)> headerBuffer{};
    secureContainer.read(headerBuffer.data(), kHeaderSize);
    const auto readSize = secureContainer.gcount();
    if (readSize != kHeaderSize)
    {
        Log_Error(m_paraRef.log) << "Secure container header size is invalid, expected " << std::dec << kHeaderSize
                                 << " bytes but got " << readSize;
        return false;
    }

    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ofstream headerFile(headerPath.c_str(), std::ios::binary | std::ios::trunc);
    if (!headerFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open secure header file: " << headerPath;
        return false;
    }

    headerFile.write(headerBuffer.data(), readSize);
    if (!headerFile.good())
    {
        Log_Error(m_paraRef.log) << "Failed to write secure header file: " << headerPath;
        return false;
    }

    std::ofstream encryptedContainerFile(encryptedContainerPath.c_str(), std::ios::binary | std::ios::trunc);
    if (!encryptedContainerFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open encrypted container file: " << encryptedContainerPath;
        return false;
    }

    Array<Char, static_cast<std::size_t>(kCopyBufferSize)> payloadBuffer{};
    while (secureContainer.good())
    {
        secureContainer.read(payloadBuffer.data(), kCopyBufferSize);
        const auto payloadSize = secureContainer.gcount();
        if (payloadSize <= 0)
        {
            break;
        }

        encryptedContainerFile.write(payloadBuffer.data(), payloadSize);
        if (!encryptedContainerFile.good())
        {
            Log_Error(m_paraRef.log) << "Failed to write encrypted container file: " << encryptedContainerPath;
            return false;
        }
    }

    Log_Debug(m_paraRef.log) << "Secure container header generated at: " << headerPath;
    Log_Debug(m_paraRef.log) << "Encrypted payload generated at: " << encryptedContainerPath;
    return true;
}

bool SecRequester::ProcessDummySecureContainerPayload(const String& containerFilePath,
                                                      const String& decryptedFilePath)
{
    constexpr auto kHeaderSize = static_cast<std::streamsize>(kSecureHeaderSizeBytes);
    constexpr auto kCopyBufferSize = static_cast<std::streamsize>(kSecurePayloadCopyBufferSizeBytes);

    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ifstream secureContainer(containerFilePath.c_str(), std::ios::binary);
    if (!secureContainer.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open dummy secure container: " << containerFilePath;
        return false;
    }

    Array<Char, static_cast<std::size_t>(kHeaderSize)> headerBuffer{};
    secureContainer.read(headerBuffer.data(), kHeaderSize);
    const auto readSize = secureContainer.gcount();
    if (readSize != kHeaderSize)
    {
        Log_Error(m_paraRef.log) << "Dummy secure container header size is invalid, expected " << std::dec << kHeaderSize
                                 << " bytes but got " << readSize;
        return false;
    }

    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ofstream decryptedFile(decryptedFilePath.c_str(), std::ios::binary | std::ios::trunc);
    if (!decryptedFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open decrypted payload file: " << decryptedFilePath;
        return false;
    }

    Array<Char, static_cast<std::size_t>(kCopyBufferSize)> payloadBuffer{};
    while (secureContainer.good())
    {
        secureContainer.read(payloadBuffer.data(), kCopyBufferSize);
        const auto payloadSize = secureContainer.gcount();
        if (payloadSize <= 0)
        {
            break;
        }

        decryptedFile.write(payloadBuffer.data(), payloadSize);
        if (!decryptedFile.good())
        {
            Log_Error(m_paraRef.log) << "Failed to write decrypted payload file: " << decryptedFilePath;
            return false;
        }
    }

    Log_Debug(m_paraRef.log) << "Dummy secure payload generated at: " << decryptedFilePath;
    return true;
}

UInt32 SecRequester::CalculateCrc32(const Vector<UInt8>& data, std::size_t length) const
{
    // Initialize the CRC value to 0
    // PRQA S 2811 # Required by zlib API; Z_NULL is the correct null initializer per zlib convention
    uLong crc = crc32(0L, nullptr, 0);
    
    // Call zlib's crc32 function to calculate the checksum
    // PRQA S 3030 # Required by zlib API; data buffer is contiguous and safely reinterpreted as Bytef
    crc = crc32(crc, reinterpret_cast<const Bytef*>(data.data()), static_cast<uInt>(length));
    
    return static_cast<UInt32>(crc);
}

bool SecRequester::VerifySecureHeaderCrc(const String& headerPath)
{
    std::ifstream headerFile(headerPath.c_str(), std::ios::binary);
    if (!headerFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open secure header file for CRC check: " << headerPath;
        return false;
    }

    headerFile.seekg(0, std::ios::end);
    const auto headerSize = headerFile.tellg();
    if (headerSize <= 0)
    {
        Log_Error(m_paraRef.log) << "Failed to get secure header size for CRC check: " << headerPath;
        return false;
    }

    headerFile.seekg(0, std::ios::beg);
    Vector<UInt8> headerBytes(static_cast<std::size_t>(headerSize));
    // PRQA S 3030 # std::istream::read requires Char*; buffer stores raw binary data safely cast
    headerFile.read(reinterpret_cast<Char*>(headerBytes.data()), headerSize);
    if (headerFile.gcount() != headerSize)
    {
        Log_Error(m_paraRef.log) << "Failed to read secure header for CRC check: " << headerPath;
        return false;
    }

    constexpr std::size_t kCrcByteSize = kSecureHeaderCrcSizeBytes;
    if (headerBytes.size() <= kCrcByteSize)
    {
        Log_Error(m_paraRef.log) << "Secure header size is too small for CRC check: " << headerBytes.size();
        return false;
    }

    const std::size_t crcOffset = headerBytes.size() - kCrcByteSize;

    //Using big endian
    const UInt32 extractedCrc = (static_cast<UInt32>(headerBytes[crcOffset]) << 24U) |
                            (static_cast<UInt32>(headerBytes[crcOffset + 1U]) << 16U) |
                            (static_cast<UInt32>(headerBytes[crcOffset + 2U]) << 8U) |
                            static_cast<UInt32>(headerBytes[crcOffset + 3U]);


    const UInt32 calculatedCrc = CalculateCrc32(headerBytes, crcOffset);
    if (calculatedCrc != extractedCrc)
    {
        Log_Error(m_paraRef.log) << "Secure header CRC check failed, extracted=" << std::hex << extractedCrc
                                 << " calculated=" << calculatedCrc;
        return false;
    }

    Log_Debug(m_paraRef.log) << "Secure header CRC check passed";
    return true;
}

bool SecRequester::ExtractSecureHeaderEcdsa(const String& headerPath, const String& ecdsaPath)
{
    constexpr std::size_t kEcdsaByteSize = kSecureHeaderEcdsaSizeBytes;
    std::ifstream headerFile(headerPath.c_str(), std::ios::binary);
    if (!headerFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open secure header file for ECDSA extraction: " << headerPath;
        return false;
    }

    Vector<UInt8> ecdsaBytes(kEcdsaByteSize);
    // PRQA S 3030 # required by std::istream::read for binary data
    headerFile.read(reinterpret_cast<char*>(ecdsaBytes.data()), static_cast<std::streamsize>(kEcdsaByteSize));
    const auto readSize = headerFile.gcount();
    if (readSize != static_cast<std::streamsize>(kEcdsaByteSize))
    {
        Log_Error(m_paraRef.log) << "Secure header size is too small for ECDSA extraction, expected "
                                 << std::dec << kEcdsaByteSize << " bytes but got " << readSize;
        return false;
    }

    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ofstream ecdsaFile(ecdsaPath.c_str(), std::ios::binary | std::ios::trunc);
    if (!ecdsaFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open ECDSA output file: " << ecdsaPath;
        return false;
    }
    // PRQA S 3030 # std::ostream::write requires const char*; binary buffer safely cast
    ecdsaFile.write(reinterpret_cast<const char*>(ecdsaBytes.data()), static_cast<std::streamsize>(ecdsaBytes.size()));
    if (!ecdsaFile.good())
    {
        Log_Error(m_paraRef.log) << "Failed to write ECDSA output file: " << ecdsaPath;
        return false;
    }

    Log_Debug(m_paraRef.log) << "ECDSA data generated at: " << ecdsaPath;
    return true;
}

bool SecRequester::ExtractIvFromSecureHeader(const String& headerPath,
                                             Array<UInt8, kSecureHeaderIvSizeBytes>& iv) const
{
    constexpr auto kIvOffset = static_cast<std::streamoff>(kSecureHeaderIvOffsetBytes);
    constexpr auto kIvSize = static_cast<std::streamsize>(kSecureHeaderIvSizeBytes);

    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ifstream headerFile(headerPath.c_str(), std::ios::binary);
    if (!headerFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open secure header file for IV extraction: " << headerPath;
        return false;
    }

    headerFile.seekg(kIvOffset, std::ios::beg);
    if (!headerFile.good())
    {
        Log_Error(m_paraRef.log) << "Failed to seek IV offset in secure header: " << headerPath;
        return false;
    }
    // PRQA S 3030 # binary read into uint8_t buffer via required API signature
    headerFile.read(reinterpret_cast<char*>(iv.data()), kIvSize);
    const auto readSize = headerFile.gcount();
    if (readSize != kIvSize)
    {
        Log_Error(m_paraRef.log) << "Secure header does not contain enough IV data, expected "
                                 << std::dec << kIvSize << " bytes but got " << readSize;
        return false;
    }

    Log_Debug(m_paraRef.log) << "IV extracted from secure header offset " << std::showbase << std::hex
                             << kSecureHeaderIvOffsetBytes;
    return true;
}

bool SecRequester::ExtractContainerHashFromSecureHeader(const String& headerPath,
                                                        Array<UInt8, kSecureHeaderContainerHashSizeBytes>& containerHash) const
{
    constexpr auto kContainerHashOffset = static_cast<std::streamoff>(kSecureHeaderContainerHashOffsetBytes);
    constexpr auto kContainerHashSize = static_cast<std::streamsize>(kSecureHeaderContainerHashSizeBytes);

    /* coverity[uninit] FALSE_POSITIVE: std::ifstream constructor always initializes __rdstate_ */
    std::ifstream headerFile(headerPath.c_str(), std::ios::binary);
    if (!headerFile.is_open())
    {
        Log_Error(m_paraRef.log) << "Failed to open secure header file for container hash extraction: " << headerPath;
        return false;
    }

    headerFile.seekg(kContainerHashOffset, std::ios::beg);
    if (!headerFile.good())
    {
        Log_Error(m_paraRef.log) << "Failed to seek container hash offset in secure header: " << headerPath;
        return false;
    }
    // PRQA S 3030 # binary read into buffer; cast required by std::istream
    headerFile.read(reinterpret_cast<char*>(containerHash.data()), kContainerHashSize);
    const auto readSize = headerFile.gcount();
    if (readSize != kContainerHashSize)
    {
        Log_Error(m_paraRef.log) << "Secure header does not contain enough container hash data, expected "
                                 << std::dec << kContainerHashSize << " bytes but got " << readSize;
        return false;
    }

    Log_Debug(m_paraRef.log) << "Container hash extracted from secure header offset " << std::showbase << std::hex
                             << kSecureHeaderContainerHashOffsetBytes;
    return true;
}


bool SecRequester::SecureContainerPreprocess(const String& container_file_path,
                                             const String& header_file_path,
                                             const String& encrypted_file_path,
                                             const String& ecdsa_file_path,
                                             Array<UInt8, kSecureHeaderIvSizeBytes>& iv,
                                             Array<UInt8, kSecureHeaderContainerHashSizeBytes>& container_hash,
                                             DiagSecurityVerifyRes::SecurityVerifyResult& verifyResult)
{
    // Step 1. split secure container
    if (!ProcessSecureContainerHeader(container_file_path, header_file_path, encrypted_file_path))
    {
        Log_Error(m_paraRef.log) << "Failed to split secure container";
        verifyResult = DiagSecurityVerifyRes::SecurityVerifyResult::E_ProcessSecureContainerHeader_FAIL;
        return false;
    }

    // Step 2. verify secure header CRC
    if (!VerifySecureHeaderCrc(header_file_path))
    {
        Log_Error(m_paraRef.log) << "Failed to verify secure header CRC";
        verifyResult = DiagSecurityVerifyRes::SecurityVerifyResult::E_VerifySecureHeaderCrc_FAIL;
        return false;
    }

    // Step 3. extract ECDSA data from secure header
    if (!ExtractSecureHeaderEcdsa(header_file_path, ecdsa_file_path))
    {
        Log_Error(m_paraRef.log) << "Failed to extract ECDSA data from secure header";
        verifyResult = DiagSecurityVerifyRes::SecurityVerifyResult::E_ExtractSecureHeaderEcdsa_FAIL;
        return false;
    }

    // Step 4. extract IV from secure header
    if (!ExtractIvFromSecureHeader(header_file_path, iv))
    {
        Log_Error(m_paraRef.log) << "Failed to extract IV from secure header";
        verifyResult = DiagSecurityVerifyRes::SecurityVerifyResult::E_ExtractIvFromSecureHeader_FAIL;
        return false;
    }

    // Step 5. extract container hash from secure header
    if (!ExtractContainerHashFromSecureHeader(header_file_path, container_hash))
    {
        Log_Error(m_paraRef.log) << "Failed to extract container hash from secure header";
        verifyResult = DiagSecurityVerifyRes::SecurityVerifyResult::E_ExtractContainerHashFromSecureHeader_FAIL;
        return false;
    }

    return true;
}

bool SecRequester::isDummySecurityContainer(const Array<UInt8, kSecureHeaderIvSizeBytes>& iv) const
{
    const Array<UInt8, kSecureHeaderIvSizeBytes> dummy_iv{
        0x11, 0x22, 0x33, 0x44, // PRQA S 2445 # Array aggregate initialization, braces are correct for this type
        0x55, 0x66, 0x77, 0x88,
        0x99, 0xAA, 0xBB, 0xCC,
        0xDD, 0xEE, 0xFF, 0x11};

    return iv == dummy_iv;
}


/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void SecRequester::SecureVerification([[maybe_unused]]const Message& msg) // PRQA S 4327 # This is a test code and will be adapted in upcoming implementation.
{

    //Dummy testing code. It shall be removed once original code updated
    // const String container_file_path = ota_paths::SECURE_CONTAINER_PATH;
    // const String encrypted_file_path = ota_paths::SECURE_ENCRYPT_CONTAINER_PATH;
    // const String decrypted_file_path = ota_paths::SECURE_DECRYPT_CONTAINER_PATH;
    // const String header_file_path = ota_paths::SECURE_HEADER_PATH;
    // const String ecdsa_file_path = ota_paths::SECURE_ECDSA_PATH;
    // Array<UInt8, kSecureHeaderIvSizeBytes> iv{};
    // Array<UInt8, kSecureHeaderContainerHashSizeBytes> container_hash{};
    // using SecurityVerifyResult = DiagSecurityVerifyRes::SecurityVerifyResult;
    // SecurityVerifyResult verifyResult = SecurityVerifyResult::E_SUCCESS;

    // std::ignore = msg;

    // const auto sendVerifyResult = [&](SecurityVerifyResult result) {
    //     m_event.sendEvent(msg.getSeqId(), msg.getSrcId(), std::make_unique<DiagSecurityVerifyRes>(result));
    // };
        

    // if (!SecureContainerPreprocess(container_file_path,
    //                                header_file_path,
    //                                encrypted_file_path,
    //                                ecdsa_file_path,
    //                                iv,
    //                                container_hash,
    //                                verifyResult))
    // {
    //     sendVerifyResult(verifyResult);
    //     return;
    // }
    // Log_Debug(m_paraRef.log) << "SecureContainerPreprocess success";
    

    // const bool dummySecurityContainer = isDummySecurityContainer(iv);
    // if (dummySecurityContainer)
    // {
    //     Log_Debug(m_paraRef.log) << "Dummy IV detected, skip signature verification and decryption";
    //     if (!ProcessDummySecureContainerPayload(container_file_path, decrypted_file_path))
    //     {
    //         Log_Error(m_paraRef.log) << "Failed to process dummy secure container payload";
    //         sendVerifyResult(SecurityVerifyResult::E_AesDecryptResult_FAIL);
    //         return;
    //     }
        
    //     sendVerifyResult(SecurityVerifyResult::E_SUCCESS);
    //     deleteFile(encrypted_file_path);
    //     deleteFile(header_file_path);
    //     deleteFile(ecdsa_file_path);
    //     Log_Debug(m_paraRef.log) << "Done delete encrypted container and header files";
    
    // } else {
    //     Log_Debug(m_paraRef.log) << "Starting Otacontainer_Signature_Verify";
    //     const auto startTime_sign = std::chrono::steady_clock::now();
    //     const SignatureVerifyResult sign_result = Otacontainer_Signature_Verify(m_paraRef,
    //                                                 std::string{encrypted_file_path.c_str()},
    //                                                 std::string{ecdsa_file_path.c_str()});
    //     const auto endTime_sign = std::chrono::steady_clock::now();
    //     const auto duration_sign = std::chrono::duration_cast<std::chrono::milliseconds>(
    //         endTime_sign - startTime_sign);
    //     Log_Debug(m_paraRef.log)  << "Time taken:" << std::dec << duration_sign.count()
    //             << " milliseconds\n";
    //     Log_Debug(m_paraRef.log) << "verify signature return value:" << std::dec << static_cast<Int32>(sign_result);
    
    //     if (sign_result != SignatureVerifyResult::E_SUCCESS)
    //     {
    //         sendVerifyResult(SecurityVerifyResult::E_SignatureVerifyResult_FAIL);
    //         return;
    //     }
    
    //     Log_Debug(m_paraRef.log) << "Starting Otacontainer_Decrypt";
    //     const auto startTime_decrypt = std::chrono::steady_clock::now();
    //     const AesDecryptResult decryptResult = Otacontainer_Decrypt(m_paraRef,
    //                                          std::string{encrypted_file_path.c_str()},
    //                                          std::string{decrypted_file_path.c_str()},
    //                                          iv.data(),
    //                                          container_hash.data());
    //     const auto endTime_decrypt = std::chrono::steady_clock::now();
    //     const auto duration_decrypt = std::chrono::duration_cast<std::chrono::milliseconds>(
    //         endTime_decrypt - startTime_decrypt);
    //     Log_Debug(m_paraRef.log)  << "Time taken for decryption:" << std::dec << duration_decrypt.count() << " milliseconds\n";
    //     Log_Debug(m_paraRef.log) << "decrypt file return value:" << std::dec << static_cast<Int32>(decryptResult);
    
    //     if (decryptResult != AesDecryptResult::E_SUCCESS)
    //     {
    //         sendVerifyResult(SecurityVerifyResult::E_AesDecryptResult_FAIL);
    //         return;
    //     }
    
    //     sendVerifyResult(SecurityVerifyResult::E_SUCCESS);  
    //     Log_Debug(m_paraRef.log) << "Notify Security Verify Success to DiagProvider";

    //     deleteFile(encrypted_file_path);
    //     deleteFile(header_file_path);
    //     deleteFile(ecdsa_file_path);
    //     Log_Debug(m_paraRef.log) << "deleted encrypted container and header files";
    // }
    
    // verify chery oem signature
    using SecurityVerifyResult = DiagSecurityVerifyRes::SecurityVerifyResult;
    // SecurityVerifyResult verifyResult = SecurityVerifyResult::E_SUCCESS;

    const auto sendVerifyResult = [this, &msg](SecurityVerifyResult result) {
        m_event.sendEvent(msg.getSeqId(), EventId::EventDiagProvider, std::make_unique<DiagSecurityVerifyRes>(result));
    };
 
    // step 1: Get signature
    const auto* const req = dynamic_cast<const DiagVerifyReq*>(&msg);
    if (req == nullptr) {
        Log_Error(m_paraRef.log) << "SecureVerification: invalid msg type\n";
        sendVerifyResult(SecurityVerifyResult::E_SignatureVerifyResult_FAIL);
        return;
    }
    
    const Vector<UInt8>& sigValue = const_cast<DiagVerifyReq*>(req)->getSecuritySignatureValue();
    if (sigValue.empty()) {
        Log_Error(m_paraRef.log) << "SecureVerification: empty signature value\n";
        sendVerifyResult(SecurityVerifyResult::E_SignatureVerifyResult_FAIL);
        return;
    }
    const std::vector<uint8_t> signature(sigValue.begin(), sigValue.end());
    Log_Debug(m_paraRef.log) << "Using signature from payload, size: " << signature.size() << "\n";

    //step 2: verify signature
    const auto startTime = std::chrono::steady_clock::now();
    const SignatureVerifyResult sign_result = Otacontainer_OEM_Signature_Verify(m_paraRef, PACKAGE_FILE_PATH, RSA_PUBKEY_FILE_PATH, signature);
    const auto endTime = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    Log_Debug(m_paraRef.log) << "Time taken: " << std::dec << duration.count() << "ms\n";
    Log_Debug(m_paraRef.log) << "verify signature return value: " << static_cast<uint8_t>(sign_result) << "\n";

    if (sign_result != SignatureVerifyResult::E_SUCCESS) {
        sendVerifyResult(SecurityVerifyResult::E_SignatureVerifyResult_FAIL);
        return;
    }

    sendVerifyResult(SecurityVerifyResult::E_SUCCESS);

}

std::vector<uint8_t> SecRequester::ComputeFileMd5(const std::string& file_path) {
    return bosch::bsw::otaclient::calculateFileMd5(m_paraRef, file_path);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
