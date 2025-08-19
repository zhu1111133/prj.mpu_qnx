/*
 * KeySlotImpl.cpp
 *
 *  Created on: Nov 5, 2019
 *      Author: silvi
 */

#include "keys/KeySlotImpl.hpp"

#include "ConnectionFactory.hpp"
#include "CryptoLog.hpp"
#include "IOInterfaceImpl.hpp"
#include "CryptoProviderImpl.hpp"
#include "IpcConnectionHelper.hpp"
#include "IpcCommonTypes.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/optional.h"
#include "crypto_error_domain.h"
#include "key_slot_content_props.h"
#include "key_slot_prototype_props.h"
#include "ObjectAllocator.hpp"
namespace ara
{
namespace crypto
{
namespace keys
{
using namespace ipc;

// RULECHECKER_comment(1, 1, check_max_parameters, "It is necessary to pass all parameters at once so that immediately upon construction it will be in a valid and meaningful state", true);
KeySlotImpl::KeySlotImpl(ipc::Connection::Uptr conn,
                         ipc::crypto_providers::CryptoProviderId serviceProvider,
                         KSVersion version,
                         KSHandle handle,
                         KeySlotContentProps contentProps,
                         KeySlotPrototypeProps prototypeProps):
    KeySlot(),
    m_serviceProvider(serviceProvider),
    m_version(version),
    m_handle(handle),
    m_contentProps(contentProps),
    m_prototypedProps(prototypeProps),
    m_ksHandler(std::move(conn))
{
}

core::Result<cryp::CryptoProvider::Uptr> KeySlotImpl::MyProvider() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto connection = NewIpcConnection(ipc::CtxID::CryptoProvider, m_serviceProvider);
    if (!connection)
    {
        LOG_ERROR << "Failed to create ipc connection" << connection.Error().Message();
        return ara::core::Result<cryp::CryptoProvider::Uptr>::FromError(connection.Error());
    }

    return ara::core::Result<cryp::CryptoProvider::Uptr>::FromValue(std::make_unique<cryp::CryptoProviderImpl>
                                                      (m_serviceProvider,
                                                      std::move(connection).Value()));
}

core::Result<void> KeySlotImpl::Clear() noexcept
{
    return m_ksHandler.Clear(m_handle, m_version);
}

core::Result<void> KeySlotImpl::SaveCopy(const IOInterface& container) noexcept
{
    return m_ksHandler.SaveCopy(static_cast<const IOInterfaceImpl&>(container),
                                m_handle,
                                m_version);
}

bool KeySlotImpl::IsEmpty() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isEmpty = m_ksHandler.IsEmpty(m_handle, m_version);
    if (!isEmpty.HasValue())
    {
       LOG_ERROR << "cannot check whether the keySlot is empty. Returning false";
        return false;
    }
    return isEmpty.Value();
}

core::Result<KeySlotContentProps> KeySlotImpl::GetContentProps() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto isEmptyRes = m_ksHandler.IsEmpty(m_handle, m_version);
    if (!isEmptyRes.HasValue())
    {
       LOG_ERROR << "unexpected error from IsEmpty";
        return core::Result<KeySlotContentProps>::FromError(isEmptyRes.Error());
    }
    if (isEmptyRes.Value())
    {
       LOG_ERROR << "keySlot is empty, returning kEmptyContainer";
        return core::Result<KeySlotContentProps>::FromError(CryptoErrc::kEmptyContainer);
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto contentPropsRes = m_ksHandler.GetContentProps(m_handle, m_version);
    if (!contentPropsRes.HasValue())
    {
       LOG_ERROR << "unexpected error from GetContentProps";
        return core::Result<KeySlotContentProps>::FromError(contentPropsRes.Error());
    }
    m_contentProps = *std::move(contentPropsRes).Value();
    return m_contentProps;
}

core::Result<KeySlotPrototypeProps> KeySlotImpl::GetPrototypedProps() const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto prototypedPropsRes = m_ksHandler.GetPrototypedProps(m_handle, m_version);
    if (!prototypedPropsRes.HasValue())
    {
        return core::Result<KeySlotPrototypeProps>::FromError(prototypedPropsRes.Error());
    }
    m_prototypedProps = *std::move(prototypedPropsRes).Value();
    return m_prototypedProps;
}

core::Result<IOInterface::Uptr> KeySlotImpl::Open(bool subscribeForUpdates,
                                                  bool writable) const noexcept
{
    if (IsEmpty())
    {
        return m_ksHandler.OpenKeySlot(
            m_serviceProvider,
            m_handle,
            m_version,
            {},
            m_prototypedProps,
            subscribeForUpdates,
            writable);
    }
    return m_ksHandler.OpenKeySlot(
        m_serviceProvider,
        m_handle,
        m_version,
        m_contentProps,
        m_prototypedProps,
        subscribeForUpdates,
        writable);
}

KeySlotImpl::~KeySlotImpl()
{
    m_ksHandler.DecrementRefCount(m_handle);
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* KeySlotImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocKeySlot(count);
}

void KeySlotImpl::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeKeySlot(ptr);
}

} // namespace keys
} // namespace crypto
} // namespace ara
