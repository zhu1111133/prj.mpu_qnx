#include "diag_app_read_write_did.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <iostream>
#include <cstdint>

namespace diagapp {

constexpr auto kPollTimeout = std::chrono::milliseconds(25000);

cust_DIDList g_didList[] = {
    {DID_F031, DID_LENGTH_F031},
    {DID_F032, DID_LENGTH_F032},
    {DID_F189, DID_LENGTH_F189},
    {DID_F013, DID_LENGTH_F013},
    {DID_F190, DID_LENGTH_F190},
    {DID_F011, DID_LENGTH_F011},
    {DID_F186, DID_LENGTH_F186},
    {DID_4000, DID_LENGTH_4000},
    {DID_4080, DID_LENGTH_4080},
    {DID_4001, DID_LENGTH_4001},
    {DID_4002, DID_LENGTH_4002},
    {DID_4003, DID_LENGTH_4003},
    {DID_4004, DID_LENGTH_4004},
    {DID_4005, DID_LENGTH_4005},
    {DID_4008, DID_LENGTH_4008},
    {DID_4009, DID_LENGTH_4009},
    {DID_400B, DID_LENGTH_400B},
    {DID_400C, DID_LENGTH_400C},
    {DID_400D, DID_LENGTH_400D},
    {DID_F193, DID_LENGTH_F193},
    {DID_F195, DID_LENGTH_F195},
    {DID_F18C, DID_LENGTH_F18C},
    {DID_F197, DID_LENGTH_F197},
    {DID_4007, DID_LENGTH_4007},
    {DID_4C0F, DID_LENGTH_4C0F},
    {DID_470B, DID_LENGTH_470B},
    {DID_400F, DID_LENGTH_400F},
    {DID_4010, DID_LENGTH_4010},
    {DID_4011, DID_LENGTH_4011},
    {DID_0102, DID_LENGTH_0102},
    {DID_F091, DID_LENGTH_F091}
};
const size_t g_didListSize = sizeof(g_didList) / sizeof(g_didList[0]);

int findDIDIndex(std::uint16_t f_didValue_u16)
{
    for (size_t i = 0; i < g_didListSize; ++i)
    {
        if (g_didList[i].m_did_u16 == f_didValue_u16)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

DiagCustomerDid::DiagCustomerDid(ara::core::InstanceSpecifier insSpecifier)
    : ara::diag::GenericDataIdentifier{std::move(insSpecifier)}
{
    std::cout << "[INFO] DiagCustomerDid constructor called" << std::endl;
}

ara::core::Future<ara::diag::GenericDataIdentifier::OperationOutput>
DiagCustomerDid::Read(std::uint16_t dataIdentifier, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    std::cout << "[INFO] DID read: " << dataIdentifier << std::endl;

    ara::core::Promise<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> promise;
    // we make a promise of OperationOutput and ErrorCode (default if not written)
    ara::diag::GenericDataIdentifier::OperationOutput operationOutput{};
    uint8_t txid = 0;
    // Response data of positive respone message
    switch (dataIdentifier)
    {
        case DID_F031:
        case DID_F032:
        case DID_F189:
        case DID_F013:
        case DID_F190:
        case DID_F011:
        case DID_4000:
        case DID_4080:
        case DID_4001:
        case DID_4002:
        case DID_4003:
        case DID_4004:
        case DID_4005:
        case DID_F193:
        case DID_F195:
        case DID_F18C:
        case DID_F197:
        case DID_4007:
        case DID_4C0F:
        case DID_470B:
        case DID_400F:
        case DID_4010:
        case DID_4011:
        case DID_0102:
        case DID_F091:
        {
            if (g_ipc_is_ready.load() == false)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            const int index = findDIDIndex(dataIdentifier);
            if (index < 0)
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
                return promise.get_future();
            }

            std::vector<uint8_t> request_msg;
            request_msg.push_back(SID_READ_DID); // SID
            request_msg.push_back(static_cast<uint8_t>(dataIdentifier >> BITS_PER_BYTE));
            request_msg.push_back(static_cast<uint8_t>(dataIdentifier & G_CONST_MASK_VALUE));
            std::uint16_t l_did_length_u16 = 0u;

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
            const std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
            if (result != 0)
            {
                std::cout << "diagapp::ipc_request_response:" << result << std::endl;
            }

            if (result > 0)
            {
                if (response_msg[0] == NRC_78)
                {
                    txid = response_msg[1];
                    std::cout << "[INFO] response_msg 1: " << static_cast<int>(txid) << std::endl;
                }
                const auto poll_start_time = std::chrono::high_resolution_clock::now();

                while (response_msg[0] == NRC_78)
                {
                    const auto elapsed = std::chrono::high_resolution_clock::now() - poll_start_time;
                    if (elapsed > kPollTimeout)
                    {
                        std::cout << "[ERROR] Polling timeout exceeded " << std::endl;
                        txid++;
                        // if txid reaches 0, reset to 1
                        if (txid == 0)
                        {
                            txid = 1;
                        }
                    }
                    
                    std::cout << "[INFO] response_msg 0 is NRC78 " << std::endl;
                    std::vector<uint8_t> poll_msg;
                    poll_msg.push_back(SID_READ_DID);
                    poll_msg.push_back(txid);
                    response_msg.resize(MAX_RESP_BUFFER_SIZE);
                    std::int32_t poll_result = diagapp::ipc_request_response(poll_msg, response_msg);
                    std::ignore = poll_result;
                    if (response_msg[0] == NRC_78)
                    {
                        std::this_thread::sleep_for(std::chrono::milliseconds(10));
                    }
                    else
                    {
                        break;
                    }
                }

                if (response_msg[0] == NRC_22)
                {
                    std::cout << "[INFO] response_msg 0 is NRC22 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                }
                else if (response_msg[0] == NRC_10)
                {
                    std::cout << "[INFO] response_msg 0 is NRC10 " << std::endl;
                    promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralReject));
                }
                else
                {
                    std::cout << "[INFO] response_msg 0 is 62 " << std::endl;
                    if (dataIdentifier != DID_F091)
                    {
                        l_did_length_u16 = g_didList[index].m_length_u16;
                    }
                    else
                    {
                        l_did_length_u16 = static_cast<std::uint16_t>(sizeof(response_msg) - ARRAY_INDEX_3);
                    }
                    
                    operationOutput.responseData.assign(response_msg.begin() + ARRAY_INDEX_3, response_msg.begin() + ARRAY_INDEX_3 + l_did_length_u16);
                    promise.set_value(operationOutput);
                }

                return promise.get_future();
            }
            else
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }

            break;
        }
        case DID_F186:
        {
            ara::core::Vector<ara::diag::Conversation::ConversationRef> rbdy_session;
            rbdy_session = ara::diag::Conversation::GetAllConversations();
            std::uint8_t session = 0U;
            if(!rbdy_session.empty())
            {
                for(ara::diag::Conversation& conversation : rbdy_session)
                {
                    session=(std::uint8_t)conversation.GetDiagnosticSession().Value();
                }
            }

            operationOutput.responseData = std::vector<std::uint8_t>{session};

            promise.set_value(operationOutput);

            break;
        }
        case DID_4008:
        {
            std::uint8_t link_status = 0U;
            const std::int32_t link_status_ret = diagapp::read_link_status(link_status);
            if (link_status_ret < 0)
            {
                std::cout << "diagapp::read_link_status failed with ret: " << link_status_ret << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }
            else
            {
                std::cout << "diagapp::read_link_status success with ret: " << link_status_ret << std::endl;
                std::cout << "Link status: " << static_cast<int>(link_status) << std::endl;

                const std::uint8_t response_byte = (link_status != 0) ? 0x01U : 0x00U;
                operationOutput.responseData = std::vector<std::uint8_t>{response_byte};
                promise.set_value(operationOutput);
            }
            break;
        }
        case DID_4009:
        {
            std::uint8_t worst_SQI_status = 0U;
            const std::int32_t read_worst_SQI_ret = diagapp::read_worst_SQI_status(worst_SQI_status);
            if (read_worst_SQI_ret < 0)
            {
                std::cout << "diagapp::read_worst_SQI_status failed with ret: " << read_worst_SQI_ret << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }
            else
            {
                std::cout << "diagapp::read_worst_SQI_status success with ret: " << read_worst_SQI_ret << std::endl;
                std::cout << "Worst SQI status: " << static_cast<int>(worst_SQI_status) << std::endl;

                std::vector<std::uint8_t> response_data(DID_LENGTH_4009, 0x00U);
                response_data[0] = static_cast<std::uint8_t>(worst_SQI_status);
                operationOutput.responseData = std::move(response_data);
                promise.set_value(operationOutput);
            }
            break;
        }
        case DID_400B:
        {
            std::uint8_t SQI_status = 0U;
            const std::int32_t read_SQI_ret = diagapp::read_SQI_status(SQI_status);
            if (read_SQI_ret < 0)
            {
                std::cout << "diagapp::read_SQI_status failed with ret: " << read_SQI_ret << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }
            else
            {
                std::cout << "diagapp::read_SQI_status success with ret: " << read_SQI_ret << std::endl;
                std::cout << "SQI status: " << static_cast<int>(SQI_status) << std::endl;

                std::vector<std::uint8_t> response_data(DID_LENGTH_400B, 0x00U);
                response_data[0] = static_cast<std::uint8_t>(SQI_status);
                operationOutput.responseData = std::move(response_data);
                promise.set_value(operationOutput);
            }
            break;
        }
        case DID_400C:
        {
            std::uint8_t master_slave_status = 0U;
            const std::int32_t read_master_slave_ret = diagapp::read_master_slave_status(master_slave_status);
            if (read_master_slave_ret < 0)
            {
                std::cout << "diagapp::read_master_slave_status failed with ret: " << read_master_slave_ret << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }
            else
            {
                std::cout << "diagapp::read_master_slave_status success with ret: " << read_master_slave_ret << std::endl;
                std::cout << "Master/Slave status: " << static_cast<int>(master_slave_status) << std::endl;

                const std::uint8_t response_byte = (master_slave_status != 0) ? 0x01U : 0x00U;
                operationOutput.responseData = std::vector<std::uint8_t>{response_byte};
                promise.set_value(operationOutput);
            }
            break;
        }
        case DID_400D:
        {
            std::uint8_t test_mode_status = 0U;
            const std::int32_t read_test_mode_ret = diagapp::read_test_mode_status(test_mode_status);
            if (read_test_mode_ret < 0)
            {
                std::cout << "diagapp::read_test_mode_status failed with ret: " << read_test_mode_ret << std::endl;
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
                return promise.get_future();
            }
            else
            {
                std::cout << "diagapp::read_test_mode_status success with ret: " << read_test_mode_ret << std::endl;
                std::cout << "Test mode status: " << static_cast<int>(test_mode_status) << std::endl;

                std::vector<std::uint8_t> response_data(DID_LENGTH_400D, 0x00U);
                response_data[0] = static_cast<std::uint8_t>(test_mode_status);
                operationOutput.responseData = std::move(response_data);
                promise.set_value(operationOutput);
            }
            break;
        }
        default:
        {
            std::cout << "[INFO] Unsupported DID:" << std::hex << dataIdentifier << std::endl;
            promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange);
            break;
        }
    }
    return promise.get_future();
}

