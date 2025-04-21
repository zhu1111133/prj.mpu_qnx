#include "FaultInjectionManager.h"

#include "SystemWrap.h"
#include "pthread_interface.h"

#include "impl_type_testevent.h"
//#include "impl_type_inject_event_id.h"
#include "impl_type_test_exe_result.h"
#include "com/bosch/wave3/testinject/swtestinject_common.h"
#include "com/bosch/wave3/testinject/swtestinject_proxy.h"

#include "FaultInjection.h"
#include "EPLFaultInjection.h"
//#include "MemFaultInjection.h"
#include "ara/log/logger.h"

using namespace ara::log; /*PRQA S 2519, 3881, 2085, 4050, 4060, 1724, 2008, 4117  EOF*/

namespace bosch {
namespace hwmonitor {
namespace injection {


FaultInjectionMgr::FaultInjectionMgr()
    : HWMObject{"FaultInjectionMgr"}
    , _stop{false}
    , _thread{0}
    , _state{ESubscriberStates::SM_WAIT_FOR_SERVICE}
    , _proxy{nullptr}
{
}

/*FaultInjectionMgr::~FaultInjectionMgr()
{

}*/

bool FaultInjectionMgr::initialize()
{
    LogW() << "Initialize Fault Injection ";

    // main domain
    _injections.push_back(new EplFaultInjection(0, 0, 0x0001, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0001_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0001_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 1, 0x0002, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0002_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0002_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 2, 0x0003, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0003_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0003_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 3, 0x0004, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0004_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 4, 0x0005, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0005_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 5, 0x0006, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0006_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 6, 0x0007, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0007_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 7, 0x0008, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0008_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0008_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 8, 0x0009, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0009_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 9, 0x000A, {
        {0x00000002, 2, "MAIN_DOMAIN_0x000A_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 10, 0x000B, {
        {0x00000001, 2, "MAIN_DOMAIN_0x000B_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x000B_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 11, 0x000C, {
        {0x00000001, 2, "MAIN_DOMAIN_0x000C_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x000C_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 12, 0x000D, {
        {0x00000001, 2, "MAIN_DOMAIN_0x000D_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x000D_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 13, 0x000E, {
        {0x00000001, 2, "MAIN_DOMAIN_0x000E_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x000E_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 14, 0x000F, {
        {0x00000002, 2, "MAIN_DOMAIN_0x000F_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 15, 0x0010, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0010_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0010_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 16, 0x0011, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0011_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0011_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 17, 0x0012, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0012_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 18, 0x0013, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0013_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 19, 0x0014, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0014_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 20, 0x0015, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0015_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 21, 0x0016, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0016_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 22, 0x0017, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0017_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 23, 0x0018, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0018_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 24, 0x0019, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0019_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 25, 0x001A, {
        {0x00000001, 2, "MAIN_DOMAIN_0x001A_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 26, 0x001B, {
        {0x00000001, 2, "MAIN_DOMAIN_0x001B_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 27, 0x001C, {
        {0x00000001, 2, "MAIN_DOMAIN_0x001C_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 28, 0x001D, {
        {0x00000001, 2, "MAIN_DOMAIN_0x001D_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 29, 0x001E, {
        {0x00000001, 2, "MAIN_DOMAIN_0x001E_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 30, 0x001F, {
        {0x00000001, 2, "MAIN_DOMAIN_0x001F_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 31, 0x0020, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0020_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 32, 0x0021, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0021_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 33, 0x0022, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0020_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 34, 0x0023, {
        {0x00000002, 2, "MAIN_DOMAIN_0x0023_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 35, 0x0024, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0024_0x00000001"},
        {0x00000002, 2, "MAIN_DOMAIN_0x0024_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(0, 36, 0x0025, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0025_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 37, 0x0026, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0026_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 38, 0x0027, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0027_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 39, 0x0028, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0028_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 40, 0x0029, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0029_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 41, 0x002A, {
        {0x00000001, 2, "MAIN_DOMAIN_0x002A_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 42, 0x002C, {
        {0x00000001, 2, "MAIN_DOMAIN_0x002C_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 43, 0x0030, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0030_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(0, 44, 0x0031, {
        {0x00000001, 2, "MAIN_DOMAIN_0x0031_0x00000001"},
    }));


    // MCU domain
    _injections.push_back(new EplFaultInjection(1, 0, 0x003C, {
        {0x00000001, 2, "MCU_DOMAIN_0x003C_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 1, 0x003F, {
        {0x00000001, 2, "MCU_DOMAIN_0x003F_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 2, 0x0040, {
        {0x00000001, 2, "MCU_DOMAIN_0x0040_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 3, 0x0041, {
        {0x00000001, 2, "MCU_DOMAIN_0x0041_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 4, 0x0042, {
        {0x00000001, 2, "MCU_DOMAIN_0x0042_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 5, 0x0043, {
        {0x00000001, 2, "MCU_DOMAIN_0x0043_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 6, 0x0044, {
        {0x00000001, 2, "MCU_DOMAIN_0x0044_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 7, 0x0045, {
        {0x00000001, 2, "MCU_DOMAIN_0x0045_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 8, 0x0046, {
        {0x00000001, 2, "MCU_DOMAIN_0x0046_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 9, 0x0047, {
        {0x00000001, 2, "MCU_DOMAIN_0x0047_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 10, 0x0048, {
        {0x00000001, 2, "MCU_DOMAIN_0x0048_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 11, 0x0049, {
        {0x00000001, 2, "MCU_DOMAIN_0x0049_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 12, 0x004A, {
        {0x00000001, 2, "MCU_DOMAIN_0x004A_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 13, 0x004B, {
        {0x00000001, 2, "MCU_DOMAIN_0x004B_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 14, 0x004C, {
        {0x00000001, 2, "MCU_DOMAIN_0x004C_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 15, 0x004E, {
        {0x00000001, 2, "MCU_DOMAIN_0x004E_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 16, 0x0053, {
        {0x00000002, 2, "MCU_DOMAIN_0x0053_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(1, 17, 0x005E, {
        {0x00000001, 2, "MCU_DOMAIN_0x005E_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 18, 0x0060, {
        {0x00000001, 2, "MCU_DOMAIN_0x0060_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(1, 19, 0x0039, {
        {0x00000001, 2, "MCU_DOMAIN_0x0039_0x00000001"},
    }));

    // Software safety mechanism processing
    _injections.push_back(new EplFaultInjection(2, 0, 0x0062, {
        {0x00000002, 2, "SAFETY_ME_0x0062_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 1, 0x0063, {
        {0x00000002, 2, "SAFETY_ME_0x0063_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 2, 0x0064, {
        {0x00000002, 2, "SAFETY_ME_0x0064_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 3, 0x0065, {
        {0x00000002, 2, "SAFETY_ME_0x0065_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 4, 0x0069, {
        {0x00000002, 2, "SAFETY_ME_0x0069_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 5, 0x006B, {
        {0x00000002, 2, "SAFETY_ME_0x006B_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 6, 0x006D, {
        {0x00000002, 2, "SAFETY_ME_0x006D_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 7, 0x006F, {
        {0x00000002, 2, "SAFETY_ME_0x006F_0x00000002"},
    }));
    _injections.push_back(new EplFaultInjection(2, 8, 0x0070, {
        {0x00000001, 2, "SAFETY_ME_0x0070_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(2, 9, 0x0071, {
        {0x00000001, 2, "SAFETY_ME_0x0071_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(2, 10, 0x0072, {
        {0x00000001, 2, "SAFETY_ME_0x0072_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(2, 11, 0x0073, {
        {0x00000001, 2, "SAFETY_ME_0x0073_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(2, 12, 0x0074, {
        {0x00000001, 2, "SAFETY_ME_0x0074_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(2, 13, 0x0075, {
        {0x00000001, 2, "SAFETY_ME_0x0075_0x00000001"},
    }));
    _injections.push_back(new EplFaultInjection(2, 14, 0x0076, {
        {0x00000002, 2, "SAFETY_ME_0x0076_0x00000002"},
    }));

    // PMIC
    
    for (auto &it : _injections) {
        std::ignore = it->initialize();
    }

    return true;
}

void FaultInjectionMgr::release()
{
    for (auto &injection: _injections) {
        if (nullptr == injection) {
            continue;
        }

        injection->release();
    }

    for (auto &injection: _injections) {
        if (nullptr == injection) {
            continue;
        }

        delete injection;
    }

    _injections.clear();
    LogW() << "Released Fault Injection ";
}

bool FaultInjectionMgr::start()
{
    LogW() << "Start Fault Injection Thread";

    _stop = false;
    if (0 != WARP.thread().w_pthread_create(&_thread, nullptr, FaultInjectionMgr::runThr, this)) {/*PRQA S 3116 EOF*/
        LogE() << "Failed to create Thread for FaultInjection. errno: " << errno; /* PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224 */
        return false;
    }
    return true;
}

void FaultInjectionMgr::stop()
{
    _stop = true;
    std::ignore = WARP.thread().w_pthread_join(_thread, nullptr);
    LogW() << "Stopped Fault Injection Thread";

}

void *FaultInjectionMgr::runThr(void *arg)
{
    FaultInjectionMgr *pThat = reinterpret_cast<FaultInjectionMgr*>(arg); /*PRQA S 3103 ++*/
    if ( nullptr == pThat) {
        // LogW() << "Invalid thread argument";
        return nullptr;
    }

    pThat->run();

    return nullptr;
}

void FaultInjectionMgr::run()
{
    LogW() << "TestInjectEventHandler Thread Begin";

    _state = ESubscriberStates::SM_WAIT_FOR_SERVICE;

    ara::core::InstanceSpecifier l_instance("Exe_HWMonitor/Exe_HWMonitor_RootSwComponent/SWTestInject_Client/RP_SWTestInject_Client");


    // Declaration of find service handler as lambda
    auto l_handler = [&](ara::com::ServiceHandleContainer<com::bosch::wave3::testinject::proxy::SWTestInjectProxy::HandleType> f_container,
    ara::com::FindServiceHandle f_handle) {
        std::ignore = f_handle;

        // iterate through the container, we only expect one "1" instance
        for (auto item : f_container)
        {
            LogI() << "Found Service Instance Id: [Exe_HWMonitor/Exe_HWMonitor_RootSwComponent/SWTestInject_Client/RP_SWTestInject_Client]";
            // we only expect take the first instance
            std::shared_ptr<com::bosch::wave3::testinject::proxy::SWTestInjectProxy> proxy;
            proxy = std::make_shared<com::bosch::wave3::testinject::proxy::SWTestInjectProxy>(item);

            // publish proxy reference to eventRx thread but only if _proxy is nullptr
            if (std::atomic_load(&_proxy) == nullptr)
            {
                LogI() << "Set proxy for Service Instance Id: [Exe_HWMonitor/Exe_HWMonitor_RootSwComponent/SWTestInject_Client/RP_SWTestInject_Client]";
                std::atomic_store(&_proxy, proxy);
            }
            else
            {
                LogW() << "Ignore setting proxy for Service Instance Id: [1], it was already set";
            }
            break;
        }
    };

    LogW() << "Start find service for Instance Id: [1]";

    std::ignore = com::bosch::wave3::testinject::proxy::SWTestInjectProxy::StartFindService(l_handler, l_instance);

    // Loop while the proxy is not terminated
    while (!_stop)
    {
        switch (_state)
        {
        case ESubscriberStates::SM_WAIT_FOR_SERVICE:
        {
            if ( _preState != _state )
                LogI() << "WAIT_FOR_SERVICE ";
            if (std::atomic_load(&_proxy) != nullptr)
            {
                LogI() << "WAIT_FOR_SERVICE, service found";
                _state = ESubscriberStates::SM_SERVICE_FOUND;
            }
            else
            {
                if ( _preState != _state )
                    LogI() << " No service found. Waiting ...";
                _state = ESubscriberStates::SM_WAIT_FOR_SERVICE;
            }
            break;
        }
        case ESubscriberStates::SM_SERVICE_FOUND:
        {
            LogI() << "SM_SERVICE_FOUND, Subscribe event";
            auto fn = std::bind(&FaultInjectionMgr::receiveHandler, this);
            std::ignore = _proxy->injectEvent.SetReceiveHandler(fn);

            std::ignore = _proxy->injectEvent.Subscribe(1);
            _state = ESubscriberStates::SM_SERVICE_POLL_SAMPLES_AND_PROCESS;
            break;
        }
        case ESubscriberStates::SM_SERVICE_POLL_SAMPLES_AND_PROCESS:
        {
            break;
        }
        default:
		{
            LogI() << "Invalid Subscribe status" << static_cast<int32_t>(_state);
            break;
        }
        }
        _preState = _state;
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    } // end while

    if (std::atomic_load(&_proxy))
    {
        // Event Unsubscription
        LogI() << "Unsubscribing ...";
        _proxy->injectEvent.Unsubscribe();
    }

    LogW() << "TestInjectEventHandler Thread Exit";

}

void FaultInjectionMgr::receiveHandler()
{
    LogW() << "Proxy: Got sample(s)";
    ara::com::SamplePtr<TestEvent> m_sample;
    auto fn = [&]( ara::com::SamplePtr<TestEvent const> s) {
        m_sample =  std::move(s);
    };
    auto result = _proxy->injectEvent.GetNewSamples( fn );
    do
    {
        if (!result.HasValue()) {
            LogI() << "[Subscriber] GetNewSamples did not succeed, is publisher still running?";
            break;
        }

        if ( result.Value() <= 0 ) {
            LogI() << "[Subscriber] GetNewSamples did not succeed, result <= 0";
            break;
        }

        auto tid = m_sample->tid;
        auto index = m_sample->index;

        LogI() << "[Subscriber] Number of data received " << result.Value();
        LogI() << "Get the software test ID: " << HexFormat(static_cast<uint8_t>(tid)) << ", Index: " << HexFormat(index);


        if(tid != INJECT_EVENT_ID::HWSYS_TEST_EVENT) {
            LogI() << "Event Id doesn't match. eid: " << HexFormat(static_cast<uint8_t>(tid));
            break;
        }

        TestEvent event{};
        event.tid = tid;
        event.index = index;

        auto r = handleEvent(static_cast<uint8_t>(tid), index);
        TEST_EXE_RESULT ret = static_cast<TEST_EXE_RESULT>(r);

        _proxy->reportTestExeResult(event, ret);
    } while (false);
}

uint8_t FaultInjectionMgr::handleEvent(uint8_t eventId, uint32_t idx)
{
    TEST_EXE_RESULT ret = TEST_EXE_RESULT::TEST_EXE_FAIL;

    LogI() << "Recv inject event for HWMon, eventId: " << HexFormat(eventId)
           << " index: " << HexFormat(idx)
           << " modid: " << HexFormat(((idx >> 16) & 0xFF))
           << " sudid: " << HexFormat(((((static_cast<uint8_t>((idx >> 8) & 0xFF)) >> 2) & 0xFF)));

    do
    {
        FaultInjection *injection = nullptr;
        for (FaultInjection *item : _injections) {
            if (item != nullptr && ReturnVal::OK == item->checkModuleId(idx)) {
                injection = item;
                break;
            }
        }

        if ( injection == nullptr ) {
            LogW() << "Recv invalid Idx: " << HexFormat(idx);
            break;
        }

        ReturnVal r = injection->handle(idx);
        if (ReturnVal::OK != r) {
            LogW() << (ReturnVal::Failed == r ? "Failed to execute Injection." : "Unsupport error code.")
                   << " idx[" << HexFormat(idx) << "]";
            break;
        }

        ret = TEST_EXE_RESULT::TEST_EXE_SUCCESS;
    } while (false);

    return static_cast<uint8_t>(ret);
}

} // namespace injection
} // namespace hwmonitor
} // namespace bosch
