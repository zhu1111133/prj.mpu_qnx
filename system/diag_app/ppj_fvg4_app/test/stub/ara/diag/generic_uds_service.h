#ifndef ARA_DIAG_GENERIC_UDS_SERVICE_H_
#define ARA_DIAG_GENERIC_UDS_SERVICE_H_

#include <cstdint>
#include <vector>
#include "ara/core/future.h"
#include "ara/core/span.h"
#include "ara/core/instance_specifier.h"
#include "ara/diag/meta_info.h"
#include "ara/diag/cancellation_handler.h"

namespace ara {
namespace diag {

class GenericUDSService {
public:
    struct OperationOutput {
        std::vector<std::uint8_t> responseData;
    };
    
    GenericUDSService() = default;
    GenericUDSService(const ara::core::InstanceSpecifier& instance) {}
    
    virtual ~GenericUDSService() = default;
    
    virtual ara::core::Future<OperationOutput> HandleMessage(
        std::uint8_t sid,
        ara::core::Span<const std::uint8_t> request_data,
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) = 0;
};

} // namespace diag
} // namespace ara

#endif // ARA_DIAG_GENERIC_UDS_SERVICE_H_
