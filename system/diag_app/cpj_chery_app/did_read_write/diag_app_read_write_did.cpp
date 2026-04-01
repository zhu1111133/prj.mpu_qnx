#include "diag_app_read_write_did.h"
#include "diag_app_ipc.h"
#include <ara/core/error_code.h>
#include "ara/diag/diag_uds_nrc_error_domain.h"


#include <iostream>
#include <cstdint>

namespace diagapp {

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
    {DID_470B, DID_LENGTH_470B}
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

            std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
            const int result = ipc_request_response(request_msg, response_msg);
            if (result != 0)
            {
                std::cout << "ipc_request_response:" << result << std::endl;
            }

            if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_READ_DID)
            {
                const std::uint16_t l_did_length_u16 = g_didList[index].m_length_u16;
                operationOutput.responseData.assign(response_msg.begin() + ARRAY_INDEX_3, response_msg.begin() + ARRAY_INDEX_3 + l_did_length_u16);
                promise.set_value(operationOutput);
            }
            else
            {
                promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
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
            std::vector<std::uint8_t> Data(DID_LENGTH_4008, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_4009:
        {
            std::vector<std::uint8_t> Data(DID_LENGTH_4009, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_400B:
        {
            std::vector<std::uint8_t> Data(DID_LENGTH_400B, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_400C:
        {
            std::vector<std::uint8_t> Data(DID_LENGTH_400C, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

            break;
        }
        case DID_400D:
        {
            std::vector<std::uint8_t> Data(DID_LENGTH_400D, 0x00);
            operationOutput.responseData.assign(Data.begin(), Data.end());

            promise.set_value(operationOutput);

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

    const int result = ipc_request_response(request_msg, response_msg);
    if (result != 0)
    {
        std::cout << "ipc_request_response:" << result << std::endl;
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
            int poll_result = ipc_request_response(poll_msg, response_msg);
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
