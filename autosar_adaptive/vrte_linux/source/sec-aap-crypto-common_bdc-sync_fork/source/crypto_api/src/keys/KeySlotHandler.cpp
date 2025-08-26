#include "keys/KeySlotHandler.hpp"

#include "../IpcConnectionHelper.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/result.h"
#include "crypto_error_domain.h"
#include "io_interface.h"
#include <cstdint>

namespace ara
{
namespace crypto
{
namespace keys
{
KeySlotHandler::KeySlotHandler(ipc::Connection::Uptr conn) noexcept:
    KeyHandlerCommon{std::move(conn)}
{
}

core::Result<bool> KeySlotHandler::IsEmpty(KSHandle handle, const KSVersion& version) const noexcept
{
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("obj not initialized");
        return core::Result<bool>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(version);

    if (!send({ipc::ReqID::KeySlotIsEmpty}))
    {
        return core::Result<bool>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Failed to ReqID::KeySlotIsEmpty");
        return core::Result<bool>::FromError(obj->ErrorCode);
    }

    return obj->flag_1;
}

core::Result<KeySlotContentProps::Uptr>
KeySlotHandler::GetContentProps(KSHandle handle, const KSVersion& version) const noexcept
{
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("obj not initialized");
        return core::Result<KeySlotContentProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(version);

    if (!send({ipc::ReqID::KeySlotContentProps}))
    {
        return core::Result<KeySlotContentProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Failed to GetContentProps");
        return core::Result<KeySlotContentProps::Uptr>::FromError(obj->ErrorCode);
    }

    if (obj->buffType.inOutSz_1 != sizeof(KeySlotContentProps))
    {
        CLOG_ERROR("ReqID::KeySlotContentProps succeded but has wrong size");
        return core::Result<KeySlotContentProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }

    KeySlotContentProps::Uptr contentProps{nullptr};

    contentProps.reset((new (std::nothrow) KeySlotContentProps));

    static_cast<void>(
        std::memcpy(contentProps.get(), obj->buffType.inOut_1.data(), sizeof(KeySlotContentProps)));
    return contentProps;
}
core::Result<KeySlotPrototypeProps::Uptr>
KeySlotHandler::GetPrototypedProps(KSHandle handle, const KSVersion& version) const noexcept
{
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("obj not initialized");
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(version);

    if (!send({ipc::ReqID::KeySlotPrototypeProps}))
    {
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }
    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Failed to GetPrototypedProps");
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(obj->ErrorCode);
    }

    if (obj->buffType.inOutSz_1 != sizeof(KeySlotPrototypeProps))
    {
        CLOG_ERROR("ReqID::KeySlotPrototypeProps succeded but has wrong size");
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }

    KeySlotPrototypeProps::Uptr prototypeProps{nullptr};
    prototypeProps.reset((new (std::nothrow) KeySlotPrototypeProps));

    static_cast<void>(
        std::memcpy(prototypeProps.get(), obj->buffType.inOut_1.data(), sizeof(KeySlotPrototypeProps)));
    return prototypeProps;
}
core::Result<IOInterface::Uptr> KeySlotHandler::OpenKeySlot(
    ipc::crypto_providers::CryptoProviderId provider,
    KSHandle handle,
    KSVersion version,
    core::Optional<std::reference_wrapper<const KeySlotContentProps>> contentProps,
    bool subscribeForUpdates,
    bool writable) const noexcept
{
    DEF_FUN_LOG

    if (subscribeForUpdates)
    {
        //  UpdatesObserver is not implemented in KeyStorageProvider of daemon
        return core::Result<IOInterface::Uptr>::FromError(
            CryptoErrorDomain::Errc::kInvalidUsageOrder);
    }

    if (!m_comClient)
    {
        LOG_ERROR("Com client not initialized");
        return core::Result<IOInterface::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR("obj not initialized");
        return core::Result<IOInterface::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->offset = static_cast<decltype(obj->offset)>(writable);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(subscribeForUpdates);
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(version);

    if (!send({ipc::ReqID::KeySlotOpen}))
    {
        return core::Result<IOInterface::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    const auto ioiVersion = static_cast<IOIVersion>(obj->Id_1);
    const auto ioiHandle = static_cast<IOIHandle>(obj->KeyHandleId);
    const auto error = obj->ErrorCode;

    if (error != CryptoErrc::kNoError)
    {
        return core::Result<IOInterface::Uptr>::FromError(error);
    }

    auto conn = NewIpcConnection(ipc::CtxID::IoInterface, provider);
    if (conn == nullptr)
    {
        return core::Result<IOInterface::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    auto io = new IOInterfaceImpl(std::move(conn), ioiHandle, ioiVersion);

    io->setIsWriteable(writable);
    io->setExportable(true);
    io->setSession(false);
    if (contentProps.has_value())
    {
        io->setCOIdentifier({contentProps->get().mObjectType, contentProps->get().mObjectUid, 0});
        io->setPrimitiveId(contentProps->get().mAlgId);
        io->setAllowedUsage(contentProps->get().mContentAllowedUsage);
        io->setPayloadSize(contentProps->get().mObjectSize);
    }

    return IOInterface::Uptr(io);
}

core::Result<void> KeySlotHandler::DecrementRefCount(const KSHandle handle)
{
    DEF_FUN_LOG

    if (!m_comClient)
    {
        LOG_ERROR("Com client not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR("obj not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);

    if (!send({ipc::ReqID::KeySlotDecrementRefCount}))
    {
        LOG_ERROR("Send failed!");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    return {};
}

core::Result<void> KeySlotHandler::Clear(KSHandle handle, KSVersion& version)
{
    DEF_FUN_LOG

    if (!m_comClient)
    {
        LOG_ERROR("Com client not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR("obj not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);
    obj->Id_1 = version;

    if (!send({ipc::ReqID::KeySlotClear}))
    {
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    auto error = obj->ErrorCode;
    if (error != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(error);
    }

    version += 1;

    return core::Result<void>{};
}

core::Result<void>
KeySlotHandler::SaveCopy(const IOInterfaceImpl& srcIoi, KSHandle targetKS, KSVersion& ksversion)
{
    DEF_FUN_LOG

    if (!m_comClient)
    {
        LOG_ERROR("Com client not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR("obj not initialized");
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(targetKS);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(ksversion);
    obj->RefKeyHandleId = static_cast<decltype(obj->RefKeyHandleId)>(srcIoi.getIOIHandleId());
    obj->Id_2 = static_cast<decltype(obj->Id_2)>(srcIoi.getIOIVersion());
    obj->Id_3 =
        static_cast<decltype(obj->Id_3)>(srcIoi.getCOIdentifier().mHandleId); // InstanceHandle

    if (!send({ipc::ReqID::KeySlotSaveCopy}))
    {
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    auto error = obj->ErrorCode;
    if (error != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(error);
    }

    /* check if the keyslot version is updated */
    ksversion = obj->Id_1; // is it a good idea to write to private member?
    cryp::CryptoObject::COIdentifier newcoid{srcIoi.getCOIdentifier().mCOType,
                                             srcIoi.getCOIdentifier().mCouid,
                                             obj->Id_3};
    srcIoi.UpdateCOIdentifier(newcoid);

    return {};
}

} // namespace keys
} // namespace crypto
} // namespace ara
