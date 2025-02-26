#include <memory>

#include "KeyStorageProvider.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

#include "KeySlotManager.hpp"

#include "MemoryManagerHeap.hpp"
#include "RamKeyContainer.hpp"

#include "CryptoLog.hpp"

#include "importfmt_xaap/Decoder.hpp"
#include "importfmt_xaap/Encoder.hpp"

using ara::crypto::CryptoErrc;

namespace svc
{
namespace crypto
{
namespace keystore
{
KeyStorageProvider::KeyStorageProvider(std::shared_ptr<IMemoryManager> pMemoryManager,
		std::shared_ptr<IRamKeyContainer> pramKeyContainer,
		std::shared_ptr<IKeySlotManager> pkeySlotManager,
		config::IKeyManagerConfig& config):
    				m_pMemoryManager(pMemoryManager),
					m_ramKeyContainer(pramKeyContainer),
					m_keySlotManager(pkeySlotManager),
					m_keyManagerConfig(config)
{
}

KeyStorageProvider::~KeyStorageProvider()
{
}

ara::core::Result<void>
KeyStorageProvider::LoadAllKeySlots(ara::crypto::ipc::crypto_providers::CryptoProviderId providerHandle)
{
	auto LoadAllRet = ara::core::Result<void>::FromError(CryptoErrc::kLogicFault);

	auto KeySlotIdVec = m_keyManagerConfig.getAllKeySlotIds(providerHandle);
	bool bLoadFailure = false;

	if (KeySlotIdVec.HasValue())
	{
		if (KeySlotIdVec.Value().size() > 0)
		{
			for (auto& iter: KeySlotIdVec.Value())
			{
				auto keySlotId = m_keySlotManager->loadKeySlot(iter);
				if (!keySlotId.HasValue())
				{
					bLoadFailure = true; // Error Occured
				}
			}

			if (bLoadFailure)
			{
				LoadAllRet.EmplaceError(CryptoErrc::kRuntimeFault);
			}
			else
			{
				LoadAllRet.EmplaceValue();
			}
		}
		else
		{
			LoadAllRet.EmplaceError(CryptoErrc::kEmptyContainer);
		}
	}
	else
	{
		LoadAllRet.EmplaceError(CryptoErrc::kRuntimeFault);
	}

	return LoadAllRet;
}

ara::core::Result<KeySlotHandleType>
KeyStorageProvider::LoadKeySlot(const ara::core::InstanceSpecifier& iSpecify, uid_t peerUid)
{
	auto keySlotHandle = ara::core::Result<KeySlotHandleType>::FromError(CryptoErrc::kLogicFault);

	auto keySlotId = m_keySlotManager->loadKeySlot(iSpecify, peerUid);
	if (keySlotId.HasValue())
	{
		auto version = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlotId.Value());
		if (version.HasValue())
		{
			KeySlotHandleType handle = {keySlotId.Value(), version.Value()};
			keySlotHandle.EmplaceValue(handle);
			CLOG_INFO("keySlotHandle = %u", keySlotId.Value());
		}
		else
		{
			CLOG_ERROR("Could not get version of keyslot with id: %u", keySlotId.Value());
			keySlotHandle.EmplaceError(version.Error());
		}
	}
	else
	{
		CLOG_ERROR("Could not load keyslot with instance specifier: %s",
				iSpecify.ToString().data());
		keySlotHandle.EmplaceError(keySlotId.Error());
	}

	return keySlotHandle;
}

ara::core::Result<IOInterfaceHandleType>
KeyStorageProvider::OpenKeySlot(const KeySlotHandleType& keySlot,
		bool subscribeForUpdates,
		bool writeable)
{
	// Will be used with not-yet implemented feature:
	// Feature 17287: [SEC][Crypto][KeyM] Key Storage - Update Observer, Register Observer
	static_cast<void>(subscribeForUpdates);

	auto ioiHandle = ara::core::Result<IOInterfaceHandleType>::FromError(CryptoErrc::kLogicFault);

    auto versionInfo = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlot.Id);
    if (!versionInfo.HasValue())
    {
        CLOG_ERROR("Unreserved Resource: %u", keySlot.Id);
        ioiHandle.EmplaceError(versionInfo.Error());
    }
    else if (versionInfo.Value() == keySlot.RuntimeVersion)
    {
		auto openKeySlot = m_keySlotManager->openKeySlot(keySlot.Id, writeable);
		if (openKeySlot.HasValue())
		{
			IOInterfaceHandleType handle = {keySlot.Id, keySlot.RuntimeVersion, writeable, 0};
			ioiHandle.EmplaceValue(handle);
		}
		else
		{
			CLOG_ERROR("Could not open keyslot with id: %u", keySlot.Id);
			ioiHandle.EmplaceError(openKeySlot.Error());
		}
	}
	else
	{
		CLOG_INFO("Attempt to open a modified keySlot: %u", keySlot.Id);
		ioiHandle.EmplaceError(CryptoErrc::kModifiedResource);
	}

