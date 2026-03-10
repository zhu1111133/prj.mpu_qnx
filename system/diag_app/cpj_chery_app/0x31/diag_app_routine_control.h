#ifndef SRC_DIAG_APP_ROUTINE_CONTROL_H_
#define SRC_DIAG_APP_ROUTINE_CONTROL_H_

#include <diagapp/diagnosticroutineinterface.h>

namespace diagapp {

class Diag_RoutineControl_0203 : public DiagnosticRoutineInterface {
public:
    Diag_RoutineControl_0203(const ara::core::StringView& root_ctx);

    ara::core::Future<DiagnosticRoutineInterface::StartOutput> Start(
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) override;
};

} // namespace diagapp

#endif
