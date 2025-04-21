#include <thread>
#include "HwmManager.h"
#include "MemoryMonitor.h"
#include "CpuMonitor.h"
#include "Log.h"
#include "SystemWrap.h"

#include "ara/phm/supervised_entity.h"

// generated header for defined interface "loop_if" - see hadl file
#include "ara/phm/supervised_entities/loop_if.h"

#ifdef FAULT_INJECTION
#include "FaultInjectionManager.h"
#endif

using namespace bosch::hwmonitor; /*PRQA S 2519,3145,4079,4117 EOF*/

namespace bosch {
namespace hwmonitor {
namespace main {

HWMonitorManager * HWMonitorManager::_ins = nullptr;

HWMonitorManager::HWMonitorManager(IMemoryMonitor *memMonitor,ICpuMonitor *cpuMonitor)
    : HWMObject{"HWMonitorManager"}
    , _stop{false}
    , _memMonitor{memMonitor}
    , _cpuMonitor{cpuMonitor}
#ifdef FAULT_INJECTION
    , _injectionMgr{nullptr}
#endif
{
    assert(_ins == nullptr);

    _ins = this;
}

HWMonitorManager::HWMonitorManager()
    : HWMonitorManager{new MemoryMonitor(),new CpuMonitor()}
{}

HWMonitorManager::~HWMonitorManager()
{
    _ins = nullptr;

    delete _memMonitor;
    delete _cpuMonitor;
    _memMonitor = nullptr;
    _cpuMonitor = nullptr;
}

bool HWMonitorManager::init(const AppContext &cxt)
{
    bool ret = false;
    do
    {
        if (!_memMonitor) {
            LogE() << " MemoryMonitor is nullptr";
            break;
        }

        if (!_cpuMonitor) {
            LogE() << " CpuMonitor is nullptr";
            break;
        }
#if 0 // here is for Nvidia
        auto r = WARP.epl().w_NvEplInit();
        if (SS_ReturnType_t::SS_E_OK != r) {
            LogE() << " Failed to initialize NvEPL. ret: " << r;
            break;
        }
#endif
        if (!_memMonitor->initialize(cxt.memThreshold)) {
            break;
        }

        if (!_cpuMonitor->initialize(cxt.cpuThreshold)) {
            LogE() << " Fail to init CPU loading monitor.";
            break;
        }

        ret = true;
    } while(false);

#ifdef FAULT_INJECTION
    bool injectionInit = false;
    do
    {
        _injectionMgr = new injection::FaultInjectionMgr();
        if (!_injectionMgr) {
            LogE() << " Failed to new FaultInjectionMgr";
            break;
        }

        if (!_injectionMgr->initialize()) {
            LogE() << " Failed to initialize FaultInjectionMgr";
            break;
        }

        if (!_injectionMgr->start()) {
            LogE() << " Failed to start FaultInjectionMgr";
            break;
        }
        injectionInit = true;
    } while (false);

    if (!injectionInit) {
        if (_injectionMgr) {
            _injectionMgr->release();
        }
        delete _injectionMgr;
        _injectionMgr = nullptr;
    }
#endif

    return ret;
}

void HWMonitorManager::release()
{
    if (_memMonitor) {
        _memMonitor->release();
    }

    if (_cpuMonitor) {
        _cpuMonitor->release();
    }

#ifdef FAULT_INJECTION
    if (_injectionMgr) {
        _injectionMgr->stop();
        _injectionMgr->release();
    }

    delete _injectionMgr;
    _injectionMgr = nullptr;
#endif
}


void HWMonitorManager::exit()
{
    _stop = true;
}

void HWMonitorManager::exec()
{
#ifdef ENABLE_PHM // enable/disable here according to phm module ready status
    using LoopCheckpoints = ara::phm::supervised_entities::loop_if::Checkpoints;
    ara::core::StringView inst_path("Exe_HWMonitor/Exe_HWMonitor_RootSwComponent/Exe_HWMonitor_RootSwComponent/Prototype0");
    ara::core::InstanceSpecifier loop_if_inst = ara::core::InstanceSpecifier::Create(inst_path).Value(); /* PRQA S 4143 ++ #RB_DEVIATION_qacpp_4143 3rd api, no need to change here */
    ara::phm::SupervisedEntity<LoopCheckpoints> loop_if_0(loop_if_inst);
#endif
    LogD() << "Begin alive check point reporting ......";
    uint64_t loop = 0;
    do
    {
        if (loop % 50 == 0) {
            LogD() << "Report alive check point, Running:" << (loop/2) << "s";
        }
        loop++;
#ifdef ENABLE_PHM
        loop_if_0.ReportCheckpoint(LoopCheckpoints::SupervisionCheckpoint_Alive); //enable/disable here according to phm module ready status
#endif
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    } while (!_stop);

    LogD() << "Exit alive check point reporting ......";
}



}
}
}
