/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#include "ComVariantServer.hpp"

#include <atomic>
#include <chrono>
// #include <csignal>
#include <iostream>
#include <thread>
#include <iomanip>
#include <regex>
#include <fstream>
#include <sstream>

#include <ara/core/initialization.h> /*PRQA S 1012 EOF*/
// #include <ara/exec/execution_client.h>
#include <ara/runtime.h>
// #include <ara/core/promise.h>

#include <ara/per/file_storage.h>



namespace rb
{
namespace vrte
{

// using namespace ara::exec;
using namespace ara::core; /*PRQA S 2519 EOF*/
using namespace ara::per;
using namespace ara::log;
using namespace com::bosch::wave3::sysinfo; /*PRQA S 2521, 2519 EOF*/
using namespace rb::bosch::variant::hu;

ComVariantServer::ComVariantServer(const ara::com::InstanceIdentifier &f_instance, const ara::com::MethodCallProcessingMode& mode)
    : skeleton::SysInfoInterfaceSkeleton(f_instance, mode)   /*PRQA S 4050,4052 EOF*/
    , m_logger(ara::log::CreateLogger("VAR", "ComVariantServer SoftwareComponent",
                                      ara::log::LogLevel::kVerbose))
    , m_thread{}
    , m_timer_thread{}
    , m_bootchainType(bootchainType::BOOTCHAIN_UNKNOWN)
    , m_HeadUnit{}
    , m_kvsHandle{}
    , m_kvsUpdateHandle{}
    , m_mcuSoftwareVersion{}
    , m_PCBA_DMC{}
    , m_bootloaderid_slave{}
    , m_mcuSoftwareVersion_slave{}
    , m_PCBA_DMC_slave{}
    , mymutex{}
{
    m_socBoardid = 0;
    m_mcuBoardid = 0;
    m_mcuBoardid_slave = 0;
}

int32_t ComVariantServer::Init()
{
    const std::string APP_NAME{"/ComVariantServer"};    // unique identifier
    m_logger.LogInfo() << "[ComVariantServer] Init(): Get instance v28";
    static_cast<void>(ara::Runtime::GetInstance(APP_NAME));

    std::ignore = m_HeadUnit.Init();
    m_bootchainType = m_HeadUnit.getBootChainType();
    m_socBoardid = m_HeadUnit.getSocBoardId();
    m_logger.LogInfo() << "soc version:" << m_HeadUnit.getSocVersion();
    m_logger.LogInfo() << "soc boardid:" << m_socBoardid;
    m_logger.LogInfo() << "manufacturerLogisticSoftwarePartNumber: " << m_HeadUnit.getLogisticSoftwarePartNum();
    m_logger.LogInfo() << "manufacturerEcuSoftwareVersionNumber: " << m_HeadUnit.getManufactureEcuSoftwareVer();
    m_logger.LogInfo() << "systemSupplierIdentifier: " << m_HeadUnit.getSystemSupplierIdentifier();
    //init kv handle
    const InstanceSpecifier instSpec("vehicleInfo");
    const auto openResult = OpenKeyValueStorage(instSpec);
    if (openResult.HasValue())
    {
        m_logger.LogInfo() << "OpenKeyValueStorage vehicleInfo success";
        m_kvsHandle = openResult.Value();
    }
    else
    {
        const auto openErmsg = openResult.Error().Message();      /*PRQA S 2325 EOF*/
        m_logger.LogError() << "Failed to open key-value-storage due to: "
                            << openErmsg.data();
        // recovery data
        const auto recoverResult = RecoverKeyValueStorage(instSpec);
        if (!(recoverResult.HasValue())) { /*PRQA S 3145 EOF*/
            //  If Persistency is not able to recover using the redundancy, it shall report kValidationFailed
            const auto recoverErmsg = recoverResult.Error().Message();
            m_logger.LogError() << "Failed to recovery key-value-storage due to: "
                                << recoverErmsg.data();

            const auto resetResult = ResetKeyValueStorage(instSpec);
            if (!(resetResult.HasValue())) {
                const auto resetErmsg = resetResult.Error().Message();
                m_logger.LogError() << "Failed to reset key-value-storage due to: "
                                    << resetErmsg.data();
                return -1;
            }
        }
        m_logger.LogInfo() << "vehicleInfo recovery complete";
        const auto openResult2 = OpenKeyValueStorage(instSpec);
        if (openResult2.HasValue())
        {
            m_kvsHandle = openResult2.Value();
        }else
        {
            m_logger.LogError() << "after recover, failed to open key-value-storage due to: "
                            << openErmsg.data();
            return -1;
        }

    }

    variantIncHandler::getInstance().registDataCallback(std::bind(&ComVariantServer::eincDataHandler, this,  std::placeholders::_1));

    std::ignore = getMcuInfo();

    std::ignore = initUpdateInfo();

    std::ignore = this->OfferService();
    return 0;
}

int32_t ComVariantServer::Run()
{
    // logging has been done for method Run()
    m_logger.LogInfo() << "[ComVariantServer] Run(): Method called";

    // start thread
    if (m_thread.joinable() == false)
    {
        m_thread = std::thread(&ComVariantServer::ThreadTx, this, std::move(m_promise.get_future()));
        m_logger.LogInfo() << "[ComVariantServer] Run(): ThreadTx created";
    }
/*
    if(m_timer_thread.joinable() == false)
    {
        m_timer_thread = std::thread(&ComVariantServer::ThreadTimer, this, std::move(m_timerRunning.get_future()));
        m_logger.LogInfo() << "[ComVariantServer] Run(): ThreadTimer created";
    }
*/
    return 0;
}

int32_t ComVariantServer::Shutdown()
{
    // logging has been done for method Shutdown()
    m_logger.LogInfo() << "[ComVariantServer] Shutdown(): Method called";

    // Stop offer server
    m_logger.LogInfo() << "[ComVariantServer] Shutdown(): Stop offering Service";
    this->StopOfferService();

    // cancel
    // join thread // Wait for shutdown
    // check if thread was already started, otherwise do nothing
    //#todo: add reason for shutdown
    m_logger.LogInfo() << "[ComVariantServer] Shutdown(): Thread successfully Joined";
    if (m_thread.joinable() == true)
    {
        m_promise.set_value(1U);    // will cause MISRA errors
        m_thread.join();
    }
    // if(m_timer_thread.joinable())
    // {
    //     m_timerRunning.set_value(1U);
    //     m_timer_thread.join();
    // }
    return 0;
}

/**
 * Transmit thread
 */
void ComVariantServer::ThreadTx(std::future<std::int32_t> &&future)    // TODO: MISRA A8-4-8
{
    std::ignore = pthread_setname_np(pthread_self(),"ThreadTx");
    while (true)
    {
        // Get a timestamp for the beginning of this iteration
        const auto start = std::chrono::high_resolution_clock::now();
        if (future.wait_until(start + std::chrono::milliseconds(1000)) == std::future_status::ready)
        {
            m_logger.LogInfo() << "[ComVariantServer] ThreadTx(): reason for stopping: " << future.get();
            break;
        }

        // publishBuildInfo();
    }

    m_logger.LogInfo() << "[ComVariantServer] ThreadTx(): Event tx thread stopping...";
}

/*
void ComVariantServer::ThreadTimer(std::future<std::int32_t> &&future)
{
    pthread_setname_np(pthread_self(),"ThreadTimer");
    while(true)
    {
        if(m_kvsHandle)
        {
            m_kvsHandle->SyncToStorage();
        }

        auto start{std::chrono::high_resolution_clock::now()};

        if (future.wait_until(start + std::chrono::milliseconds(2000)) == std::future_status::ready)
        {
            m_logger.LogInfo() << "[ComVariantServer] ThreadTimer(): reason for stopping: " << future.get();
            break;
        }
    }
    m_logger.LogInfo() << "[ComVariantServer] Threadtimer(): Event timer thread stopping...";
}
*/
int32_t ComVariantServer::initUpdateInfo()
{
    //handle for update info
    const auto openResult = OpenKeyValueStorage(InstanceSpecifier("updateInfo"));
    if (openResult.HasValue())
    {
        m_kvsUpdateHandle = openResult.Value();
    }
    else
    {
        const auto openErmsg = openResult.Error().Message();
        m_logger.LogError() << "Failed to open updateInfo due to: "
                            << openErmsg.data();
        // recovery data
        const auto recoverResult = RecoverKeyValueStorage(InstanceSpecifier("updateInfo"));
        if (!(recoverResult.HasValue())) {
            //  If Persistency is not able to recover using the redundancy, it shall report kValidationFailed
            const auto recoverErmsg = recoverResult.Error().Message();
            m_logger.LogError() << "Failed to recovery updateInfo due to: "
                                << recoverErmsg.data();

            const auto resetResult = ResetKeyValueStorage(InstanceSpecifier("updateInfo"));
            if (!(resetResult.HasValue())) {
                const auto resetErmsg = resetResult.Error().Message();
                m_logger.LogError() << "Failed to reset updateInfo due to: "
                                    << resetErmsg.data();
                return -1;
            }
        }
        m_logger.LogInfo() << "updateInfo recovery complete";
        const auto openResult2 = OpenKeyValueStorage(InstanceSpecifier("updateInfo"));
        if (openResult2.HasValue())
        {
            m_kvsUpdateHandle = openResult2.Value();
        }else
        {
            m_logger.LogError() << "after recover, failed to open key-value-storage due to: "
                            << openErmsg.data();
            return -1;
        }
    }

    //static value from buildInfo
    if(bootchainType::BOOTCHAIN_TYPEA == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "A_softwareVersionNumber", m_HeadUnit.getSocVersion());
        std::ignore = setStringToKV("updateInfo", "A_supplierIdentifier", m_HeadUnit.getSystemSupplierIdentifier());
    }else if(bootchainType::BOOTCHAIN_TYPEB == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "B_softwareVersionNumber", m_HeadUnit.getSocVersion());
        std::ignore = setStringToKV("updateInfo", "B_supplierIdentifier", m_HeadUnit.getSystemSupplierIdentifier());
    }    /*PRQA S 4070 EOF*/
    else
    {
        // Do nothing  qacpp-6.2.0:4070
    }
    return 0;
}

