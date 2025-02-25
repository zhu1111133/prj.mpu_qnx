#ifndef INCLUDE_PRD_ENV_VARS_HPP_
#define INCLUDE_PRD_ENV_VARS_HPP_

#include <stdint.h>

namespace prd
{

enum class ExecutionState : int8_t
{
    kRunning = 0
};

static constexpr const char* ENV_VAR_PRD_CLIENT = "PRD_CLIENT";
static constexpr const char* ENV_VAR_PRD_CLIENT_R  = "PRD_CLIENT_R";

} // namespace prd
#endif /* _INCLUDE_PRD_ENV_VARS_HPP_ */
