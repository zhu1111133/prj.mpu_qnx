#ifndef APL_IOPERATION_HPP_INCLUDED
#define APL_IOPERATION_HPP_INCLUDED

#include "utils/AppInstStatus.hpp"

namespace prd
{

// Forward declarations
namespace utils
{
class ITimeoutNotificator;
class ITimeoutServer;
}

namespace apl
{
class ApplicationInstance;

class IOperation
{
public:
    enum class Type : int8_t
    {
        NO_OPERATION = -1,
        STARTING = 1,
        STOPPING = 2
    };

    virtual ~IOperation() noexcept = default;

    virtual IOperation::Type get() const = 0;
    virtual bool initialize(utils::ITimeoutServer& timeout_server) = 0;

    virtual void initiate(const IOperation::Type operation_type) = 0;

    virtual bool start_timeout(
        uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, ApplicationInstance* app_inst) = 0;

    virtual void complete(AppInstId app_id, AppInstStatus status) = 0;
    virtual bool cancel_timeout_if_needed() = 0;

    virtual void timeout_expired() = 0;

    virtual void set_report_flag(const bool is_report) = 0;
};

} /* namespace apl */
} /* namespace prd */

#endif