int32_t ComVariantServer::getMcuInfo()
{
    const std::vector<uint8_t> req{REQ_SINGLE, 0, BOARD_ID};
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, MASTER_MCU, BOARD_ID, req, wave3::einc::CHAN_NAME_SYSTEM_INFO); //master mcu
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, SLAVE_MCU, BOARD_ID, req, wave3::einc::CHAN_NAME_SYSTEM_INFO); //slave mcu

    const std::vector<uint8_t> req2{REQ_SINGLE, 0, BOOTLOADER_ID};
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, MASTER_MCU, BOOTLOADER_ID, req2, wave3::einc::CHAN_NAME_SYSTEM_INFO); //master mcu
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, SLAVE_MCU,  BOOTLOADER_ID, req2, wave3::einc::CHAN_NAME_SYSTEM_INFO); //slave mcu

    const std::vector<uint8_t> req3{REQ_SINGLE, 0, MCU_SW_VER};
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, MASTER_MCU, MCU_SW_VER, req3, wave3::einc::CHAN_NAME_SYSTEM_INFO); //master mcu
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, SLAVE_MCU, MCU_SW_VER, req3, wave3::einc::CHAN_NAME_SYSTEM_INFO); //slave mcu

    const std::vector<uint8_t> req4{REQ_SINGLE, 0, PCBA_DMC};
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, MASTER_MCU, PCBA_DMC, req4, wave3::einc::CHAN_NAME_SYSTEM_INFO); //master mcu
    std::ignore = variantIncHandler::getInstance().sendIncMsg(true, SLAVE_MCU, PCBA_DMC, req4, wave3::einc::CHAN_NAME_SYSTEM_INFO); //slave mcu
    return 0;
}

