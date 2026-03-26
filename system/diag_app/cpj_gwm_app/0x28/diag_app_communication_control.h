#ifndef DIAG_APP_COMMUNICATION_CONTROL_H
#define DIAG_APP_COMMUNICATION_CONTROL_H

#include <ara/diag/generic_uds_service.h>
#include <ara/core/string_view.h>

namespace diagapp {

class DiagnosticCommunicationControlHandler final : public ara::diag::GenericUDSService
{
public:
    explicit DiagnosticCommunicationControlHandler(const ara::core::StringView& root_ctx);

    ~DiagnosticCommunicationControlHandler() override = default;

    ara::core::Future<ara::diag::GenericUDSService::OperationOutput> HandleMessage(
        std::uint8_t sid,
        ara::core::Span<const std::uint8_t> requestData,
        const ara::diag::MetaInfo& metaInfo,
        ara::diag::CancellationHandler cancellationHandler) override;
};

} // namespace diagapp

#endif // DIAG_APP_COMMUNICATION_CONTROL_H