	return ioiHandle;
}

void KeyStorageProvider::ReleaseKeySlotObject(const KeySlotHandleType& keySlot)
{
	m_keySlotManager->decrementRefCount(keySlot.Id);
}

ara::core::Result<bool> KeyStorageProvider::IsKeySlotEmpty(const KeySlotHandleType& keySlot) const
{
	auto empty = ara::core::Result<bool>::FromError(CryptoErrc::kLogicFault);
	auto keySlotVersion = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlot.Id);
	if (keySlotVersion.HasValue())
	{
		if (keySlot.RuntimeVersion == keySlotVersion.Value())
		{
			empty = m_keyManagerConfig.isKeySlotEmpty(keySlot.Id);
		}
		else
		{
			CLOG_ERROR("RuntimeVersionOfKeySlot does not match Lib Object %u", keySlot.Id);
			empty.EmplaceError(CryptoErrc::kModifiedResource);
		}
	}
	else
	{
		CLOG_ERROR("Could not get runtimeVersionOfKeySlot %u", keySlot.Id);
        empty.EmplaceError(CryptoErrc::kUnreservedResource);
    }

	return empty;
}

ara::core::Result<ResourceId>
KeyStorageProvider::InsertCryptoObject(const CryptoMaterialContentPropertiesType& contentProps,
		const std::uint8_t* keyData,
		size_t keyDataSize)
{
	return m_ramKeyContainer->Insert(contentProps, keyData, keyDataSize, true);
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetKeySlotContentProps(const KeySlotHandleType& keySlot) const
{
	auto resourceId = m_keySlotManager->getResourceId(keySlot.Id);
	if (!resourceId.HasValue())
	{
        return ara::core::Result<CryptoMaterialContentPropertiesType>::FromError(
            resourceId.Error());
    }

	return m_ramKeyContainer->GetContentProps(resourceId.Value());
}

ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps>
KeyStorageProvider::GetKeySlotPrototypeProps(const KeySlotHandleType& keySlot) const
{
	return m_keyManagerConfig.getPrototypeProps(keySlot.Id);
}

ara::core::Result<ara::crypto::ipc::crypto_providers::CryptoProviderId>
KeyStorageProvider::GetAssociatedProviderHandle(const KeySlotHandleType& keySlot) const
{
	return m_keyManagerConfig.getAssociatedProviderHandle(keySlot.Id);
}

ara::core::Result<void> KeyStorageProvider::ClearKeySlot(const KeySlotHandleType& keySlot)
{
	auto keySlotVersionRes = m_keySlotManager->getRuntimeVersionOfKeySlot(keySlot.Id);
	if (!keySlotVersionRes.HasValue())
	{
		return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
	}
	if (keySlot.RuntimeVersion != keySlotVersionRes.Value())
	{
		return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
	}

	CLOG_INFO("Clearing KeySlot content from Slot: %u", keySlot.Id);
	return m_keySlotManager->Clear(keySlot.Id);
}

ara::core::Result<CryptoObjectHandleType>
KeyStorageProvider::SaveCopyToKeySlot(KeySlotHandleType& destKeySlot,
		const IOInterfaceHandleType& sourceIoi)
{
	/* check if source is valid */
    auto ioiValidRes = IsIOInterfaceValid(sourceIoi);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("Could not find SourceIoi with Id  %u", sourceIoi.Id);
        return ara::core::Result<CryptoObjectHandleType>::FromError(
            CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("SourceIoi was modified. Id  %u", sourceIoi.Id);
        return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kModifiedResource);
    }

    /* check if target key slot is valid */
	auto keySlotVersionRes = m_keySlotManager->getRuntimeVersionOfKeySlot(destKeySlot.Id);
	if (!keySlotVersionRes.HasValue())
	{
        return ara::core::Result<CryptoObjectHandleType>::FromError(
            CryptoErrc::kUnreservedResource);
    }
	if (destKeySlot.RuntimeVersion != keySlotVersionRes.Value())
	{
		return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kModifiedResource);
	}

	/* fetch the resource ID in ram container */
	ResourceId resourceId;
	if (isIoiKeySlot(sourceIoi))
	{
		/* check if source has some data */
		auto isKeySlotEmpty = m_keyManagerConfig.isKeySlotEmpty(sourceIoi.Id);
		if (!isKeySlotEmpty.HasValue())
		{
			// failed to fetch empty status
			return ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kResourceFault);
		}
		if (isKeySlotEmpty.Value())
		{
			// ioi is empty
			return ara::core::Result<CryptoObjectHandleType>::FromError(
					CryptoErrc::kEmptyContainer);
		}

		// IOI is key slot
		auto id = m_keySlotManager->getResourceId(sourceIoi.Id);
		if (!id)
		{
			return ara::core::Result<CryptoObjectHandleType>::FromError(
					CryptoErrc::kUnreservedResource);
		}
		resourceId = *id;
	}
	else
	{
		// IOI is volatile container
        if (sourceIoi.InstanceHandle == 0U)
        {
			/* check if source has some data */
			auto emptyRes = m_ramKeyContainer->IsElementEmpty(sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE);
			if (!emptyRes)
			{
				// failed to fetch empty status
				return ara::core::Result<CryptoObjectHandleType>::FromError(
						CryptoErrc::kResourceFault);
			}
			if (*emptyRes)
			{
				// ioi is empty
				return ara::core::Result<CryptoObjectHandleType>::FromError(
						CryptoErrc::kEmptyContainer);
			}

			// this is the original volatile container
			// duplicate the ram entry, as its not read only
			auto resourceIdRes =
					m_ramKeyContainer->DuplicateElement(sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE, true);
			if (!resourceIdRes)
			{
				return ara::core::Result<CryptoObjectHandleType>::FromError(resourceIdRes.Error());
			}
			resourceId = (*resourceIdRes);
			sourceIoi.InstanceHandle = (*resourceIdRes);
		}
		else
		{
			// this is an instance (copy) of the volatile container
			resourceId = sourceIoi.InstanceHandle;
		}
	}

	/* open key slot, perform copy and return updated version number to user */
	auto openRes = m_keySlotManager->openKeySlot(destKeySlot.Id, true);
	if (!openRes)
	{
		return ara::core::Result<CryptoObjectHandleType>::FromError(openRes.Error());
	}
	auto importRes = m_keySlotManager->importToKeySlot(destKeySlot.Id, resourceId);
	m_keySlotManager->closeKeySlot(destKeySlot.Id, true);
	if (!importRes)
	{
		return ara::core::Result<CryptoObjectHandleType>::FromError(importRes.Error());
	}
	destKeySlot.RuntimeVersion++;
	return ara::core::Result<CryptoObjectHandleType>::FromValue(resourceId);
}