int32_t ComVariantServer::getStringFromKV(const string& module, const string& key, string& value)
{
    ara::per::SharedHandle<ara::per::KeyValueStorage> handle;
    if("vehicleInfo" == module)
    {
        m_logger.LogInfo() << "[ComPsisServer] getStringFromKV, handle is vehicleInfo";
        handle = m_kvsHandle;
    }else if("updateInfo" == module)
    {
        m_logger.LogInfo() << "[ComPsisServer] getStringFromKV, handle is updateInfo";
        handle = m_kvsUpdateHandle;
    }
    else
    {
        m_logger.LogError() << "[ComVariantServer] invalid module: " << module;
        return -1;
    }
    if(!(bool)handle)  /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
    {
        m_logger.LogError() << "[ComVariantServer] invalid handle. ";
        return -1;
    }
    const auto hasKeyResult = handle->KeyExists(key);
    if (hasKeyResult.HasValue() && hasKeyResult.Value())
    {
        const auto getValueResult = handle->GetValue<ara::core::String>(
                    ara::core::StringView(key.c_str()));
        if (getValueResult)
        {
            value = getValueResult.Value().c_str();
            m_logger.LogInfo() << "[ComVariantServer] key: " << key << ", data: " << value;
            return 0;
        }
        else
        {
            // Error! Value not retrieved
            m_logger.LogWarn() << "[ComVariantServer] Failed to retrieve value of key " << key
                                << ", reason:" << getValueResult.Error().Message();
        }
    }else
    {
        m_logger.LogWarn() << "[ComVariantServer] key not exist: " << key;
    }
    return -1;
}

