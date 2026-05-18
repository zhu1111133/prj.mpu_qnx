#include <cstring>
#include <cstdio>          // Added for printf
#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <cstdint>
#include <exception>
#include <iostream>
#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include "diag_app_hard_reset.h"
#include "diag_app_secure_access.h"
#include "diag_app_routine_control.h"
#include "diag_app_read_write_did.h"
#include "diag_app_reportsupportdtc.h"
#include "diag_app_cleardtc.h"
#include "diag_app_communicationcontrol.h"
#include "diag_app_controldtcsetting.h"

// QNX logging includes
#include <sys/slog.h>
#include <sys/slogcodes.h>

//ipc header files 
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"

// Socket and network includes for Ethernet register access
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#include <sys/socket.h>

// Define logging macros if not already defined
#ifndef pr_debug_with_tag
#define pr_debug_with_tag(tag, fmt, ...) printf("[DEBUG] " tag ": " fmt, ##__VA_ARGS__)
#endif

#ifndef pr_info_with_tag
#define pr_info_with_tag(tag, fmt, ...) printf("[INFO] " tag ": " fmt, ##__VA_ARGS__)
#endif

#ifndef pr_err_with_tag
#define pr_err_with_tag(tag, fmt, ...) fprintf(stderr, "[ERROR] " tag ": " fmt, ##__VA_ARGS__)
#endif

#define MODULE_NAME         "Exe_Diag_App"
#define SMP_SLEEP_1S		(1u)/**< sample sleep 1s*/

#define RES_TIMEOUT_VAL      (1800)/**< recv timeout value*/
#define SMP_4KB_LEN         (1024*4)/**< sample send and recv data length*/

#define SMP_CFG_FILE        "/opt/app/diag_app/etc/EvM_ipcfhal_config.json" 

// definition for the global IPC status flag.
// It is declared with 'extern' in diag_app_ipc.h to be made visible to other source files.
std::atomic<bool> g_ipc_is_ready{false};

namespace diagapp 
{
    /* PRQA S 2313 ++ */
    static std::atomic<bool> flag_initialized_tx{false};
    static std::atomic<bool> flag_initialized{false};
    static std::atomic<bool> g_ipc_request_response_in_progress{false};
    static std::atomic<bool> g_ipc_request_response_pending{false};
    static std::vector<uint8_t> g_ipc_receive_buffer(MAX_RESP_BUFFER_SIZE);
    constexpr std::int32_t IPC_BACKGROUND_RECV_TIMEOUT_MS = 100;
    constexpr std::int32_t IPC_REQUEST_RESPONSE_WAIT_RETRY_MAX = 2000;
} // namespace diagapp

// (cleanup_ipc, initialize_ipc, and all IPC helpers declared in namespace diagapp via diag_app_ipc.h)

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

static struct service_context_t g_ctx {
    SMP_4KB_LEN,
    SMP_CFG_FILE,
};

static ipcfhal_chan_t ipcf_generic_ch;
static ipcfhal_chan_t ipcf_generic_ch_tx;

std::int32_t diagapp::ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, std::int32_t len)
{
    std::int32_t retry_count = 5;

    while((hb_ipcfhal_send(data, len, channel) != len) && (retry_count-- > 0))
    {
        sleep(SMP_SLEEP_1S);
    }

    if (retry_count == 0)
    {
        printf("ipcfhal_send fail!\n");
        return -1;
    }

    return 0;
}

#define DWCEQOS_CMD_LINKSTATUS          1006
#define DWCEQOS_CMD_SQI                 1007
#define DWCEQOS_CMD_SQI_WORST           1016
#define DWCEQOS_CMD_READ_TESTMODE       1017
#define DWCEQOS_CMD_READ_MASTER_SLAVE   1018
#define DWCEQOS_CMD_CABLE_TEST          1011
#define DWCEQOS_CMD_MASTER_SLAVE        1008
#define DWCEQOS_CMD_TESTMODE1           1000
#define DWCEQOS_CMD_TESTMODE2           1001
#define DWCEQOS_CMD_TESTMODE3           1002
#define DWCEQOS_CMD_TESTMODE4           1003
#define DWCEQOS_CMD_TESTMODE5           1004
#define DWCEQOS_CMD_EXITTESTMODE        1005
#define DWCEQOS_CMD_TESTMODE6_1120      1125
#define DWCEQOS_CMD_TESTMODE7_1120      1126


int fd = -1; // File descriptor for socket, initialized to -1 to indicate it's not open yet

