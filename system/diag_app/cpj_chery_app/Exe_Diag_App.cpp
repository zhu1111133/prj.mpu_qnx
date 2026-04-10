#include <cstring>
#include <cstdio>          // Added for printf
#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/log/logger.h>
#include <csignal>
#include <thread>
#include <atomic>
#include <cstdint>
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

// De-initializes the global IPC channels(Rx and Tx) before the application exits.
static void cleanup_ipc();

struct service_context_t {
    uint32_t package_size; /* Max package size*/
    const char* ipcfhal_config; /* ipcfhal json config file */
};

static struct service_context_t g_ctx {
    SMP_4KB_LEN,
    SMP_CFG_FILE,
};

static bool flag_initialized_tx = false;
static bool flag_initialized = false;
static ipcfhal_chan_t ipcf_generic_ch;
static ipcfhal_chan_t ipcf_generic_ch_tx;

static int ipcfhal_send(ipcfhal_chan_t* channel, const uint8_t* data, int len)
{
    int retry_count = 5;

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
int read_link_status(char& f_link_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_LINKSTATUS;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_link_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read SQI status
//PRQA S 2000,2314,2427 ++ 
int read_SQI_status(char& f_SQI_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_SQI_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read worst SQI status
//PRQA S 2000,2314,2427 ++ 
int read_worst_SQI_status(char& f_worst_SQI_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_SQI_WORST;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_worst_SQI_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read master-slave status
//PRQA S 2000,2314,2427 ++ 
int read_master_slave_status(char& f_master_slave_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_READ_MASTER_SLAVE;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_master_slave_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to read test mode status
//PRQA S 2000,2314,2427 ++ 
int read_test_mode_status(char& f_test_mode_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_READ_TESTMODE;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_test_mode_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to start cable diagnosis
//PRQA S 2000,2314,2427 ++ 
int start_Cable_diag(char& f_cable_diag_status)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_CABLE_TEST;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_cable_diag_status;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to set master-slave status
//PRQA S 2000,2314,2427 ++ 
int set_Master_Slave(char& f_master_slave)
{
    struct ifdrv ifd;
    memset(&ifd, 0, sizeof(ifd));
    strncpy(ifd.ifd_name, "dwceqos0", IFNAMSIZ);
    ifd.ifd_cmd = DWCEQOS_CMD_MASTER_SLAVE;
    ifd.ifd_len = sizeof(char);
    ifd.ifd_data = &f_master_slave;

    // Use SIOCSDRVSPEC for SET operations
    return ioctl(fd, SIOCSDRVSPEC, &ifd);
    //PRQA S 2000,2314,2427 --
}

// Function to set test mode
// PRQA S 2000,2314,2427,4066,4068 ++
int set_test_mode(uint8_t test_mode_request)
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
            for (auto& diagCustomerDid : m_diagCustomerDidVector)
            {
                std::ignore = diagCustomerDid->Offer();
            }

            auto CheckProgrammingPreconditionsPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine0203"));
            m_diagCustomerRidVector.push_back(std::move(CheckProgrammingPreconditionsPtr));
            auto EOLPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4081"));
            m_diagCustomerRidVector.push_back(std::move(EOLPtr));
            auto IOCALPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4084"));
            m_diagCustomerRidVector.push_back(std::move(IOCALPtr));
            auto EthernetCableDiagPtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4085"));
            m_diagCustomerRidVector.push_back(std::move(EthernetCableDiagPtr));
            auto MasterSlaveModePtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4086"));
            m_diagCustomerRidVector.push_back(std::move(MasterSlaveModePtr));
            auto EthernetEnableTestModePtr = std::make_unique<diagapp::DiagCustomerRid>(ara::core::InstanceSpecifier("Exe_Diag_App/Exe_Diag_App_RootSwComponent/diag_app_ApplicationComponent/PPortPrototype_Routine4087"));
            m_diagCustomerRidVector.push_back(std::move(EthernetEnableTestModePtr));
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

bool initialize_ipc()
{
    bool is_ok = true; 
    const char *json_path = g_ctx.ipcfhal_config;
    int32_t ret = 0;

    // --- Initialize RX channel ---
    if (!flag_initialized)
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
            flag_initialized = true;
        }
    }

    // --- Initialize TX channel ---
    if (!flag_initialized_tx && is_ok) // Only proceed if everything is still ok.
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
            flag_initialized_tx = true;
        }
    }

    if (is_ok) {
        printf("[INFO] IPC channels initialized successfully.\n");
    }

    return is_ok; 
}

 

// Implementation of the general request/response function
int ipc_request_response(const std::vector<uint8_t>& request_msg, std::vector<uint8_t>& response_msg) {
    
    // 1. Send the request to MCU
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, request_msg.data(), static_cast<int>(request_msg.size()));
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }

    // 2. Wait for the response from MCU
    int32_t timeout_ms = RES_TIMEOUT_VAL;
    const int recv_ret = hb_ipcfhal_recv(response_msg.data(), static_cast<uint32_t>(response_msg.size()), timeout_ms, &ipcf_generic_ch);
  
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0)
     {
             printf("Recv failed: ret=%d\n",recv_ret);

    } 
    else if (recv_ret == -IPCF_HAL_E_TIMEOUT)
    {
            printf("Recv timeout: ret=%d\n", recv_ret);

    }
    else 
    {
        response_msg.resize(recv_ret); 
    }

    return recv_ret; // Return the result 
}

// Generic IPC send helper
int ipc_send_msg(const std::vector<uint8_t>& transmit_msg) 
{
    // Send the message to MCU
    const int send_ret = ipcfhal_send(&ipcf_generic_ch_tx, transmit_msg.data(), static_cast<int>(transmit_msg.size()));
    if (send_ret < 0) {
        printf(" send to MCU failed!\n");
        return -1; 
    }
    return send_ret; // Return the result 
}

// Generic IPC receive helper
int ipc_receive_msg(std::vector<uint8_t>& buf, size_t max_len, int timeout_ms)
{
    if (max_len == 0) {
        return 0;
    }

    // Ensure buffer has the requested capacity
    buf.resize(max_len);

    const int recv_ret = hb_ipcfhal_recv(buf.data(), static_cast<uint32_t>(max_len), timeout_ms, &ipcf_generic_ch);
    if (recv_ret != -IPCF_HAL_E_TIMEOUT && recv_ret < 0) {
        printf("ipc_receive_msg: recv failed: %d\n", recv_ret);
       
    }

    if (recv_ret == -IPCF_HAL_E_TIMEOUT) {
        printf("ipc_receive_msg: recv timeout\n");
        
    }

    // Success: resize buffer to actual received length
    buf.resize(recv_ret);
    return recv_ret;
}
void cleanup_ipc()
{
    printf("Cleaning up IPC channels.\n");
    if (flag_initialized)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch);
    }
    if (flag_initialized_tx)
    {
        hb_ipcfhal_deinit(&ipcf_generic_ch_tx);
    }
}

#ifndef DV_TEST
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

    if (initialize_ipc())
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

    while (Executable::stopMain == false)
    {
        app.Run();
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }

    printf("[INFO] Application shutting down\n");

    close(fd);
    // Call cleanup function 
    cleanup_ipc();
    auto deinit_ret = ara::core::Deinitialize();
    if (deinit_ret.HasValue() == false)
    {
        fprintf(stderr, "[ERROR] Failed to Deinitialize\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
#endif