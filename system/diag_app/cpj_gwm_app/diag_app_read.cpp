#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <ara/diag/generic_data_identifier.h>   /*PRQA S 1012 ++*/
#include <iostream>
#include <cstdint>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <memory>
#include <thread>
#include <chrono>
#include <exception>

// using diagapp::SID_READ_DID;
// using diagapp::POS_RESP_READ_DID;
// using diagapp::ARRAY_INDEX_0;
// using diagapp::MAX_RESP_BUFFER_SIZE;

namespace diagapp {

namespace {

constexpr const char* OTA_DB_PATH = "/ota/bsw/persist/ota.db";
constexpr const char* REBOOT_GAP_FILE_PATH = "/ota/bsw/persist/reboot_gap";

// Minimal JSON key lookup: finds "key":value in the ota.db JSON file.
// Supports integer values (stored as 0 or 1 for booleans).
int readJsonIntFlag(const char* filePath, const std::string& key, int defaultValue)
{
    std::ifstream f(filePath);
    if (!f.is_open()) {
        return defaultValue;
    }
    // Search for "key" : value pattern
    const std::string searchKey = "\"" + key + "\"";
    std::string line;
    while (std::getline(f, line)) {
        const auto pos = line.find(searchKey);
        if (pos == std::string::npos) {
            continue;
        }
        // Find the colon after the key
        const auto colonPos = line.find(':', pos + searchKey.size());
        if (colonPos == std::string::npos) {
            continue;
        }
        // Extract the numeric value after the colon
        std::string valStr;
        for (auto i = colonPos + 1U; i < line.size(); ++i) {
            const char c = line[i];
            if ((c >= '0') && (c <= '9')) {
                valStr += c;
            } else if (!valStr.empty()) {
                break;
            } else {
                // No action needed for non-digit when valStr is still empty
            }
        }
        if (!valStr.empty()) {
            return std::stoi(valStr);
        }
    }
    return defaultValue;
}

void writeJsonIntFlag(const char* filePath, const std::string& key, int value)
{
    // Read existing content
    std::string content;
    {
        std::ifstream f(filePath);
        if (f.is_open()) {
            content.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
        }
    }
    const std::string searchKey = "\"" + key + "\"";
    const auto pos = content.find(searchKey);
    if (pos != std::string::npos) {
        // Find colon
        const auto colonPos = content.find(':', pos + searchKey.size());
        if (colonPos != std::string::npos) {
            // Find start and end of existing value
            auto valStart = colonPos + 1U;
            while (valStart < content.size() && (content[valStart] == ' ' || content[valStart] == '\t')) {
                ++valStart;
            }
            auto valEnd = valStart;
            while (valEnd < content.size() && ((content[valEnd] >= '0' && content[valEnd] <= '9') || content[valEnd] == '-')) {
                ++valEnd;
            }
            content.replace(valStart, valEnd - valStart, std::to_string(value));
        }
    } else {
        // Key does not exist yet (e.g. RID 0x0208 not called yet). Insert it before the last '}'.
        const auto closeBrace = content.rfind('}');
        if (closeBrace != std::string::npos) {
            const std::string entry = ",\n    \"" + key + "\": " + std::to_string(value);
            content.insert(closeBrace, entry);
            std::cout << "[INFO] writeJsonIntFlag: key \"" << key << "\" created in " << filePath << std::endl;
        } else {
            // File is empty or not valid JSON -- create minimal JSON
            content = "{\n    \"" + key + "\": " + std::to_string(value) + "\n}\n";
            std::cout << "[INFO] writeJsonIntFlag: created new JSON with key \"" << key << "\" in " << filePath << std::endl;
        }
    }
    std::ofstream fout(filePath, std::ios::trunc);
    if (fout.is_open()) {
        fout << content;
    }
}

bool getInstallCompleted()
{
    return readJsonIntFlag(OTA_DB_PATH, "InstallCompletedFlagField", 0) != 0;
}

void setInstallCompleted(bool value)
{
    writeJsonIntFlag(OTA_DB_PATH, "InstallCompletedFlagField", value ? 1 : 0);
}

bool getInstallProgressRebootedFlag()
{
    return readJsonIntFlag(OTA_DB_PATH, "InstallProgressRebootedFlagField", 0) != 0;
}

void setInstallProgressRebootedFlag(bool value)
{
    writeJsonIntFlag(OTA_DB_PATH, "InstallProgressRebootedFlagField", value ? 1 : 0);
}

bool getInstallFirst97()
{
    return readJsonIntFlag(OTA_DB_PATH, "InstallFirst97FlagField", 0) != 0;
}

void setInstallFirst97(bool value)
{
    writeJsonIntFlag(OTA_DB_PATH, "InstallFirst97FlagField", value ? 1 : 0);
}

int readRebootGapFlag()
{
    std::ifstream f(REBOOT_GAP_FILE_PATH);
    int val = 0;
    if (f.is_open()) {
        f >> val;
    }
    return val;
}

void writeRebootGapFlag(int val)
{
    std::ofstream f(REBOOT_GAP_FILE_PATH, std::ios::trunc);
    if (f.is_open()) {
        f << val;
    }
}

} // anonymous namespace

TcpDisconnectApp::TcpDisconnectApp()
{
   std::cout << "reported kRunning" << std::endl;
   ara::exec::ExecutionClient exe_client;
   auto                       exec_status = exe_client.ReportExecutionState( ara::exec::ExecutionState::kRunning );
}

TcpDisconnectApp::~TcpDisconnectApp()
{
}

void TcpDisconnectApp::onServiceAvailable(
   ara::com::ServiceHandleContainer<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType> handles,
   ara::com::FindServiceHandle findHandle )
{
   if( handles.empty() )
   {
      std::cout << "DiagnosticConversation service not yet available" << std::endl;
      return;
   }

   std::lock_guard<std::mutex> lock( m_mutex );
   if( m_triggered )
   {
      return;  // Already triggered, ignore subsequent notifications
   }

   auto handle = handles.begin();
   auto iid    = ( *handle ).GetInstanceId().ToString();
   auto id     = ara::core::String( iid.data(), iid.size() );

   std::cout << "Service instance found via StartFindService callback:: id is " << id << std::endl;
   m_conversationProxy = std::make_unique<ara::diag::internal::proxy::DiagnosticConversationProxy>( *handle );
   m_conversationProxy->TcpDisconnect( m_clientAddress );
   m_triggered = true;
   m_cv.notify_one();
}

void TcpDisconnectApp::waitForServiceAndTrigger( uint16_t clientAddress )
{
   m_clientAddress = clientAddress;
   std::cout << "Registering for DiagnosticConversation service availability with clientAddress=0x"
             << std::hex << clientAddress << std::dec << std::endl;

   auto startResult = ara::diag::internal::proxy::DiagnosticConversationProxy::StartFindService(
      [this]( ara::com::ServiceHandleContainer<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType> handles,
              ara::com::FindServiceHandle findHandle )
      {
         onServiceAvailable( std::move( handles ), findHandle );
      },
      ara::com::InstanceIdentifier( "1" ) );

   if( !startResult )
   {
      std::cout << "StartFindService failed" << std::endl;
      return;
   }

   // Wait until the callback fires and triggers the disconnect.
   {
      std::unique_lock<std::mutex> lock( m_mutex );
      m_cv.wait( lock, [this]{ return m_triggered; } );
   }

   ara::diag::internal::proxy::DiagnosticConversationProxy::StopFindService( startResult.Value() );
   std::cout << "TcpDisconnect triggered successfully" << std::endl;
}
MyReadWrite::MyReadWrite(const ara::core::StringView& root_ctx) :
    DataIdentifier_MyPort(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/pMyPort"),
        {ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot, 
         ara::diag::ReentrancyType::kNot})
{
    std::cout << "[INFO] MyReadWrite constructor called" << std::endl;
}

ara::core::Future<DataIdentifier_MyPort::Output> MyReadWrite::Read(
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    // bool status = Read_ETH_Device_Status();
    

   DataIdentifier_MyPort::Output output;
  
    ara::core::Promise<DataIdentifier_MyPort::Output> promise;

    if (g_ipc_is_ready.load() == false) {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    
     const uint16_t did_to_request = MPU_DID;
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(did_to_request >> BITS_PER_BYTE));   
    request_msg.push_back(static_cast<uint8_t>(did_to_request & G_CONST_MASK_VALUE)); 

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const int result = ipc_request_response(request_msg, response_msg);


   

    
     if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID) {
        
        output.value = response_msg[ARRAY_INDEX_3]; 
        promise.set_value(output);
    } else {
       
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }
    
    
    return promise.get_future();
}