// Function to read link status
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::read_link_status(std::uint8_t& f_link_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &f_link_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read SQI status
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::read_SQI_status(std::uint8_t& f_SQI_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &f_SQI_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read worst SQI status
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::read_worst_SQI_status(std::uint8_t& f_worst_SQI_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI_WORST;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &f_worst_SQI_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read master-slave status
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::read_master_slave_status(std::uint8_t& f_master_slave_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_READ_MASTER_SLAVE;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &f_master_slave_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read test mode status
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::read_test_mode_status(std::uint8_t& f_test_mode_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_READ_TESTMODE;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &f_test_mode_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to start cable diagnosis
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::start_Cable_diag(std::uint8_t& f_cable_diag_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_CABLE_TEST;
    ifd.ifd_len = sizeof(std::uint8_t);
    ifd.ifd_data = &f_cable_diag_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to set master-slave status
//PRQA S 2000,2314,2427 ++ 
std::int32_t diagapp::set_Master_Slave(char f_master_slave)
{
    char master_slave_data = f_master_slave;
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_MASTER_SLAVE;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &master_slave_data;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to set test mode
// PRQA S 2000,2314,2427,4066,4068 ++
std::int32_t diagapp::set_test_mode(uint8_t test_mode_request)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    switch(test_mode_request)
    {
        case 1:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE1;
            break;
        case 2:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE2;
            break;
        case 4:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE4;
            break;
        case 5:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE5;
            break;
        case 6:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE6_1120;
            break;
        case 7:
            ifd.ifd_cmd = DWCEQOS_CMD_TESTMODE7_1120;
            break;
        default:
            ifd.ifd_cmd = DWCEQOS_CMD_EXITTESTMODE;
            break;
    }
    ifd.ifd_len = 0;
    ifd.ifd_data = NULL;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    // PRQA S 2000,2314,2427,4066,4068 --
}

namespace Executable
{
    static const ara::core::StringView COMPONENT_CONTEXT{"Exe_Diag_App/Exe_Diag_App_RootSwComponent"};
    static volatile std::atomic<bool> stopMain{false};

    class App
    {
    public:
        App(const ara::core::StringView& root_ctx) :mMyReadWrite(root_ctx),
            mEcuResetHandlerHard(root_ctx),
            mSecurityAccessAppl(ara::core::String{root_ctx}),
            mSecurityAccessProg(ara::core::String{root_ctx}),
            mGenericReadDtcUdsServiceAppl(root_ctx),
            mGenericClearDtcUdsServiceAppl(root_ctx),
            mGenericCommunicationControlUdsServiceAppl(root_ctx),
            mGenericControlDtcSettingUdsServiceAppl(root_ctx)
        {
            printf("[INFO] App constructor called\n");   
        }

        void Init()
        {
            printf("[INFO] Initializing application\n");
            mMyReadWrite.Offer();
            mEcuResetHandlerHard.Offer();
            mSecurityAccessAppl.Offer();
            mSecurityAccessProg.Offer();
            mGenericReadDtcUdsServiceAppl.Offer();
            mGenericClearDtcUdsServiceAppl.Offer();
            mGenericCommunicationControlUdsServiceAppl.Offer();
            mGenericControlDtcSettingUdsServiceAppl.Offer();

            auto VehicleManufacturerCalibPNPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VehicleManufacturerCalibPN_F031_Data"));
            m_diagCustomerDidVector.push_back(std::move(VehicleManufacturerCalibPNPtr));
            auto VehicleManufacturerCalibVersionPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VehicleManufacturerCalibVersion_F032_Data"));
            m_diagCustomerDidVector.push_back(std::move(VehicleManufacturerCalibVersionPtr));
            auto VehicleManufacturerECUSWVersionPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VehicleManufacturerECUSWVersion_F189_Data"));
            m_diagCustomerDidVector.push_back(std::move(VehicleManufacturerECUSWVersionPtr));
            auto VehicleManufacturerLogisticSWPNPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VehicleManufacturerLogisticSWPN_F013_Data"));
            m_diagCustomerDidVector.push_back(std::move(VehicleManufacturerLogisticSWPNPtr));
            auto VINPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VIN_F190_Data"));
            m_diagCustomerDidVector.push_back(std::move(VINPtr));
            auto VehicleConfigurationPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VehicleConfiguration_F011_Data"));
            m_diagCustomerDidVector.push_back(std::move(VehicleConfigurationPtr));
            auto ActiveDiagnosticSessionPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ActiveDiagnosticSession_F186_Data"));
            m_diagCustomerDidVector.push_back(std::move(ActiveDiagnosticSessionPtr));
            auto ADCCParamConfig1Ptr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ADCCParamConfig1_4000_Data"));
            m_diagCustomerDidVector.push_back(std::move(ADCCParamConfig1Ptr));
            auto ADCCParamConfig2Ptr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ADCCParamConfig2_4080_Data"));
            m_diagCustomerDidVector.push_back(std::move(ADCCParamConfig2Ptr));
            auto BatteryVoltagePtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_BatteryVoltage_4001_Data"));
            m_diagCustomerDidVector.push_back(std::move(BatteryVoltagePtr));
            auto VehicleSpeedPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_VehicleSpeed_4002_Data"));
            m_diagCustomerDidVector.push_back(std::move(VehicleSpeedPtr));
            auto OdometerPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_Odometer_4003_Data"));
            m_diagCustomerDidVector.push_back(std::move(OdometerPtr));
            auto GlobalRealTimePtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_GlobalRealTime_4004_Data"));
            m_diagCustomerDidVector.push_back(std::move(GlobalRealTimePtr));
            auto ProductionModePtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ProductionMode_4005_Data"));
            m_diagCustomerDidVector.push_back(std::move(ProductionModePtr));
            auto ETHPortLinkStatusPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ETHPortLinkStatus_4008_Data"));
            m_diagCustomerDidVector.push_back(std::move(ETHPortLinkStatusPtr));
            auto ETHPortMinSQIPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ETHPortMinSQI_4009_Data"));
            m_diagCustomerDidVector.push_back(std::move(ETHPortMinSQIPtr));
            auto CurrentPortSQIPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_CurrentPortSQI_400B_Data"));
            m_diagCustomerDidVector.push_back(std::move(CurrentPortSQIPtr));
            auto MasterSlaveStatusPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_MasterSlaveStatus_400C_Data"));
            m_diagCustomerDidVector.push_back(std::move(MasterSlaveStatusPtr));
            auto TestModeStatusPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_TestModeStatus_400D_Data"));
            m_diagCustomerDidVector.push_back(std::move(TestModeStatusPtr));
            auto SystemSupplierECUHWVersionPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_SystemSupplierECUHWVersion_F193_Data"));
            m_diagCustomerDidVector.push_back(std::move(SystemSupplierECUHWVersionPtr));
            auto SystemSupplierECUSWVersionPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_SystemSupplierECUSWVersion_F195_Data"));
            m_diagCustomerDidVector.push_back(std::move(SystemSupplierECUSWVersionPtr));
            auto ECUSerialNumberPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ECUSerialNumber_F18C_Data"));
            m_diagCustomerDidVector.push_back(std::move(ECUSerialNumberPtr));
            auto SystemNamePtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_SystemName_F197_Data"));
            m_diagCustomerDidVector.push_back(std::move(SystemNamePtr));
            auto ReadEOLParameterPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ReadEOLParameter_4007_Data"));
            m_diagCustomerDidVector.push_back(std::move(ReadEOLParameterPtr));
            auto ReadIOCALParameterPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ReadIOCALParameter_4C0F_Data"));
            m_diagCustomerDidVector.push_back(std::move(ReadIOCALParameterPtr));
            auto ConfigCodeInDatasetPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_ConfigCodeInDataset_470B_Data"));
            m_diagCustomerDidVector.push_back(std::move(ConfigCodeInDatasetPtr));
            auto AftersalesCalibrationPreconditionStatusPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_AftersalesCalibrationPreconditionStatus_400F_Data"));
            m_diagCustomerDidVector.push_back(std::move(AftersalesCalibrationPreconditionStatusPtr));
            auto AftersalesCalibrationResultPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_AftersalesCalibrationResult_4010_Data"));
            m_diagCustomerDidVector.push_back(std::move(AftersalesCalibrationResultPtr));
            auto AftersalesCalibrationResultDeltaPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_AftersalesCalibrationResultDelta_4011_Data"));
            m_diagCustomerDidVector.push_back(std::move(AftersalesCalibrationResultDeltaPtr));
            auto FrontCameraCalibrationResultPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_FrontCameraCalibrationResult_0102_Data"));
            m_diagCustomerDidVector.push_back(std::move(FrontCameraCalibrationResultPtr));
            auto DTCFaultNumberMappingPtr = std::make_unique<diagapp::DiagCustomerDid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PP_DTCFaultNumMapping_F091_Data"));
            m_diagCustomerDidVector.push_back(std::move(DTCFaultNumberMappingPtr));
            for (auto& diagCustomerDid : m_diagCustomerDidVector)
            {
                std::ignore = diagCustomerDid->Offer();
            }

            auto CheckProgrammingPreconditionsPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine0203"));
            m_diagCustomerRidVector.push_back(std::move(CheckProgrammingPreconditionsPtr));
            auto SvcEOLPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4081"));
            m_diagCustomerRidVector.push_back(std::move(SvcEOLPtr));
            auto SvcIOCALPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4084"));
            m_diagCustomerRidVector.push_back(std::move(SvcIOCALPtr));
            auto EthernetCableDiagPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4085"));
            m_diagCustomerRidVector.push_back(std::move(EthernetCableDiagPtr));
            auto MasterSlaveModePtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4086"));
            m_diagCustomerRidVector.push_back(std::move(MasterSlaveModePtr));
            auto EthernetEnableTestModePtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4087"));
            m_diagCustomerRidVector.push_back(std::move(EthernetEnableTestModePtr));
            auto SvcAftersalesEOLPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4082"));
            m_diagCustomerRidVector.push_back(std::move(SvcAftersalesEOLPtr));
            auto FrontCameraEOLPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine800B"));
            m_diagCustomerRidVector.push_back(std::move(FrontCameraEOLPtr));
            auto FrontCameraIOCALPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine800C"));
            m_diagCustomerRidVector.push_back(std::move(FrontCameraIOCALPtr));
            for (auto& diagCustomerRid : m_diagCustomerRidVector)
            {
                std::ignore = diagCustomerRid->Offer();
            }

            printf("[INFO] Service offered\n");
        }

        void Run()
        {
        }

    private:
        diagapp::MyReadWrite mMyReadWrite;
        diagapp::EcuResetHardResetHandler mEcuResetHandlerHard;
        ara::diag::swc1::SecurityAccessAppl mSecurityAccessAppl;
        ara::diag::swc1::SecurityAccessProg mSecurityAccessProg;
        std::vector<diagapp::DiagCustomerRid::Ptr> m_diagCustomerRidVector{};
        std::vector<diagapp::DiagCustomerDid::Ptr> m_diagCustomerDidVector{};
        diagapp::GenericReadDtcUdsServiceAppl mGenericReadDtcUdsServiceAppl;
        diagapp::GenericClearDtcUdsServiceAppl mGenericClearDtcUdsServiceAppl;
        diagapp::GenericCommunicationControlUdsServiceAppl mGenericCommunicationControlUdsServiceAppl;
        diagapp::GenericControlDtcSettingUdsServiceAppl mGenericControlDtcSettingUdsServiceAppl;
    };

    static void signalHandler(std::int32_t signal)
    {
        static_cast<void>(signal);
        printf("[INFO] Received signal, shutting down...\n");
        Executable::stopMain = true;
    }
} // namespace Executable

bool diagapp::initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!diagapp::flag_initialized.load())
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch2", &ipcf_generic_ch, json_path);
        if (ret < 0)
        {
            printf("[ERROR] RX channel getchan failed!\n");
            is_ok = false; // On failure, set the flag to false.
        }

        if (is_ok) // Only proceed if the previous step was successful.
        {
            ret = hb_ipcfhal_init(&ipcf_generic_ch);
            if (ret < 0) {
                printf("[ERROR] RX channel init failed!\n");
                is_ok = false;
            }
        }

        if (is_ok)
        {
           ret = hb_ipcfhal_config(&ipcf_generic_ch);
           if (ret < 0) {
                printf("[ERROR] RX channel config failed!\n");
                is_ok = false;
           }
        }

        if(is_ok) {
            diagapp::flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!diagapp::flag_initialized_tx.load() && is_ok) // Only proceed if everything is still ok.
    {
        ret = hb_ipcfhal_getchan_byjson("cpu2mcu_ins4ch3", &ipcf_generic_ch_tx, json_path);
        if (ret < 0)
        {
            printf("[ERROR] TX channel getchan failed!\n");
            is_ok = false;
        }

        if (is_ok) 
        {
             ret = hb_ipcfhal_init(&ipcf_generic_ch_tx);
            if (ret < 0) { 
            printf(" Channel[] failed with hb_ipcfhal_init!\n"); 
             is_ok = false;
            }
        }

        if(is_ok)
        {
          ret = hb_ipcfhal_config(&ipcf_generic_ch_tx);
          if (ret < 0)
          {
            printf("Channel failed with hb_ipcfhal_config!\n");
             is_ok = false;
           
           }  
        }

        if(is_ok) {
            diagapp::flag_initialized_tx = true;
        }
    }

    if (is_ok) {
        printf("[INFO] IPC channels initialized successfully.\n");
    }

    return is_ok; 
}

 

// Implementation of the general request/response function
std::int32_t diagapp::ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg) {
    diagapp::g_ipc_request_response_pending.store(true, std::memory_order_release);

    std::int32_t retry = 0;
    bool slot_acquired = !diagapp::g_ipc_request_response_in_progress.exchange(true, std::memory_order_acq_rel);
    while (!slot_acquired) {
        retry++;
        if (retry >= diagapp::IPC_REQUEST_RESPONSE_WAIT_RETRY_MAX) {
            std::cout << "ipc_request_response: timeout waiting for IPC slot" << std::endl;
            diagapp::g_ipc_request_response_pending.store(false, std::memory_order_release);
            return -1;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        slot_acquired = !diagapp::g_ipc_request_response_in_progress.exchange(true, std::memory_order_acq_rel);
    }

    diagapp::g_ipc_request_response_pending.store(false, std::memory_order_release);

    // 1. Send the request to MCU
    const std::int32_t send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg.data(), static_cast<std::int32_t>(request_msg.size()));
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        diagapp::g_ipc_request_response_in_progress.store(false, std::memory_order_release);
        return -1;
    }

    // 2. Wait for the response from MCU
    int32_t timeout_ms = RES_TIMEOUT_VAL;
    const std::int32_t recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<uint32_t>(response_msg.size()), timeout_ms, &ipcf_generic_ch);
  
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
    {
        std::cout << "Recv failed: ret=" << recv_ret << std::endl;
    } 
    else if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
        std::cout << "Recv timeout: ret=" << recv_ret << std::endl;
    }
    else 
    {
        response_msg.resize(recv_ret); 
    }

    diagapp::g_ipc_request_response_in_progress.store(false, std::memory_order_release);
    return recv_ret; // Return the result 
}

