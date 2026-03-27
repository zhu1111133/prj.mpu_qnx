#ifndef SRC_DIAG_APP_ROUTINE_CONTROL_H_
#define SRC_DIAG_APP_ROUTINE_CONTROL_H_

#include <ara/diag/generic_routine.h> /*PRQA S 1012 ++*/

namespace diagapp {

constexpr std::uint16_t RID_FF12 = 0xFF12;

class DiagCustomerRid : public ara::diag::GenericRoutine
{
public:
    using Ptr = std::unique_ptr<DiagCustomerRid>;

    DiagCustomerRid() = delete;
    /// Explicit parameterized constructor
    DiagCustomerRid(ara::core::InstanceSpecifier insSpecifier);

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
    Start(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    Stop(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

    ara::core::Future<ara::diag::GenericRoutine::OperationOutput>
    RequestResults(std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler) override;

private:
};

} // namespace diagapp

#endif
