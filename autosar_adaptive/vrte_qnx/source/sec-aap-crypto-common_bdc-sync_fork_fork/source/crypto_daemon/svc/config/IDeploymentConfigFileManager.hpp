//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef SOURCE_CRYPTO_DAEMON_SVC_CONFIG_IDEPLOYMENTCONFIGFILEMANAGER
#define SOURCE_CRYPTO_DAEMON_SVC_CONFIG_IDEPLOYMENTCONFIGFILEMANAGER

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"

#include "ara/crypto/keys/key_slot_content_props.h"
#include "ara/crypto/keys/key_slot_prototype_props.h"

#include "IKeyManagerConfig.hpp"
#include "IpcCommonTypes.hpp"
#include "ksp/IKeyStorageProvider.hpp"
#include "ksp/KeyStorageProviderHandles.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

///	@brief Interface class for the DeploymentConfigFileManager
class IDeploymentConfigFileManager
{
public:
    using Uptr = std::unique_ptr<IDeploymentConfigFileManager>;

    virtual ~IDeploymentConfigFileManager() = default;

    /**
     * @brief This is the helper function which helps in updating
     * the bin file in the RB consept of key storage. The call will
     * check for the contetn properties which is written to the
     * keyslot file for the target provider and deployment
     *
     * @param keyslotId
     * @param contentProps
     * @param payloadData
     * @param payloadDataSize
     * @param updateCounter
     * @return ara::core::Result<void>
     */
    virtual ara::core::Result<void> UpdateDeploymentFileConfig(
        ksp::KeySlotId keyslotId,
        const ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps,
        const std::uint8_t* payloadData,
        std::size_t payloadDataSize,
        std::uint32_t updateCounter = 0) = 0;

    virtual ara::core::Result<bool> IsPayloadEmpty(ksp::KeySlotId keyslotId) const = 0;

    virtual ara::core::Result<void> Clear(ksp::KeySlotId keySlotId) = 0;

    virtual ara::core::Result<ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType>
    GetContentProps(ksp::KeySlotId keyslotId) const = 0;

    virtual ara::core::Result<void> GetPayloadData(ksp::KeySlotId keyslotId,
                                                   std::uint8_t* keyBuffer,
                                                   std::size_t keyBufferSize) const = 0;

    virtual ara::core::Result<const std::uint32_t>
    GetUpdateCounter(const ksp::KeySlotId keyslotId) const = 0;
};

} // namespace config
} // namespace crypto
} // namespace svc

#endif