void KeyStorageProvider::CloseIOInterface(const IOInterfaceHandleType& sourceIoi)
{
	CLOG_INFO("Deleting ioiHandle: %u", sourceIoi.Id);

	if (isIoiKeySlot(sourceIoi))
	{
		m_keySlotManager->closeKeySlot(sourceIoi.Id, sourceIoi.WriteAccess);
	}
	else
	{
		auto mappedIoi = sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE;
		m_ramKeyContainer->DecrementRefCount(mappedIoi);
		if (sourceIoi.InstanceHandle != 0)
		{
			m_ramKeyContainer->DecrementRefCount(sourceIoi.InstanceHandle);
		}
	}
}

// TODO: Maybe IsIOIntefaceValid shall return an ara::coreResult -> with true or flase or keyslots,
// and true or error for VolContainer (if not found)
ara::core::Result<bool>
KeyStorageProvider::IsIOInterfaceValid(const IOInterfaceHandleType& sourceIoi) const
{
	bool validHandle = false;

	if (isIoiKeySlot(sourceIoi))
	{
		auto keySlotVersion = m_keySlotManager->getRuntimeVersionOfKeySlot(sourceIoi.Id);
		if (keySlotVersion.HasValue())
		{
			validHandle = (sourceIoi.RuntimeVersion == keySlotVersion.Value());
		}
		else
		{
			CLOG_ERROR("Attempt to use unknown IOI: %u", sourceIoi.Id);
            return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
        }
	}
	else
	{
		auto mappedIoi = sourceIoi.Id - MAX_IOI_KEYSLOT_RANGE;
		auto contentProps = m_ramKeyContainer->GetContentProps(mappedIoi);
		if (contentProps.HasValue())
		{
			validHandle = true;
		}
		else
		{
			CLOG_ERROR("Attempt to use unknown IOI: %u", mappedIoi);
            return ara::core::Result<bool>::FromError(CryptoErrc::kUnreservedResource);
        }
	}

	return validHandle;
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetIOInterfaceContentProps(const IOInterfaceHandleType& ioiHandle) const
{
    auto ioiValidRes = IsIOInterfaceValid(ioiHandle);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("Could not find IOI with Id  %u", ioiHandle.Id);
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("IOI was modified. Id  %u", ioiHandle.Id);
        return ara::core::Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::
            FromError(CryptoErrc::kModifiedResource);
    }

	if (isIoiKeySlot(ioiHandle))
	{
		auto coHandle = m_keySlotManager->getResourceId(ioiHandle.Id);
		if (!coHandle)
		{
			return ara::core::
					Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
							coHandle.Error());
		}
		auto contentProps = m_ramKeyContainer->GetContentProps(*coHandle);
		if (!contentProps)
		{
			return ara::core::
					Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
							contentProps.Error());
		}
		return *contentProps;
	}
	else
	{
		auto actualId = ioiHandle.Id - MAX_IOI_KEYSLOT_RANGE;
		auto contentProps = m_ramKeyContainer->GetContentProps(actualId);
		if (!contentProps)
		{
			return ara::core::
					Result<const IKeyStorageProvider::CryptoMaterialContentPropertiesType>::FromError(
							contentProps.Error());
		}
		return *contentProps;
	}
}