// Generic IPC send helper
std::int32_t diagapp::ipc_send_msg(const std::vector<uint8_t>& transmit_msg) 
{
    // Send the message to MCU
    const std::int32_t send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), static_cast<std::int32_t>(transmit_msg.size()));
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }
    diagapp::g_ipc_request_response_in_progress.store(false, std::memory_order_release);
    return send_ret; // Return the result 
}

// Generic IPC receive helper
std::int32_t diagapp::ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, std::int32_t timeout_ms)
{
    if (max_len == 0) {
        return 0;
    }

    // Ensure buffer has the requested capacity
    buf.resize(max_len);

    const std::int32_t recv_ret = hb_ipcfhal_recv(buf.data(), static_cast<uint32_t>(max_len), timeout_ms, &ipcf_generic_ch);
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0) {
        printf("ipc_receive_msg: recv failed: %d\n", recv_ret);
        diagapp::g_ipc_request_response_in_progress.store(false, std::memory_order_release);
        return recv_ret; // Return the error code
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        //printf("ipc_receive_msg: recv timeout\n");
        diagapp::g_ipc_request_response_in_progress.store(false, std::memory_order_release);
        return recv_ret; // Return the timeout code
    }

    // Success: resize buffer to actual received length
    buf.resize(recv_ret);
    return recv_ret;
}

