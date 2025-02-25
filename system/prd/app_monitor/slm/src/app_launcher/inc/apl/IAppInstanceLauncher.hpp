#ifndef IAPPINSTLAUNCHER_HPP_INCLUDED
#define IAPPINSTLAUNCHER_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include <stdint.h>

namespace prd
{

namespace utils
{
class ITimeoutServer;
}

namespace apl
{
class ApplicationInstance;
class Operation;
class IExecutor;
}

class IAppInstanceLauncher
{
public:
    virtual ~IAppInstanceLauncher() noexcept = default;
    IAppInstanceLauncher() = default;

    /// @brief when app instance finally terminated
    /// @param app_id 
    virtual void truly_terminate_with_error(AppInstId app_id) = 0;

    virtual apl::Operation* get_operation(AppInstId app_id) = 0;
    virtual apl::ApplicationInstance* get_instance(AppInstId app_id) = 0;

    virtual utils::ITimeoutServer& get_tm_server() const = 0;

    virtual apl::IExecutor& get_executor() const = 0;

    virtual void start_app(AppInstId app_id) = 0;
    virtual void stop_app(AppInstId app_id) = 0;
};
}

#endif
