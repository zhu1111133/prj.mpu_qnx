#ifndef ARA_CORE_PROMISE_H_
#define ARA_CORE_PROMISE_H_

#include "ara/core/future.h"
#include "ara/core/error_code.h"

#include <memory>

namespace ara {
namespace core {

template<typename T, typename E = ErrorCode>
class Promise {
public:
    Promise() : state_(std::make_shared<typename Future<T, E>::State>()) {}

    Future<T, E> get_future() {
        return Future<T, E>(state_);
    }

    void set_value(const T& value) {
        state_->value = value;
    }

    template<typename ErrT>
    void SetError(const ErrT& error) {
        (void)error;
    }

private:
    std::shared_ptr<typename Future<T, E>::State> state_;
};

template<typename E>
class Promise<void, E> {
public:
    Promise() : state_(std::make_shared<typename Future<void, E>::State>()) {}

    Future<void, E> get_future() {
        return Future<void, E>(state_);
    }

    void set_value() {
    }

    template<typename ErrT>
    void SetError(const ErrT& error) {
        (void)error;
    }

private:
    std::shared_ptr<typename Future<void, E>::State> state_;
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_PROMISE_H_