int32_t ComVariantServer::setStringToKV(const string& module, const string& key, const string& value)
{
    ara::per::SharedHandle<ara::per::KeyValueStorage> handle;
    if("vehicleInfo" == module)
    {
        handle = m_kvsHandle;
    }else if("updateInfo" == module)
    {
        handle = m_kvsUpdateHandle;
    }
    else
    {
        m_logger.LogError() << "[ComVariantServer] setStringToKV: invalid module: " << module;
        return -1;
    }
    if(!(bool)handle)
    {
        m_logger.LogError() << "[ComVariantServer] invalid handle. ";
        return -1;
    }
    const std::lock_guard<std::mutex> guard(mymutex);
    const auto setResult = handle->SetValue<ara::core::String>(key, value);
    if (setResult)
    {
        m_logger.LogDebug() << "[ComVariantServer] set " << key << ": " << value << " success";
        std::ignore = handle->SyncToStorage();
        return 0;
    }
    else
    {
        m_logger.LogDebug() << "[ComVariantServer] set " << key << ": " << value << " fail, reason: "
                            << setResult.Error().Message().data();
        return -1;
    }
}

ara::core::Future<OutputGetSysInfo> ComVariantServer::GetSysInfo(void)
{
    struct SysInfo sys_info;

    sys_info.socBoardId = m_socBoardid;
    sys_info.mcuBoardId = m_mcuBoardid;
    sys_info.socVersion = m_HeadUnit.getSocVersion();
    sys_info.mcuVersion = m_mcuSoftwareVersion;

    sys_info.manufacturerLogisticSoftwarePartNumber = m_HeadUnit.getLogisticSoftwarePartNum();
    sys_info.manufacturerEcuSoftwareVersionNumber = m_HeadUnit.getManufactureEcuSoftwareVer();
    sys_info.systemSupplierIdentifier = m_HeadUnit.getSystemSupplierIdentifier();
    // sys_info.bootloaderVersion = m_bootloaderid; //win
    sys_info.bootloaderVersion = "00.01.00";        //J6
    sys_info.bootloaderVersion_slave = m_bootloaderid_slave;
    sys_info.hardwareNumber = getMappedHwVersion();
    sys_info.pcba_dmc = m_PCBA_DMC;

    sys_info.mcuBoardId_slave = m_mcuBoardid_slave;
    sys_info.mcuVersion_slave = m_mcuSoftwareVersion_slave;
    sys_info.pcba_dmc_slave = m_PCBA_DMC_slave;
    sys_info.socVariant = m_HeadUnit.getSocVariant();
    sys_info.versionHDMap = m_HeadUnit.getHDMapVersion();
    sys_info.internalBuildId = m_HeadUnit.getInternalBuild();

    ara::core::Promise<OutputGetSysInfo> promise;
    struct OutputGetSysInfo res;
    res.sysinfo = sys_info;
    promise.set_value(res);

    return promise.get_future();
}

#if 0
void ComVariantServer::publishBuildInfo()
{
    // allocate memory for event object
    auto allocate_result = this->SysInfoEvent.Allocate();
    auto l_topic = std::move(allocate_result).Value();
    // add value to event object

    l_topic->socVersion = "master_wave3_11_10"; // TODO:
    std::ignore = this->SysInfoEvent.Send(std::move(l_topic));
    m_logger.LogInfo() << "[ComVariantServer] sendData(): Method end"
                       << "master_wave3_11_07";
}
#endif


void ComVariantServer::stringToVector(const std::string& hexString, uint8_vec &outVec) {
    if (hexString.length() % 2 != 0) {
        m_logger.LogError() << "Invalid string length.";
    }
    for (size_t i = 0; i < hexString.length(); i += 2) {
        std::string byteString = hexString.substr(i, 2);
        uint8_t byte = (uint8_t)std::stoi(byteString,nullptr, 16) ;
        outVec.push_back(byte);
    }
}

ara::core::Future<OutputGetByDID> ComVariantServer::GetByDID(const string DID)
{
    ara::core::Promise<OutputGetByDID> promise;
    struct OutputGetByDID res;
    UNION_Type value;

    auto didType = mapDIDDomain.find(DID);
    switch (didType->second)
    {
    case DIDDomainType::DOMAIN_BUILDINFO:
        {
            // todo 
        }
        break;
    case DIDDomainType::DOMAIN_KV:
        {
            uint8_vec valueVec;
            string valueString = "0";  // Default value set to 0
            std::ignore = getStringFromKV("vehicleInfo", DID, valueString);
            if(valueString.substr(0,6) == "U8VEC-")
            {
                std::string tmpStdString{valueString.substr(6).c_str()};
                stringToVector(tmpStdString, valueVec);
                value  = valueVec;
            }
            else
            {
                value = valueString;
            }
        }
        break;
    case DIDDomainType::DOMAIN_MCU:
        {
            // todo 
        }
        break;
    case DIDDomainType::DOMAIN_FIXVALUE:
        {
            value = mapFixValueDIDBuffer.find(DID)->second;
        }
        break;
    default:
        {
            value = "";
            m_logger.LogError() << "Unknow Input DID : " << DID;
        }
        break;
    }
    res.dataUnion = value;
    promise.set_value(res);
    return promise.get_future();
}



