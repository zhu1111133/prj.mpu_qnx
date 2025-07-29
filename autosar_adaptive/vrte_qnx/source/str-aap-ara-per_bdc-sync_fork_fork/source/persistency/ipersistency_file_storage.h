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
    /// @brief Default constructor
    IPersistencyFileStorage() = default;

    /// @brief Default destructor
    ~IPersistencyFileStorage() override = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    IPersistencyFileStorage(const IPersistencyFileStorage&) = delete;
    IPersistencyFileStorage&
    operator=(const IPersistencyFileStorage&) = delete;
    IPersistencyFileStorage(IPersistencyFileStorage&&) = delete;
    IPersistencyFileStorage&
    operator=(IPersistencyFileStorage&&) = delete;

    /// @brief  Open the file storage
    /// @return A Result, containing the shared handle to the file storage, or one of the errors defined for Persistency
    ///         in PerErrc in case of error
    virtual ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
    Open() = 0;
};

/// @note Factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyFileStorage>
make_FileStorage(const config::FileStorage& fsConfig);

}  // namespace persistency

#endif  // PERSISTENCY_IPERSISTENCY_FILE_STORAGE_H
