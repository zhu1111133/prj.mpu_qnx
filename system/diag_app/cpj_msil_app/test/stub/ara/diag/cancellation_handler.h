#ifndef ARA_DIAG_CANCELLATION_HANDLER_H_
#define ARA_DIAG_CANCELLATION_HANDLER_H_

namespace ara {
namespace diag {

class CancellationHandler {
public:
    CancellationHandler() = default;
    bool IsCanceled() const { return false; }
};

}  // namespace diag
}  // namespace ara

#endif // ARA_DIAG_CANCELLATION_HANDLER_H_
