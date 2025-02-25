#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <ara/runtime.h>

// #include "com/bosch/wave3/variant/variantinterface_proxy.h"
#include "com/bosch/wave3/sysinfo/sysinfointerface_proxy.h"
#include "com/bosch/wave3/calibration/calibrationinterface_proxy.h"
#include "com/bosch/wave3/calibration/impl_type_caliberror.h"
#include "com/bosch/wave3/calibration/impl_type_calibrationfilereadres.h"
#include "com/bosch/wave3/calibration/impl_type_eolcalibresult.h"
#include "com/bosch/wave3/calibration/impl_type_deltasensorextrinsic.h"
#include "com/bosch/wave3/persistency/persistencyinterface_proxy.h"

using namespace ara::exec;
using namespace ara::core;
using namespace ara::log;
// using namespace com::bosch::wave3::variant;
using namespace com::bosch::wave3::sysinfo;

namespace Executable
{
static std::atomic<bool> clientStopMain { false };
static void clientSignalHandler(std::int32_t signal)
{
    std::cout << "[variant_client] ["<< __FUNCTION__ << "] [" << __LINE__ <<"] " << "Recive signal: " << signal << std::endl;
    Executable::clientStopMain = true;
}
}    // namespace Executable

/*Create the Logger "myLogger" */
ara::log::Logger myLogger { ara::log::CreateLogger("PEVC", "PROC_EXEC_VARIANT_Client",
                                                    ara::log::LogLevel::kVerbose) };

class Exe_VariantClient
{
private:
    std::unique_ptr<proxy::SysInfoInterfaceProxy> m_TqDem_Proxy;
    std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy> m_calib_proxy;
    std::unique_ptr<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy> m_persist_proxy;
    // void ReceiveMsg();
    // void ProcessMsg(CalibrationUpdate data);

public:
    void Init();
};

// void Exe_VariantClient::ProcessMsg(CalibrationUpdate data)
// {
// }

// void Exe_VariantClient::ReceiveMsg()
// {
//     if (ara::com::SubscriptionState::kSubscribed
//         == m_TqDem_Proxy->KeyUpdateEvent.GetSubscriptionState())
//     {
//         auto result = m_TqDem_Proxy->KeyUpdateEvent.GetNewSamples(
//             [this](const ara::com::SamplePtr<const CalibrationUpdate> l_samples)
//             {
//                 myLogger.LogInfo() << "Received CalibrationUpdate data : ";
//                 ProcessMsg(*l_samples);
//             });

//         if (!result.HasValue())
//         {
//             myLogger.LogError() << "No Inc data samples received!";
//         }
//     }
//     else
//     {
//         myLogger.LogError() << "[ComPsisServer] KeyUpdateEvent(): No samples received";
//     }
// }