GwmReadWrite::GwmReadWrite(const ara::core::StringView& root_ctx) :
    ara::diag::GenericDataIdentifier(
        ara::core::InstanceSpecifier(
            ara::core::String(root_ctx) + "/diag_app_ApplicationComponent/PPortPrototype_DID_ReadWrite_Generic"))
{
    std::cout << "[INFO] GwmReadWrite constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> GwmReadWrite::Read(
    std::uint16_t data_identifier,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    // Response data of positive respone message

    // ara::diag::GenericDataIdentifier::OperationOutput output;
    // ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput> promise;


    switch (data_identifier)
    {
        case DID_SOFTWARE_INFORMATION_F1BC:
        case DID_HARDWARE_INFORMATION_F1BD:
        case DID_DIAGNOSTIC_SECURITY_AUTH_MODE_F1EF:
        case DID_VEHICLE_MANUFACTURER_SPARE_PART_NUMBER_F187:
        case DID_SYSTEM_SUPPLIER_IDENTIFIER_F18A:
        case DID_ECU_SERIAL_NUMBER_F18C:
        case DID_SYSTEM_SUPPLIER_HW_VERSION_NUMBER_F193:
        case DID_SYSTEM_SUPPLIER_SW_VERSION_NUMBER_F195:
        case DID_CAN_MATRIX_VERSION_F1A2:
        case DID_VEHICLE_IDENTIFICATION_NUMBER_F190:
        case DID_ECU_LEVEL_NETWORK_CONFIG_F1B1:
        case DID_VEHICLE_MANUFACTURER_SW_VERSION_F189:
        case DID_VEHICLE_MANUFACTURER_CALIBRATION_SW_VERSION_F1C0:
        case DID_VEHICLE_MANUFACTURER_BOOT_SW_VERSION_F1C1:
        case DID_UIN_F1C5:
        case DID_NODE_ADDRESS_F1B3:
        case DID_NAME_F1B5:
        case DID_TOOL_VERSION_F1B6:
        case DID_COMPID_1_F1B4:
        case DID_COMPID_2_F1B9:
        case DID_COMPID_3_F1BE:
        case DID_VEHICLE_MODEL_F112:
        {
            if (g_ipc_is_ready.load() == false) {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_READ_DID); // SID
            request_msg.push_back(static_cast<uint8_t>(data_identifier >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(data_identifier & G_CONST_MASK_VALUE));

            std::cout << "diag rx read data_identifier = " << data_identifier << std::endl;

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
            const int result = ipc_request_response(request_msg, response_msg);

            if (result > 0
                && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID
                && response_msg[ARRAY_INDEX_1] == static_cast<uint8_t>(data_identifier >> BITS_PER_BYTE)
                && response_msg[ARRAY_INDEX_2] == static_cast<uint8_t>(data_identifier & G_CONST_MASK_VALUE)) {
                // Variable-length DID payload: 0x62 + DID_H + DID_L + data...
                operationOutput.responseData.assign(response_msg.begin() + ARRAY_INDEX_3, response_msg.begin() + result);
                promise.set_value(operationOutput);
                std::cout << "MCU response data_identifier = 0x62 " << data_identifier << std::endl;
            } else {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                std::cout << "ipc_request_response:" << result << std::endl;
                std::cout << "MCU response data_identifier " << data_identifier << " NRC " << response_msg[ARRAY_INDEX_0]<< std::endl;
            }
            break;
        }
        case DID_INSTALLATION_PROGRESS_F1BA:
        {
            // Response format: 8 bytes
            // [0]=0x2A [1]=0x2F [2]=0x11 [3]=0x3A [4]=status [5]=progress [6]=0x2F [7]=0x2A
            // status: 0x00=success, 0x01=fail, 0x02=flashing, 0x03=no_flash_req
            // progress: 0x00-0x64 (0-100%), 0xFF=not available
            std::vector<uint8_t> data = {0x2A, 0x2F, 0x11, 0x3A, 0x03, 0xFF, 0x2F, 0x2A};
            bool needReboot = false;

            // Read real-time progress from shared file written by ota_app (/tmp = tmpfs, <0.1ms)
            uint8_t actualStatus = 0x03;
            uint8_t actualProgress = 0xFF;
            {
                std::ifstream pf("/tmp/ota_bsw_install_progress");
                if (pf.is_open()) {
                    int s = 0x03;
                    int p = 0xFF;
                    long long ts = 0;
                    if (pf >> s >> p >> ts) {
                        // Check staleness: if data is older than 120s, treat as stale
                        const long long now = static_cast<long long>(std::time(nullptr));
                        if ((now - ts) <= 120) {
                            actualStatus = static_cast<uint8_t>(s);
                            actualProgress = static_cast<uint8_t>(p);
                        } else {
                            std::cout << "[WARN] F1BA: Progress file stale (age="
                                      << (now - ts) << "s), using defaults" << std::endl;
                        }
                    }
                }
            }
            data[4] = actualStatus;
            data[5] = actualProgress;
            std::cout << "[INFO] F1BA: Read progress file, status=" << static_cast<int>(actualStatus)
                      << " progress=" << static_cast<int>(actualProgress) << std::endl;

            // Apply same state machine as ota_app diagdownloaddid.cpp
            if (getInstallCompleted()) {
                data[4] = 0x00;
                data[5] = 0x64;
                std::cout << "[INFO] F1BA: Install already completed, report 100%" << std::endl;
            } else if (getInstallProgressRebootedFlag()) {
                const int rebootGapVal = readRebootGapFlag();
                std::cout << "[INFO] F1BA: Rebooted, reboot_gap=" << rebootGapVal << std::endl;
                if (rebootGapVal >= 3) {
                    data[4] = 0x00;
                    data[5] = 0x64;
                    writeRebootGapFlag(0);
                    setInstallProgressRebootedFlag(false);
                    setInstallFirst97(false);
                    setInstallCompleted(true);
                    std::cout << "[INFO] F1BA: Second reboot done, report 100%, marked completed" << std::endl;
                } else {
                    data[4] = 0x02;
                    data[5] = 0x62;
                    std::cout << "[INFO] F1BA: First reboot done, report 98%" << std::endl;
                }
            } else if (actualProgress != 0xFF && actualProgress >= 0x64) {
                if (!getInstallFirst97()) {
                    data[4] = 0x02;
                    data[5] = 0x61;
                    setInstallFirst97(true);
                    std::cout << "[INFO] F1BA: First time >=100%, report 97%" << std::endl;
                } else {
                    data[4] = 0x02;
                    data[5] = 0x62;
                    setInstallProgressRebootedFlag(true);
                    writeRebootGapFlag(1);
                    needReboot = true;
                    std::cout << "[INFO] F1BA: Second time >=100%, report 98%, set reboot_gap=1, triggering reboot" << std::endl;
                }
            } else if (actualProgress != 0xFF && actualProgress >= 0x61) {
                data[4] = 0x02;
                data[5] = 0x61;
                std::cout << "[INFO] F1BA: Progress 97-99%, clamp to 97%" << std::endl;
            } else {
                std::cout << "[INFO] F1BA: Normal progress, report actual value: "
                          << static_cast<int>(actualProgress) << "%" << std::endl;
            }

            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);

            // Trigger system reboot after returning 98% (same as ota_app: sleep 3s then reboot)
            if (needReboot) {
                std::thread([](){
                (void) ara::Runtime::GetInstance( "/tcpDisconnectApp" );
                TcpDisconnectApp obj;

                std::this_thread::sleep_for( std::chrono::milliseconds( 200 ) );

                obj.waitForServiceAndTrigger( 0x1001 );

                std::this_thread::sleep_for( std::chrono::seconds( 2 ) );
                std::cout << "TcpDisconnect done" << std::endl;
                }).detach();

                std::thread([](){
                    std::this_thread::sleep_for(std::chrono::milliseconds(3500));
                    std::cout << "[INFO] F1BA: Executing system reboot now" << std::endl;
                    static_cast<void>(std::system("reboot")); // PRQA S 5031, 5368 # Intentional system reboot after OTA install
                }).detach();
            }
            break;
        }
        case DID_INSTALLATION_PROGRESS_OBD_F1AC:
        {
            // Response format: 8 bytes
            // [0]=0x2A [1]=0x2F [2]=0x11 [3]=0x3A [4]=status [5]=progress [6]=0x2F [7]=0x2A
            // status: 0x00=success, 0x01=fail, 0x02=flashing, 0x03=no_flash_req
            // progress: 0x00-0x64 (0-100%), 0xFF=not available
            std::vector<uint8_t> data = {0x03, 0xFF};
            bool needReboot = false;

            // Read real-time progress from shared file written by ota_app (/tmp = tmpfs, <0.1ms)
            uint8_t actualStatus = 0x03;
            uint8_t actualProgress = 0xFF;
            {
                std::ifstream pf("/tmp/ota_bsw_install_progress");
                if (pf.is_open()) {
                    int s = 0x03;
                    int p = 0xFF;
                    long long ts = 0;
                    if (pf >> s >> p >> ts) {
                        // Check staleness: if data is older than 120s, treat as stale
                        const long long now = static_cast<long long>(std::time(nullptr));
                        if ((now - ts) <= 120) {
                            actualStatus = static_cast<uint8_t>(s);
                            actualProgress = static_cast<uint8_t>(p);
                        } else {
                            std::cout << "[WARN] F1AC: Progress file stale (age="
                                      << (now - ts) << "s), using defaults" << std::endl;
                        }
                    }
                }
            }
            data[0] = actualStatus;
            data[1] = actualProgress;
            std::cout << "[INFO] F1AC: Read progress file, status=" << static_cast<int>(actualStatus)
                      << " progress=" << static_cast<int>(actualProgress) << std::endl;

            // Apply same state machine as ota_app diagdownloaddid.cpp
            if (getInstallCompleted()) {
                data[0] = 0x00;
                data[1] = 0x64;
                std::cout << "[INFO] F1AC: Install already completed, report 100%" << std::endl;
            } else if (getInstallProgressRebootedFlag()) {
                const int rebootGapVal = readRebootGapFlag();
                std::cout << "[INFO] F1AC: Rebooted, reboot_gap=" << rebootGapVal << std::endl;
                if (rebootGapVal >= 3) {
                    data[0] = 0x00;
                    data[1] = 0x64;
                    writeRebootGapFlag(0);
                    setInstallProgressRebootedFlag(false);
                    setInstallFirst97(false);
                    setInstallCompleted(true);
                    std::cout << "[INFO] F1AC: Second reboot done, report 100%, marked completed" << std::endl;
                } else {
                    data[0] = 0x02;
                    data[1] = 0x62;
                    std::cout << "[INFO] F1AC: First reboot done, report 98%" << std::endl;
                }
            } else if (actualProgress != 0xFF && actualProgress >= 0x64) {
                if (!getInstallFirst97()) {
                    data[0] = 0x02;
                    data[1] = 0x61;
                    setInstallFirst97(true);
                    std::cout << "[INFO] F1AC: First time >=100%, report 97%" << std::endl;
                } else {
                    data[0] = 0x02;
                    data[1] = 0x62;
                    setInstallProgressRebootedFlag(true);
                    writeRebootGapFlag(1);
                    needReboot = true;
                    std::cout << "[INFO] F1AC: Second time >=100%, report 98%, set reboot_gap=1, triggering reboot" << std::endl;
                }
            } else if (actualProgress != 0xFF && actualProgress >= 0x61) {
                data[0] = 0x02;
                data[1] = 0x61;
                std::cout << "[INFO] F1AC: Progress 97-99%, clamp to 97%" << std::endl;
            } else {
                std::cout << "[INFO] F1AC: Normal progress, report actual value: "
                          << static_cast<int>(actualProgress) << "%" << std::endl;
            }

            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);

            // Trigger system reboot after returning 98% (same as ota_app: sleep 3s then reboot)
            if (needReboot) {
				std::thread([](){
                (void) ara::Runtime::GetInstance( "/tcpDisconnectApp" );
                TcpDisconnectApp obj;

                std::this_thread::sleep_for( std::chrono::milliseconds( 200 ) );

                obj.waitForServiceAndTrigger( 0x1001 );

                std::this_thread::sleep_for( std::chrono::seconds( 2 ) );
                std::cout << "TcpDisconnect done" << std::endl;
                }).detach();

                std::thread([](){
                    std::this_thread::sleep_for(std::chrono::milliseconds(3500));
                    std::cout << "[INFO] F1AC: Executing system reboot now" << std::endl;
                    static_cast<void>(std::system("reboot")); // PRQA S 5031, 5368 # Intentional system reboot after OTA install
                }).detach();
            }
            break;
        }
        case DID_ECU_TYPE_F1D9:
        {
            std::vector<uint8_t> data(DID_LENGTH_F1D9);
            // GenericDataIdentifier::responseData carries DID payload only.
            data[ARRAY_INDEX_0] = 0x00;
            operationOutput.responseData.assign(data.begin(), data.end());
            promise.set_value(operationOutput);
            break;
        }
        default:
        {
            std::cout << "[INFO] Unsupported DID:" << std::hex << data_identifier << std::endl;
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            break;
        }
    }

    return promise.get_future();
}

