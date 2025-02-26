/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "execution_client.h"

#include "utils/chrono_measurement.h"

namespace utils
{

std::shared_ptr<ara::exec::IExecutionClient>
make_ExecutionClient()
{
    CHRONO_MEASUREMENT;
    return std::make_shared<ara::exec::ExecutionClient>();
}

std::shared_ptr<bosch::vrte::exm::IExecutionClientExt>
make_ExecutionClientExt()
{
    CHRONO_MEASUREMENT;
    return std::make_shared<bosch::vrte::exm::ExecutionClientExt>();
}

}  // namespace utils
