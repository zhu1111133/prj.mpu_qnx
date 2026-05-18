//! @copyright 2018-2025 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ServiceValidationApp.h"
#include "diag_app_ipc.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <ara/core/promise.h>

#include <iostream>
#include <iomanip>
#include <mutex>
#include <sstream>
#include <string>
#include <vector>

namespace
{
constexpr std::uint8_t kServiceDiagnosticSessionControl{0x10U};
constexpr std::uint8_t kProgrammingSessionSubFunction{0x02U};
constexpr std::uint8_t kPositiveResponseDiagnosticSessionControl{0x50U};
constexpr std::uint8_t kServiceSecurityAccess{0x27U};
constexpr std::uint8_t kSuppressPositiveResponseBit{0x80U};
constexpr ara::core::StringView kMetaInfoRequestHandle{"kRequestHandle"};

std::mutex g_validationIpcMutex;
std::mutex g_programmingRequestMutex;
std::string g_pendingProgrammingRequestHandle{};

std::string FormatBytes(const std::vector<std::uint8_t>& data)
{
   std::ostringstream stream;
   stream << std::hex << std::uppercase << std::setfill('0');

   for (std::size_t index = 0U; index < data.size(); ++index)
   {
      if (index != 0U)
      {
         stream << ' ';
      }

      stream << "0x" << std::setw(2) << static_cast<unsigned int>(data[index]);
   }

   return stream.str();
}

std::string MetaInfoValueToString(const ara::core::Optional<ara::core::StringView>& value)
{
   if (!value.HasValue())
   {
      return "N/A";
   }

   const ara::core::StringView text = value.Value();
   return std::string{text.data(), text.size()};
}

std::string GetRequestHandle(const ara::diag::MetaInfo& metaInfo)
{
   return MetaInfoValueToString(metaInfo.GetValue(kMetaInfoRequestHandle));
}

void StoreProgrammingRequestHandle(const std::string& requestHandle)
{
   std::lock_guard<std::mutex> lock(g_programmingRequestMutex);
   g_pendingProgrammingRequestHandle = requestHandle;
}

std::string ReadStoredProgrammingRequestHandle()
{
   std::lock_guard<std::mutex> lock(g_programmingRequestMutex);
   return g_pendingProgrammingRequestHandle;
}

void ClearStoredProgrammingRequestHandle()
{
   std::lock_guard<std::mutex> lock(g_programmingRequestMutex);
   g_pendingProgrammingRequestHandle.clear();
}

bool IsSuppressPositiveResponseRequested(ara::core::Span<const std::uint8_t> requestData)
{
   return (requestData.size() > 1U) && ((requestData[1] & kSuppressPositiveResponseBit) != 0U);
}

bool IsProgrammingSessionRequest(ara::core::Span<const std::uint8_t> requestData)
{
   return (requestData.size() > 1U) &&
          (requestData[0] == kServiceDiagnosticSessionControl) &&
          ((requestData[1] & static_cast<std::uint8_t>(~kSuppressPositiveResponseBit)) == kProgrammingSessionSubFunction);
}

ara::core::ErrorCode MakeResponsePendingError()
{
   return ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(diagapp::NRC_78));
}
} // anonymous namespace

namespace ara {

namespace diag {

namespace swc1 {

ServiceValidationAppl::ServiceValidationAppl( const ara::core::StringView& root_ctx )
   : ServiceValidation{ ara::core::InstanceSpecifier{ ara::core::String{ root_ctx } + "/diag_app_ApplicationComponent/validation" } }
{
}

ServiceValidationAppl::~ServiceValidationAppl() noexcept = default;
ara::core::Future<void> ServiceValidationAppl::Validate( ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   if (requestData.empty())
   {
      std::cout << "ServiceValidationAppl::Validate request data is empty, skip manufacturer validation" << std::endl;
      promise.set_value();
      return promise.get_future();
   }

   if( (requestData[0] == kServiceSecurityAccess) && IsSuppressPositiveResponseRequested(requestData) )
   {
      std::cout << "ServiceValidationAppl::Validate reject SecurityAccess suppress positive response request with NRC 0x12" << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );
      return promise.get_future();
   }

   if (IsProgrammingSessionRequest(requestData))
   {
      const std::string requestHandle = GetRequestHandle(metaInfo);
      std::cout << "ServiceValidationAppl::Validate received 0x10 0x02 with RequestHandle="
             << requestHandle << std::endl;

      std::lock_guard<std::mutex> lock(g_validationIpcMutex);
      std::vector<std::uint8_t> request_msg(requestData.begin(), requestData.end());
      std::vector<std::uint8_t> response_msg(diagapp::MAX_RESP_BUFFER_SIZE);
      const diagapp::IpcResult result = diagapp::ipc_request_response(request_msg, response_msg);

      std::cout << "ServiceValidationAppl::Validate STM IPC result=" << static_cast<int>(result)
                << ", request=[" << FormatBytes(request_msg) << "]"
                << ", response=[" << FormatBytes(response_msg) << "]" << std::endl;

      if ((result != diagapp::IpcResult::Ok) || (!response_msg.empty() && (response_msg[0] == diagapp::NRC_78)))
      {
         std::cout << "ServiceValidationAppl::Validate return NRC 0x78 for 0x10 0x02 because STM IPC is not ready; first response byte="
                   << (response_msg.empty() ? -1 : static_cast<int>(response_msg[0])) << std::endl;
         promise.SetError(MakeResponsePendingError());
         return promise.get_future();
      }

      if (response_msg.empty() ||
           (response_msg[0] != kPositiveResponseDiagnosticSessionControl))
      {
         std::cout << "ServiceValidationAppl::Validate reject 0x10 0x02 because STM IPC response is unexpected; first response byte="
                   << (response_msg.empty() ? -1 : static_cast<int>(response_msg[0])) << std::endl;
         promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
         return promise.get_future();
      }

      std::cout << "ServiceValidationAppl::Validate STM accepted 0x10 0x02 with first response byte="
                << static_cast<int>(response_msg[0]) << std::endl;

      StoreProgrammingRequestHandle(requestHandle);
      std::cout << "ServiceValidationAppl::Validate stored accepted 0x10 0x02 RequestHandle="
             << requestHandle << std::endl;
   }

   std::cout << "ServiceValidationAppl::Validate request accepted by manufacturer validation" << std::endl;
   promise.set_value();

   return promise.get_future();
}

ara::core::Future<void> ServiceValidationAppl::Confirmation( ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& metaInfo )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise;
   const std::string requestHandle = GetRequestHandle(metaInfo);
   const std::string storedRequestHandle = ReadStoredProgrammingRequestHandle();
   const bool isTrackedProgrammingRequest =
      (!storedRequestHandle.empty() && (requestHandle == storedRequestHandle));

   std::cout << "ServiceValidationAppl::Confirmation status=" << static_cast<int>(status)
             << ", RequestHandle=" << requestHandle
             << ", storedRequestHandle=" << storedRequestHandle
             << ", matchedProgrammingRequest=" << (isTrackedProgrammingRequest ? "true" : "false")
             << std::endl;

   if (isTrackedProgrammingRequest)
   {
      std::cout << "ServiceValidationAppl::Confirmation matched accepted 0x10 0x02 lifecycle callback"
                << std::endl;
      ClearStoredProgrammingRequestHandle();
   }

   promise.set_value();

   return promise.get_future();
}

} // namespace swc1

} // namespace diag

} // namespace ara
