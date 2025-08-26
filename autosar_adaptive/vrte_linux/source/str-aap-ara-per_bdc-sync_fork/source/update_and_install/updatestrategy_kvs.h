/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_KVS_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_KVS_H

#include "updatestrategy_storage.h"

#include "config/key_value_storage.h"
#include "utils/file_system_helper.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/work_transaction.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/optional.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

namespace update_and_install
{

//## class UpdateStrategyKvs
class UpdateStrategyKvs : public UpdateStrategyStorage
{

public:
    UpdateStrategyKvs() = delete;

    /**
     **************************************************************************************************
     * \brief Constructor for UpdateStrategyKvs
     * \param[in]  kvsConfig Contains the configuration of the storage
     * \param[in]  kvs Contains the Key value storage database
     * \return     None
     **
     * This function is called in make_update.h
     **************************************************************************************************/
    UpdateStrategyKvs(const config::KeyValueStorage& kvsConfig, std::shared_ptr<ara::per::KeyValueStorage> kvs);

    // rule of five
    // no copy, no move to prevent slicing
    ~UpdateStrategyKvs() override = default;
    UpdateStrategyKvs(const UpdateStrategyKvs&) = delete;
    UpdateStrategyKvs&
    operator=(const UpdateStrategyKvs&) = delete;
    UpdateStrategyKvs(UpdateStrategyKvs&&) = delete;
    UpdateStrategyKvs&
    operator=(UpdateStrategyKvs&&) = delete;

    /**
     **************************************************************************************************
     * \brief Used to update the manifest data of kvs
     * \param[in]  None
     * \return     Result having error or update status
     **
     * Called in UpdatePersistency()
     **************************************************************************************************/
    ara::core::Result<void>
    updatePersistentData() override;  // this method is used to update the manifest data

private:
    /**
     **************************************************************************************************
     * \brief Used to deploy the Key and value in the key value database if the kvs pair is not existing
     * \param[in]  Key which has to be updated
     * \param[in]  Value which has to be updated
     * \param[in]  Datatype of the value which has to be updated
     * \return     Result having error or update status
     **
     * Called in updatePersistentData() when the update strategy is finalised to be keepexisting
     **************************************************************************************************/
    ara::core::Result<void>
    keepExistingKvsPair(ara::core::StringView key,
                        const ara::core::Optional<config::DataElement::InitValueViewT>& valueOpt,
                        ara::core::StringView type) const;  // deploy the kvs pair if not exist

    /**
     **************************************************************************************************
     * \brief Used to overwrite the value corresponding to the key in the key value database
     * \param[in]  Key which has to be updated
     * \param[in]  Value which has to be updated
     * \param[in]  Datatype of the value which has to be updated
     * \return     Result having error or update status
     **
     * Called in updatePersistentData() when the update strategy is finalised to be overwrite
     **************************************************************************************************/
    ara::core::Result<void>
    overWriteKvsPair(ara::core::StringView key,
                     const config::DataElement::InitValueViewT& value,
                     ara::core::StringView type) const;  // overwrite the kvs pair from manifest content

    std::shared_ptr<ara::per::KeyValueStorage> m_kvs;
    config::KeyValueStorage m_kvsConfig;
};

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::KeyValueStorage& kvsConfig, std::shared_ptr<ara::per::KeyValueStorage> data);

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_KVS_H
