#include "MemFaultInjection.h"

using namespace ara::log; /*PRQA S 2519, 3840, 4117 EOF*/

namespace bosch {
namespace hwmonitor {
namespace injection {

MemFaultInjection::MemFaultInjection(uint64_t block, uint32_t count)
: FaultInjection{8, 0, "MemFaultInjection"}, _block{block}, _count{count}
{

}

/* MemFaultInjection::~MemFaultInjection()
{} */

ReturnVal MemFaultInjection::handle(uint32_t idx)
{
    auto errorLevel = getErrorLevel(idx);
    auto index = getTestcaseIndex(idx);

    auto ret = ReturnVal::Unsupported;

    char ** buffers = nullptr;

    do
    {
        if (ret == checkModuleId(idx)) {
            //
            break;
        }

        LogW() << "Mem Injection "
            << " module " << HexFormat(_moduleId)
            << " subModule " << HexFormat(_submoduleId)
            << " index " << HexFormat(index) << "->" << index
            << " level: " << errorLevel
            << " idx: " << HexFormat(idx);

        ret = ReturnVal::Failed;

        if (_block == 0) {
            LogW() << "<block-size> is invalid\n";
            break;
        }

        if (_count == 0) {
            LogW() << "<count> is invalid\n";
            break;
        }

        uint64_t b = _block;
        int32_t n = 0;
        while (b / 1024 > 0) {
            b = b / 1024;
            n++;
        }

        static char units[6][3] = { " B", "KB", "MB", "GB", "TB", "PB" };

        LogW() << "Block-szie: " << _block << " -> " << b << units[n] << " count: " << _count; 

        buffers = new char*[_count];

        std::ignore = std::memset(buffers, 0, sizeof(char *) * _count);/* PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_qacpp_5017 */

        uint32_t index = 0;
        for (index = 0; index < _count; index++)
        {
            char *p = nullptr;
            try
            {
                p = new char[_block];
            }
            catch(const std::exception& e)
            {
                LogW() << "Failed to allocate memory block[" << _block << "] index[" << index << "] : " << e.what();
                break;
            }

            if ( nullptr != p ) {
                buffers[index] = p;
            }
        }

        b = _block * (static_cast<uint64_t>(index)-1);
        n = 0;
        while (b / 1024 > 0) {
            b = b / 1024;
            n++;
        }

        LogW() << "Allocate memory successfully. Block["<< _block << "] X Count[real: "<<index-1 << " expect: "<< _count << " ] Total: " << b << units[n];
        ret = ReturnVal::OK;
    } while (false);

    for (uint64_t i = 0; i < _count; ++i) {
        delete[] buffers[i]; /* PRQA S 2822 EOF #RB_DEVIATION_PJ-W3_qacpp_2822 */
        buffers[i] = nullptr;
    }

    delete[] buffers;
    buffers = nullptr;

    return ret;
}

} // namespace injection
} // namespace hwmonitor
} // namespace bosch
