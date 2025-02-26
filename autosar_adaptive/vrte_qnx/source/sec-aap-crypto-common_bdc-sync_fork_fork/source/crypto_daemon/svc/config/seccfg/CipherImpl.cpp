/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "CipherImpl.hpp"

#include "AlgId.hpp"
#include "providers/Entrypoint.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
core::Result<std::vector<std::uint8_t>>
CipherImpl::Encrypt(core::Span<const uint8_t> plaintext,
                    core::Span<const uint8_t> nonce,
                    ipc::crypto_providers::CryptoProviderId cp,
                    svc::crypto::ksp::IKeyStorageProvider& ksp,
                    svc::crypto::ksp::ResourceId key) const noexcept

{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto* factory = svc::crypto::providers::GetFactory(cp);
    if (factory == nullptr)
    {
        LOG_ERROR << "crypto provider is not valid:" << cp;
        return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto cipher = factory->CreateAuthCipher(ksp, CtxAlgId::GCM_AES_128);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = cipher->SetKey(key, CryptoTransform::kEncrypt);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "SetKey failed:" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    err = cipher->Start(nonce);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "Start failed:" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    constexpr std::size_t authTagSize{16U};

    std::vector<std::uint8_t> ciphertext{};

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation:TRUE] Cannot wrap since plaintext comes from api and have less than 1 MB
    ciphertext.resize(plaintext.size() + authTagSize);
    // clang-format on

    err = cipher->Encrypt(plaintext, ciphertext);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "Encrypt failed" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    std::size_t outSize = authTagSize;
    // clang-format off
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic - PWI #62176
    std::uint8_t* authTag = ciphertext.data() + plaintext.size();
    // clang-format on

    err = cipher->GetDigest(authTag, outSize);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "GetDigest failed" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    return ciphertext;
}

core::Result<std::vector<std::uint8_t>>
CipherImpl::Decrypt(core::Span<const uint8_t> buf,
                    core::Span<const uint8_t> nonce,
                    ipc::crypto_providers::CryptoProviderId cp,
                    svc::crypto::ksp::IKeyStorageProvider& ksp,
                    svc::crypto::ksp::ResourceId key) const noexcept
{
    const std::size_t authTagSize{16U}; // for AES-GCM

    if (buf.size() < authTagSize)
    {
        LOG_ERROR << "input buffer size smaller than auth tag size";
        return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto* factory = svc::crypto::providers::GetFactory(cp);
    if (factory == nullptr)
    {
        LOG_ERROR << "crypto provider is not valid:" << cp;
        return core::Result<std::vector<std::uint8_t>>::FromError(CryptoErrc::kInvalidArgument);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto cipher = factory->CreateAuthCipher(ksp, CtxAlgId::GCM_AES_128);

    const std::size_t ciphertextSize{buf.size() - authTagSize};
    const std::size_t plaintextSize{ciphertextSize};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto* const ciphertext = buf.data();
    // clang-format off
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic - PWI #62176
    const auto* const authTag {ciphertext + ciphertextSize};
    // clang-format on

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = cipher->SetKey(key, CryptoTransform::kDecrypt);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "SetKey failed" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    err = cipher->Start(nonce);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "Start failed:" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    std::vector<std::uint8_t> plaintext{};
    plaintext.resize(plaintextSize);

    err = cipher->Decrypt({ciphertext, ciphertextSize},
                          {authTag, authTagSize},
                          {plaintext.data(), plaintextSize});
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "Decrypt failed:" << MakeErrorCode(err, 0).Message();
        return core::Result<std::vector<std::uint8_t>>::FromError(err);
    }

    return plaintext;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
