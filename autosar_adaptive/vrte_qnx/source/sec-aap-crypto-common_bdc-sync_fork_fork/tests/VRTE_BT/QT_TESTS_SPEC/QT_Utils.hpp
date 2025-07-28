/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#ifndef SEC_AAP_CRYPTO_COMMON_TESTS_VRTE_BT_TESTS_SPEC_UTILS_HPP_
#define SEC_AAP_CRYPTO_COMMON_TESTS_VRTE_BT_TESTS_SPEC_UTILS_HPP_

#include <fstream>

#include "ara/crypto/common/entry_point.h"
#include "util/CryptoLog.hpp"

namespace api
{
namespace utils
{

const ara::core::InstanceSpecifier kWolfsslInstanceSpecifier{
    "CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP"};

const ara::core::InstanceSpecifier
    kDummyCPInstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_DummyCP");

const ara::core::InstanceSpecifier
    kSampleCPInstanceSpecifier("CryptoQTExecutable/RSCP_CryptoQTUser/RP_CryptoQTApp_CP_SP1");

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
        LOG_ERROR << "LoadObject failed: " << objectResult.Error().Message().data();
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
        LOG_ERROR << "LoadKeySlot failed: " << keySlot.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(keySlot.Error());
    }

    auto resultIoi = keySlot.Value()->Open(false, writeable);
    if (!resultIoi.HasValue())
    {
        LOG_ERROR << "resultIoi is not valid: " << resultIoi.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(resultIoi.Error());
    }

    return LoadConcreteObject<ExpectedObject>(cryptoProvider, *resultIoi.Value());
}

inline core::Optional<std::string> ReadFile(core::StringView file)
{
    std::ifstream f(file.data(), std::ios::in);
    if (!f)
    {
        LOG_ERROR << "failed to open file " << file;
        return core::nullopt;
    }

    if (!f.seekg(0, f.end))
    {
        LOG_ERROR << "failed to seek to end of file " << file;
        return core::nullopt;
    }

    const auto size = static_cast<int>(f.tellg());
    if (size == -1)
    {
        LOG_ERROR << "tellg failed for file " << file;
        return core::nullopt;
    }

    if (!f.seekg(0, f.beg))
    {
        LOG_ERROR << "failed to seek to begin of file " << file;
        return core::nullopt;
    }

    std::vector<char> buff{};
    buff.resize(static_cast<size_t>(size));

    if (!f.read(buff.data(), size))
    {
        LOG_ERROR << "failed to read from file " << file;
        return core::nullopt;
    }

    if (f.gcount() != size)
    {
        LOG_ERROR << "failed to read all bytes from file : " << file << "expected= " << size
                  << "read= " << f.gcount();
        return core::nullopt;
    }

    std::string returnBuff(buff.data(), buff.data() + size);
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
        "CryptoQTExecutable/RSCP_CryptoQTUser/RP_master_symmetric_key");
    if (!kek)
    {
        LOG_ERROR << "could not load kek: " << kek.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(kek.Error());
    }

    auto algId{cryptoProvider.ConvertToAlgId("KEYWRAP/AES-128")};
    auto keyWrapper = cryptoProvider.CreateSymmetricKeyWrapperCtx(algId);
    if (!keyWrapper)
    {
        LOG_ERROR << "create keyWrapper failed: " << keyWrapper.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(keyWrapper.Error());
    }

    auto voidRes = keyWrapper.Value()->SetKey(*kek.Value(), CryptoTransform::kDecrypt);

    if (!voidRes)
    {
        LOG_ERROR << "keyWrapper->SetKey failed: " << voidRes.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(voidRes.Error());
    }

    auto container = cryptoProvider.AllocVolatileContainer();
    if (!container)
    {
        LOG_ERROR << "AllocVolatileContainer failed: " << container.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(container.Error());
    }

    auto& ioIf = container.Value()->GetIOInterface();

    auto res = cryptoProvider.ImportSecuredObject(ioIf, keyData, *keyWrapper.Value());
    if (!res)
    {
        LOG_ERROR << "ImportSecuredObject failed: " << res.Error().Message().data();
        return core::Result<typename ExpectedObject::Uptrc>::FromError(res.Error());
    }

    return LoadConcreteObject<ExpectedObject>(cryptoProvider, ioIf);
}

template<typename ExpectedObject>
core::Result<typename ExpectedObject::Uptrc>
ImportSecuredObjFromFile(cryp::CryptoProvider& cryptoProvider,
                         keys::KeyStorageProvider& storageProvider,
                         core::StringView file)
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

#endif /* SEC_AAP_CRYPTO_COMMON_TESTS_VRTE_BT_QT_UTILS_HPP_ */
