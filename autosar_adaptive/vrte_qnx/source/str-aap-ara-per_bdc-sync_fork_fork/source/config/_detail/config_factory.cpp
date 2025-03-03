/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config_factory.h"

using ara::core::Result;
using ara::core::StringView;

namespace config
{
namespace _detail
{
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<DataElement>
ConfigFactory::CreateDataElement(const DataElement::DataRequiredComSpecT* rcsDataNullable,
                                 const DataElement::DataInterfaceT* iDataNullable,
                                 const DataElement::DataDeploymentT* dDataNullable,
                                 StringView kvsName) noexcept
{
    Result<void> res {};
    DataElement de { rcsDataNullable, iDataNullable, dDataNullable, kvsName, res };
    if (res.HasValue())
    {
        return de;
    }
    else
    {
        return Result<DataElement>::FromError(res.Error());
    }
}

Result<FileElement>
ConfigFactory::CreateFileElement(const FileElement::FileInterfaceT* iFileNullable,
                                 const FileElement::FileDeploymentT* dFileNullable,
                                 StringView fsName) noexcept
{
    Result<void> res {};
    FileElement fe { iFileNullable, dFileNullable, fsName, res };
    if (res.HasValue())
    {
        return fe;
    }
    else
    {
        return Result<FileElement>::FromError(res.Error());
    }
}

Result<RedundancyHandling>
ConfigFactory::CreateRedundancyHandling(const RedundancyHandling::RhT& phr, StringView storageName) noexcept
{
    Result<void> res {};
    RedundancyHandling rh {phr, storageName, res };
    if (res.HasValue())
    {
        return rh;
    }
    else
    {
        return Result<RedundancyHandling>::FromError(res.Error());
    }
}

Result<FileStorage>
ConfigFactory::CreateFileStorage(const FileStorage::FsMappingT& mFs) noexcept
{
    Result<void> res {};
    FileStorage fs { mFs, res };
    if (res.HasValue())
    {
        return fs;
    }
    else
    {
        return Result<FileStorage>::FromError(res.Error());
    }
}

Result<KeyValueStorage>
ConfigFactory::CreateKeyValueStorage(const KeyValueStorage::KvsMappingT& mKvs) noexcept
{
    Result<void> res {};
    KeyValueStorage kvs { mKvs, res };
    if (res.HasValue())
    {
        return kvs;
    }
    else
    {
        return Result<KeyValueStorage>::FromError(res.Error());
    }
}

}  // namespace _detail
}  // namespace config