void Exe_VariantClient::Init()
{
    // initialize m_TqDem_Proxy, if it hasn't been done before
    if (m_TqDem_Proxy == nullptr)
    {
        myLogger.LogInfo() << "Init(): Create instance";
        ara::com::InstanceIdentifier l_instance("17");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find Service
        to return a handle.
        */
        auto serviceHandlesResult = proxy::SysInfoInterfaceProxy::FindService(l_instance);
        while (!serviceHandlesResult.HasValue())
        {
            myLogger.LogInfo() << "[variant_client] Init():Busy waiting for find Service";
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_TqDem_Proxy = std::unique_ptr<proxy::SysInfoInterfaceProxy>(
                new proxy::SysInfoInterfaceProxy(serviceHandles[0U]));

            // m_TqDem_Proxy->SysInfoEvent.Subscribe(1);
            // m_TqDem_Proxy->SysInfoEvent.SetReceiveHandler(
            //     static_cast<ara::com::EventReceiveHandler>(
            //         std::bind(&Exe_VariantClient::ReceiveMsg, this)));    // this

            // call method
            // {
            //     struct BuildInfo build_info;
            //     auto result = m_TqDem_Proxy->SetSysInfo(build_info);
            //     auto res = result.get();
            //     myLogger.LogInfo() << static_cast<uint8_t>(res.result);
            // }

            {
                auto resulthw = m_TqDem_Proxy->GetHardwareNumber();
                auto reshw = resulthw.get();
                //myLogger.LogInfo() << "hardwareNumber is " << reshw.hardwareNumber;

#if defined(WAVE3_3P) || defined(WAVE3_2)
                auto result = m_TqDem_Proxy->GetSysInfo();
                auto res = result.get();
                myLogger.LogInfo() << "MASTER SOC:";
                myLogger.LogInfo() << "socVersion: " << res.sysinfo.socVersion;
                myLogger.LogInfo() << "mcuVersion: " << res.sysinfo.mcuVersion;
                myLogger.LogInfo() << "socBoardId: " << res.sysinfo.socBoardId;
                myLogger.LogInfo() << "mcuBoardId: " << res.sysinfo.mcuBoardId;
                myLogger.LogInfo() << "manufacturerLogisticSoftwarePartNumber: " << res.sysinfo.manufacturerLogisticSoftwarePartNumber;
                myLogger.LogInfo() << "manufacturerEcuSoftwareVersionNumber: " << res.sysinfo.manufacturerEcuSoftwareVersionNumber;
                myLogger.LogInfo() << "systemSupplierIdentifier: " << res.sysinfo.systemSupplierIdentifier;
                myLogger.LogInfo() << "bootloaderVersion: " << res.sysinfo.bootloaderVersion;
                //myLogger.LogInfo() << "hardwareNumber: " << res.sysinfo.hardwareNumber;
                myLogger.LogInfo() << "hardwareNumber: " << reshw.hardwareNumber;
                myLogger.LogInfo() << "PCBA_DMC: " << res.sysinfo.pcba_dmc;
#else
                auto result = m_TqDem_Proxy->GetSysInfo();
                auto res = result.get();
                myLogger.LogInfo() << "SLAVE SOC:";
                myLogger.LogInfo() << "socVersion: " << res.sysinfo.socVersion;
                myLogger.LogInfo() << "mcuVersion: " << res.sysinfo.mcuVersion_slave;
                myLogger.LogInfo() << "socBoardId: " << res.sysinfo.socBoardId;
                myLogger.LogInfo() << "mcuBoardId: " << res.sysinfo.mcuBoardId_slave;
                myLogger.LogInfo() << "manufacturerLogisticSoftwarePartNumber: " << res.sysinfo.manufacturerLogisticSoftwarePartNumber;
                myLogger.LogInfo() << "manufacturerEcuSoftwareVersionNumber: " << res.sysinfo.manufacturerEcuSoftwareVersionNumber;
                myLogger.LogInfo() << "systemSupplierIdentifier: " << res.sysinfo.systemSupplierIdentifier;
                myLogger.LogInfo() << "bootloaderVersion: " << res.sysinfo.bootloaderVersion_slave;
                //myLogger.LogInfo() << "hardwareNumber: " << res.sysinfo.hardwareNumber;
                myLogger.LogInfo() << "hardwareNumber: " << reshw.hardwareNumber;
                myLogger.LogInfo() << "PCBA_DMC: " << res.sysinfo.pcba_dmc_slave;
#endif
            }
            {
                myLogger.LogInfo() << "==================================================";
                auto result = m_TqDem_Proxy->GetSparePartNumber();
                auto res = result.get();
                myLogger.LogInfo() << "sparePartNumber is " << res.sparePartNumber;

                auto result2 = m_TqDem_Proxy->GetEcuSerialNumber();
                auto res2 = result2.get();
                myLogger.LogInfo() << "ecuSerialNumber is " << res2.ecuSerialNumber;

                auto result3 = m_TqDem_Proxy->GetVinDataIdentifier();
                auto res3 = result3.get();
                myLogger.LogInfo() << "vinDataIdentifier is " << res3.vinDataIdentifier;
                
                auto result4 = m_TqDem_Proxy->GetProductPartNumber();
                auto res4 = result4.get();
                myLogger.LogInfo() << "productPartNumber is " << res4.productPartNumber;
                
                auto result5 = m_TqDem_Proxy->GetProductSerialNumber();
                auto res5 = result5.get();
                myLogger.LogInfo() << "productSerialNumber is " << res5.productSerialNumber;
            }
            {
                myLogger.LogInfo() << "==================================================";
                auto result = m_TqDem_Proxy->GetUpdateInfo();
                auto res = result.get();
                myLogger.LogInfo() << "Active_sparePartNumber is "       << res.updateInfo.Active_sparePartNumber;
                myLogger.LogInfo() << "Active_ecuSerialNumber is "       << res.updateInfo.Active_ecuSerialNumber;
                myLogger.LogInfo() << "Active_softwareVersionNumber is " << res.updateInfo.Active_softwareVersionNumber;
                myLogger.LogInfo() << "Active_hardwareNumber is "        << res.updateInfo.Active_hardwareNumber;
                myLogger.LogInfo() << "Active_supplierIdentifier is "    << res.updateInfo.Active_supplierIdentifier;
                
                myLogger.LogInfo() << "Inactive_sparePartNumber is "       << res.updateInfo.Inactive_sparePartNumber;
                myLogger.LogInfo() << "Inactive_ecuSerialNumber is "       << res.updateInfo.Inactive_ecuSerialNumber;
                myLogger.LogInfo() << "Inactive_softwareVersionNumber is " << res.updateInfo.Inactive_softwareVersionNumber;
                myLogger.LogInfo() << "Inactive_hardwareNumber is "        << res.updateInfo.Inactive_hardwareNumber;
                myLogger.LogInfo() << "Inactive_supplierIdentifier is "    << res.updateInfo.Inactive_supplierIdentifier;
            } 
        }
        else
        {
            myLogger.LogInfo() << "[variant_client Fld_tq] size:" << serviceHandles.size();
        }
    }
    else
    {
        myLogger.LogInfo() << "[variant_client] Init(): variant_client_Proxy already instantiated";
    }
    
    if (m_calib_proxy == nullptr)
    {
        myLogger.LogInfo() << "calibration client Init(): Create instance";
        ara::com::InstanceIdentifier l_instance("18");

        /* The required service might not  have been offered by the application
        running on another domain, the while loop is busy waiting for Find Service
        to return a handle.
        */
        auto serviceHandlesResult = com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy::FindService(l_instance);
        if(!serviceHandlesResult.HasValue())
        {
            myLogger.LogError() << "[calibration_client] Init():can not find calibration Service";
            return;
        }
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_calib_proxy = std::unique_ptr<com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy>(
                new com::bosch::wave3::calibration::proxy::CalibrationInterfaceProxy(serviceHandles[0U]));


            auto result = m_calib_proxy->calibrationFileGet();
            auto res = result.get();
            myLogger.LogInfo() << "response from calibration server is: " << res.ret.data;
        }
        else
        {
            myLogger.LogInfo() << "[calibration_client Fld_tq] size:" << serviceHandles.size();
        }

    }