ara::core::Future<OutputSetByDID> ComVariantServer::SetByDID(const string DID, UNION_Type input0)  /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
    ara::core::Promise<OutputSetByDID> promise;
    struct OutputSetByDID res;
    SysInfoResult ret = SysInfoResult::kSuccess;

    auto didType = mapDIDDomain.find(DID);
    switch (didType->second)
    {
    case DIDDomainType::DOMAIN_KV:
        {
            string toSetValue;
            auto u8vecDataPtr = ara::core::get_if<uint8_vec>(&input0);
            auto stringDataPtr = ara::core::get_if<string>(&input0);

            if(u8vecDataPtr)
            {
                // input is string
                std::ostringstream oss;
                for (uint8_t byte : *(u8vecDataPtr)) {
                    oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(byte);
                }
                toSetValue = "U8VEC-" + oss.str();
            }
            else if(stringDataPtr)
            {
                toSetValue = *stringDataPtr;
            }
            else
            {
                ret = SysInfoResult::kUnKnown;
                m_logger.LogError() << "Unknow Input Data type(uint8_vec | string) .";
            }

            if(ret != SysInfoResult::kUnKnown)
            {
                if(0 == setStringToKV("vehicleInfo", DID, toSetValue))
                {
                    ret = SysInfoResult::kSuccess;
                }
                else
                {
                    ret = SysInfoResult::kUnKnown;
                }
            }
            else
            {}
        }
        break;
    case DIDDomainType::DOMAIN_MCU:
        {
            // todo 
        }
        break;
    default:
        {
            ret = SysInfoResult::kUnKnown;
            m_logger.LogError() << "Unable to Set for DID : " << DID;
        }
        break;
    }
    
    
    res.result = ret;
    promise.set_value(res);
    return promise.get_future();
}


ara::core::Future<OutputGetSparePartNumber> ComVariantServer::GetSparePartNumber(void)
{
    ara::core::Promise<OutputGetSparePartNumber> promise;
    struct OutputGetSparePartNumber res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "sparePartNumber", value);
    res.sparePartNumber = value;
    promise.set_value(res);
    return promise.get_future();
}
ara::core::Future<OutputSetSparePartNumber> ComVariantServer::SetSparePartNumber(const string input0)  /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
{
    ara::core::Promise<OutputSetSparePartNumber> promise;
    struct OutputSetSparePartNumber res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "sparePartNumber", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }
    res.result = ret;
    promise.set_value(res);

    if(bootchainType::BOOTCHAIN_TYPEA == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "A_sparePartNumber", input0);
    }else if(bootchainType::BOOTCHAIN_TYPEB == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "B_sparePartNumber", input0);
    }
    else
    {
        // Do nothing
    }
    return promise.get_future();
}

ara::core::Future<OutputGetSoftwarePartNumber> ComVariantServer::GetSoftwarePartNumber(void)
{
    ara::core::Promise<OutputGetSoftwarePartNumber> promise;
    struct OutputGetSoftwarePartNumber res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "softwarePartNumber", value);
    res.softwarePartNumber = value;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputSetSoftwarePartNumber> ComVariantServer::SetSoftwarePartNumber(const string input0)
{
    ara::core::Promise<OutputSetSoftwarePartNumber> promise;
    struct OutputSetSoftwarePartNumber res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "softwarePartNumber", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }
    res.result = ret;
    promise.set_value(res);

    return promise.get_future();
}
ara::core::Future<OutputGetEcuSerialNumber> ComVariantServer::GetEcuSerialNumber(void)
{
    ara::core::Promise<OutputGetEcuSerialNumber> promise;
    struct OutputGetEcuSerialNumber res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "ecuSerialNumber", value);
    res.ecuSerialNumber = value;
    promise.set_value(res);
    return promise.get_future();
}
ara::core::Future<OutputSetEcuSerialNumber> ComVariantServer::SetEcuSerialNumber(const string input0)
{
    ara::core::Promise<OutputSetEcuSerialNumber> promise;
    struct OutputSetEcuSerialNumber res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "ecuSerialNumber", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }

    std::ofstream ofs(m_sn_backupFile);
    if(ofs.is_open())
    {
        ofs << input0;
        ofs.close();
    }

    res.result = ret;
    promise.set_value(res);

    if(bootchainType::BOOTCHAIN_TYPEA == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "A_ecuSerialNumber", input0);
    }else if(bootchainType::BOOTCHAIN_TYPEB == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "B_ecuSerialNumber", input0);
    }
    else
    {
        // Do nothing 
    }

    return promise.get_future();
}
ara::core::Future<OutputGetVinDataIdentifier> ComVariantServer::GetVinDataIdentifier(void)
{
    ara::core::Promise<OutputGetVinDataIdentifier> promise;
    struct OutputGetVinDataIdentifier res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "vinDataIdentifier", value);
    res.vinDataIdentifier = value;
    promise.set_value(res);
    return promise.get_future();
}
ara::core::Future<OutputSetVinDataIdentifier> ComVariantServer::SetVinDataIdentifier(const string input0)
{
    ara::core::Promise<OutputSetVinDataIdentifier> promise;
    struct OutputSetVinDataIdentifier res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "vinDataIdentifier", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }

    std::ofstream ofs(m_vin_backupFile);
    if(ofs.is_open())
    {
        ofs << input0;
        ofs.close();
    }

    res.result = ret;
    promise.set_value(res);

    return promise.get_future();
}

