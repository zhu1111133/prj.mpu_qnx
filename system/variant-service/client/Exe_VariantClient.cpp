#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>
#include <iomanip>
#include <sstream>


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
    void AutoTest(uint32_t _rounds);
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
                // Test fot F188
                {
                    myLogger.LogInfo() << "==================DID F188 Test =================";
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F188");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F188 Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F188 Get Null ";
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->SetByDID("F188", "852369741");
                        if(resulttest.get().result == SysInfoResult::kSuccess)
                        {
                            myLogger.LogInfo() << "Set DID F188 Value  sucess";
                        }
                        else
                        {
                            myLogger.LogInfo() << "Set DID F188 Value  Failed";
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F188");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F188 Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F188 Get Null ";
                        }
                    }
                }

                {
                    myLogger.LogInfo() << "==================DID F18A Test =================" ;
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F18A");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F18A Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F18A Get Null ";
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->SetByDID("F18A", "852369741");
                        if(resulttest.get().result == SysInfoResult::kSuccess)
                        {
                            myLogger.LogInfo() << "Set DID F18A Value  sucess" ;
                        }
                        else
                        {
                            myLogger.LogInfo() << "Set DID F18A Value  Failed" ;
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F18A");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F18A Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F18A Get Null ";
                        }
                    }
                }

                {
                    myLogger.LogInfo() << "==================DID F18B Test =================" ;
                    {
                        auto resulttest2 = m_TqDem_Proxy->GetByDID("F18B");
                        auto t12 = resulttest2.get();
                        uint8_vec* vec = (ara::core::get_if<uint8_vec>(&t12.dataUnion));
                        if(vec)
                        {
                            std::ostringstream oss;
                            for (uint8_t byte : *vec) {
                                oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(byte);
                            }
                            myLogger.LogInfo() << "F18B Get is " << oss.str();
                        }
                        else
                        {
                            myLogger.LogError() << "F18B Get Null ";
                        }
                    }
                    {
                        uint8_vec input{12,4,5,1};
                        auto resulttest = m_TqDem_Proxy->SetByDID("F18B", input);
                        if(resulttest.get().result == SysInfoResult::kSuccess)
                        {
                            myLogger.LogInfo() << "Set DID F18B Value  sucess" ;
                        }
                        else
                        {
                            myLogger.LogInfo() << "Set DID F18B Value  Failed" ;
                        }
                    }
                    {
                        auto resulttest2 = m_TqDem_Proxy->GetByDID("F18B");
                        auto t12 = resulttest2.get();
                        uint8_vec* vec = (ara::core::get_if<uint8_vec>(&t12.dataUnion));
                        if(vec)
                        {
                            std::ostringstream oss;
                            for (uint8_t byte : *vec) {
                                oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(byte);
                            }
                            myLogger.LogInfo() << "F18B Get is " << oss.str();
                        }
                        else
                        {
                            myLogger.LogError() << "F18B Get Null ";
                        }
                    }
                }

                {
                    myLogger.LogInfo() << "==================DID F18C Test =================" ;
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F18C");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F18C Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F18C Get Null ";
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->SetByDID("F18C", "852369741");
                        if(resulttest.get().result == SysInfoResult::kSuccess)
                        {
                            myLogger.LogInfo() << "Set DID F18C Value  sucess" ;
                        }
                        else
                        {
                            myLogger.LogInfo() << "Set DID F18C Value  Failed" ;
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F18C");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F18C Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F18C Get Null ";
                        }
                    }
                }

                {
                    myLogger.LogInfo() << "==================DID F191 Test =================" ;
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F191");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F191 Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F191 Get Null ";
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->SetByDID("F191", "852369741");
                        if(resulttest.get().result == SysInfoResult::kSuccess)
                        {
                            myLogger.LogInfo() << "Set DID F191 Value  sucess" ;
                        }
                        else
                        {
                            myLogger.LogInfo() << "Set DID F191 Value  Failed" ;
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("F191");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << "F191 Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << "F191 Get Null ";
                        }
                    }
                }

                {
                    myLogger.LogInfo() << "==================DID Undefine Test =================" ;
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("awdsad");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << " Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << " Get Null ";
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->SetByDID("awdsad", "852369741");
                        if(resulttest.get().result == SysInfoResult::kSuccess)
                        {
                            myLogger.LogInfo() << "Set DID  Value  sucess" ;
                        }
                        else
                        {
                            myLogger.LogInfo() << "Set DID  Value  Failed" ;
                        }
                    }
                    {
                        auto resulttest = m_TqDem_Proxy->GetByDID("awdsad");
                        auto t1 = resulttest.get();
                        auto resPtr = (ara::core::get_if<ara::core::String>(&t1.dataUnion));
                        if(resPtr)
                        {
                            myLogger.LogInfo() << " Get is " << *resPtr;
                        }
                        else
                        {
                            myLogger.LogError() << " Get Null ";
                        }
                    }

                }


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

