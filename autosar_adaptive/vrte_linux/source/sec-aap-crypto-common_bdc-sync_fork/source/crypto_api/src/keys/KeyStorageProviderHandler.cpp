#include "keys/KeyStorageProviderHandler.hpp"

#include "CryptoLog.hpp"
#include "IpcCommonTypes.hpp"
#include "IpcConnectionHelper.hpp"
#include "IpcErrorCode.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "crypto_error_domain.h"
#include "key_slot_content_props.h"
#include "key_slot_prototype_props.h"
#include "keys/KeySlotImpl.hpp"
#include "keyslot.h"
#include "mem_region.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <new>

namespace ara
{
namespace crypto
{
namespace keys
{
KeyStorageProviderHandler::KeyStorageProviderHandler(ipc::Connection::Uptr conn) noexcept:
    KeyHandlerCommon{std::move(conn)}
{
}

core::Result<KeySlot::Uptr>
KeyStorageProviderHandler::LoadKeySlot(core::InstanceSpecifier& iSpecify)
{
    const auto instSpec = iSpecify.ToString();

    ipc::CryptoDataType* obj = m_comClient->GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("obj not initialized");
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    obj->buffType.inOutSz_1 = instSpec.size();
    std::memcpy(obj->buffType.inOut_1.data(), instSpec.data(), instSpec.size());

    ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};
    if (!send(req))
    {
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    const auto provider = static_cast<ipc::crypto_providers::CryptoProviderId>(obj->offset);
    const auto version = static_cast<KSVersion>(obj->Id_1);
    const auto error = obj->ErrorCode;
    const auto ksHandle = static_cast<KSHandle>(obj->KeyHandleId);

    if (error != CryptoErrc::kNoError)
    {
        return core::Result<KeySlot::Uptr>::FromError(error);
    }

    KeySlotContentProps::Uptr contentProps{nullptr};
    if (obj->buffType.inOutSz_1 != 0U)
    {
        contentProps.reset((new (std::nothrow) KeySlotContentProps));
        std::memcpy(contentProps.get(), obj->buffType.inOut_1.data(), sizeof(KeySlotContentProps));
    }
    KeySlotPrototypeProps::Uptr prototypeProps(new (std::nothrow) KeySlotPrototypeProps);
    std::memcpy(prototypeProps.get(), obj->buffType.inOut_2.data(), sizeof(KeySlotPrototypeProps));

    auto conn = NewIpcConnection(ipc::CtxID::KeySlot, provider);
    if (conn == nullptr)
    {
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    KeySlot::Uptr aKeySlot(new KeySlotImpl(iSpecify,
                                           std::move(conn),
                                           provider,
                                           version,
                                           ksHandle,
                                           std::move(contentProps),
                                           std::move(prototypeProps)));

    return aKeySlot;
}

} // namespace keys
} // namespace crypto
} // namespace ara
