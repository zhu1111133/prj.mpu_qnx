/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "CryptoObjectHandler.hpp"

#include "CryptoLog.hpp"
#include "IOInterfaceImpl.hpp"
#include "IpcCommonTypes.hpp"
#include "SafeMemFunctions.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
core::Result<void> CryptoObjectHandler::DecrementRefCount(CryptoObjectHandle handle) const
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto* obj = m_comClient->GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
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

core::Result<void> CryptoObjectHandler::IncrementRefCount(CryptoObjectHandle handle) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto* obj = m_comClient->GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(handle);

    if (!send({ipc::ReqID::IncrementRefCount}))
    {
        LOG_ERROR << "Send failed!";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    return {};
}

core::Result<void>
CryptoObjectHandler::Save(IOInterface& container,
                          const CryptoObject::COIdentifier& objectHandleId) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto& containerImpl = static_cast<IOInterfaceImpl&>(container);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto* obj = m_comClient->GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(objectHandleId.mHandleId);
    obj->RefKeyHandleId =
        static_cast<decltype(obj->RefKeyHandleId)>(containerImpl.getIOIHandleId());
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(containerImpl.getIOIVersion());
    obj->Id_2 = static_cast<decltype(obj->Id_2)>(containerImpl.IsWritable());
    obj->Id_3 = static_cast<decltype(obj->Id_3)>(containerImpl.getCOIdentifier().mHandleId);

    if (!send({ipc::ReqID::CryptoObjectSave}))
    {
        LOG_ERROR << "Send failed!";
        return core::Result<void>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(obj->ErrorCode);
    }

    CryptoObject::COIdentifier objectId{objectHandleId.mCOType,
                                        objectHandleId.mCouid,
                                        obj->RefKeyHandleId};
    containerImpl.UpdateCOIdentifier(objectId);
    containerImpl.UpdateVersion(obj->Id_1);

    containerImpl.setAllowedUsage(obj->ContentProps1.mContentAllowedUsage);
    containerImpl.setPrimitiveId(obj->ContentProps1.mAlgId);
    containerImpl.setPayloadSize(obj->ContentProps1.mObjectSize);
    containerImpl.setExportable(obj->flag_1);
    containerImpl.setSession(obj->flag_2);

    return {};
}

core::Result<core::Vector<core::Byte>>
CryptoObjectHandler::ExportPublicly(std::uint32_t objId,
                                    Serializable::FormatId formatId) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto* obj = m_comClient->GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->KeyHandleId = objId;
    obj->Id_3 = formatId;

    ipc::IPCRequest req{ipc::ReqID::ExportPublicly};
    if (!send(req))
    {
        LOG_ERROR << "Send failed!";
        return core::Result<core::Vector<core::Byte>>::FromError(CryptoErrc::kRuntimeFault);
    }
    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<core::Vector<core::Byte>>::FromError(obj->ErrorCode);
    }

    core::Vector<core::Byte> result{};
    result.resize(obj->buffType.inOutSz_1);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = util::safemem::Copy(result,
                                       core::Span<uint8_t>{obj->buffType.inOut_1},
                                       obj->buffType.inOutSz_1);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy output from shm";
        return core::Result<core::Vector<core::Byte>>::FromError(copyRes.Error());
    }

    return {result};
}

} // namespace cryp
} // namespace crypto
} // namespace ara
