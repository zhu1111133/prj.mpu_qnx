#ifndef ARA_CORE_PROMISE_H_
#define ARA_CORE_PROMISE_H_

#include "ara/core/future.h"
#include "ara/core/error_code.h"

namespace ara {
namespace core {

template<typename T, typename E = ErrorCode>
class Promise {
public:
    Promise() = default;

    Future<T, E> get_future() {
        return Future<T, E>();
    }

    void set_value(const T& value) {
        (void)value;
    }

    void SetError(const E& error) {
        (void)error;
    }
};

template<typename E>
class Promise<void, E> {
public:
    Promise() = default;

    Future<void, E> get_future() {
        return Future<void, E>();
    }

    void set_value() {
    }

    void SetError(const E& error) {
        (void)error;
    }
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_PROMISE_H_