ara::core::Future<OutputGetProductPartNumber> ComVariantServer::GetProductPartNumber(void)
{
    ara::core::Promise<OutputGetProductPartNumber> promise;
    struct OutputGetProductPartNumber res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "productPartNumber", value);
    res.productPartNumber = value;
    promise.set_value(res);
    return promise.get_future();
}
ara::core::Future<OutputSetProductPartNumber> ComVariantServer::SetProductPartNumber(const string input0)
{
    ara::core::Promise<OutputSetProductPartNumber> promise;
    struct OutputSetProductPartNumber res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "productPartNumber", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }
    res.result = ret;
    promise.set_value(res);

    return promise.get_future();
}

ara::core::Future<OutputGetProductSerialNumber> ComVariantServer::GetProductSerialNumber(void)
{
    ara::core::Promise<OutputGetProductSerialNumber> promise;
    struct OutputGetProductSerialNumber res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "productSerialNumber", value);
    res.productSerialNumber = value;
    promise.set_value(res);
    return promise.get_future();
}
ara::core::Future<OutputSetProductSerialNumber> ComVariantServer::SetProductSerialNumber(const string input0)
{
    ara::core::Promise<OutputSetProductSerialNumber> promise;
    struct OutputSetProductSerialNumber res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "productSerialNumber", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }
    res.result = ret;
    promise.set_value(res);

    return promise.get_future();
}

ara::core::Future<OutputGetHardwareNumber> ComVariantServer::GetHardwareNumber(void)
{
    ara::core::Promise<OutputGetHardwareNumber> promise;
    struct OutputGetHardwareNumber res;
    string value;
    std::ignore = getStringFromKV("vehicleInfo", "hardwareNumber", value);
    res.hardwareNumber = value;
    promise.set_value(res);
    return promise.get_future();
}

