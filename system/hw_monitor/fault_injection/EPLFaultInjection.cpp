#include "EPLFaultInjection.h"
#include "EplReporter.h"

using namespace ara::log; /*PRQA S 2519, 4117 EOF*/

namespace bosch {
namespace hwmonitor {
namespace injection {

EplFaultInjection::EplFaultInjection(uint32_t moduleId, uint32_t submoduleId, uint16_t reportId, const Errors &errors)
: FaultInjection{moduleId, submoduleId, "EplFaultInjection"}
, _reportId{reportId}, _errors{errors}
{}

bool EplFaultInjection::initialize()
{
    return true;
}

void EplFaultInjection::release()
{

}


ReturnVal EplFaultInjection::handle(uint32_t idx)
{
    auto errorLevel = getErrorLevel(idx);
    auto index = getTestcaseIndex(idx);

    auto ret = ReturnVal::Unsupported;

    do
    {
        if (ret == checkModuleId(idx)) {
            //
            break;
        }

        LogW() << "EPL Injection reportId: " << HexFormat(_reportId)
            << " module " << HexFormat(_moduleId)
            << " subModule " << HexFormat(_submoduleId)
            << " index " << HexFormat(index) << "->" << index
            << " level: " << errorLevel
            << " idx: " << HexFormat(idx);

        ret = ReturnVal::OutOfRange;
        if (index >= _errors.size()) {
            LogW() << "Failed to find error code reportId: " << HexFormat(_reportId)
                << " module " << HexFormat(_moduleId)
                << " subModule " << HexFormat(_submoduleId)
                << " index " << HexFormat(index) << "->" << index
                << " level: " << errorLevel
                << " idx: " << HexFormat(idx);
            break;
        }

        ret = ReturnVal::Failed;
        auto &item = _errors[index];

        common::EPLReporter reporter(_reportId);

        auto r = reporter.report(item.errorCode, item.attribute);
        if (r != 0) {
            LogW() << "Failed to report EPL error[id: " << HexFormat(_reportId)
                << " code: " << HexFormat(item.errorCode)
                << " attr: " << HexFormat(item.attribute)
                << " level: " << errorLevel
                << " desc: " << item.desc << " ] ret: " << r;
            break;
        }

        LogW() << "Report EPL error successfully [id: " << HexFormat(_reportId)
            << " code: " << HexFormat(item.errorCode)
            << " attr: " << HexFormat(item.attribute)
            << " level: " << errorLevel
            << " desc: " << item.desc << " ]";
        ret = ReturnVal::OK;
    } while (false);

    return ret;
}

} // namespace injection
} // namespace hwmonitor
} // namespace bosch