ara::core::Future<void>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
DiagCustomerDid::Write(std::uint16_t dataIdentifier, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler)
{
    std::ignore = metaInfo;
    std::ignore = cancellationHandler;

    std::cout << "[INFO] DID write: " << dataIdentifier << std::endl;

    ara::core::Promise<void> promise;

    if (g_ipc_is_ready.load() == false)
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }

    const int index = findDIDIndex(dataIdentifier);
    if (index < 0)
    {
        std::cout << "[ERROR] DID not found " << std::endl;
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
        return promise.get_future();
    }

    const std::uint16_t l_did_length_u16 = g_didList[index].m_length_u16;

    std::vector<uint8_t> request_msg;
    uint8_t txid = 0;

    request_msg.push_back(SID_WRITE_DID); // SID
    request_msg.push_back(static_cast<uint8_t>(dataIdentifier >> BITS_PER_BYTE));
    request_msg.push_back(static_cast<uint8_t>(dataIdentifier & G_CONST_MASK_VALUE));
    request_msg.insert(request_msg.cend(), requestData.cbegin() , requestData.cbegin() + l_did_length_u16);

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

    const std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
    if (result != 0)
    {
        std::cout << "diagapp::ipc_request_response:" << result << std::endl;
    }

    if (result > 0)
    {
        txid = response_msg[1];

        std::cout << "[INFO] response_msg 1: " << static_cast<int>(txid) << std::endl;

        while (response_msg[0] == NRC_78)
        {
            std::cout << "[INFO] response_msg 0 is NRC78 " << std::endl;
            std::vector<uint8_t> poll_msg;
            poll_msg.push_back(SID_WRITE_DID);
            poll_msg.push_back(txid);
            response_msg.resize(MAX_RESP_BUFFER_SIZE);
            std::int32_t poll_result = diagapp::ipc_request_response(poll_msg, response_msg);
            std::ignore = poll_result;
            if (response_msg[0] == NRC_78)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else
            {
                break;
            }
        }

        if (response_msg[0] == NRC_31)
        {
            std::cout << "[INFO] response_msg 0 is NRC31 " << std::endl;
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kRequestOutOfRange));
        }
        else if (response_msg[0] == NRC_72)
        {
            std::cout << "[INFO] response_msg 0 is NRC72 " << std::endl;
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kGeneralProgrammingFailure));
        }
        else
        {
            std::cout << "[INFO] response_msg 0 is 6E " << std::endl;
            promise.set_value();
        }

        return promise.get_future();
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        return promise.get_future();
    }
}

} // namespace diagapp