ara::core::Future<OutputSetHardwareNumber> ComVariantServer::SetHardwareNumber(const string input0)
{
    ara::core::Promise<OutputSetHardwareNumber> promise;
    struct OutputSetHardwareNumber res;
    SysInfoResult ret = SysInfoResult::kSuccess;
    if(0 == setStringToKV("vehicleInfo", "hardwareNumber", input0))
    {
        ret = SysInfoResult::kSuccess;
    }else
    {
        ret = SysInfoResult::kUnKnown;
    }
    res.result = ret;
    promise.set_value(res);
    if(bootchainType::BOOTCHAIN_TYPEA == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "A_hardwareNumber", input0);
    }else if(bootchainType::BOOTCHAIN_TYPEB == m_bootchainType)
    {
        std::ignore = setStringToKV("updateInfo", "B_hardwareNumber", input0);
    }
    else
    {
        // Do nothing 
    }
    return promise.get_future();
}
/*PRQA S 2755 EOF #RB_DEVIATION_PJ-W3_qacpp_2755*/
ara::core::Future<OutputGetUpdateInfo> ComVariantServer::GetUpdateInfo(void)
{
    ara::core::Promise<OutputGetUpdateInfo> promise;
    struct OutputGetUpdateInfo res;
    if(bootchainType::BOOTCHAIN_TYPEA == m_bootchainType)
    {
        std::ignore = getStringFromKV("updateInfo", "A_sparePartNumber",       res.updateInfo.Active_sparePartNumber);
        std::ignore = getStringFromKV("updateInfo", "A_ecuSerialNumber",       res.updateInfo.Active_ecuSerialNumber);
        std::ignore = getStringFromKV("updateInfo", "A_softwareVersionNumber", res.updateInfo.Active_softwareVersionNumber);
        std::ignore = getStringFromKV("updateInfo", "A_hardwareNumber",        res.updateInfo.Active_hardwareNumber);
        std::ignore = getStringFromKV("updateInfo", "A_supplierIdentifier",    res.updateInfo.Active_supplierIdentifier);

        std::ignore = getStringFromKV("updateInfo", "B_sparePartNumber",       res.updateInfo.Inactive_sparePartNumber);
        std::ignore = getStringFromKV("updateInfo", "B_ecuSerialNumber",       res.updateInfo.Inactive_ecuSerialNumber);
        std::ignore = getStringFromKV("updateInfo", "B_softwareVersionNumber", res.updateInfo.Inactive_softwareVersionNumber);
        std::ignore = getStringFromKV("updateInfo", "B_hardwareNumber",        res.updateInfo.Inactive_hardwareNumber);
        std::ignore = getStringFromKV("updateInfo", "B_supplierIdentifier",    res.updateInfo.Inactive_supplierIdentifier);
    }else if(bootchainType::BOOTCHAIN_TYPEB == m_bootchainType)
    {
        std::ignore = getStringFromKV("updateInfo", "B_sparePartNumber",       res.updateInfo.Active_sparePartNumber);
        std::ignore = getStringFromKV("updateInfo", "B_ecuSerialNumber",       res.updateInfo.Active_ecuSerialNumber);
        std::ignore = getStringFromKV("updateInfo", "B_softwareVersionNumber", res.updateInfo.Active_softwareVersionNumber);
        std::ignore = getStringFromKV("updateInfo", "B_hardwareNumber",        res.updateInfo.Active_hardwareNumber);
        std::ignore = getStringFromKV("updateInfo", "B_supplierIdentifier",    res.updateInfo.Active_supplierIdentifier);

        std::ignore = getStringFromKV("updateInfo", "A_sparePartNumber",       res.updateInfo.Inactive_sparePartNumber);
        std::ignore = getStringFromKV("updateInfo", "A_ecuSerialNumber",       res.updateInfo.Inactive_ecuSerialNumber);
        std::ignore = getStringFromKV("updateInfo", "A_softwareVersionNumber", res.updateInfo.Inactive_softwareVersionNumber);
        std::ignore = getStringFromKV("updateInfo", "A_hardwareNumber",        res.updateInfo.Inactive_hardwareNumber);
        std::ignore = getStringFromKV("updateInfo", "A_supplierIdentifier",    res.updateInfo.Inactive_supplierIdentifier);
    }
    else
    {
        // Do thing 
    }
    promise.set_value(res);
    return promise.get_future();
}
/*PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803*/
/*PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008*/
//ref: https://inside-docupedia.bosch.com/confluence/display/wave3/Variant+einc+interface
void ComVariantServer::eincDataHandler(IncData data)
{
    m_logger.LogInfo() << "variantServer: get einc data";
    if(data.msg_data[0] != RET_SUCCESS)
    {
        m_logger.LogError() << "error return code " << data.msg_data[0];
        return;
    }
    switch(data.msg_id)
    {
        case BOARD_ID:
        {
            if(1+BOARD_ID_SIZE != data.msg_data.size())
            {
                m_logger.LogError() << "error receive board id";
                return;
            }else
            {
                /*PRQA S 2176 EOF #RB_DEVIATION_PJ-W3_qacpp_2176*/
                using UInt32ByteUnion = union {
                    uint32_t val;
                    uint8_t a[4];
                };
                UInt32ByteUnion u;
                u.a[0] = data.msg_data[1];
                u.a[1] = data.msg_data[2];
                u.a[2] = data.msg_data[3];
                u.a[3] = 0;
                if(MASTER_MCU == data.origin)
                {
                    m_mcuBoardid = u.val;
                    m_logger.LogInfo() << "get master mcu board id " << m_mcuBoardid;
                }else if(SLAVE_MCU == data.origin)
                {
                    m_mcuBoardid_slave = u.val;
                    m_logger.LogInfo() << "get slave mcu board id " << m_mcuBoardid_slave;
                }else
                {
                    m_logger.LogError() << "unknow origin for board id";
                }
            }
            break;
        }

        case BOOTLOADER_ID:
        {
            if(1+BOOTLOADER_ID_SIZE != data.msg_data.size())
            {
                m_logger.LogError() << "error receive bootloader identity";
                return;
            }else
            {
                if(MASTER_MCU == data.origin)
                {
                    std::ignore = m_bootloaderid.assign(&data.msg_data[1], &data.msg_data[BOOTLOADER_ID_SIZE+1]);
                    m_logger.LogInfo() << "get master bootloader id: " << m_bootloaderid;
                }else if(SLAVE_MCU == data.origin)
                {
                    std::ignore = m_bootloaderid_slave.assign(&data.msg_data[1], &data.msg_data[BOOTLOADER_ID_SIZE+1]);
                    m_logger.LogInfo() << "get slave bootloader id: " << m_bootloaderid_slave;
                }else
                {
                    m_logger.LogError() << "unknown orin for bootloarder version";
                }
            }
            break;
        }
        case MCU_SW_VER:
        {
            if(data.msg_data.size() > 1 + MCU_SW_VER_SIZE)
            {
                m_logger.LogError() << "error receive mcu software version";
                return;
            }else
            {
                if(MASTER_MCU == data.origin)
                {
                    std::ignore = m_mcuSoftwareVersion.assign(data.msg_data.begin()+1, data.msg_data.end());
                    m_logger.LogInfo() << "get master mcu software version: " << m_mcuSoftwareVersion;
                }else if(SLAVE_MCU == data.origin)
                {
                    std::ignore = m_mcuSoftwareVersion_slave.assign(data.msg_data.begin()+1, data.msg_data.end());
                    m_logger.LogInfo() << "get slave mcu software version: " << m_mcuSoftwareVersion_slave;
                }else
                {
                    m_logger.LogError() << "unknown orin for mcu version";
                }
            }
            break;
        }
        case PCBA_DMC:
        {
            if(1+PCBA_DMC_SIZE != data.msg_data.size())
            {
                m_logger.LogError() << "error receive mcu PCBA_DMC";
                return;
            }else
            {
                if(MASTER_MCU == data.origin)
                {
                    std::ignore = m_PCBA_DMC.assign(&data.msg_data[1], &data.msg_data[PCBA_DMC_SIZE+1]);
                    m_logger.LogInfo() << "get master mcu PCBA_DMC: " << m_PCBA_DMC;
                }else if(SLAVE_MCU == data.origin)
                {
                    std::ignore = m_PCBA_DMC_slave.assign(&data.msg_data[1], &data.msg_data[PCBA_DMC_SIZE+1]);
                    m_logger.LogInfo() << "get slave mcu PCBA_DMC: " << m_PCBA_DMC_slave;
                }else
                {
                    m_logger.LogError() << "unknown orin for mcu PCBA_DMC";
                }
            }
            break;
        }
        default:
        {
            m_logger.LogDebug() << "ComVariantServer skip msg_id: " << data.msg_id;
            break;
        }
    }

}

