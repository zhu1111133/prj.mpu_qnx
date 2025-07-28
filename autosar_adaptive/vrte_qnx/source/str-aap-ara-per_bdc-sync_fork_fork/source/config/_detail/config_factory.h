/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_CONFIG_FACTORY_H
#define CONFIG_DETAIL_CONFIG_FACTORY_H

#include "config_factory_fwd.h"

#include "config/data_element.h"
#include "config/file_element.h"
#include "config/file_storage.h"
#include "config/key_value_storage.h"
#include "config/redundancy.h"

namespace config
{
namespace _detail
{
/// @brief Helper class which can construct all config:: types with private constructors.
/// @details This exists because we need to be able to construct these types in tests, but don't want users
///          to be able to construct these types. Putting the "constructor" in a private folder is the middle ground.
class ConfigFactory
{
public:
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<DataElement>
    CreateDataElement(const DataElement::DataRequiredComSpecT* rcsDataNullable,
                      const DataElement::DataInterfaceT* iDataNullable,
                      const DataElement::DataDeploymentT* dDataNullable,
                      ara::core::StringView kvsName) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<FileElement>
    CreateFileElement(const FileElement::FileInterfaceT* iFileNullable,
                      const FileElement::FileDeploymentT* dFileNullable,
                      ara::core::StringView fsName) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<RedundancyHandling>
    CreateRedundancyHandling(const RedundancyHandling::RhT& rh, ara::core::StringView storageName) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<FileStorage>
    CreateFileStorage(const FileStorage::FsMappingT& mFs) noexcept;

    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    [[nodiscard]] static ara::core::Result<KeyValueStorage>
    CreateKeyValueStorage(const KeyValueStorage::KvsMappingT& mKvs) noexcept;
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_CONFIG_FACTORY_H
