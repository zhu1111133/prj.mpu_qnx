/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "utils/persistency_helper.h"

#include "persistency/persistency.h"

#include "ara/core/abort.h"

namespace utils
{

void
AbortIfPersistencyNotInitialized()
{
    if (!persistency::Persistency::isInitialized())
    {
        ara::core::Abort("Persistency not initialized");
    }
}
}  // namespace utils
