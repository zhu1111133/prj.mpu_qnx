/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IPERSISTENCY_KEYVALUE_STORAGE_H
#define PERSISTENCY_IPERSISTENCY_KEYVALUE_STORAGE_H

#include "ipersistency_storage.h"

#include "config/key_value_storage.h"
#include "key_value_storage/kvs_impl.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

namespace persistency
{

class IPersistencyKvsStorage : public IPersistencyStorage
{
public:
    /// @brief Default constructor
    IPersistencyKvsStorage() = default;

    /// @brief Default destructor
    ~IPersistencyKvsStorage() override = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    IPersistencyKvsStorage(const IPersistencyKvsStorage&) = delete;
    IPersistencyKvsStorage&
    operator=(const IPersistencyKvsStorage&) = delete;
    IPersistencyKvsStorage(IPersistencyKvsStorage&&) = delete;
    IPersistencyKvsStorage&
    operator=(IPersistencyKvsStorage&&) = delete;

    /// @brief  Open the key value storage
    /// @return A Result, containing the shared handle to the key/value storage, or one of the errors defined for
    ///         Persistency in PerErrc in case of error
    virtual ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>
    Open() = 0;

    /// @brief  Returns a shared pointer to the KvsImpl member of a KVS
    /// @return Shared pointer to the KvsImpl member of a KVS
    virtual std::shared_ptr<key_value_storage::KvsImpl>
    getKvsImpl() const noexcept = 0;
};

/// @note Factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyKvsStorage>
make_KvsStorage(const config::KeyValueStorage& kvsConfig);

}  // namespace persistency

#endif  // PERSISTENCY_IPERSISTENCY_KEYVALUE_STORAGE_H
