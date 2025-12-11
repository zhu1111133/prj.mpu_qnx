#ifndef ARA_CORE_PROMISE_H_
#define ARA_CORE_PROMISE_H_

#include "error_code.h" // Include our ErrorCode stub

namespace ara {
namespace core {

// Forward declare Future since Promise uses it
template <typename T>
class Future;

template <typename T>
class Promise {
public:
    Promise() = default;

    // The method that was causing the error
    void SetError(const ErrorCode& err) {
        // Stub implementation can be empty
    }

    void set_value(T value) {
        // Stub implementation
    }

    Future<T> get_future() {
        // Stub implementation
        return Future<T>();
    }
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_PROMISE_H_