/*
 * QT_Utils.hpp
 *
 *  Created on: Feb 2, 2022
 *      Author: silvi
 */

#ifndef SEC_AAP_CRYPTO_COMMON_TESTS_VRTE_QT_TESTS_SPEC_UTILS_HPP_
#define SEC_AAP_CRYPTO_COMMON_TESTS_VRTE_QT_TESTS_SPEC_UTILS_HPP_

#include <fstream>

#include "ara/crypto/common/entry_point.h"
#include "util/CryptoLog.hpp"

namespace api
{
namespace utils
{

const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier{"wolfssl"};

} // namespace utils
} // namespace api

namespace ara
{
namespace crypto
{
namespace qt
{
namespace util
{
template<typename ExpectedObject>
core::Result<typename ExpectedObject::Uptrc>
LoadConcreteObject(cryp::CryptoProvider& provider, const IOInterface& container) noexcept
{
    auto objectResult = provider.LoadObject(container);
    if (!objectResult)
    {
        CLOG_ERROR("LoadObject failed: %s", objectResult.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(objectResult.Error());
    }
    return core::Result<typename ExpectedObject::Uptrc>::FromValue(
        static_cast<const ExpectedObject*>(std::move(objectResult).Value().release()));
}

template<typename ExpectedObject>
core::Result<typename ExpectedObject::Uptrc>
LoadKeyFromInstance(cryp::CryptoProvider& cryptoProvider,
                    keys::KeyStorageProvider& storageProvider,
                    const std::string& keyInstance,
                    bool writeable = false)
{
    auto keyIspec = core::InstanceSpecifier(keyInstance);
    auto keySlot = storageProvider.LoadKeySlot(keyIspec);
    if (!keySlot.HasValue())
    {
        CLOG_ERROR("LoadKeySlot failed: %s", keySlot.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(keySlot.Error());
    }

    auto resultIoi = keySlot.Value()->Open(false, writeable);
    if (!resultIoi.HasValue())
    {
        CLOG_ERROR("resultIoi is not valid: %s", resultIoi.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(resultIoi.Error());
    }

    return LoadConcreteObject<ExpectedObject>(cryptoProvider, *resultIoi.Value());
}

inline core::Optional<std::string> ReadFile(const std::string& file)
{
    std::ifstream f(file, std::ios::in);
    if (!f)
    {
        CLOG_ERROR("failed to open file %s", file.c_str());
        return core::nullopt;
    }

    if (!f.seekg(0, f.end))
    {
        CLOG_ERROR("failed to seek to end of file %s", file.c_str());
        return core::nullopt;
    }

    const auto size = static_cast<int>(f.tellg());
    if (size == -1)
    {
        CLOG_ERROR("tellg failed for file %s", file.c_str());
        return core::nullopt;
    }

    if (!f.seekg(0, f.beg))
    {
        CLOG_ERROR("failed to seek to begin of file %s", file.c_str());
        return core::nullopt;
    }

    char buff[size];

    if (!f.read(buff, size))
    {
        CLOG_ERROR("failed to read from file %s", file.c_str());
        return core::nullopt;
    }

    if (f.gcount() != size)
    {
        CLOG_ERROR("failed to read all bytes from file %s: expected=%d, read=%ld",
                   file.c_str(),
                   size,
                   f.gcount());
        return core::nullopt;
    }

    std::string returnBuff(buff, buff + size);
    return {returnBuff};
}

template<typename ExpectedObject>
core::Result<typename ExpectedObject::Uptrc>
ImportSecuredObj(cryp::CryptoProvider& cryptoProvider,
                 keys::KeyStorageProvider& storageProvider,
                 ReadOnlyMemRegion keyData)
{
    auto kek = LoadKeyFromInstance<cryp::SymmetricKey>(
        cryptoProvider,
        storageProvider,
        "CryptoQTProcess/CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    if (!kek)
    {
        CLOG_ERROR("could not load kek: %s", kek.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(kek.Error());
    }

    auto algId{cryptoProvider.ConvertToAlgId("KEYWRAP/AES-128")};
    auto keyWrapper = cryptoProvider.CreateSymmetricKeyWrapperCtx(algId);
    if (!keyWrapper)
    {
        CLOG_ERROR("create keyWrapper failed: %s", keyWrapper.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(keyWrapper.Error());
    }

    auto voidRes = keyWrapper.Value()->SetKey(*kek.Value(), CryptoTransform::kDecrypt);

    if (!voidRes)
    {
        CLOG_ERROR("keyWrapper->SetKey failed: %s", voidRes.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(voidRes.Error());
    }

    auto container = cryptoProvider.AllocVolatileContainer();
    if (!container)
    {
        CLOG_ERROR("AllocVolatileContainer failed: %s", container.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(container.Error());
    }

    auto& ioIf = container.Value()->GetIOInterface();

    auto res = cryptoProvider.ImportSecuredObject(ioIf, keyData, *keyWrapper.Value());
    if (!res)
    {
        CLOG_ERROR("ImportSecuredObject failed: %s", res.Error().Message().data());
        return core::Result<typename ExpectedObject::Uptrc>::FromError(res.Error());
    }

    return LoadConcreteObject<ExpectedObject>(cryptoProvider, ioIf);
}

template<typename ExpectedObject>
core::Result<typename ExpectedObject::Uptrc>
ImportSecuredObjFromFile(cryp::CryptoProvider& cryptoProvider,
                         keys::KeyStorageProvider& storageProvider,
                         const std::string& file)
{
    auto data = ReadFile(file);
    if (!data)
    {
        return core::Result<typename ExpectedObject::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    const auto dataBytes = api::utils::bytes::fromHex(*data);

    return ImportSecuredObj<ExpectedObject>(cryptoProvider, storageProvider, dataBytes);
}

} // namespace util
} // namespace qt
} // namespace crypto
} // namespace ara

#endif /* SEC_AAP_CRYPTO_COMMON_TESTS_VRTE_QT_QT_UTILS_HPP_ */
