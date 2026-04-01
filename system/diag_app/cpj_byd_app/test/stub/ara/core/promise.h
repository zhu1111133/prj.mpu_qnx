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
       
    }

    void SetError(const E& error) {
        
    }
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_PROMISE_H_