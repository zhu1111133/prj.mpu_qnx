#ifndef SRC_DIAG_APP_ROUTINECONTROL_H_
#define SRC_DIAG_APP_ROUTINECONTROL_H_

#include <ara/diag/generic_routine.h> /*PRQA S 1012 ++*/

namespace diagapp {

constexpr std::uint16_t RID_FF12 = 0xFF12;

class DiagPlatformRid : public ara::diag::GenericRoutine
{
public:
    using Ptr = std::unique_ptr<DiagPlatformRid>;

    DiagPlatformRid() = delete;
    /// Explicit parameterized constructor
    DiagPlatformRid(ara::core::InstanceSpecifier insSpecifier);

    /// Copy Semantics
    DiagPlatformRid(const DiagPlatformRid&) = delete;
    /// Move Semantics
    DiagPlatformRid(DiagPlatformRid&& that) noexcept = delete;

    /// Copy Semantics
    DiagPlatformRid& operator=(const DiagPlatformRid& that) = delete;
    /// Move Semantics
    DiagPlatformRid& operator=(DiagPlatformRid&&) = delete;

    /// Virtual destructor
    ~DiagPlatformRid() override = default; /*PRQA S 0204 EOF*/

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
