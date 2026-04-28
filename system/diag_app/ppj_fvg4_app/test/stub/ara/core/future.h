#ifndef ARA_CORE_FUTURE_H_
#define ARA_CORE_FUTURE_H_

#include "ara/core/result.h"
#include "ara/core/error_code.h"

#include <memory>

namespace ara {
namespace core {

template<typename T, typename E = ErrorCode>
class Future {
public:
    struct State {
        T value{};
    };

    Future() : state_(std::make_shared<State>()) {}

    explicit Future(std::shared_ptr<State> state) : state_(std::move(state)) {}

    T get()
    {
        return state_->value;
    }

private:
    std::shared_ptr<State> state_;
};

template<typename E>
class Future<void, E> {
public:
    struct State {};

    Future() : state_(std::make_shared<State>()) {}

    explicit Future(std::shared_ptr<State> state) : state_(std::move(state)) {}

    void get()
    {
    }

private:
    std::shared_ptr<State> state_;
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_FUTURE_H_