void diagapp::cleanup_ipc()
{
    printf("Cleaning up IPC channels.\n");
    if (diagapp::flag_initialized.load())
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch);
    }
    if (diagapp::flag_initialized_tx.load())
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch_tx);
    }
}

void diagapp::process_DID_request(void)
{
    // PRQA S 3010, 3003 EOF 
    const std::uint16_t l_did_u16 =
        (static_cast<std::uint16_t>(diagapp::g_ipc_receive_buffer[1]) << 8) |
        static_cast<std::uint16_t>(diagapp::g_ipc_receive_buffer[2]);

    switch (l_did_u16)
    {
        case diagapp::DID_4008: // DID for Ethernet Port Link Status
        {
            std::uint8_t link_status = 0U;
            if (read_link_status(link_status) >= 0)
            {
                const std::uint8_t response_byte = (link_status != 0U) ? 0x01U : 0x00U;
                const std::vector<uint8_t> response{diagapp::POS_RESP_READ_DID, diagapp::g_ipc_receive_buffer[1], diagapp::g_ipc_receive_buffer[2], response_byte};
                std::ignore = ipc_send_msg(response);
            }
            else
            {
                std::cout << "Failed to read link status" << std::endl;
                const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_22};
                std::ignore = ipc_send_msg(negative_response);
            }
            break;
        }
        case diagapp::DID_4009: // DID for Ethernet Port Minimum SQI
        {
            std::uint8_t worst_SQI_status = 0U;
            if (read_worst_SQI_status(worst_SQI_status) >= 0)
            {
                std::vector<std::uint8_t> response_data(diagapp::DID_LENGTH_4009, 0x00U);
                response_data[0] = worst_SQI_status;
                std::vector<uint8_t> response{diagapp::POS_RESP_READ_DID, diagapp::g_ipc_receive_buffer[1], diagapp::g_ipc_receive_buffer[2]};
                std::ignore = response.insert(response.cend(), response_data.cbegin(), response_data.cend());
                std::ignore = ipc_send_msg(response);
            }
            else
            {
                std::cout << "Failed to read minimum SQI status" << std::endl;
                const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_22};
                std::ignore = ipc_send_msg(negative_response);
            }
            break;
        }
        case diagapp::DID_400B: // DID for Current Port SQI
        {
            std::uint8_t SQI_status = 0U;
            if (read_SQI_status(SQI_status) >= 0)
            {
                std::vector<std::uint8_t> response_data(diagapp::DID_LENGTH_400B, 0x00U);
                response_data[0] = SQI_status;
                std::vector<uint8_t> response{diagapp::POS_RESP_READ_DID, diagapp::g_ipc_receive_buffer[1], diagapp::g_ipc_receive_buffer[2]};
                std::ignore = response.insert(response.cend(), response_data.cbegin(), response_data.cend());
                std::ignore = ipc_send_msg(response);
            }
            else
            {
                std::cout << "Failed to read current SQI status" << std::endl;
                const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_22};
                std::ignore = ipc_send_msg(negative_response);
            }
            break;
        }
        case diagapp::DID_400C: // DID for Master-Slave Status
        {
            std::uint8_t master_slave_status = 0U;
            if (read_master_slave_status(master_slave_status) >= 0)
            {
                const std::uint8_t response_byte = (master_slave_status != 0U) ? 0x01U : 0x00U;
                const std::vector<uint8_t> response{diagapp::POS_RESP_READ_DID, diagapp::g_ipc_receive_buffer[1], diagapp::g_ipc_receive_buffer[2], response_byte};
                std::ignore = ipc_send_msg(response);
            }
            else
            {
                std::cout << "Failed to read master-slave status" << std::endl;
                const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_22};
                std::ignore = ipc_send_msg(negative_response);
            }
            break;
        }
        case diagapp::DID_400D: // DID for Test Mode Status
        {
            std::uint8_t test_mode_status = 0U;
            if (read_test_mode_status(test_mode_status) >= 0)
            {
                std::vector<std::uint8_t> response_data(diagapp::DID_LENGTH_400D, 0x00U);
                response_data[0] = test_mode_status;
                std::vector<uint8_t> response{diagapp::POS_RESP_READ_DID, diagapp::g_ipc_receive_buffer[1], diagapp::g_ipc_receive_buffer[2]};
                std::ignore = response.insert(response.cend(), response_data.cbegin(), response_data.cend());
                std::ignore = ipc_send_msg(response);
            }
            else
            {
                std::cout << "Failed to read test mode status" << std::endl;
                const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_22};
                std::ignore = ipc_send_msg(negative_response);
            }
            break;
        }
        // Add more cases here for different DIDs and corresponding actions
        default:
        {
            std::cout << "Unknown DID requested: 0x" << std::hex << l_did_u16 << std::endl;
            const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_31};
            std::ignore = ipc_send_msg(negative_response);
            break;
        }
    }
}