ara::core::Result<void> KeyStorageProvider::SetIOInterfaceData(IOInterfaceHandleType& ioi,
                                                               const CryptoMaterialContentPropertiesType& contentProps,
                                                               CryptoMaterialDataType data)
{
    auto ioiValidRes = IsIOInterfaceValid(ioi);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("Could not find IOI with Id  %u", ioi.Id);
        return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("IOI was modified. Id  %u", ioi.Id);
        return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(ioi))
	{
		/* allocate a new ram container for the input data */
		auto resourceId = m_ramKeyContainer->Insert(contentProps, data.data(), data.size(), true);
		if (!resourceId)
		{
			CLOG_ERROR("Could not import into IOI with id: %x", ioi.Id);
			return ara::core::Result<void>::FromError(resourceId.Error());
		}

		// put the data from the new container into the target key slot
		auto res = m_keySlotManager->importToKeySlot(ioi.Id, *resourceId);

		// during import KSM increments the refcount. Thus we can decrement it here
		// to indicate, we do not make use of it here anymore
		m_ramKeyContainer->DecrementRefCount(*resourceId);

		if (!res)
			return res;
	}
	else
	{
		auto actualId = ioi.Id - MAX_IOI_KEYSLOT_RANGE;

        auto res = m_ramKeyContainer->SetContentProps(actualId, contentProps);
        if (!res)
            return res;

        res = m_ramKeyContainer->SetValue(actualId, data.data(), data.size());
        if (!res)
            return res;

        ioi.InstanceHandle = 0U;
    }
	++ioi.RuntimeVersion;

	return {};
}

ara::core::Result<void>
KeyStorageProvider::SaveCryptoObject(IOInterfaceHandleType& destIoi,
		const CryptoObjectHandleType& sourceCryptoObject)
{
    auto ioiValidRes = IsIOInterfaceValid(destIoi);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("Could not find IOI with Id  %u", destIoi.Id);
        return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("IOI was modified. Id  %u", destIoi.Id);
        return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(destIoi))
	{
		if (!destIoi.WriteAccess)
		{
			CLOG_ERROR("Attempt to save to IOI, which is not writeable with id: %x", destIoi.Id);
			return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
		}

		auto ret = m_keySlotManager->importToKeySlot(destIoi.Id, sourceCryptoObject);
		if (!ret)
		{
			CLOG_ERROR("Could not save into IOI with id: %x", destIoi.Id);
			return ara::core::Result<void>::FromError(ret.Error());
		}
	}
	else
	{
		// get the resource id from iointerface id
		auto destResouceId = destIoi.Id & 0x7FFF'FFFF;

				// RamKeyContainer internally checks for sufficient capcity of dest
				auto copyRes = m_ramKeyContainer->CopyElement(destResouceId, sourceCryptoObject);
		if (!copyRes.HasValue())
		{
			CLOG_ERROR("Error copying crypto element with id: 0x%x\n", sourceCryptoObject);
			return ara::core::Result<void>::FromError(copyRes.Error());
		}

		if (0 != destIoi.InstanceHandle)
		{
			m_ramKeyContainer->DecrementRefCount(destIoi.InstanceHandle);
		}
		m_ramKeyContainer->IncrementRefCount(sourceCryptoObject);
		destIoi.InstanceHandle = sourceCryptoObject;
	}

	destIoi.RuntimeVersion += 1;

	CLOG_INFO("Save succesfull to IOI with id: %u", destIoi.Id);

	return ara::core::Result<void>::FromValue();
}

