/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "config/flatcfg/FlatCfgParser.hpp"

namespace svc
{
namespace crypto
{
namespace config
{

ara::core::Result<void> FlatCfgParser::Parse(
    std::string path,
    ara::core::Map<keystore::KeySlotIdType, KeySlotConfigurationType>& keySlotConfiguration)
{
    return {};
}

} // namespace config
} // namespace crypto
} // namespace svc
