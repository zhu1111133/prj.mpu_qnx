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
    if (!m_comClient)
    {
        LOG_ERROR << "Com client not initialized";
        return core::Result<bool>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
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
        LOG_ERROR << "Failed to ReqID::KeySlotIsEmpty";
        return core::Result<bool>::FromError(obj->ErrorCode);
    }

    return obj->flag_1;
}

core::Result<KeySlotContentProps::Uptr>
KeySlotHandler::GetContentProps(KSHandle handle, const KSVersion& version) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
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
        LOG_ERROR << "Failed to GetContentProps";
        return core::Result<KeySlotContentProps::Uptr>::FromError(obj->ErrorCode);
    }

    if (obj->buffType.inOutSz_1 != sizeof(KeySlotContentProps))
    {
        LOG_ERROR << "ReqID::KeySlotContentProps succeded but has wrong size";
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
    if (!m_comClient)
    {
        LOG_ERROR << "Com client not initialized";
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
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
        LOG_ERROR << "Failed to GetPrototypedProps";
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(obj->ErrorCode);
    }

    if (obj->buffType.inOutSz_1 != sizeof(KeySlotPrototypeProps))
    {
        LOG_ERROR << "ReqID::KeySlotPrototypeProps succeded but has wrong size";
        return core::Result<KeySlotPrototypeProps::Uptr>::FromError(
            CryptoErrorDomain::Errc::kRuntimeFault);
    }

    KeySlotPrototypeProps::Uptr prototypeProps{nullptr};
    prototypeProps.reset((new (std::nothrow) KeySlotPrototypeProps));

    static_cast<void>(std::memcpy(prototypeProps.get(),
                                  obj->buffType.inOut_1.data(),
                                  sizeof(KeySlotPrototypeProps)));
    return prototypeProps;
}

// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "It is necessary to pass all parameters at once so that immediately upon construction it will be in a valid and meaningful state", true);
// clang-format on
core::Result<IOInterface::Uptr> KeySlotHandler::OpenKeySlot(
    ipc::crypto_providers::CryptoProviderId provider,
    KSHandle handle,
    KSVersion version,
    const KeySlotContentProps& contentProps,
    const KeySlotPrototypeProps& prototypeProps,
    bool subscribeForUpdates,
    bool writable) const noexcept
{
    if (subscribeForUpdates)
    {
        //  UpdatesObserver is not implemented in KeyStorageProvider of daemon
        return core::Result<IOInterface::Uptr>::FromError(
            CryptoErrorDomain::Errc::kInvalidUsageOrder);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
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

    const uint64_t ioiVersion{static_cast<IOIVersion>(obj->Id_1)};
    const uint32_t ioiHandle{static_cast<IOIHandle>(obj->KeyHandleId)};
    const CryptoErrc error{obj->ErrorCode};

    if (error != CryptoErrc::kNoError)
    {
        return core::Result<IOInterface::Uptr>::FromError(error);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto conn = NewIpcConnection(ipc::CtxID::IoInterface, provider);
    if (!conn)
    {
        return core::Result<IOInterface::Uptr>::FromError(conn.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto io = std::make_unique<IOInterfaceImpl>(std::move(conn).Value(), ioiHandle, ioiVersion);

    io->setIsWriteable(writable);
    io->setExportable(true);
    io->setSession(false);
    io->setCOIdentifier({contentProps.mObjectType, contentProps.mObjectUid, 0U});
    io->setPrimitiveId(contentProps.mAlgId);
    io->setAllowedUsage(contentProps.mContentAllowedUsage);
    io->setPayloadSize(contentProps.mObjectSize);
    io->setCapacity(prototypeProps.mSlotCapacity);

    return IOInterface::Uptr(std::move(io));
}

core::Result<void> KeySlotHandler::DecrementRefCount(const KSHandle handle)
{
    if (!m_comClient)
    {
        LOG_ERROR << "Com client not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);

    if (!send({ipc::ReqID::DecrementRefCount}))
    {
        LOG_ERROR << "Send failed!";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    return {};
}

core::Result<void> KeySlotHandler::Clear(KSHandle handle, KSVersion& version)
{
    if (!m_comClient)
    {
        LOG_ERROR << "Com client not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);
    obj->Id_1 = version;

    if (!send({ipc::ReqID::KeySlotClear}))
    {
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    CryptoErrc error{obj->ErrorCode};
    if (error != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(error);
    }

    const std::uint64_t add_value{1ULL};
    // coverity[autosar_cpp14_a4_7_1_violation] version never stores a value larger than uint64
    version = static_cast<KSVersion>(version + add_value);

    return core::Result<void>{};
}

core::Result<void>
KeySlotHandler::SaveCopy(const IOInterfaceImpl& srcIoi, KSHandle targetKS, KSVersion& ksversion)
{
    if (!m_comClient)
    {
        LOG_ERROR << "Com client not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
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
    CryptoErrc error{obj->ErrorCode};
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