void Exe_VariantClient::AutoTest(uint32_t _rounds = 1)
{
    // initialize m_TqDem_Proxy, if it hasn't been done before
    myLogger.LogInfo() << "++++ variant Auto Test Start ++++\n";
    int round = 0;
    int ret = 0;
    for(round = 0; round < _rounds ; ++round)
    {
        if (m_TqDem_Proxy == nullptr)
        {
            myLogger.LogInfo() << "[variant_client] Init(): Create instance";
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
                    myLogger.LogInfo() << "---- GetSysInfo Auto Test Start ----";
#if defined(WAVE3_3P) || defined(WAVE3_2)
                    auto result = m_TqDem_Proxy->GetSysInfo();
                    try
                    {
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
                        myLogger.LogInfo() << "hardwareNumber: " << res.sysinfo.hardwareNumber;
                        // myLogger.LogInfo() << "hardwareNumber: " << reshw.hardwareNumber;
                        myLogger.LogInfo() << "PCBA_DMC: " << res.sysinfo.pcba_dmc;
                        myLogger.LogInfo() << "GetSysInfo Success";
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetSysInfo Falied: " << e.what();
                        ret = -1;
                        break;
                    }
#else
                    auto result = m_TqDem_Proxy->GetSysInfo();
                    try
                    {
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
                        myLogger.LogInfo() << "hardwareNumber: " << res.sysinfo.hardwareNumber;
                        // myLogger.LogInfo() << "hardwareNumber: " << reshw.hardwareNumber;
                        myLogger.LogInfo() << "PCBA_DMC: " << res.sysinfo.pcba_dmc_slave;
                        myLogger.LogInfo() << "GetSysInfo Success";
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetSysInfo Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetSysInfo Auto Test End ----";
#endif
                }
                {
                    myLogger.LogInfo() << "---- SetSparePartNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->SetSparePartNumber("1250");
                    try
                    {
                        auto res = result.get(); 
                        myLogger.LogInfo() << "SetSparePartNumber Success";

                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SetSparePartNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SetSparePartNumber Auto Test End ----";
                }

                {   
                    myLogger.LogInfo() << "---- GetSparePartNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetSparePartNumber();
                    try
                    {
                        auto res = result.get(); 
                        myLogger.LogInfo() << "sparePartNumber is " << res.sparePartNumber;
                        if(res.sparePartNumber == "1250")
                        {
                            myLogger.LogInfo() << "GetSparePartNumber Success";
                        }
                        else
                        {
                            myLogger.LogError() << "GetSparePartNumber Falied: " << "Value wrong--" << res.sparePartNumber;
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetSparePartNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetSparePartNumber Auto Test End ----";
                }

                {
                    myLogger.LogInfo() << "---- SetSoftwarePartNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->SetSoftwarePartNumber("1250");
                    try
                    {
                        auto res = result.get(); 
                        myLogger.LogInfo() << "SetSoftwarePartNumber Success";
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SetSoftwarePartNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SetSoftwarePartNumber Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- GetSoftwarePartNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetSoftwarePartNumber();
                    try
                    {
                        auto res = result.get(); 
                        if(res.softwarePartNumber == "1250")
                        {
                            myLogger.LogInfo() << "GetSoftwarePartNumber Success";
                        }
                        else
                        {
                            myLogger.LogError() << "GetSoftwarePartNumber Falied: " << "Value wrong--" << res.softwarePartNumber;
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetSoftwarePartNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetSoftwarePartNumber Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- SetEcuSerialNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->SetEcuSerialNumber("1250");
                    try
                    {
                        auto res = result.get();
                        myLogger.LogInfo() << "SetEcuSerialNumber Success";

                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SetEcuSerialNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SetEcuSerialNumber Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- GetEcuSerialNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetEcuSerialNumber();
                    try
                    {
                        auto res = result.get(); 
                        if(res.ecuSerialNumber == "1250")
                        {
                            myLogger.LogInfo() << "GetEcuSerialNumber Success";
                        }
                        else
                        {
                            myLogger.LogError() << "GetEcuSerialNumber Falied: " << "Value wrong--" << res.ecuSerialNumber;
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetEcuSerialNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetEcuSerialNumber Auto Test End ----";
                }


                {
                    myLogger.LogInfo() << "---- SetVinDataIdentifier Auto Test Start ----";
                    auto result = m_TqDem_Proxy->SetVinDataIdentifier("1250");
                    try
                    {
                        auto res = result.get();
                        myLogger.LogInfo() << "SetVinDataIdentifier Success";

                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SetVinDataIdentifier Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SetVinDataIdentifier Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- GetVinDataIdentifier Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetVinDataIdentifier();
                    try
                    {
                        auto res = result.get(); 
                        if(res.vinDataIdentifier == "1250")
                        {
                            myLogger.LogInfo() << "GetVinDataIdentifier Success";
                        }
                        else
                        {
                            myLogger.LogError() << "GetVinDataIdentifier Falied: " << "Value wrong--" << res.vinDataIdentifier;
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetVinDataIdentifier Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetVinDataIdentifier Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- SetProductSerialNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->SetProductSerialNumber("1250");
                    try
                    {
                        auto res = result.get();
                        myLogger.LogInfo() << "SetProductSerialNumber Success";

                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SetProductSerialNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SetProductSerialNumber Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- GetProductSerialNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetProductSerialNumber();
                    try
                    {
                        auto res = result.get(); 
                        if(res.productSerialNumber == "1250")
                        {
                            myLogger.LogInfo() << "GetProductSerialNumber Success";
                        }
                        else
                        {
                            myLogger.LogError() << "GetProductSerialNumber Falied: " << "Value wrong--" << res.productSerialNumber;
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetProductSerialNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetProductSerialNumber Auto Test End ----";
                }

                {
                    myLogger.LogInfo() << "---- SetHardwareNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->SetHardwareNumber("1250");
                    try
                    {
                        auto res = result.get();
                        myLogger.LogInfo() << "SetHardwareNumber Success";

                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SetHardwareNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SetHardwareNumber Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- GetHardwareNumber Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetHardwareNumber();
                    try
                    {
                        auto res = result.get(); 
                        if(res.hardwareNumber == "1250")
                        {
                            myLogger.LogInfo() << "GetHardwareNumber Success";
                        }
                        else
                        {
                            myLogger.LogError() << "GetHardwareNumber Falied: " << "Value wrong--" << res.hardwareNumber;
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetHardwareNumber Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- GetHardwareNumber Auto Test End ----";
                }

                {
                    myLogger.LogInfo() << "---- GetUpdateInfo Auto Test Start ----";
                    auto result = m_TqDem_Proxy->GetUpdateInfo();
                    try
                    {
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
                        myLogger.LogInfo() << "GetUpdateInfo Success";
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "GetUpdateInfo Falied: " << e.what();
                        ret = -1;
                        break;
                    }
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


                {
                    myLogger.LogInfo() << "---- EolCalibResultSet Auto Test Start ----";
                    com::bosch::wave3::calibration::EolCalibResult input{
                        {com::bosch::wave3::calibration::SensorId::FRONT_LIDAR},
                        {com::bosch::wave3::calibration::ResultStatus::XXTRINSIC_VALID},
                        {
                            {1.0, 1.0, 1.0, 1.0, 1.0, 1.0}
                        },
                        {
                            com::bosch::wave3::calibration::CalibError::CALIB_SUCCESS
                        }
                    };
                    auto result = m_calib_proxy->EolCalibResultSet(input);
                    try
                    {
                        auto res = result.get();
                        if(res.ret == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            myLogger.LogInfo() << "EolCalibResultSet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "EolCalibResultSet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "EolCalibResultSet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- EolCalibResultSet Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- EolCalibResultGet Auto Test Start ----";
                    auto result = m_calib_proxy->EolCalibResultGet();
                    try
                    {
                        auto res = result.get(); 
                        if(res.ret.res == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            if(res.ret.data.sensor_ids.size() == 1 && com::bosch::wave3::calibration::SensorId::FRONT_LIDAR == res.ret.data.sensor_ids[0])
                            {
                                myLogger.LogInfo() << "EolCalibResultGet Success";
                            }
                            else
                            {
                                myLogger.LogError() << "EolCalibResultGet Falied: " << "Value wrong--";
                                ret = -1;
                                break;
                            }
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "EolCalibResultGet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- EolCalibResultGet Auto Test End ----";
                }
                {
                    myLogger.LogInfo() << "---- SensorXxtrinsicSet Auto Test Start ----";
                    com::bosch::wave3::calibration::SensorXxtrinsic input;
                    // com::bosch::wave3::calibration::VehicleIdentificationNumber a{0,4,3,4};
                    com::bosch::wave3::calibration::VehicleSize input_size;
                    input_size.length = 1.2358;
                    input_size.width = 1.2358;
                    input_size.wheel_base = 1.2358;
                    input.vehicle_size = input_size;
                    auto result = m_calib_proxy->SensorXxtrinsicSet(input);
                    try
                    {
                        auto res = result.get();
                        if(res.ret == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            myLogger.LogInfo() << "SensorXxtrinsicSet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "SensorXxtrinsicSet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SensorXxtrinsicSet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SensorXxtrinsicSet Auto Test End ----";
                }
                {
                    // SensorXxtrinsicGet
                    myLogger.LogInfo() << "---- SensorXxtrinsicGet Auto Test Start ----";
                    auto result = m_calib_proxy->SensorXxtrinsicGet();
                    try
                    {
                        auto res = result.get(); 
                        if(res.ret.res == com::bosch::wave3::calibration::result::kSuccess && res.ret.data.vehicle_size.length == 1.2358 && res.ret.data.vehicle_size.width == 1.2358 && res.ret.data.vehicle_size.wheel_base == 1.2358)
                        {
                            myLogger.LogInfo() << "SensorXxtrinsicGet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "SensorXxtrinsicGet Falied: " << "Value wrong--";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "SensorXxtrinsicGet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- SensorXxtrinsicGet Auto Test End ----";
                }
                {
                    // OnlineSensorXxtrinsicSet
                    myLogger.LogInfo() << "---- OnlineSensorXxtrinsicSet Auto Test Start ----";
                    
                    com::bosch::wave3::calibration::SensorXxtrinsic input;
                    // com::bosch::wave3::calibration::VehicleIdentificationNumber a{0,4,3,4};
                    com::bosch::wave3::calibration::VehicleSize input_size;
                    input_size.length = 1.2358;
                    input_size.width = 1.2358;
                    input_size.wheel_base = 1.2358;
                    input.vehicle_size = input_size;
                    auto result = m_calib_proxy->OnlineSensorXxtrinsicSet(input);
                    try
                    {
                        auto res = result.get();
                        if(res.ret == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            myLogger.LogInfo() << "OnlineSensorXxtrinsicSet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "OnlineSensorXxtrinsicSet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "OnlineSensorXxtrinsicSet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- OnlineSensorXxtrinsicSet Auto Test End ----";
                }
                {
                    // OnlineSensorXxtrinsicGet
                    myLogger.LogInfo() << "---- OnlineSensorXxtrinsicGet Auto Test Start ----";
                    auto result = m_calib_proxy->OnlineSensorXxtrinsicGet();
                    try
                    {
                        auto res = result.get(); 
                        if(res.ret.res == com::bosch::wave3::calibration::result::kSuccess && res.ret.data.vehicle_size.length == 1.2358 && res.ret.data.vehicle_size.width == 1.2358 && res.ret.data.vehicle_size.wheel_base == 1.2358)
                        {
                            myLogger.LogInfo() << "OnlineSensorXxtrinsicGet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "OnlineSensorXxtrinsicGet Falied: ";
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "OnlineSensorXxtrinsicGet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- OnlineSensorXxtrinsicGet Auto Test End ----";
                }

                {
                    // calibrationFileSet
                    myLogger.LogInfo() << "---- calibrationFileSet Auto Test Start ----";
                    auto result = m_calib_proxy->calibrationFileSet("input");
                    try
                    {
                        auto res = result.get();
                        if(res.ret == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            myLogger.LogInfo() << "calibrationFileSet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "calibrationFileSet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "calibrationFileSet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- calibrationFileSet Auto Test End ----";
                }


                {
                    // calibrationFileGet
                    myLogger.LogInfo() << "---- calibrationFileGet Auto Test Start ----";
                    auto result = m_calib_proxy->calibrationFileGet();
                    try
                    {
                        auto res = result.get();
                        if(res.ret.res == com::bosch::wave3::calibration::result::kSuccess  && res.ret.data == "{success}")
                        {
                            myLogger.LogInfo() << "calibrationFileGet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "calibrationFileGet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "calibrationFileGet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- calibrationFileGet Auto Test End ----";
                }

                {
                    // provisionDataGet
                    myLogger.LogInfo() << "---- provisionDataGet Auto Test Start ----";
                    auto result = m_calib_proxy->provisionDataGet();
                    try
                    {
                        auto res = result.get();
                        if(res.ret.res == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            myLogger.LogInfo() << "provisionDataGet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "provisionDataGet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "provisionDataGet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- provisionDataGet Auto Test End ----";
                }
                {
                    // IMU_Calibrate_ParameterSet
                    myLogger.LogInfo() << "---- IMU_Calibrate_ParameterSet Auto Test Start ----";
                    com::bosch::wave3::calibration::IMU_Calibrate_Parameter a;
                    a.roll = 2568.01;
                    auto result = m_calib_proxy->IMU_Calibrate_ParameterSet(a);
                    try
                    {
                        auto res = result.get();
                        if(res.ret == com::bosch::wave3::calibration::result::kSuccess)
                        {
                            myLogger.LogInfo() << "IMU_Calibrate_ParameterSet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "IMU_Calibrate_ParameterSet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "IMU_Calibrate_ParameterSet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- IMU_Calibrate_ParameterSet Auto Test End ----";
                }
                {
                    // IMU_Calibrate_ParameterGet
                    myLogger.LogInfo() << "---- IMU_Calibrate_ParameterGet Auto Test Start ----";
                    auto result = m_calib_proxy->IMU_Calibrate_ParameterGet();
                    try
                    {
                        auto res = result.get();
                        if(res.ret.res == com::bosch::wave3::calibration::result::kSuccess && res.ret.data.roll == 2568.01)
                        {
                            myLogger.LogInfo() << "IMU_Calibrate_ParameterGet Success";
                        }
                        else
                        {
                            myLogger.LogError() << "IMU_Calibrate_ParameterGet Falied: ";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "IMU_Calibrate_ParameterGet Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- IMU_Calibrate_ParameterGet Auto Test End ----";
                }
            }
            else
            {
                myLogger.LogInfo() << "[calibration_client Fld_tq] size:" << serviceHandles.size();
            }

        }
        //persistencyServer test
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
                                "key7",
                                "key8",
                                "key9"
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

                auto removeSpacesAndNewlines = [](const std::string& input) {
                                std::string result;
                                for (char c : input) {
                                    if (!std::isspace(c)) {
                                        result += c;
                                    }
                                }
                                return result;
                            };

                {
                    myLogger.LogInfo() << "---- persistencyOperation str_set Auto Test Start ----";
                    {
                        auto result = m_persist_proxy->persistencyOperation(str_set);
                        try
                        {
                            auto res = result.get();
                            std::cout << std::endl << res.res << std::endl;
                            std::string set_res = R"(
                                {"block" :
                                            {
                                                    "cmd" : "set",
                                                    "key-values" :
                                                    {
                                                            "key7" : "value7",
                                                            "key8" : "value8",
                                                            "key9" : "value9"
                                                    }
                                            },
                                            "module" : "FCT",
                                            "response" : "YES",
                                            "result" : "OK"
                                }
                            )";
                            
                            std::string stdStr(res.res.c_str());

                            auto line1 = removeSpacesAndNewlines(set_res);
                            auto line2 = removeSpacesAndNewlines(stdStr);
                            if(line1 == line2)
                            {
                                myLogger.LogInfo() << "persistencyOperation str_set Success";
                            }
                            else
                            {
                                myLogger.LogError() << "persistencyOperation str_set Falied: " << "Value wrong--";
                                ret = -1;
                                break;
                            }

                        }
                        catch(const std::exception& e)
                        {
                            myLogger.LogError() << "persistencyOperation str_set Falied: " << e.what();
                            ret = -1;
                            break;
                        }
                    }
                    myLogger.LogInfo() << "---- persistencyOperation str_set Auto Test End ----";

                    myLogger.LogInfo() << "---- persistencyOperation str_get Auto Test Start ----";
                    {
                        auto result = m_persist_proxy->persistencyOperation(str_get);
                        try
                        {
                            auto res = result.get();
                            std::cout << std::endl << res.res << std::endl;
                            std::string set_res = R"(
                                {
                                    "block" :
                                    {
                                            "cmd" : "get",
                                            "key-values" :
                                            {
                                                    "key7" : "value7",
                                                    "key8" : "value8",
                                                    "key9" : "value9"
                                            }
                                    },
                                    "module" : "FCT",
                                    "response" : "YES",
                                    "result" : "OK"
                            }
                            )";
                            
                            std::string stdStr(res.res.c_str());

                            auto line1 = removeSpacesAndNewlines(set_res);
                            auto line2 = removeSpacesAndNewlines(stdStr);
                            if(line1 == line2)
                            {
                                    myLogger.LogInfo() << "persistencyOperation str_get Success";
                            }
                            else
                            {
                                myLogger.LogError() << "persistencyOperation str_get Falied: " << "Value wrong--";
                                ret = -1;
                                break;
                            }
                        }
                        catch(const std::exception& e)
                        {
                            myLogger.LogError() << "persistencyOperation str_get Falied: " << e.what();
                            ret = -1;
                            break;
                        }

                    }
                    myLogger.LogInfo() << "---- persistencyOperation str_get Auto Test End ----";

                    myLogger.LogInfo() << "---- persistencyOperation str_delete Auto Test Start ----";
                    {
                        auto result = m_persist_proxy->persistencyOperation(str_delete);
                        try
                        {
                            auto res = result.get();
                            std::cout << std::endl << res.res << std::endl;
                            std::string set_res = R"(
                                {
                                        "block" :
                                        {
                                                "cmd" : "delete",
                                                "keys" :
                                                [
                                                        "key7",
                                                        "key8",
                                                        "key9"
                                                ]
                                        },
                                        "module" : "FCT",
                                        "response" : "YES",
                                        "result" : "OK"
                                }
                            )";
                            
                            std::string stdStr(res.res.c_str());

                            auto line1 = removeSpacesAndNewlines(set_res);
                            auto line2 = removeSpacesAndNewlines(stdStr);
                            if(line1 == line2)
                            {
                                    myLogger.LogInfo() << "persistencyOperation str_delete Success";
                            }
                            else
                            {
                                myLogger.LogError() << "persistencyOperation str_delete Falied: " << "Value wrong--";
                                ret = -1;
                                break;
                            }
                        }
                        catch(const std::exception& e)
                        {
                            myLogger.LogError() << "persistencyOperation str_delete Falied: " << e.what();
                            ret = -1;
                            break;
                        }

                    }
                    myLogger.LogInfo() << "---- persistencyOperation str_delete Auto Test End ----";
                }

                {
                    myLogger.LogInfo() << "---- psisSetVal Auto Test Start ----";
                    auto result = m_persist_proxy->psisSetVal("key10", "value10");
                    try
                    {
                        auto res = result.get();
                        if(res.res == opresult::kSuccess)
                        {
                                myLogger.LogInfo() << "psisSetVal  Success";
                        }
                        else
                        {
                            myLogger.LogError() << "psisSetVal  Falied: " << "Value wrong--";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "psisSetVal  Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- psisSetVal Auto Test End ----";

                }

                {
                    myLogger.LogInfo() << "---- psisGetVal Auto Test Start ----";
                    auto result = m_persist_proxy->psisGetVal("key10");
                    try
                    {
                        auto res = result.get();
                        if(res.val == "value10")
                        {
                                myLogger.LogInfo() << "psisGetVal  Success";
                        }
                        else
                        {
                            myLogger.LogError() << "psisGetVal  Falied: " << "Value wrong--";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "psisGetVal  Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- psisGetVal Auto Test End ----";
                }

                {
                    myLogger.LogInfo() << "---- psisSetByteArray Auto Test Start ----";
                    auto result = m_persist_proxy->psisSetByteArray("keyv11", {1,2,3,4,5});
                    try
                    {
                        auto res = result.get();
                        if(res.res == opresult::kSuccess)
                        {
                                myLogger.LogInfo() << "psisSetByteArray  Success";
                        }
                        else
                        {
                            myLogger.LogError() << "psisSetByteArray  Falied: " << "Value wrong--";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "psisSetByteArray  Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- psisSetByteArray Auto Test End ----";
                }

                {
                    myLogger.LogInfo() << "---- psisGetByteArray Auto Test Start ----";
                    auto result = m_persist_proxy->psisGetByteArray("keyv11");
                    try
                    {
                        auto res = result.get();
                        if(res.ret.res == opresult::kSuccess && res.ret.data == ara::core::Vector<uint8_t>{1,2,3,4,5})
                        {
                                myLogger.LogInfo() << "psisGetByteArray  Success";
                        }
                        else
                        {
                            myLogger.LogError() << "psisGetByteArray  Falied: " << "Value wrong--";
                            ret = -1;
                            break;
                        }
                    }
                    catch(const std::exception& e)
                    {
                        myLogger.LogError() << "psisGetByteArray  Falied: " << e.what();
                        ret = -1;
                        break;
                    }
                    myLogger.LogInfo() << "---- psisGetByteArray Auto Test End ----";
                }

            }
            else
            {
                myLogger.LogInfo() << "[persistency_client Fld_tq] size:" << serviceHandles.size();
            }

        }
    }

    if (round == _rounds && ret == 0)
        myLogger.LogInfo() << "++++ Sec Manager Auto Test ALL Pass ++++";
    else
        myLogger.LogInfo() << "++++ Sec Manager Auto Test  Pass ++++";

}    

   

// PRQA S 1509 EOF #Variant module requires two processes, Server and Client. Therefore, there are two main functions.
// PRQA S 1510 EOF #Variant module requires two processes, Server and Client. Therefore, there are two main functions.
int main(int argc, char* argv[])
{
    int opt;
    bool isAutoTest = false;
    bool autoTestRound = 1;
    while ((opt = getopt(argc, argv, "t:r:")) != -1) {
        switch (opt) {
            case 't':
                std::cout << "Option -t is set with value: " << optarg <<std::endl;
                if (std::strcmp(optarg, "AutoTest") == 0) {
                    isAutoTest  = true;
                }
                else {

                }
                break;
            case 'r':
                std::cout << "Option -r is set with value: " << optarg << std::endl;
                autoTestRound = std::atoi(optarg);
                break;
            case '?':
                std::cerr << "Unknown option: " << static_cast<char>(optopt) << std::endl;
                return 1;
        }
    }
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

    if(isAutoTest)
    {
        t_client.AutoTest();
    }
    else
    {
        t_client.Init();
    }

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
