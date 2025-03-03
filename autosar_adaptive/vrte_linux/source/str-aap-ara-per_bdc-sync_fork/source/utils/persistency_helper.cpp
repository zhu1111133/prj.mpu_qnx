/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "utils/persistency_helper.h"

#include "persistency/persistency.h"

#include "ara/core/abort.h"

namespace utils
{

void
AbortIfPersistencyNotInitialized()
{
    // Currently the coverage report shows that persistency not initialized case is not covered
    // Actually it is covered by the unit test, but the CTC is not able to capture the coverage
    // As soon as the Problem 31198 is resolved, CTC would be able to capture complete coverage
    if (!persistency::Persistency::isInitialized())
    {
        ara::core::Abort("Persistency not initialized");
    }
}
}  // namespace utils
