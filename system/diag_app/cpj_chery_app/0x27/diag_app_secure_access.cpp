//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <algorithm>
#include <ara/core/promise.h>
#include <iostream>
#include <diag_app_secure_access.h>
#include "diag_app_ipc.h"

using diagapp::SEC_LEVEL1_SUBFUN_01;
using diagapp::SEC_LEVEL1_SUBFUN_02;
using diagapp::SEC_LEVEL9_SUBFUN_11;
using diagapp::SEC_LEVEL9_SUBFUN_12;
using diagapp::SID_SECURITY_ACCESS;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::ARRAY_INDEX_0;
using diagapp::ARRAY_INDEX_1;
using diagapp::ARRAY_INDEX_2;
using diagapp::ARRAY_INDEX_3;
using diagapp::POS_RESP_SECURITY_ACCESS;
using diagapp::NRC_78;

namespace ara {
namespace diag {
namespace swc1 {

std::int32_t SendSecurityAccessRequestWithPolling(const uint8_t subfunc_to_request,
                                                  const std::vector<uint8_t>& request_data,
                                                  std::vector<uint8_t>& response_msg)
{
    std::vector<uint8_t> request_msg;
    request_msg.push_back(SID_SECURITY_ACCESS);
    request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));
    std::ignore = request_msg.insert(request_msg.cend(), request_data.cbegin(), request_data.cend());

    const std::int32_t result = diagapp::ipc_request_response(request_msg, response_msg);
    if (result != 0)
    {
        std::cout << "diagapp::ipc_request_response:" << result << std::endl;
    }

    if (result > 0)
    {
        const uint8_t txid = response_msg[ARRAY_INDEX_1];

        while (response_msg[ARRAY_INDEX_0] == NRC_78)
        {
            std::cout << "[INFO] response_msg 0 is NRC78 " << std::endl;
            std::vector<uint8_t> poll_msg;
            poll_msg.push_back(SID_SECURITY_ACCESS);
            poll_msg.push_back(static_cast<uint8_t>(subfunc_to_request));
            poll_msg.push_back(txid);
            response_msg.resize(MAX_RESP_BUFFER_SIZE);
            const std::int32_t poll_result = diagapp::ipc_request_response(poll_msg, response_msg);
            std::ignore = poll_result;
            if (response_msg[ARRAY_INDEX_0] == NRC_78)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
            else
            {
                break;
            }
        }
    }

