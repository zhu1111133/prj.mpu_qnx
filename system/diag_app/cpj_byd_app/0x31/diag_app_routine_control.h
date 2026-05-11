// PRQA S 2203 EOF # Bulk suppress from qacli-view-analysis.csv iteration 2 aggressive low-severity policy
#ifndef SRC_DIAG_APP_ROUTINE_CONTROL_H_
#define SRC_DIAG_APP_ROUTINE_CONTROL_H_

//PRQA S 2300,1800,2120,2203 EOF
extern bool g_reset_flag;

#include <ara/diag/generic_routine.h> /*PRQA S 1012 ++*/
#include <ara/core/error_code.h>
#include <ara/core/promise.h>
#include <vector>

namespace diagapp {

constexpr std::uint16_t RID_0203 = 0x0203;
constexpr std::uint16_t RID_FF14 = 0xFF14;

class DiagCustomerRid : public ara::diag::GenericRoutine
{
public:
    using Ptr = std::unique_ptr<DiagCustomerRid>;

    DiagCustomerRid() = delete;
    /// Explicit parameterized constructor
    DiagCustomerRid(const ara::core::InstanceSpecifier& insSpecifier);

    /// Copy Semantics
    DiagCustomerRid(const DiagCustomerRid&) = delete;
    /// Move Semantics
    DiagCustomerRid(DiagCustomerRid&& that) noexcept = delete;

    /// Copy Semantics
    DiagCustomerRid& operator=(const DiagCustomerRid& that) = delete;
    /// Move Semantics
    DiagCustomerRid& operator=(DiagCustomerRid&&) = delete;

    /// Virtual destructor
    ~DiagCustomerRid() override = default; /*PRQA S 0204 EOF*/

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override; // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override; // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override; // PRQA S 2008 # this function parameter is defined by VRTE code gen, can't modify

private:
};

bool SendRoutineRequestWithPolling(const std::vector<uint8_t>& request_msg,
                                   std::vector<uint8_t>& response_msg,
                                   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode>& promise);

bool SetPositiveResponse(std::vector<uint8_t>& response_msg,
                         std::size_t payloadLen,
                         ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode>& promise);

} // namespace diagapp

#endif