ara::core::Future<void> GwmReadWrite::Write(
    std::uint16_t data_identifier,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<void> promise;
    std::cout << "[INFO] diag rx write data_identifier = 0x" << std::hex << data_identifier << std::endl;

    switch (data_identifier)
    {
        case DID_DIAGNOSTIC_SECURITY_AUTH_MODE_F1EF:
        case DID_VEHICLE_IDENTIFICATION_NUMBER_F190:
        case DID_ECU_LEVEL_NETWORK_CONFIG_F1B1:
        case DID_VEHICLE_MODEL_F112:
        {
            if (g_ipc_is_ready.load() == false)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            // Build 0x2E request: SID + DID_H + DID_L + data[]
            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_WRITE_DID);
            request_msg.push_back(static_cast<uint8_t>(data_identifier >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(data_identifier & G_CONST_MASK_VALUE));
            request_msg.insert(request_msg.end(), request_data.begin(), request_data.end());

            std::cout << "[INFO] Write DID 0x" << std::hex << data_identifier
                      << ", data length=" << std::dec << request_data.size() << std::endl;

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
            const int result = ipc_request_response(request_msg, response_msg);

            // Positive response: 0x6E + DID_H + DID_L
            if (result >= 3
                && response_msg[ARRAY_INDEX_0] == POS_RESP_WRITE_DID
                && response_msg[ARRAY_INDEX_1] == static_cast<uint8_t>(data_identifier >> BITS_PER_BYTE)
                && response_msg[ARRAY_INDEX_2] == static_cast<uint8_t>(data_identifier & G_CONST_MASK_VALUE))
            {
                std::cout << "[INFO] Write DID 0x" << std::hex << data_identifier << " succeeded" << std::endl;
                promise.set_value();
            }
            else if ((result > 0) && (response_msg[ARRAY_INDEX_0] != POS_RESP_WRITE_DID))
            {
                std::cout << "[INFO] response_msg 0: " << static_cast<int>(response_msg[ARRAY_INDEX_0]) << std::endl;
                std::cout << "[INFO] response_msg 1: " << static_cast<int>(response_msg[ARRAY_INDEX_1]) << std::endl;
                uint8_t txid = response_msg[ARRAY_INDEX_1];
                std::int32_t poll_result = 0x00;
                while (response_msg[0] == NRC_PENDING)
                {
                    std::cout << "[INFO] response_msg 0 is NRC78 " << std::endl;
                    std::vector<uint8_t> poll_msg;
                    poll_msg.push_back(SID_WRITE_DID);
                    poll_msg.push_back(txid);
                    response_msg.resize(MAX_RESP_BUFFER_SIZE);
                    std::int32_t poll_result = ipc_request_response(poll_msg, response_msg);
                    if (response_msg[0] == NRC_PENDING)
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    }
                    else
                    {
                        break;
                    }
                }
                if (response_msg[ARRAY_INDEX_0] == POS_RESP_WRITE_DID)
                {
                    std::cout << "[INFO] Write DID success after Pending" << std::endl;
                    promise.set_value();
                }
                else if (response_msg[0] == NRC_REQUEST_OUT_OF_RANGE)
                {
                    std::cout << "[INFO] response_msg 0 is NRC31 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                }
                else if (response_msg[0] == NRC_REQUEST_OUT_OF_RANGE)
                {
                    std::cout << "[INFO] response_msg 0 is NRC31 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                }
                else if (response_msg[0] == NRC_PROGRAMMING_FAILED)
                {
                    std::cout << "[INFO] response_msg 0 is NRC72 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
                }
                else
                {
                    std::cout << "[INFO] response_msg 0 is Unexpected " << std::endl;
                    std::cout << "[INFO] response_msg 0: " << static_cast<int>(response_msg[ARRAY_INDEX_0]) << std::endl;
                    std::cout << "[INFO] response_msg 1: " << static_cast<int>(response_msg[ARRAY_INDEX_1]) << std::endl;
                    std::cout << "[INFO] response_msg 2: " << static_cast<int>(response_msg[ARRAY_INDEX_2]) << std::endl;
                    std::cout << "[INFO] response_msg 3: " << static_cast<int>(response_msg[ARRAY_INDEX_3]) << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                }
            }
            else
            {
                std::cout << "[INFO] Write DID 0x" << std::hex << data_identifier
                          << " failed, NRC=0x" << static_cast<int>(response_msg[ARRAY_INDEX_0]) << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
            }
            break;
        }
        default:
        {
            std::cout << "[INFO] Write: Unsupported DID 0x" << std::hex << data_identifier << std::endl;
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
            break;
        }
    }

    return promise.get_future();
}

// bool Read_ETH_Device_Status()
// {
//     int fd;
//     struct ifdrv ifd;
 
//     fd = socket(AF_INET, SOCK_DGRAM, 0);
//     if (fd < 0) {
//         perror("socket");
//         return 1;
//     }
//     char value;
   
//     memset(&ifd, 0, sizeof(ifd));
//     strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
//     ifd.ifd_cmd = DWCEQOS_CMD_READ_MASTER_SLAVE;          
//     ifd.ifd_len = sizeof(char);                             // for DWCEQOS_CMD_LINKSTATUS and DWCEQOS_CMD_SQI must add ifd_len and ifd_data!!!!!!! for testmode, ifd_len is 0 and ifd_data is null
//     ifd.ifd_data = &value;
 
//     if (ioctl(fd, SIOCSDRVSPEC, &ifd) < 0) {
//         perror("ioctl SIOCSDRVSPEC");
//         return 1;
//     }
 
//     printf("read master slave ioctl sent successfully!\n");
//     printf("returnval is %d\n",value);
//     close(fd);
//     return 0;
// }

} // namespace diagapp