/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_KVS_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_KVS_H

#include "updatestrategy_storage.h"

#include "config/key_value_storage.h"
#include "key_value_storage/kvs_impl.h"
#include "utils/file_system_helper.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/work_transaction.h"

#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/optional.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

namespace update_and_install
{

// class UpdateStrategyKvs
class UpdateStrategyKvs : public UpdateStrategyStorage
{

public:
    /// @note No default constructor
    UpdateStrategyKvs() = delete;

    /// @brief     Constructor for UpdateStrategyKvs
    /// @note      This function is called in make_update.h
    /// @param[in] kvsConfig Config for the key/value storage to be created
    /// @param[in] kvs Pointer to the key/value storage database
    UpdateStrategyKvs(const config::KeyValueStorage& kvsConfig, std::shared_ptr<key_value_storage::KvsImpl> kvs);

    /// @brief Default destructor
    ~UpdateStrategyKvs() override = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    UpdateStrategyKvs(const UpdateStrategyKvs&) = delete;
    UpdateStrategyKvs&
    operator=(const UpdateStrategyKvs&) = delete;
    UpdateStrategyKvs(UpdateStrategyKvs&&) = delete;
    UpdateStrategyKvs&
    operator=(UpdateStrategyKvs&&) = delete;

    /// @brief  Update the manifest data for the key/value storage
    /// @note   Called in UpdatePersistency()
    /// @return A Result of type void containing the update status, or one of the errors defined for Persistency in
    ///         PerErrc in case of error
    ara::core::Result<void>
    updatePersistentData() override;

private:
    /// @brief     Deploy the key and value in the key value database if the kvs pair is not existing
    /// @note      Called in updatePersistentData() when the update strategy is finalised to be keepexisting
    /// @param[in] Key which has to be updated
    /// @param[in] Value which has to be updated
    /// @param[in] Datatype of the value which has to be updated
    /// @return    A Result of type void containing the update status, or one of the errors defined for Persistency in
    ///            PerErrc in case of error
    ara::core::Result<void>
    keepExistingKvsPair(ara::core::StringView key,
                        const ara::core::Optional<config::DataElement::InitValueViewT>& valueOpt,
                        ara::core::StringView type) const;  // deploy the kvs pair if not exist

    /// @brief     Overwrite the value corresponding to the key in the key value database
    /// @note      Called in updatePersistentData() when the update strategy is finalised to be overwrite
    /// @param[in] Key which has to be updated
    /// @param[in] Value which has to be updated
    /// @param[in] Datatype of the value which has to be updated
    /// @return    A Result of type void containing the update status, or one of the errors defined for Persistency in
    ///            PerErrc in case of error
    ara::core::Result<void>
    overWriteKvsPair(ara::core::StringView key,
                     const config::DataElement::InitValueViewT& value,
                     ara::core::StringView type) const;  // overwrite the kvs pair from manifest content

    std::shared_ptr<key_value_storage::KvsImpl> m_kvs;
    config::KeyValueStorage m_kvsConfig;
};

/// @brief     Factory method for creating an instance of UpdateStrategyKvs
/// @details   Invokes the constructor and returns a pointer to the created UpdateStrategyKvs object
/// @param[in] kvsConfig Config for the key/value storage to be created
/// @param[in] data Pointer to the key/value storage database
/// @return    Shared pointer to the created UpdateStrategyKvs object
std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::KeyValueStorage& kvsConfig, std::shared_ptr<key_value_storage::KvsImpl> data);

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_KVS_H
