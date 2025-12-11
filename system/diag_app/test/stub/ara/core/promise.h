#ifndef ARA_CORE_PROMISE_H_
#define ARA_CORE_PROMISE_H_

#include "error_code.h" 
#include "future.h"     

namespace ara {
namespace core {


template <typename T, typename E = ara::core::ErrorCode>
class Promise {
public:
    Promise() = default;

    void SetError(const E& err) {
       
    }

    void set_value(T value) {
        
    }

    
    Future<T, E> get_future() {
        return Future<T, E>();
    }
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_PROMISE_H_