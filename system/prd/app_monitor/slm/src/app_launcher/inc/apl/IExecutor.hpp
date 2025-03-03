#ifndef IEXECUTOR_HPP_INCLUDED
#define IEXECUTOR_HPP_INCLUDED

#include<sys/types.h>

#include "utils/AppInstId.hpp"

namespace prd
{
namespace apl
{

class IExecutor
{
public:
    virtual ~IExecutor() noexcept = default;

    virtual bool spawn(AppInstId app_id, bool is_report) = 0;

    virtual bool terminate(AppInstId app_id) = 0;
    virtual bool terminate_forced(AppInstId app_id) = 0;

    virtual bool register_pid_for_self_app(AppInstId app_id, pid_t pid) = 0;
};

} /* namespace apl */
} /* namespace prd */

#endif
