#ifndef SRC_DIAG_APP_READ_H_
#define SRC_DIAG_APP_READ_H_

#include <diagapp/dataidentifier_myport.h>

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>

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
constexpr std::uint16_t DID_INSTALLATION_PROGRESS_F1BA = 0xF1BA;
constexpr std::uint16_t DID_LENGTH_F1BA = 8;
constexpr std::uint16_t DID_INSTALLATION_PROGRESS_F1AC = 0xF1AC;
constexpr std::uint16_t DID_LENGTH_F1AC = 2;
constexpr std::uint16_t DID_SW_INFO_F1BC = 0xF1BC;
constexpr std::uint16_t DID_LENGTH_F1BC = 63;
constexpr std::uint16_t DID_HW_INFO_F1BD = 0xF1BD;
constexpr std::uint16_t DID_LENGTH_F1BD = 39;
constexpr std::uint16_t DID_ECU_TYPE_F1D9 = 0xF1D9;
constexpr std::uint16_t DID_LENGTH_F1D9 = 1;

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

//ETH Device Master/Slave status read
// bool Read_ETH_Device_Status();

} // namespace diagapp

#endif