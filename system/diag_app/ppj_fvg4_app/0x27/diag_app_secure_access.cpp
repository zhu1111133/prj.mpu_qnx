//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
//#include "TestApps_fileParser.h"
#include <algorithm>
#include <ara/core/promise.h>
#include <iostream>
#include <utility>
#include <diag_app_secure_access.h>
#include "diag_app_ipc.h"

using diagapp::SEC_LEVEL1_SUBFUN_01;
using diagapp::SEC_LEVEL1_SUBFUN_02;
using diagapp::SID_SECURITY_ACCESS;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::ARRAY_INDEX_0;
using diagapp::ARRAY_INDEX_1;
using diagapp::POS_RESP_SECURITY_ACCESS;

namespace {

template <typename T>
ara::core::Future<T> MakeDiagErrorFuture(ara::diag::DiagUdsNrcErrc errc) noexcept
{
   try
   {
      ara::core::Promise<T, ara::core::ErrorCode> promise {};
      auto future = promise.get_future();
      promise.SetError(ara::core::ErrorCode(errc));
      return future;
   }
   catch (...)
   {
      return ara::core::Future<T> {};
   }
}

} // namespace

namespace ara {
namespace diag {
namespace swc1 {

SecurityAccessAppl::SecurityAccessAppl( ara::core::String context )
   : SecurityAccess{ara::core::InstanceSpecifier(ara::core::String(std::move(context)) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl1")},
     m_OEMSeed{},
     m_OEMKey{},
     m_getSeedCalled{0U}
{
}

SecurityAccessAppl::~SecurityAccessAppl() noexcept = default;

ara::core::Future<ara::core::Span<std::uint8_t>> SecurityAccessAppl::GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                              const ara::diag::MetaInfo&          meta_info,
                                                                              ara::diag::CancellationHandler      cancellation_handler )
{
   try
   {
      std::ignore = security_access_data_record;
      std::ignore = meta_info;
      std::ignore = cancellation_handler;

      ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};
      auto future = promise.get_future();

      const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_01;
      std::vector<std::uint8_t> request_msg;
      request_msg.reserve(2U);

      request_msg.push_back(SID_SECURITY_ACCESS);
      request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));

      std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
      const diagapp::IpcResult result = diagapp::ipc_request_response(request_msg, response_msg);

      if (result == diagapp::IpcResult::Ok &&
          response_msg.size() > 3U &&
          response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
      {
         m_OEMSeed = {response_msg[2], response_msg[3]};
         const ara::core::Span<std::uint8_t> getSeed_output(m_OEMSeed.data(), m_OEMSeed.size());
         m_getSeedCalled = 1U;
         promise.set_value(getSeed_output);
      }
      else
      {
         m_getSeedCalled = 0U;
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
      }

      return future;
   }
   catch (...)
   {
      m_getSeedCalled = 0U;
      return MakeDiagErrorFuture<ara::core::Span<std::uint8_t>>(
         ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
   }
}

// PRQA S 2008 # Signature required by base class/interface; cannot change to reference.
ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   try
   {
      std::ignore = meta_info;
      std::ignore = cancellation_handler;

      ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};
      auto future = promise.get_future();

      if (0U == m_getSeedCalled)
      {
         std::cout << "Request ComapareKey: wrong sequence." << std::endl;
         promise.SetError(ara::diag::DiagUdsNrcErrc::kRequestSequenceError);
         return future;
      }

      if (key.size() < 2U)
      {
         m_getSeedCalled = 0U;
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
         return future;
      }

      const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_02;
      std::vector<std::uint8_t> request_msg;
      std::vector<std::uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);
      request_msg.reserve(4U);

      request_msg.push_back(SID_SECURITY_ACCESS);
      request_msg.push_back(subfunc_to_request);
      request_msg.push_back(key[0]);
      request_msg.push_back(key[1]);

      const diagapp::IpcResult result = diagapp::ipc_request_response(request_msg, response_msg);

      if (result == diagapp::IpcResult::Ok &&
          response_msg.size() > 1U &&
          response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS &&
          response_msg[ARRAY_INDEX_1] == subfunc_to_request)
      {
         promise.set_value(KeyCompareResultType::kKeyValid);
      }
      else
      {
         promise.set_value(KeyCompareResultType::kKeyInvalid);
      }

      m_getSeedCalled = 0U;
      return future;
   }
   catch (...)
   {
      m_getSeedCalled = 0U;
      return MakeDiagErrorFuture<KeyCompareResultType>(
          ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect);
   }
}

} // namespace swc1
} // namespace diag
} // namespace ara
