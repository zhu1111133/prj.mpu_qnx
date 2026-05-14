#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_

#include <diagapp/dataidentifier_myport.h>

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <ara/diag/internal/diagnosticconversation_proxy.h>
#include <ara/exec/execution_client.h>
#include <ara/runtime.h>
#include <memory>
#include <exception>

// Define ETH Device Master/Slave
#define DWCEQOS_CMD_TESTMODE1    1000
#define DWCEQOS_CMD_TESTMODE2    1001
#define DWCEQOS_CMD_TESTMODE3    1002
#define DWCEQOS_CMD_TESTMODE4    1003
#define DWCEQOS_CMD_TESTMODE5    1004
#define DWCEQOS_CMD_EXITTESTMODE    1005
#define DWCEQOS_CMD_LINKSTATUS    1006
#define DWCEQOS_CMD_SQI    1007
#define DWCEQOS_CMD_MASTER_SLAVE    1008
#define DWCEQOS_CMD_READ_TESTMODE  1017
#define DWCEQOS_CMD_READ_MASTER_SLAVE  1018

namespace diagapp {

// ReadDataByIdentifier
constexpr std::uint16_t DID_INSTALLATION_PROGRESS_OBD_F1AC = 0xF1AC;
constexpr std::uint16_t DID_LENGTH_F1AC = 2;
constexpr std::uint16_t DID_INSTALLATION_PROGRESS_F1BA = 0xF1BA;
constexpr std::uint16_t DID_LENGTH_F1BA = 8;
constexpr std::uint16_t DID_LOGFILE_INFORMATION_F1BB = 0xF1BB;
constexpr std::uint16_t DID_LENGTH_F1BB = 113;
constexpr std::uint16_t DID_SOFTWARE_INFORMATION_F1BC = 0xF1BC;
constexpr std::uint16_t DID_LENGTH_F1BC = 63;
constexpr std::uint16_t DID_HARDWARE_INFORMATION_F1BD = 0xF1BD;
constexpr std::uint16_t DID_LENGTH_F1BD = 39;
constexpr std::uint16_t DID_DIAGNOSTIC_SECURITY_AUTH_MODE_F1EF = 0xF1EF;
constexpr std::uint16_t DID_LENGTH_F1EF = 1;
constexpr std::uint16_t DID_VEHICLE_MANUFACTURER_SPARE_PART_NUMBER_F187 = 0xF187;
constexpr std::uint16_t DID_LENGTH_F187 = 13;
constexpr std::uint16_t DID_SYSTEM_SUPPLIER_IDENTIFIER_F18A = 0xF18A;
constexpr std::uint16_t DID_LENGTH_F18A = 5;
constexpr std::uint16_t DID_ECU_SERIAL_NUMBER_F18C = 0xF18C;
constexpr std::uint16_t DID_LENGTH_F18C = 10;
constexpr std::uint16_t DID_SYSTEM_SUPPLIER_HW_VERSION_NUMBER_F193 = 0xF193;
constexpr std::uint16_t DID_LENGTH_F193 = 10;
constexpr std::uint16_t DID_SYSTEM_SUPPLIER_SW_VERSION_NUMBER_F195 = 0xF195;
constexpr std::uint16_t DID_LENGTH_F195 = 15;
constexpr std::uint16_t DID_CAN_MATRIX_VERSION_F1A2 = 0xF1A2;
constexpr std::uint16_t DID_LENGTH_F1A2 = 19;
constexpr std::uint16_t DID_VEHICLE_IDENTIFICATION_NUMBER_F190 = 0xF190;
constexpr std::uint16_t DID_LENGTH_F190 = 17;
constexpr std::uint16_t DID_ECU_LEVEL_NETWORK_CONFIG_F1B1 = 0xF1B1;
constexpr std::uint16_t DID_LENGTH_F1B1 = 31;
constexpr std::uint16_t DID_VEHICLE_MANUFACTURER_SW_VERSION_F189 = 0xF189;
constexpr std::uint16_t DID_LENGTH_F189 = 15;
constexpr std::uint16_t DID_VEHICLE_MANUFACTURER_CALIBRATION_SW_VERSION_F1C0 = 0xF1C0;
constexpr std::uint16_t DID_LENGTH_F1C0 = 15;
constexpr std::uint16_t DID_VEHICLE_MANUFACTURER_BOOT_SW_VERSION_F1C1 = 0xF1C1;
constexpr std::uint16_t DID_LENGTH_F1C1 = 15;
constexpr std::uint16_t DID_UIN_F1C5 = 0xF1C5;
constexpr std::uint16_t DID_LENGTH_F1C5 = 20;
constexpr std::uint16_t DID_NODE_ADDRESS_F1B3 = 0xF1B3;
constexpr std::uint16_t DID_LENGTH_F1B3 = 9;
constexpr std::uint16_t DID_NAME_F1B5 = 0xF1B5;
constexpr std::uint16_t DID_LENGTH_F1B5 = 3;
constexpr std::uint16_t DID_TOOL_VERSION_F1B6 = 0xF1B6;
constexpr std::uint16_t DID_LENGTH_F1B6 = 8;
constexpr std::uint16_t DID_COMPID_1_F1B4 = 0xF1B4;
constexpr std::uint16_t DID_LENGTH_F1B4 = 31;
constexpr std::uint16_t DID_COMPID_2_F1B9 = 0xF1B9;
constexpr std::uint16_t DID_LENGTH_F1B9 = 31;
constexpr std::uint16_t DID_COMPID_3_F1BE = 0xF1BE;
constexpr std::uint16_t DID_LENGTH_F1BE = 31;
constexpr std::uint16_t DID_VEHICLE_MODEL_F112 = 0xF112;
constexpr std::uint16_t DID_LENGTH_F112 = 20;
constexpr std::uint16_t DID_ECU_TYPE_F1D9 = 0xF1D9;
constexpr std::uint16_t DID_LENGTH_F1D9 = 1;
constexpr std::uint16_t DID_LINK_STATUS_F1E5 = 0xF1E5;
constexpr std::uint16_t DID_LENGTH_F1E5 = 1;
constexpr std::uint16_t DID_SQI_THRESHOLD_F1E6 = 0xF1E6;
constexpr std::uint16_t DID_LENGTH_F1E6 = 1;
constexpr std::uint16_t DID_SQI_F1E8 = 0xF1E8;
constexpr std::uint16_t DID_LENGTH_F1E8 = 1;
constexpr std::uint16_t DID_POLARITY_DETECTION_STATUS_F1E9 = 0xF1E9;
constexpr std::uint16_t DID_LENGTH_F1E9 = 1;
constexpr std::uint16_t DID_MAC_ADDRESS_F1EC = 0xF1EC;
constexpr std::uint16_t DID_LENGTH_F1EC = 6;
constexpr std::uint16_t DID_NEIGHBOR_PROP_DELAY_F1D4 = 0xF1D4;
constexpr std::uint16_t DID_LENGTH_F1D4 = 13;
constexpr std::uint16_t DID_SIGNAL_LINES_CURRENT_STATUS_F1D5 = 0xF1D5;
constexpr std::uint16_t DID_LENGTH_F1D5 = 1;
constexpr std::uint16_t DID_SWITCH_ARL_TABLE_F1D6 = 0xF1D6;
constexpr std::uint16_t DID_LENGTH_F1D6 = 7;
constexpr std::uint16_t DID_MASTER_SLAVE_STATUS_F1D7 = 0xF1D7;
constexpr std::uint16_t DID_LENGTH_F1D7 = 1;
constexpr std::uint16_t DID_TEST_MODE_STATUS_F1D8 = 0xF1D8;
constexpr std::uint16_t DID_LENGTH_F1D8 = 1;

class MyReadWrite : public DataIdentifier_MyPort {
public:
    MyReadWrite(const ara::core::StringView& root_ctx);

    ara::core::Future<DataIdentifier_MyPort::Output> Read(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class GwmReadWrite : public ara::diag::GenericDataIdentifier {
public:
    GwmReadWrite(const ara::core::StringView& root_ctx);

    ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput> Read(
        std::uint16_t data_identifier,
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;

    ara::core::Future<void> Write(
        std::uint16_t data_identifier,
        ara::core::Span<const std::uint8_t> request_data,
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

class TcpDisconnectApp
{
public:
   TcpDisconnectApp();
   ~TcpDisconnectApp();
   void waitForServiceAndTrigger( uint16_t clientAddress );
private:
   void onServiceAvailable(
      ara::com::ServiceHandleContainer<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType> handles,
      ara::com::FindServiceHandle findHandle );
   std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> m_conversationProxy;
   std::mutex              m_mutex;
   std::condition_variable m_cv;
   bool                    m_triggered { false };
   uint16_t                m_clientAddress { 0x1001 };
};
//ETH Device Master/Slave status read
// bool Read_ETH_Device_Status();

} // namespace diagapp

#endif