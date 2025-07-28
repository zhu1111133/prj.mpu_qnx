//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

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

core::Result<KeySlot::Uptr> KeyStorageProviderHandler::LoadKeySlot(core::StringView iSpecify)
{
    ipc::CryptoDataType* obj{m_comClient->GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "obj not initialized";
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    obj->buffType.inOutSz_1 = iSpecify.size();
    std::memcpy(obj->buffType.inOut_1.data(), iSpecify.data(), iSpecify.size());

    ipc::IPCRequest req{ipc::ReqID::KeySlotLoad};
    if (!send(req))
    {
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrorDomain::Errc::kRuntimeFault);
    }

    // coverity[autosar_cpp14_a4_7_1_violation] Because NewIpcConnection only holds provider of size uint16
    const uint16_t provider{static_cast<ipc::crypto_providers::CryptoProviderId>(obj->offset)};
    const uint64_t version{static_cast<KSVersion>(obj->Id_1)};
    const CryptoErrc error{obj->ErrorCode};
    const uint32_t ksHandle{static_cast<KSHandle>(obj->KeyHandleId)};

    if (error != CryptoErrc::kNoError)
    {
        return core::Result<KeySlot::Uptr>::FromError(error);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    KeySlotContentProps contentProps{};

    const size_t inOutSz_1_constant{0U};
    if (obj->buffType.inOutSz_1 != inOutSz_1_constant)
    {
        std::memcpy(&contentProps, obj->buffType.inOut_1.data(), sizeof(KeySlotContentProps));
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    KeySlotPrototypeProps prototypeProps{};
    std::memcpy(&prototypeProps, obj->buffType.inOut_2.data(), sizeof(KeySlotPrototypeProps));
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto conn = NewIpcConnection(ipc::CtxID::KeySlot, provider);
    if (!conn)
    {
        return core::Result<KeySlot::Uptr>::FromError(conn.Error());
    }

    KeySlot::Uptr aKeySlot{(std::make_unique<KeySlotImpl>(std::move(conn).Value(),
                                                          provider,
                                                          version,
                                                          ksHandle,
                                                          contentProps,
                                                          prototypeProps))};
    if (!aKeySlot)
    {
        return core::Result<KeySlot::Uptr>::FromError(CryptoErrorDomain::Errc::kBusyResource);
    }

    return aKeySlot;
}

} // namespace keys
} // namespace crypto
} // namespace ara
