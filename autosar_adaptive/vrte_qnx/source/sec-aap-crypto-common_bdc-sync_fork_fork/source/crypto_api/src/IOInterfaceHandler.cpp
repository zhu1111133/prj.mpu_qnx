/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "IOInterfaceHandler.hpp"

#include "ConnectionFactory.hpp"
#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
bool IOInterfaceHandler::IsValid(IOIHandle ioIHandle, IOIVersion version) const noexcept
{
    ipc::CryptoDataType* obj{m_comClient->GetTargetMem()};

    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
        return false;
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(ioIHandle);
    obj->Id_1 = static_cast<decltype(obj->Id_1)>(version);

    ipc::IPCRequest req{ipc::ReqID::IOInterfaceIsValid};
    if (!send(req))
    {
        return false;
    }

    if (obj->ErrorCode == CryptoErrc::kNoError)
    {
        bool valid{static_cast<bool>(obj->offset)};
        return valid;
    }

    return false;
}

void IOInterfaceHandler::DecrementRefCount(IOIHandle ioIHandle,
                                           IOIInstanceHandle instanceHandle,
                                           bool isWriteable) const noexcept
{
    ipc::CryptoDataType* obj{m_comClient->GetTargetMem()};

    if (obj == nullptr)
    {
        LOG_ERROR << "object not initialized";
        return;
    }

    obj->KeyHandleId = static_cast<decltype(obj->KeyHandleId)>(ioIHandle);
    obj->RefKeyHandleId = static_cast<decltype(obj->RefKeyHandleId)>(instanceHandle);
    obj->flag_1 = static_cast<decltype(obj->flag_1)>(isWriteable);

    ipc::IPCRequest req{ipc::ReqID::DecrementRefCount};
    static_cast<void>(send(req));
}
} // namespace crypto
} // namespace ara
