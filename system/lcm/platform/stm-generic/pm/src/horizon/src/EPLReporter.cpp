#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "epl/EPLReporter.hpp"
namespace stm
{
namespace pm
{

EPLReporter::EPLReporter()
{
    LOG_DEBUG;
}

void EPLReporter::Report(ReportId report_id, evt::SupervisionType type)
{
    LOG_DEBUG;
    std::ignore = report_id;
    std::ignore = type;
}

}  // namespace pm
}  // namespace stm
