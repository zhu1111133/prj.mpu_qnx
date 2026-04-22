#include "diag_app_read.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>

// using diagapp::SID_READ_DID;
// using diagapp::POS_RESP_READ_DID;
// using diagapp::ARRAY_INDEX_0;
// using diagapp::MAX_RESP_BUFFER_SIZE;

namespace diagapp {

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



    ara::diag::GenericDataIdentifier::OperationOutput output;
    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput> promise;

    if (g_ipc_is_ready.load() == false) {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_READ_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(data_identifier >> BITS_PER_BYTE));
    request_msg.push_back(static_cast<uint8_t>(data_identifier & G_CONST_MASK_VALUE));

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
    const int result = ipc_request_response(request_msg, response_msg);

    if (result > 0
        && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID
        && response_msg[ARRAY_INDEX_1] == static_cast<uint8_t>(data_identifier >> BITS_PER_BYTE)
        && response_msg[ARRAY_INDEX_2] == static_cast<uint8_t>(data_identifier & G_CONST_MASK_VALUE)) {
        // Variable-length DID payload: 0x62 + DID_H + DID_L + data...
        output.responseData.assign(response_msg.begin() + ARRAY_INDEX_3, response_msg.begin() + result);
        promise.set_value(output);
    } else {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}

ara::core::Future<void> GwmReadWrite::Write(
    std::uint16_t data_identifier,
    ara::core::Span<const std::uint8_t> request_data,
    const ara::diag::MetaInfo& meta_info,
    ara::diag::CancellationHandler cancellation_handler)
{
    std::ignore = data_identifier;
    std::ignore = request_data;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<void> promise;
    // Current generic port is read-only.
    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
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