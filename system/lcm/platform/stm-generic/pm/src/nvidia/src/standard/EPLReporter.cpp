
#include <unistd.h>
#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "epl/EPLReporter.hpp"
namespace stm
{
namespace pm
{

void EPLReporter::Report(ReportId id, evt::SupervisionType type)
{
    LOG_DEBUG;
    static_cast<void>(id);
    static_cast<void>(type);
}

static IErrorReporter* ErrorReporterFactory::Create()
{
    return new EPLReporter();
}

}  // namespace pm
}  // namespace stm
