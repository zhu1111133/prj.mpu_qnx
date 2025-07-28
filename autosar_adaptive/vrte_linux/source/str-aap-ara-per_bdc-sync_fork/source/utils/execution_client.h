/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_EXECUTION_CLIENT_H
#define UTILS_EXECUTION_CLIENT_H

#include "bosch/vrte/exm/ExecutionClientExt.hpp"

#include "ara/exec/execution_client.h"

#include <memory>

namespace utils
{

std::shared_ptr<ara::exec::IExecutionClient>
make_ExecutionClient();

std::shared_ptr<bosch::vrte::exm::IExecutionClientExt>
make_ExecutionClientExt();

}  // namespace utils

#endif  // UTILS_EXECUTION_CLIENT_H
