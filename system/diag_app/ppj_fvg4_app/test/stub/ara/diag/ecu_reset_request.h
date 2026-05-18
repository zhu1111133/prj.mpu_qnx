#ifndef ARA_DIAG_ECU_RESET_REQUEST_H_
#define ARA_DIAG_ECU_RESET_REQUEST_H_

#include <cstdint>

#include "ara/core/future.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/optional.h"
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/meta_info.h"

namespace ara {
namespace diag {

enum class ResetRequestType : std::uint8_t
{
    kHardReset = 0x01U
};

class EcuResetRequest
{
public:
    explicit EcuResetRequest(const ara::core::InstanceSpecifier&) {}
    virtual ~EcuResetRequest() = default;

    virtual ara::core::Future<void> EnableRapidShutdown(
        bool enable,
        const MetaInfo& metaInfo,
        CancellationHandler cancellationHandler) = 0;

    virtual ara::core::Future<void> RequestReset(
        ResetRequestType resetType,
        ara::core::Optional<std::uint8_t> id,
        const MetaInfo& metaInfo,
        CancellationHandler cancellationHandler) = 0;

    virtual void ExecuteReset(const MetaInfo& metaInfo) = 0;
};

}  // namespace diag
}  // namespace ara

#endif