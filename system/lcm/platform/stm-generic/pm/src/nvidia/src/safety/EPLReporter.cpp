
#include <unistd.h>
#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "epl/EPLReporter.hpp"

#include "NvEpl.h"
#include <sys/neutrino.h>
namespace stm
{
namespace pm
{

enum class ReportCode : uint32_t
{
    CODE_ERROR = 0,
    PHM_ALIVE = 1,
    PHM_DEADLINE = 2,
    PHM_LOGICAL = 3,
    VM_GET_INITDONE = 4,
    VM_SET_OPERATIONAL = 5,
    VM_SET_DEINIT = 6
};

EPLReporter::EPLReporter()  /*PRQA S 4054*/
{
    auto r = NvEplInit();
    static_cast<void>(r);
}

void EPLReporter::Report(ReportId report_id, evt::SupervisionType type)
{
    LOG_DEBUG;
    std::string epl_test{"/persist/LCM_Test/epl_test.txt"};
    if (access(epl_test.c_str(), F_OK) == 0) {
        LOG_INFO << "/persist/LCM_Test/epl_test.txt exist, disable epl function";
        return;
    } else {
        LOG_INFO << "epl function is open";
    }
    
    ReportCode report_code = ReportCode::CODE_ERROR;
    if (type == evt::SupervisionType::ALIVE) {
        report_code = ReportCode::PHM_ALIVE;
    } else if (type == evt::SupervisionType::DEADLINE) {
        report_code = ReportCode::PHM_DEADLINE;
    } else if (type == evt::SupervisionType::LOGICAL) {
        report_code = ReportCode::PHM_LOGICAL;
    } else {
        LOG_ERROR << "report_code error, actual value: " << static_cast<int32_t>(type);
    }

    SS_ErrorReportFrame_t frame;

    frame.ReporterId = static_cast<uint16_t>(report_id);
    frame.ErrorCode = static_cast<uint32_t>(report_code);
    frame.Error_Attribute = 0;
    frame.timestamp = static_cast<uint32_t>(ClockCycles());

    LOG_INFO << "report id: " << std::hex << static_cast<uint16_t>(report_id)
        << ", report_code: " << std::hex << static_cast<uint16_t>(report_code) << ", call NvEpl_ReportError()";

    SS_ReturnType_t lRet = NvEpl_ReportError(frame);

    LOG_INFO << "NvEpl_ReportError result: " << lRet;
}

// static
IErrorReporter* ErrorReporterFactory::Create()
{
    return new EPLReporter();
}

}  // namespace pm
}  // namespace stm