void diagapp::process_RID_request(void)
{
    const std::uint8_t l_subfunction_u8 = diagapp::g_ipc_receive_buffer[1];
    // PRQA S 3010, 3003 EOF 
    const std::uint16_t l_rid_u16 =
        (static_cast<std::uint16_t>(diagapp::g_ipc_receive_buffer[2]) << 8) |
        static_cast<std::uint16_t>(diagapp::g_ipc_receive_buffer[3]);

    if (l_subfunction_u8 != diagapp::SUBFUNC_START_ROUTINE)
    {
        std::cout << "Unsupported sub-function for RID request: 0x" << std::hex << static_cast<std::int32_t>(l_subfunction_u8) << std::endl;
        const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_12};
        std::ignore = ipc_send_msg(negative_response);
        return;
    }

    switch (l_rid_u16)
    {
        case diagapp::RID_4085:
        {
            const std::uint8_t l_req_data = diagapp::g_ipc_receive_buffer[4];
            std::vector<std::uint8_t> response_data(6U, 0x00U); //PRQA S 4117  # Behavior is intended and safe 

            if ((l_req_data & 0x01U) == 0x01U)
            {
                std::uint8_t cable_diag_status = 0U;
                if (start_Cable_diag(cable_diag_status) < 0)
                {
                    std::cout << "Failed to start cable diagnosis" << std::endl;
                    const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_22};
                    std::ignore = ipc_send_msg(negative_response);
                    break;
                }
                const std::uint32_t status_u32 = static_cast<std::uint32_t>(cable_diag_status);
                const std::uint8_t fault_type = static_cast<std::uint8_t>(status_u32 & 0x07U);
                const std::uint8_t tdr_state = static_cast<std::uint8_t>((status_u32 >> 3U) & 0x07U);
                /// for 1000baseT ethernet, the cable_diag_status will be:
                /// bit 2-0: FAULT_TYPE
                ///             000 - NO_CABLE_FAULT_DETECTED
                ///             001 - SHORT
                ///             010 - OPEN
                ///             011~110 - Reserved
                ///             111 - NO_ABLE_TO_DETECTED
                /// bit 5-3: TDR_STATE
                ///             000 - NO_TST_ONGOING
                ///             001 - LINK_TEST
                ///             010 - TDR_CALIBRATION
                ///             011 - TDR_CABLE_TEST
                ///             100~101 - Reserved
                ///             110 - CALCULATING_RESULT
                ///             111 - Reserved
                if (tdr_state == 0x00U)
                {
                    response_data[0] = 0x03U; // No request to activate cable diagnostics
                }
                else if ((tdr_state == 0x01U) || (tdr_state == 0x02U))
                {
                    response_data[0] = 0x10U; // cable diagnosis already running
                }
                else if (tdr_state == 0x06U)
                {
                    if (fault_type == 0x00U)
                    {
                        response_data[0] = 0x00U; // no cabling errors detected
                    }
                    else if (fault_type == 0x01U)
                    {
                        response_data[0] = 0x01U; // short circuit detected
                    }
                    else if (fault_type == 0x02U)
                    {
                        response_data[0] = 0x02U; // open circuit detected
                    }
                    else
                    {
                        response_data[0] = 0xFFU; //able diagnosis could not be started, the PHY does not support cable diagnosis or the specified port does not exit
                    }
                }
                else
                {
                    response_data[0] = 0xFFU; //able diagnosis could not be started, the PHY does not support cable diagnosis or the specified port does not exit
                }
            }
            else
            {
                response_data[0] = 0x03U;
            }

            for (std::uint8_t bit_index = 1U; bit_index <= 5U; ++bit_index)
            {
                const std::uint8_t bit_mask = static_cast<std::uint8_t>(1U << bit_index);
                response_data[bit_index] = ((l_req_data & bit_mask) == 0x00U) ? 0x03U : 0xFFU;
            }

            std::vector<uint8_t> response{
                diagapp::POS_RESP_ROUTINE_CONTROL,
                diagapp::g_ipc_receive_buffer[1],
                diagapp::g_ipc_receive_buffer[2],
                diagapp::g_ipc_receive_buffer[3]
            };
            std::ignore = response.insert(response.cend(), response_data.cbegin(), response_data.cend());
            std::ignore = ipc_send_msg(response);
            break;
        }
        case diagapp::RID_4086:
        {
            std::vector<std::uint8_t> response_data(1U, 0x00U);
            const char master_slave_request = ((diagapp::g_ipc_receive_buffer[4] & 0x01U) != 0U) ? '1' : '0';

            if (set_Master_Slave(master_slave_request) < 0)
            {
                std::cout << "Failed to set master-slave mode" << std::endl;
                response_data[0] = 0x01U;
            }
            else
            {
                response_data[0] = 0x00U;
            }

            std::vector<uint8_t> response{
                diagapp::POS_RESP_ROUTINE_CONTROL,
                diagapp::g_ipc_receive_buffer[1],
                diagapp::g_ipc_receive_buffer[2],
                diagapp::g_ipc_receive_buffer[3]
            };
            std::ignore = response.insert(response.cend(), response_data.cbegin(), response_data.cend());
            std::ignore = ipc_send_msg(response);
            break;
        }
        case diagapp::RID_4087:
        {
            const std::uint8_t request_flags = diagapp::g_ipc_receive_buffer[4];
            const std::uint8_t test_mode_value = diagapp::g_ipc_receive_buffer[5];
            std::vector<std::uint8_t> response_data(2U, 0x00U);

            if ((request_flags & 0x01U) == 0x01U)
            {
                if (set_test_mode(test_mode_value) < 0)
                {
                    std::cout << "Failed to set test mode" << std::endl;
                    response_data[0] = static_cast<std::uint8_t>((response_data[0] & 0xFCU) | 0x01U);
                }
                else
                {
                    response_data[0] = static_cast<std::uint8_t>((response_data[0] & 0xFCU) | 0x00U);
                }
            }
            else
            {
                response_data[0] = static_cast<std::uint8_t>((response_data[0] & 0xFCU) | 0x03U);
            }

            const auto set_pair_from_req_bit = [request_flags](std::uint8_t& dst, std::uint8_t dst_shift, std::uint8_t req_bit)
            {
                    const std::uint8_t req_mask = static_cast<std::uint8_t>(1U << req_bit);
                    const std::uint8_t field_val =
                        ((request_flags & req_mask) == 0U) ? 0x03U : 0x02U;
                    const std::uint8_t pair_mask = static_cast<std::uint8_t>(0x03U << dst_shift);
                    const std::uint8_t clear_mask = static_cast<std::uint8_t>(~pair_mask);
                    const std::uint8_t shifted_field = static_cast<std::uint8_t>(field_val << dst_shift);
                    dst = static_cast<std::uint8_t>((dst & clear_mask) | shifted_field);
            };

            set_pair_from_req_bit(response_data[0], 2U, 1U);
            set_pair_from_req_bit(response_data[0], 4U, 2U);
            set_pair_from_req_bit(response_data[0], 6U, 3U);
            set_pair_from_req_bit(response_data[1], 0U, 4U);
            set_pair_from_req_bit(response_data[1], 2U, 5U);

            std::vector<uint8_t> response{
                diagapp::POS_RESP_ROUTINE_CONTROL,
                diagapp::g_ipc_receive_buffer[1],
                diagapp::g_ipc_receive_buffer[2],
                diagapp::g_ipc_receive_buffer[3]
            };
            std::ignore = response.insert(response.cend(), response_data.cbegin(), response_data.cend());
            std::ignore = ipc_send_msg(response);
            break;
        }
        default:
        {
            std::cout << "Unknown RID requested: 0x" << std::hex << l_rid_u16 << std::endl;
            const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_31};
            std::ignore = ipc_send_msg(negative_response);
            break;
        }
    }
}

