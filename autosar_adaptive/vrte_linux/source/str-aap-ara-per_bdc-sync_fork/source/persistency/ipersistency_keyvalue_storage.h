/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IPERSISTENCY_KEYVALUE_STORAGE_H
#define PERSISTENCY_IPERSISTENCY_KEYVALUE_STORAGE_H

#include "ipersistency_storage.h"

#include "config/key_value_storage.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

namespace persistency
{

class IPersistencyKvsStorage : public IPersistencyStorage
{
public:
    IPersistencyKvsStorage() = default;

    // rule of five
    // no copy, no move to prevent slicing
    ~IPersistencyKvsStorage() override = default;
    IPersistencyKvsStorage(const IPersistencyKvsStorage&) = delete;
    IPersistencyKvsStorage&
    operator=(const IPersistencyKvsStorage&) = delete;
    IPersistencyKvsStorage(IPersistencyKvsStorage&&) = delete;
    IPersistencyKvsStorage&
    operator=(IPersistencyKvsStorage&&) = delete;

    virtual ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>
    Open() = 0;
};

// factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyKvsStorage>
make_KvsStorage(const config::KeyValueStorage& kvsConfig);

}  // namespace persistency

#endif  // PERSISTENCY_IPERSISTENCY_KEYVALUE_STORAGE_H
