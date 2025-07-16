/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IPERSISTENCY_FILE_STORAGE_H
#define PERSISTENCY_IPERSISTENCY_FILE_STORAGE_H

#include "ipersistency_storage.h"

#include "config/file_storage.h"

#include <ara/per/file_storage.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

namespace persistency
{

class IPersistencyFileStorage : public IPersistencyStorage
{
public:
    IPersistencyFileStorage() = default;

    // rule of five
    // no copy, no move to prevent slicing
    ~IPersistencyFileStorage() override = default;
    IPersistencyFileStorage(const IPersistencyFileStorage&) = delete;
    IPersistencyFileStorage&
    operator=(const IPersistencyFileStorage&) = delete;
    IPersistencyFileStorage(IPersistencyFileStorage&&) = delete;
    IPersistencyFileStorage&
    operator=(IPersistencyFileStorage&&) = delete;

    virtual ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
    Open() = 0;
};

// factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyFileStorage>
make_FileStorage(const config::FileStorage& fsConfig);

}  // namespace persistency

#endif  // PERSISTENCY_IPERSISTENCY_FILE_STORAGE_H