//persistencyServer test
#if 0
    if (m_persist_proxy == nullptr)
    {
        myLogger.LogInfo() << "persistency client Init(): Create instance";
        ara::com::InstanceIdentifier l_instance("19");
        auto serviceHandlesResult = com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy::FindService(l_instance);
        if(!serviceHandlesResult.HasValue())
        {
            myLogger.LogError() << "[persistency_client] Init():can not find persistency Service";
            return;
        }
        auto serviceHandles = serviceHandlesResult.Value();
        if (0 != serviceHandles.size())
        {
            m_persist_proxy = std::unique_ptr<com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy>(
                new com::bosch::wave3::persistency::proxy::PersistencyInterfaceProxy(serviceHandles[0U]));

            std::string str_delete = R"json(
    {
	"module": "FCT",
	"response": "NO",
	"result": "",
	"block": {
		"cmd": "delete",
		"keys": [
			"key4",
			"key5",
			"key6"
		]
	}
    }
    )json";

            std::string str_set = R"json(
{
	"module": "FCT",
	"response": "NO",
	"result": "",
	"block": {
		"cmd": "set",
		"key-values": {
			"key7": "value7",
			"key8": "value8",
			"key9": "value9"
		}
	}
}
    )json";

    std::string str_get = R"json(
{
    "module": "FCT",
    "response": "NO",
    "result": "",
    "block":{
        "cmd":"get",
        "keys":[
            "key7",
            "key8",
            "key9"
        ]
    }
}
    )json";

            auto result = m_persist_proxy->persistencyOperation(str_get);
            auto res = result.get();
            myLogger.LogInfo() << "response from persistency server is: " << res.res;
        }
        else
        {
            myLogger.LogInfo() << "[persistency_client Fld_tq] size:" << serviceHandles.size();
        }

    }
    #endif
}

int main()
{
    /* Initalize adaptive AUTOSAR middleware components */
    /* the Persistency shall read in the manifest information and prepare the access structures to
       all Key- Value Storages and File Storages that are defined in the manifest */
    ara::core::Result<void> rt { ara::core::Initialize() };
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        myLogger.LogError() << "ara::core could not be initialized. Error: " << ec.Message() << "["
                            << ec.SupportData() << "]";
        return EXIT_FAILURE;
    }

    const std::string APP_NAME { "/Exe_Proc_VariantClient" };    // unique identifier
    // This function initialises COM-Runtime
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    std::signal(SIGINT, &Executable::clientSignalHandler);
    std::signal(SIGTERM, &Executable::clientSignalHandler);

    myLogger.LogInfo() << "variant_client v1.0.0";
    Exe_VariantClient t_client;
    t_client.Init();

    ExecutionClient exec_client;
    exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);

    // Shutdown the components
    // For apps which are not started by the ExM (EcuCfg) it is not possible to report the state to
    // ExM exec_client.ReportExecutionState(ara::exec::ExecutionState::kTerminating);

    // while (Executable::clientStopMain == 0)
    // {
    //     std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    // }

    // Shutdown the components
    myLogger.LogInfo() << "component shutdown";

    /* all File Storages are persisted, and that not persisted
       values in all Key-Value Storages are dropped */
    ara::core::Deinitialize();

    return EXIT_SUCCESS;
}