ara::core::Result<IOInterfaceHandleType>
KeyStorageProvider::AllocVolatileContainer(ara::crypto::ipc::crypto_providers::CryptoProviderId provider,
                                           std::size_t expsize)
{
    CLOG_INFO("Allocating Volatile Container");

    // allocating an new container through RamKeyContainer
    auto size = (expsize == 0 ? IRamKeyContainer::MAX_KEY_SIZE : expsize);
    auto resourceId = m_ramKeyContainer->AllocateElement(size);
    if (!resourceId.HasValue())
    {
        CLOG_ERROR("Could not allocate volatile container");
        return ara::core::Result<IOInterfaceHandleType>::FromError(resourceId.Error());
    }

    auto contentPropsRes = m_ramKeyContainer->GetContentProps(*resourceId);
    if (!contentPropsRes)
    {
        CLOG_ERROR("Could not get contentProps: %s", contentPropsRes.Error().Message().data());
        return ara::core::Result<IOInterfaceHandleType>::FromError(contentPropsRes.Error());
    }
    auto contentProps = contentPropsRes.Value();

    contentProps.mProvider = provider;

    auto res = m_ramKeyContainer->SetContentProps(*resourceId, contentProps);
    if (!res)
    {
        CLOG_ERROR("Could not set contentProps: %s", res.Error().Message().data());
        return ara::core::Result<IOInterfaceHandleType>::FromError(res.Error());
    }

    // populating return value
    IOInterfaceHandleType ret;
    ret.RuntimeVersion =
        0; // setting version as 0 for the first time. It will be updated on import.
    ret.WriteAccess = true; // since its creation time, a follow up import is expected
    ret.Id = 0x80000000 |
             resourceId.Value(); // IOInterfaceIdType: Setting the MSB for volatile container
    ret.InstanceHandle = 0;      // CryptoObjectHandleType: What is the purpose of this here?

    return ara::core::Result<IOInterfaceHandleType>::FromValue(ret);
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
KeyStorageProvider::ExportCryptoObject(const CryptoObjectHandleType& cryptoObject,
		ara::crypto::Serializable::FormatId formatId) const
{
	if (formatId != ara::crypto::Serializable::kFormatDerEncoded)
	{
		CLOG_ERROR("Unsupported format requested: %u\n", formatId);
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
				CryptoErrc::kUnsupportedFormat);
	}

	auto contentProps = m_ramKeyContainer->GetContentProps(cryptoObject);
	if (!contentProps)
	{
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
				contentProps.Error());
	}
	if (!contentProps.Value().mIsExportable)
	{
		CLOG_ERROR("Attempt to export non-exportable object with id: %u", cryptoObject);
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
				CryptoErrc::kIncompatibleObject);
	}

	auto coData = m_ramKeyContainer->GetData(cryptoObject);
	if (!coData)
	{
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(coData.Error());
	}

	auto fmt = importfmt::Format{
		*contentProps,
		importfmt::Encoding::raw,
		false,
		true,
		coData->data(),
		coData->size(),
	};

	CLOG_INFO(
			"contentProps: {"
			"mObjectUid: {{%lu, %lu}, %lu}, "
			"mAlgId: %lu, "
			"mObjectSize: %zu, "
			"mContentAllowedUsage: %u, "
			"CryptoObjectType: %u"
			"}",
			fmt.contentProps.mObjectUid.mGeneratorUid.mQwordMs,
			fmt.contentProps.mObjectUid.mGeneratorUid.mQwordLs,
			fmt.contentProps.mObjectUid.mVersionStamp,
			fmt.contentProps.mAlgId,
			fmt.contentProps.mObjectSize,
			fmt.contentProps.mContentAllowedUsage,
			static_cast<std::uint32_t>(fmt.contentProps.mObjectType));

	ara::core::Vector<ara::core::Byte> encodedBuf;
	encodedBuf.resize(4096);

	size_t encodingLength = 0;
	if (!importfmt::encoder::Encode(fmt,
			reinterpret_cast<uint8_t*>(encodedBuf.data()),
			encodedBuf.size(),
			encodingLength))
	{
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
				CryptoErrc::kRuntimeFault);
	}

	CLOG_INFO("encodingLength=%ld", encodingLength);

	encodedBuf.resize(encodingLength);

	return encodedBuf;
}

ara::core::Result<ara::core::Vector<ara::core::Byte>>
KeyStorageProvider::ExportFromIOInterface(const IOInterfaceHandleType& ioi,
		ara::crypto::Serializable::FormatId formatId) const
{
    CryptoObjectHandleType resourceID = 0U;

    auto ioiValidRes = IsIOInterfaceValid(ioi);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("Could not find IOI with Id  %u", ioi.Id);
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("IOI was modified. Id  %u", ioi.Id);
        return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
            CryptoErrc::kModifiedResource);
    }

    if (isIoiKeySlot(ioi))
	{
		// keyslot detected
		// get the resource id from iointerface id
		auto ret = m_keySlotManager->getResourceId(ioi.Id);
		if (ret)
		{
			resourceID = *ret;
		}
	}
	else
	{
		// IOI is volatile container
        if (0U != ioi.InstanceHandle)
        {
			// Get InstanceHandle as read-only instance of the content
			resourceID = ioi.InstanceHandle;
		}
		else
		{
			// Create read-only of the content by duplication
            auto resId = ioi.Id & 0x7F'FF'FF'FFU;
            auto newInstance = m_ramKeyContainer->DuplicateElement(resId, true);
			if (!newInstance.HasValue())
			{
				return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
						CryptoErrc::kRuntimeFault);
			}
			resourceID = newInstance.Value();
			ioi.InstanceHandle = newInstance.Value();
		}
	}

    if (resourceID == 0U)
    {
		CLOG_ERROR("ResourceID invalid for IOI with id: 0x%x\n", ioi.Id);
		return ara::core::Result<ara::core::Vector<ara::core::Byte>>::FromError(
				ara::crypto::CryptoErrc::kInvalidArgument);
	}
	return ExportCryptoObject(resourceID, formatId);
}