void ComVariantServer::RecoverData()
{
    //recover vin
    std::string vin;
    std::ifstream ifs_vin(m_vin_backupFile);
    if(ifs_vin.is_open())
    {
        std::ignore = std::getline(ifs_vin, vin);
        if(!vin.empty())
        {
            std::ignore = setStringToKV("vehicleInfo", "vinDataIdentifier", vin);
        }
        ifs_vin.close();
    }
    //recover sn
    std::string sn;
    std::ifstream ifs_sn(m_sn_backupFile);
    if(ifs_sn.is_open())
    {
        std::ignore = std::getline(ifs_sn, sn);
        if(!sn.empty())
        {
            std::ignore = setStringToKV("vehicleInfo", "ecuSerialNumber", sn);
        }
        ifs_sn.close();
    }
}
std::string ComVariantServer::getMappedHwVersion()
{
#if defined(WAVE3_3P) || defined(WAVE3_2)
    m_logger.LogInfo() << "getMappedHwVersion, soc Boardid is: " << m_socBoardid
                        << "mcu Boardid is :" << m_mcuBoardid;
    if(0x22080 == m_socBoardid &&
       0x22080 == m_mcuBoardid)
    {
        return "0.0.1";
    }else if(0x22100 == m_socBoardid &&
       0x22100 == m_mcuBoardid)
    {
        return "0.0.2";
    }else
    {
        return "0.0.0";
    }
#else
    m_logger.LogInfo() << "getMappedHwVersion, soc Boardid is: " << m_socBoardid
                        << "mcu Boardid is :" << m_mcuBoardid_slave;
    if(0x22480 == m_socBoardid &&
       0x22480 == m_mcuBoardid_slave)
    {
        return "0.0.1";
    }else if(0x22500 == m_socBoardid &&
       0x22500 == m_mcuBoardid_slave)
    {
        return "0.0.2";
    }else
    {
        return "0.0.0";
    }
#endif
}

}    // namespace vrte
}    // namespace rb
