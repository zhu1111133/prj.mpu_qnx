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
#include "IpcCommonTypes.hpp"
#include "ObjectHandles.hpp"
#include "crypto_error_domain.h"
#include "key_slot_content_props.h"
#include "key_slot_prototype_props.h"

namespace ara
{
namespace crypto
{
namespace keys
{
using namespace ipc;

KeySlotImpl::KeySlotImpl(core::InstanceSpecifier instanceSpecifier, ipc::Connection::Uptr conn):
    m_InstanceSpecifier{instanceSpecifier},
    m_ksHandler(std::move(conn))
{
}

KeySlotImpl::KeySlotImpl(core::InstanceSpecifier instanceSpecifier,
                         ipc::Connection::Uptr conn,
                         ipc::crypto_providers::CryptoProviderId serviceProvider,
                         KSVersion version,
                         KSHandle handle,
                         KeySlotContentProps::Uptr contentProps,
                         KeySlotPrototypeProps::Uptr prototypeProps):
    m_InstanceSpecifier(instanceSpecifier),
    m_serviceProvider(serviceProvider),
    m_version(version),
    m_handle(handle),
    m_contentProps(std::move(contentProps)),
    m_prototypedProps(std::move(prototypeProps)),
    m_ksHandler(std::move(conn))
{
}

core::Result<cryp::CryptoProvider::Uptr> KeySlotImpl::MyProvider() const noexcept
{
    return cryp::CryptoProvider::Uptr{};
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
    auto isEmpty = m_ksHandler.IsEmpty(m_handle, m_version);
    if (!isEmpty.HasValue())
    {
        CLOG_ERROR("cannot check whether the keySlot is empty. Returning false");
        return false;
    }
    return isEmpty.Value();
}

core::Result<KeySlotContentProps> KeySlotImpl::GetContentProps() const noexcept
{
    auto isEmptyRes = m_ksHandler.IsEmpty(m_handle, m_version);
    if (!isEmptyRes.HasValue())
    {
        CLOG_ERROR("unexpected error from IsEmpty");
        return core::Result<KeySlotContentProps>::FromError(isEmptyRes.Error());
    }
    if (isEmptyRes.Value())
    {
        CLOG_ERROR("keySlot is empty, returning kEmptyContainer");
        return core::Result<KeySlotContentProps>::FromError(CryptoErrc::kEmptyContainer);
    }
    auto contentPropsRes = m_ksHandler.GetContentProps(m_handle, m_version);
    if (!contentPropsRes.HasValue())
    {
        CLOG_ERROR("unexpected error from GetContentProps");
        return core::Result<KeySlotContentProps>::FromError(contentPropsRes.Error());
    }
    m_contentProps = std::move(contentPropsRes).Value();
    return *m_contentProps;
}

core::Result<KeySlotPrototypeProps> KeySlotImpl::GetPrototypedProps() const noexcept
{
    auto prototypedPropsRes = m_ksHandler.GetPrototypedProps(m_handle, m_version);
    if (!prototypedPropsRes.HasValue())
    {
        return core::Result<KeySlotPrototypeProps>::FromError(prototypedPropsRes.Error());
    }
    m_prototypedProps = std::move(prototypedPropsRes).Value();
    return *m_prototypedProps;
}

core::Result<IOInterface::Uptr> KeySlotImpl::Open(bool subscribeForUpdates,
                                                  bool writable) const noexcept
{
    if (IsEmpty())
    {
        return m_ksHandler
            .OpenKeySlot(m_serviceProvider, m_handle, m_version, {}, subscribeForUpdates, writable);
    }
    return m_ksHandler.OpenKeySlot(m_serviceProvider,
                                   m_handle,
                                   m_version,
                                   std::cref(*m_contentProps),
                                   subscribeForUpdates,
                                   writable);
}

KeySlotImpl::~KeySlotImpl()
{
    m_ksHandler.DecrementRefCount(m_handle);
}

} // namespace keys
} // namespace crypto
} // namespace ara
