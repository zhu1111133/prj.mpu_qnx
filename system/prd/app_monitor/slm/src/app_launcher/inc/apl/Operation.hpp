#ifndef OPERATION_HPP_INCLUDED
#define OPERATION_HPP_INCLUDED
#include "utils/AppInstId.hpp"

#include "apl/IOperation.hpp"
#include "apl/Timeout.hpp"

namespace prd
{
class IAppInstanceLauncherNotificator;

namespace utils
{
class ITimeout;
}

namespace apl
{

class Operation : public IOperation
{
public:
    explicit Operation(IAppInstanceLauncherNotificator &notificator);
    ~Operation() noexcept override = default;

    Operation(const Operation& other) = delete;
    Operation& operator=(const Operation& other) = delete;

    IOperation::Type get() const override;

    bool initialize(utils::ITimeoutServer& timeout_server) override;
    void initiate(const IOperation::Type operation_type) override;

    bool start_timeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, ApplicationInstance* app_inst) override;

    void complete(AppInstId app_id, AppInstStatus status) override;
    bool cancel_timeout_if_needed() override;

    void timeout_expired() override;

    void set_report_flag(const bool is_report) override
    {
        timeout.set_report_flag(is_report);
    }

private:
    IAppInstanceLauncherNotificator &notificator_;
    bool is_ready_to_notify_{false};
    Timeout timeout;
    IOperation::Type current_op_type_;
};

} /* namespace apl */
} /* namespace prd */

#endif