ara::core::Result<void>
KeyStorageProvider::ImportToIOInterface(IOInterfaceHandleType& destIoi,
		ara::crypto::ReadOnlyMemRegion serialized,
		ara::crypto::CryptoObjectType expectedType,
		bool isExportable)
{
	auto ioiID = destIoi.Id;

	importfmt::Decoder decoder{serialized.data(), serialized.size()};
	importfmt::Format importObject;
	if (!decoder.Decode(importObject))
		return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnexpectedValue);

	auto contentProps = CryptoMaterialContentProps{};
	contentProps.mObjectUid = importObject.contentProps.mObjectUid;
	contentProps.mAlgId = importObject.contentProps.mAlgId;
	contentProps.mObjectSize = importObject.contentProps.mObjectSize;
	contentProps.mContentAllowedUsage = importObject.contentProps.mContentAllowedUsage;
	contentProps.mObjectType = importObject.contentProps.mObjectType;
	contentProps.mIsSession = importObject.isSession;
	//Set the mIsExportable flag (used in keys) and mContentAllowedUsage flag(used in crypt) 
	//based on input for Secured Object and always to true for PublicObject
	contentProps.mIsExportable = isExportable;
	// mContentAllowedUsage need to be set as below once kAllowExport is added in TPS Manifest. #WI41531
	// Flag also need to be added in slot prototype props, parser code & related key metadata
    // (isExportable)? contentProps.mContentAllowedUsage |= ara::crypto::kAllowExport :
    //                contentProps.mContentAllowedUsage &= ~(ara::crypto::kAllowExport);
	CLOG_INFO("Importing object of size: %zu", contentProps.mObjectSize);
	if (expectedType != ara::crypto::CryptoObjectType::kUndefined &&
			expectedType != importObject.contentProps.mObjectType)
	{
		CLOG_ERROR("Imported object does not match expectedType");
		return ara::core::Result<void>::FromError(CryptoErrc::kBadObjectType);
	}

	/* check if target is valid */
    auto ioiValidRes = IsIOInterfaceValid(destIoi);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("Could not find IOI with Id  %u", destIoi.Id);
        return ara::core::Result<void>::FromError(CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("IOI was modified. Id  %u", destIoi.Id);
        return ara::core::Result<void>::FromError(CryptoErrc::kModifiedResource);
	}

	if (isIoiKeySlot(destIoi))
	{
		// keyslot detected

        // set provider
        {
            auto providerRes = m_keyManagerConfig.getAssociatedProviderHandle(destIoi.Id);
            if (!providerRes)
            {
                CLOG_ERROR("Could not set get provider from config: %s",
                           providerRes.Error().Message().data());
                return ara::core::Result<void>::FromError(providerRes.Error());
            }
            contentProps.mProvider = *providerRes;
        }

        if (contentProps.mContentAllowedUsage == ara::crypto::kAllowPrototypedOnly)
        {
            ara::core::Result<ara::crypto::keys::KeySlotPrototypeProps> protoProps =
                m_keyManagerConfig.getPrototypeProps(destIoi.Id);
            if (!protoProps)
            {
                CLOG_ERROR("Could not fetch prototype properties for IOI with id: %x", destIoi.Id);
                return ara::core::Result<void>::FromError(protoProps.Error());
            }
            if ((*protoProps).mContentAllowedUsage == ara::crypto::kAllowPrototypedOnly)
            {
                CLOG_ERROR(
                    "Prototype properties shall not have mContentAllowedUsage set to "
                    "kAllowPrototypedOnly. IOI with id: %x",
                    destIoi.Id);
                return ara::core::Result<void>::FromError(
                    ara::crypto::CryptoErrc::kContentRestrictions);
            }
            contentProps.mContentAllowedUsage = (*protoProps).mContentAllowedUsage;
        }

		/* allocate a new ram container for the input data */
		auto resourceId = m_ramKeyContainer->Insert(contentProps,
				importObject.payload,
				importObject.payloadSize,
				true);
		if (!resourceId)
		{
			CLOG_ERROR("Could not import into IOI with id: %x", destIoi.Id);
			return ara::core::Result<void>::FromError(resourceId.Error());
		}

		auto ret = m_keySlotManager->importToKeySlot(destIoi.Id, *resourceId);
		if (!ret)
		{
			m_ramKeyContainer->DecrementRefCount(*resourceId);
			CLOG_ERROR("Could not import into IOI with id: %x", destIoi.Id);
			return ara::core::Result<void>::FromError(ret.Error());
		}

		// KeySlotManager Increases RefCount during importToKeySlot
		// here we need to release our ownership by decrementing it
		m_ramKeyContainer->DecrementRefCount(*resourceId);
	}
	else
	{
		// IOI is volatile container

		// get the resource id from iointerface id
		auto resourceID = ioiID & 0x7FFF'FFFF;

        // get vtc provider and set it to co content props
        auto vtcContentProps = m_ramKeyContainer->GetContentProps(resourceID);
        if (!vtcContentProps)
        {
            CLOG_ERROR("Could not get content props for ResourceID: 0x%x\n", resourceID);
            return ara::core::Result<void>::FromError(vtcContentProps.Error());
        }
        contentProps.mProvider = vtcContentProps->mProvider;

        // check if target container will fit the current object
        auto capacity = m_ramKeyContainer->GetPayloadCapacity(resourceID);
		if (!capacity.HasValue())
		{
			CLOG_ERROR("Could not get payload capacity for ResourceID: 0x%x\n", resourceID);
			return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
		}
		if (capacity.Value() < importObject.payloadSize)
		{
			CLOG_ERROR("Insufficient memory in target container for IOI with id: 0x%x\n", ioiID);
			return ara::core::Result<void>::FromError(
					ara::crypto::CryptoErrc::kInsufficientCapacity);
        }



		// check for validity of content props
		if (contentProps.mContentAllowedUsage == ara::crypto::kAllowPrototypedOnly)
		{
			CLOG_ERROR(
					"In content props, mContentAllowedUsage shall not be set to kAllowPrototypedOnly "
					"while importing to volatile container. IOI id: 0x%x\n",
					ioiID);
			return ara::core::Result<void>::FromError(
					ara::crypto::CryptoErrc::kContentRestrictions);
		}

		// set the content props
		auto ret = m_ramKeyContainer->SetContentProps(resourceID, contentProps);
		if (!ret.HasValue())
		{
			CLOG_ERROR("Could not set content properties into IOI with id: 0x%x\n", ioiID);
			return ara::core::Result<void>::FromError(ret.Error());
		}

        // set the key material
        ret =
            m_ramKeyContainer->SetValue(resourceID, importObject.payload, importObject.payloadSize);
        if (!ret.HasValue())
        {
            CLOG_ERROR("Could not import into IOI with id: 0x%x\n", ioiID);
            return ara::core::Result<void>::FromError(ret.Error());
        }

        if (0 != destIoi.InstanceHandle)
		{
			m_ramKeyContainer->DecrementRefCount(destIoi.InstanceHandle);
			destIoi.InstanceHandle = 0;
		}
	}

	destIoi.RuntimeVersion += 1;

	CLOG_INFO("Import successfull into IOI with id: %u", ioiID);
	return ara::core::Result<void>::FromValue();
}

