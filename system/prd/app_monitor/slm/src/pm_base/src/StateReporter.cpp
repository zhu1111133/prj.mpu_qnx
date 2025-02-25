#include <climits>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>

#include <memory>

#include "prd_env_vars.hpp"
#include "pm_base/StateReporter.hpp"
#include "utils/Try.hpp"

namespace prd
{
namespace pm
{

void StateReporter::start(apl::IProcess &iproc)
{
    PRD_Log(Severity::INFO, "StateReporter::start");
    iprocess_ = &iproc; /*PRQA S 2516 ++ #RB_DEVIATION_PJ-W3_qacpp_2516*/
}

void StateReporter::join() /*PRQA S 4212 ++ #RB_DEVIATION_PJ-W3_qacpp_4212*/
{
}

void StateReporter::cancel() /*PRQA S 4212 ++ #RB_DEVIATION_PJ-W3_qacpp_4212*/
{
}

void StateReporter::report_state_running(AppInstId app_id)
{
    if (iprocess_ != nullptr) {
        iprocess_->running(app_id);
    }
}

void StateReporter::report_state_terminating(AppInstId app_id)
{
    if (iprocess_ != nullptr) {
        iprocess_->terminating(app_id);
    }
}

void StateReporter::report_state_terminated(AppInstId app_id, apl::IProcess::AppTermState term_state)
{
    if (iprocess_ != nullptr) {
        iprocess_->terminated(app_id, term_state);
    }
}

}
}