void diagapp::HandleIPCRequestPerEachcycle(void)
{
    try
    {
        //std::this_thread::sleep_for(std::chrono::milliseconds(10000));
        while (Executable::stopMain == false)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            std::int32_t return_value = 0;

            if (diagapp::g_ipc_request_response_pending.load(std::memory_order_acquire))
            {
                continue;
            }

            const bool has_ipc_slot = !diagapp::g_ipc_request_response_in_progress.exchange(true, std::memory_order_acq_rel);
            if (has_ipc_slot)
            {
                return_value = ipc_receive_msg(diagapp::g_ipc_receive_buffer, diagapp::MAX_RESP_BUFFER_SIZE, diagapp::IPC_BACKGROUND_RECV_TIMEOUT_MS);
            }

            if (return_value > 0)
            {
                std::cout << "IPC data Received, Length of IPC data: " << static_cast<std::int32_t>(return_value) << std::endl;
                switch (diagapp::g_ipc_receive_buffer[0]) // Assuming the first byte indicates the message type
                {
                    case diagapp::SID_READ_DID: // Example message type for link status request
                    {
                        process_DID_request(); // Process the DID request and prepare response
                        break;
                    }
                    case diagapp::SID_ROUTINE_CONTROL: // Example message type for SQI status request
                    {
                        process_RID_request(); // Process the RID request and prepare response
                        break;
                    }
                    // Add more cases here for different message types and corresponding actions
                    default:
                    {
                        std::cout << "Unknown IPC message type: " << static_cast<std::int32_t>(diagapp::g_ipc_receive_buffer[0]) << std::endl;

                        const std::vector<uint8_t> negative_response{diagapp::NEG_RSP, diagapp::g_ipc_receive_buffer[0], diagapp::NRC_31};
                        std::ignore = ipc_send_msg(negative_response);
                        break;
                    }
                }
            }
            else
            {
                /// Handle the case where no data is received or an error occurred
                if (has_ipc_slot)
                {
                    diagapp::g_ipc_request_response_in_progress.store(false, std::memory_order_release);
                }
            }
        }
    }
    catch (const std::exception& ex)
    {
        std::cout << "[ERROR] Unhandled exception in IPC thread: " << ex.what() << std::endl;
        Executable::stopMain = true;
    }
    catch (...)
    {
        std::cout << "[ERROR] Unknown exception in IPC thread" << std::endl;
        Executable::stopMain = true;
    }
}