ara::core::Result<CryptoObjectHandleType>
KeyStorageProvider::LoadFromIOInterface(const IOInterfaceHandleType& ioi,
		ara::crypto::CryptoObjectType expectedType)
{
	auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

	CLOG_INFO("Loading crypto material from ioiId: %u", ioi.Id);

	if (isIoiKeySlot(ioi))
	{
		keyHandle = loadCryptoMaterialFromKeySlot(ioi, expectedType);
	}
	else
	{
		keyHandle = loadCryptoMaterialFromContainer(ioi, expectedType);
	}

	return keyHandle;
}

auto KeyStorageProvider::loadCryptoMaterialFromKeySlot(const IOInterfaceHandleType& ioiHandle,
		ara::crypto::CryptoObjectType expectedType)
-> ara::core::Result<CryptoObjectHandleType>
{
	auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

	auto versionofKeySlot = m_keySlotManager->getRuntimeVersionOfKeySlot(ioiHandle.Id);
	if(versionofKeySlot.HasValue())
	{
		if (ioiHandle.RuntimeVersion == versionofKeySlot)
		{
			auto contentProps = m_keyManagerConfig.getContentProps(ioiHandle.Id);
			if (contentProps.HasValue())
			{
				if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
						expectedType == contentProps.Value().mObjectType)
				{
					keyHandle = m_keySlotManager->loadKey(ioiHandle.Id);
				}
				else
				{
					CLOG_INFO("Attempt to load an object with an unexpected type");
					keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
				}
			}
			else
			{
				CLOG_ERROR("Could not get contentProps of KeySlot with IOI Id: %u", ioiHandle.Id);
				keyHandle.EmplaceError(contentProps.Error());
			}
		}
		else
		{
			CLOG_INFO("Attempt to load from a modified ioiHandle: %u", ioiHandle.Id);
			keyHandle.EmplaceError(CryptoErrc::kModifiedResource);
		}
	}
	else
	{
		CLOG_INFO("Failed to get the version of keyslot");
		keyHandle.EmplaceError(CryptoErrc::kUnreservedResource);
	}

	return keyHandle;
}

