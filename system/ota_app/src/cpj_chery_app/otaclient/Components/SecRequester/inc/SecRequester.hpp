/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/SecRequester/SecRequester.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SECREQUESTER_HPP
#define SECREQUESTER_HPP
#include "typesdefine.hpp"
#include "componentParameterRef.hpp"
#include "eventservice.hpp"
#include "event.hpp"
//#include "ara/stm_inculdes.h" /*PRQA S 1012 ++*/
#include "message_stm.hpp"
#include "message_diag.hpp"
/* coverity[include_recursion] Circular include guarded by header guards; required for type access. */
#include "security_otacontainer_signatureverify.hpp"
/* coverity[include_recursion] Circular include guarded by header guards; required for type access. */
#include "security_otacontainer_decrypt.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class SecRequester : public EventService
{
public:

    using Ptr = std::unique_ptr<SecRequester>;

    /// Explicit parameterized constructor
    SecRequester(ComponentParameterRef& paraRef, Event::Ptr eventPtr);

    /// Copy Semantics
    SecRequester(const SecRequester&) = delete;
    /// Move Semantics
    SecRequester(SecRequester&& that) noexcept = delete;
    /// Copy Semantics
    SecRequester& operator=(const SecRequester& that) = delete;
    /// Move Semantics
    SecRequester& operator=(SecRequester&&) = delete;

    /// Virtual destructor
    ~SecRequester() override = default;

    void start() override;
    void stop() override;

    void init();
    ComponentParameterRef& m_paraRef;

    void SecureVerification(const Message &msg);
    //void ComputeFileMd5Handler(const Message& msg);
    std::vector<uint8_t> ComputeFileMd5(const std::string& file_path);
private:
    static constexpr std::size_t kSecureHeaderSizeBytes{4096U};
    static constexpr std::size_t kSecurePayloadCopyBufferSizeBytes{4096U};
    static constexpr std::size_t kSecureHeaderCrcSizeBytes{4U};
    static constexpr std::size_t kSecureHeaderEcdsaSizeBytes{343U};
    static constexpr std::size_t kSecureHeaderIvSizeBytes{16U};
    static constexpr std::size_t kSecureHeaderContainerHashSizeBytes{32U};
    static constexpr std::size_t kSecureHeaderIvOffsetBytes{0xF00U};
    static constexpr std::size_t kSecureHeaderContainerHashOffsetBytes{0xE00U};
    bool SecureContainerPreprocess(const String& container_file_path,
                                   const String& header_file_path,
                                   const String& encrypted_file_path,
                                   const String& ecdsa_file_path,
                                   Array<UInt8, kSecureHeaderIvSizeBytes>& iv,
                                   Array<UInt8, kSecureHeaderContainerHashSizeBytes>& container_hash,
                                   DiagSecurityVerifyRes::SecurityVerifyResult& verifyResult);
    bool ProcessSecureContainerHeader(const String& secureContainerPath,
                                      const String& headerPath,
                                      const String& encryptedContainerPath);
    bool ProcessDummySecureContainerPayload(const String& containerFilePath,
                                            const String& decryptedFilePath);
    bool VerifySecureHeaderCrc(const String& headerPath);
    bool ExtractSecureHeaderEcdsa(const String& headerPath, const String& ecdsaPath);
    bool ExtractIvFromSecureHeader(const String& headerPath,
                                   Array<UInt8, kSecureHeaderIvSizeBytes>& iv) const;
    bool isDummySecurityContainer(const Array<UInt8, kSecureHeaderIvSizeBytes>& iv) const;
    bool ExtractContainerHashFromSecureHeader(const String& headerPath,
                                              Array<UInt8, kSecureHeaderContainerHashSizeBytes>& containerHash) const;
    UInt32 CalculateCrc32(const Vector<UInt8>& data, std::size_t length) const;
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    inline const Char* logComponentName() const { return "SecRequester"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:

    // std::shared_ptr<ara::sm::sysmode_request::proxy::TriggerInOut_SysModeRequestProxy> m_sysModeRequestProxy{nullptr};
    // std::shared_ptr<ara::sm::proxy::TriggerOut_EcuStateNotifierProxy> m_ecuStateProxy{nullptr};
    // std::shared_ptr<ara::sm::proxy::TriggerIn_Custom_Reset_RequestProxy> m_ecu_resetProxy{nullptr};

    std::mutex m_mutex{};
    std::thread m_queryThread{};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //STMREQUESTER_HPP
