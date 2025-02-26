/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_UPDATE_STRATEGY_INTERFACE_H
#define MOCK_UPDATE_STRATEGY_INTERFACE_H

#include "update_and_install/updatestrategy_filestorage.h"
#include "update_and_install/updatestrategy_interface.h"
#include "update_and_install/updatestrategy_kvs.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;

using InitValueViewT = config::DataElement::InitValueViewT;

using update_and_install::UpdateStrategyInterface;

class MockUpdateStrategy : public update_and_install::UpdateStrategyStorage
{
public:
    MOCK_METHOD(Result<void>, updatePersistentData, (), (override));
    MOCK_METHOD(bool, makeUpdateStrategy_FS, ());
    MOCK_METHOD(bool, makeUpdateStrategy_KVS, ());
};

MockUpdateStrategy* mockUpdateKvsPtr = nullptr;
MockUpdateStrategy* mockUpdateFsPtr = nullptr;

namespace update_and_install
{

UpdateStrategyKvs::UpdateStrategyKvs(const config::KeyValueStorage& kvsConfig,
                                     std::shared_ptr<key_value_storage::KvsImpl>)
    : m_kvsConfig(kvsConfig)
{ }

// KVS

Result<void>
UpdateStrategyKvs::updatePersistentData()
{
    return mockUpdateKvsPtr->updatePersistentData();
}

Result<void>
UpdateStrategyKvs::keepExistingKvsPair(StringView, const Optional<InitValueViewT>&, StringView) const
{
    return Result<void>::FromValue();
}

Result<void>
UpdateStrategyKvs::overWriteKvsPair(StringView, const InitValueViewT&, StringView) const
{
    return Result<void>::FromValue();
}

// FS
UpdateStrategyFileStorage::UpdateStrategyFileStorage(const config::FileStorage& fsConfig,
                                                     std::shared_ptr<file_storage::FileStorageImpl>)
    : m_fsConfig(fsConfig)
{ }

Result<void>
UpdateStrategyFileStorage::updatePersistentData()
{
    return mockUpdateFsPtr->updatePersistentData();
}

Result<void>
UpdateStrategyFileStorage::keepExistingFile(ara::core::StringView) const
{
    return Result<void>::FromValue();
}

Result<void>
UpdateStrategyFileStorage::deleteExistingFile(ara::core::StringView) const
{
    return Result<void>::FromValue();
}

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::KeyValueStorage& kvsConfig, std::shared_ptr<key_value_storage::KvsImpl> kvs)
{
    if (mockUpdateKvsPtr->makeUpdateStrategy_KVS())
    {
        return std::make_shared<UpdateStrategyKvs>(kvsConfig, kvs);
    }
    else
    {
        return nullptr;
    }
}

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::FileStorage& fsConfig, std::shared_ptr<file_storage::FileStorageImpl> fs)
{
    if (mockUpdateFsPtr->makeUpdateStrategy_FS())
    {
        return std::make_shared<UpdateStrategyFileStorage>(fsConfig, fs);
    }
    else
    {
        return nullptr;
    }
}

}  // namespace update_and_install

#endif  // MOCK_UPDATE_STRATEGY_INTERFACE_H