bool KeyStorageProvider::isIoiKeySlot(const IOInterfaceHandleType& ioiHandle) const
{
	if (ioiHandle.Id < MAX_IOI_KEYSLOT_RANGE)
	{
		return true;
	}
	else
	{
		return false;
	}
}

auto KeyStorageProvider::loadCryptoMaterialFromContainer(const IOInterfaceHandleType& ioiHandle,
		ara::crypto::CryptoObjectType expectedType)
-> ara::core::Result<CryptoObjectHandleType>
{
	auto keyHandle = ara::core::Result<CryptoObjectHandleType>::FromError(CryptoErrc::kLogicFault);

	if (ioiHandle.InstanceHandle != 0)
	{
		auto contentProps = m_ramKeyContainer->GetContentProps(ioiHandle.InstanceHandle);
		if (contentProps.HasValue())
		{
			if (contentProps.Value().mObjectSize > 0)
			{
				if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
						expectedType == contentProps.Value().mObjectType)
				{
					m_ramKeyContainer->IncrementRefCount(ioiHandle.InstanceHandle);
					keyHandle.EmplaceValue(ioiHandle.InstanceHandle);
				}
				else
				{
					CLOG_ERROR("Attempt to load an object with an unexpected type");
					keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
				}
			}
			else
			{
				CLOG_ERROR("Attempt to load from a empty volContainer: %u", ioiHandle.Id);
				keyHandle.EmplaceError(CryptoErrc::kEmptyContainer);
			}
		}
		else
		{
			CLOG_ERROR("Could not get contentProps of KeySlot with IOI Id: %u", ioiHandle.Id);
			keyHandle.EmplaceError(CryptoErrc::kRuntimeFault);
		}
	}
	else
	{
		auto mappedIoi = ioiHandle.Id - MAX_IOI_KEYSLOT_RANGE;

		auto contentProps = m_ramKeyContainer->GetContentProps(mappedIoi);
		if (contentProps.HasValue())
		{
			if (contentProps.Value().mObjectSize > 0)
			{
				CLOG_INFO("Loading Crypto Object of size: %zu", contentProps.Value().mObjectSize);
				if (expectedType == ara::crypto::CryptoObjectType::kUndefined ||
						expectedType == contentProps.Value().mObjectType)
				{
					auto newInstanceHandle = m_ramKeyContainer->DuplicateElement(mappedIoi, true);
					if (newInstanceHandle.HasValue())
					{
						m_ramKeyContainer->IncrementRefCount(newInstanceHandle.Value());
						ioiHandle.InstanceHandle = newInstanceHandle.Value();
						keyHandle.EmplaceValue(newInstanceHandle.Value());
					}
					else
					{
						CLOG_ERROR(
								"Could not reserve memory to instantiate object of vol container with "
								"IOI Id: %u, %s",
								mappedIoi,
								newInstanceHandle.Error().Message().data());
						keyHandle.EmplaceError(CryptoErrc::kUnreservedResource);
					}
				}
				else
				{
					CLOG_ERROR("Attempt to load an object with an unexpected type");
					keyHandle.EmplaceError(CryptoErrc::kIncompatibleObject);
				}
			}
			else
			{
				CLOG_ERROR("Attempt to load from a empty volContainer: %u", mappedIoi);
				keyHandle.EmplaceError(CryptoErrc::kEmptyContainer);
			}
		}
		else
		{
			CLOG_ERROR("Could not get contentProps of KeySlot with IOI Id: %u", mappedIoi);
			keyHandle.EmplaceError(CryptoErrc::kRuntimeFault);
		}
	}

	return keyHandle;
}

ara::core::Result<IKeyStorageProvider::CryptoMaterialContentPropertiesType>
KeyStorageProvider::GetCryptoObjectContentProps(ResourceId resourceId) const
{
	CLOG_INFO("Retrieving content props for ResourceId: %u", resourceId);
	return m_ramKeyContainer->GetContentProps(resourceId);
}

ara::core::Result<const IKeyStorageProvider::CryptoMaterialDataType>
KeyStorageProvider::GetCryptoObjectData(ResourceId resourceId) const
{
	return m_ramKeyContainer->GetData(resourceId);
}

ara::core::Result<void> KeyStorageProvider::IncrementRefCountCryptoObject(ResourceId resourceId)
{
	return m_ramKeyContainer->IncrementRefCount(resourceId);
}

ara::core::Result<void> KeyStorageProvider::DecrementRefCountCryptoObject(ResourceId resourceId)
{
	return m_ramKeyContainer->DecrementRefCount(resourceId);
}

ara::core::Result<ResourceId> KeyStorageProvider::FindPublicKey(ResourceId privKeyResourceId) const
{
	return m_ramKeyContainer->FindPublicKey(privKeyResourceId);
}

} // namespace keystore
} // namespace crypto
} // namespace svc
