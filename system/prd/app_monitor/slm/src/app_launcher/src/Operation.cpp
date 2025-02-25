#include "apl/Operation.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"

#include "utils/ITimeout.hpp"
#include "utils/ITimeoutServer.hpp"
#include "utils/Try.hpp"

namespace prd
{
namespace apl
{

Operation::Operation(IAppInstanceLauncherNotificator &notificator)
    : IOperation()
    , notificator_{notificator}
    , timeout()
    , current_op_type_(Type::NO_OPERATION)
{
}

IOperation::Type Operation::get() const
{ 
    return current_op_type_;
}

void Operation::timeout_expired()
{ 
    timeout.timeout_expired();
}

bool Operation::initialize(utils::ITimeoutServer& timeout_server)
{
    return timeout.initialize(timeout_server);
}

void Operation::initiate(const IOperation::Type operation_type)
{
    current_op_type_ = operation_type;
    is_ready_to_notify_ = true;
}

bool Operation::start_timeout(
    uint32_t time_ms,
    utils::ITimeoutNotificator& timeout_notificator,
    ApplicationInstance* app_inst)
{
    bool retVal = true;

    switch (current_op_type_)
    {
        case Type::STARTING:
        {
            TRY_MSG(
                timeout.start_starting_app_timeout(time_ms, timeout_notificator, app_inst),
                "Operation::start_timeout() - timeout start failed");
            break;
        }

        case Type::STOPPING:
        {
            TRY_MSG(
                timeout.start_stopping_app_timeout(time_ms, timeout_notificator, app_inst),
                "Operation::start_timeout() - timeout start failed");
            break;
        }

        case Type::NO_OPERATION:
        default:
        {
            retVal = false;
            break;
        }
    }

    return retVal;
}

void Operation::complete(AppInstId app_id, AppInstStatus status)
{
    if (Type::NO_OPERATION != current_op_type_) {
        const auto ignored = timeout.cancel();
        static_cast<void>(ignored);
    }

    if (is_ready_to_notify_) {
        notificator_.app_status_changed(app_id, status);
    }

    current_op_type_ = Type::NO_OPERATION;
    is_ready_to_notify_ = false;
}

bool Operation::cancel_timeout_if_needed()
{
    if (Type::NO_OPERATION != current_op_type_) {
        TRY_MSG(timeout.cancel(), "Operation::complete() - timeout cancellation failed");
    }

    return true;
}

} /* namespace apl */
} /* namespace prd */