// PRQA S 4038 ++
int main(int argc, char **argv)
{
    std::ignore = argc;
    std::ignore = argv;

    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to initialize AUTOSAR middleware\n");
        ara::core::ErrorCode ec{rt.Error()}; //PRQA S 4038,3803,4117  # Behavior is intended and safe 
        return EXIT_FAILURE;
    }

    // Initialize socket for ioctl
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0)
    {
        perror("socket");
        printf("Failed to create socket for ioctl.\n");
        return EXIT_FAILURE;
    }

    if (diagapp::initialize_ipc())
    {
        // Set the global flag to true only on complete success.
        g_ipc_is_ready = true;
        printf(" IPC channels initialized successfully at startup.\n");
    }
    else
    {
        // If initialization fails, the application exits.
        fprintf(stderr, "[ERROR] IPC initialization failed. Application exits.\n");
         return EXIT_FAILURE; // Exit immediately.
    }

    auto signal_ret = std::signal(SIGINT, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        fprintf(stderr, "[ERROR] Failed to register SIGINT handler\n");
        return EXIT_FAILURE;
    }
    signal_ret = std::signal(SIGTERM, &Executable::signalHandler);
    if (signal_ret == SIG_ERR)
    {
        fprintf(stderr, "[ERROR] Failed to register SIGTERM handler\n");
        return EXIT_FAILURE;
    }

    Executable::App app(Executable::COMPONENT_CONTEXT);
    app.Init();

    ara::exec::ExecutionClient exec_client;
    auto ret = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (!ret)
    {
        close(fd);
        fprintf(stderr, "[ERROR] Failed to report running state\n");
        ara::core::Deinitialize();
        return EXIT_FAILURE;
    }

    std::cout << "[INFO] start thread for IPC request handling" << std::endl;
    std::thread m_queryThread(diagapp::HandleIPCRequestPerEachcycle);

    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    std::cout << "[INFO] Application shutting down" << std::endl;

    close(fd);
    if (m_queryThread.joinable())
    {
        std::cout << "[INFO] stop m_queryThread" << std::endl;
        m_queryThread.join();
        std::cout << "[INFO] stop m_queryThread done" << std::endl;
    }
    // Call cleanup function 
    diagapp::cleanup_ipc();
    auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to Deinitialize\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
// PRQA S 4038 --