    return result;
}

SecurityAccessAppl::SecurityAccessAppl( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl1"))
   , m_OEMSeed{}
   ,m_OEMKey{}
{
    m_getSeedCalled = 0U;
    std::cout << "[INFO] SecurityAccessAppl constructor called" << std::endl;
}

SecurityAccessAppl::~SecurityAccessAppl() = default;

ara::core::Future<ara::core::Span<std::uint8_t>> SecurityAccessAppl::GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                              const ara::diag::MetaInfo&          meta_info,
                                                                              ara::diag::CancellationHandler      cancellation_handler )
{
    std::ignore = security_access_data_record;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

    m_getSeedCalled = 1U;
    std::cout << "[INFO] SecurityAccessAppl GetSeed called" << std::endl;

    const uint8_t subfunc_to_request = diagapp::SEC_LEVEL1_SUBFUN_01;
    const std::vector<uint8_t> request_data{};
    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const std::int32_t result = SendSecurityAccessRequestWithPolling(subfunc_to_request, request_data, response_msg);

    if (result > 0)
    {
        if (response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
        {
            m_OEMSeed.assign(&response_msg[ARRAY_INDEX_3], &response_msg[ARRAY_INDEX_3 + SEEDKEY_LENGTH]);
            const ara::core::Span<std::uint8_t> getSeed_output(m_OEMSeed.data(), m_OEMSeed.size());
            promise.set_value(getSeed_output);
        }
        else
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};
    std::cout << "[INFO] SecurityAccessAppl CompareKey called" << std::endl;

    if (0U == m_getSeedCalled)
    {
        std::cout << "Request ComapareKey: wrong sequence." << std::endl;
        promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
    }
    else
    {
        // Unlocking the server
        const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_02;
        std::vector<uint8_t> request_data;
        std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

        std::ignore = request_data.insert(request_data.cend(), key.cbegin(), std::next(key.cbegin(), SEEDKEY_LENGTH));

        const std::int32_t result = SendSecurityAccessRequestWithPolling(subfunc_to_request, request_data, response_msg);

        if (result > 0)
        {
            if (response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
            {
                std::cout << "Request ComapareKey: kKeyValid." << std::endl;
                promise.set_value(KeyCompareResultType::kKeyValid );
            }
            else
            {
                std::cout << "Request ComapareKey: kKeyInvalid." << std::endl;
                promise.set_value(KeyCompareResultType::kKeyInvalid );
            }
        }
        else
        {
            std::cout << "Request ComapareKey: ipc_request_response failed." << std::endl;
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }

        m_getSeedCalled = 0U;
    }

    return promise.get_future();
}

SecurityAccessProg::SecurityAccessProg( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl3"))
   , m_OEMSeed_Lev3{}
   ,m_OEMKey_Lev3{}
{
   std::cout << "[INFO] SecurityAccessProg constructor called" << std::endl;
   m_getSeedCalled_Lev3 = 0U;
}

SecurityAccessProg::~SecurityAccessProg() = default;

ara::core::Future<ara::core::Span<std::uint8_t>> SecurityAccessProg::GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                              const ara::diag::MetaInfo&          meta_info,
                                                                              ara::diag::CancellationHandler      cancellation_handler )
{
    std::ignore = security_access_data_record;
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

    m_getSeedCalled_Lev3 = 1U;
    std::cout << "[INFO] SecurityAccessProg GetSeed called" << std::endl;

    const uint8_t subfunc_to_request = diagapp::SEC_LEVEL9_SUBFUN_11;
    const std::vector<uint8_t> request_data{};
    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
    const std::int32_t result = SendSecurityAccessRequestWithPolling(subfunc_to_request, request_data, response_msg);

    if (result > 0)
    {
        if (response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
        {
            m_OEMSeed_Lev3.assign(&response_msg[ARRAY_INDEX_3], &response_msg[ARRAY_INDEX_3 + SEEDKEY_LENGTH]);
            const ara::core::Span<std::uint8_t> getSeed_output(m_OEMSeed_Lev3.data(), m_OEMSeed_Lev3.size());
            promise.set_value(getSeed_output);
        }
        else
        {
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }
    }
    else
    {
        promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
    }

    return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessProg::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
    std::ignore = meta_info;
    std::ignore = cancellation_handler;

    ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};
    std::cout << "[INFO] SecurityAccessProg CompareKey called" << std::endl;

    if (0U == m_getSeedCalled_Lev3)
    {
        std::cout << "Request ComapareKey: wrong sequence." << std::endl;
        promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
    }
    else
    {
        // Unlocking the server
        const uint8_t subfunc_to_request = SEC_LEVEL9_SUBFUN_12;
        std::vector<uint8_t> request_data;
        std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

        std::ignore = request_data.insert(request_data.cend(), key.cbegin(), std::next(key.cbegin(), SEEDKEY_LENGTH));

        const std::int32_t result = SendSecurityAccessRequestWithPolling(subfunc_to_request, request_data, response_msg);

        if (result > 0)
        {
            if (response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
            {
                std::cout << "Request ComapareKey: kKeyValid." << std::endl;
                promise.set_value(KeyCompareResultType::kKeyValid );
            }
            else
            {
                std::cout << "Request ComapareKey: kKeyInvalid." << std::endl;
                promise.set_value(KeyCompareResultType::kKeyInvalid );
            }
        }
        else
        {
            std::cout << "Request ComapareKey: ipc_request_response failed." << std::endl;
            promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
        }

        m_getSeedCalled_Lev3 = 0U;
    }

    return promise.get_future();
}

} // namespace swc1
} // namespace diag
} // namespace ara
