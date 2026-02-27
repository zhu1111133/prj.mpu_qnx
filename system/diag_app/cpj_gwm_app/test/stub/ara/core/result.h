#ifndef ARA_CORE_RESULT_H_
#define ARA_CORE_RESULT_H_

#include "ara/core/error_code.h"
#include <new>          
#include <utility>     

namespace ara {
namespace core {

template<typename T, typename E = ErrorCode>
class Result {
private:
    union {
        T mValue;
        E mError;
    };
    bool mHasValue;

public:
 
    Result(T const& value) : mHasValue(true) {
        new (&mValue) T(value);
    }

    
    Result(E const& error) : mHasValue(false) {
        new (&mError) E(error);
    }

    
    ~Result() {
        if (mHasValue) {
            mValue.~T();
        } else {
            mError.~E();
        }
    }

   
    Result(const Result&) = delete;
    Result& operator=(const Result&) = delete;

    bool HasValue() const {
        return mHasValue;
    }

    T& Value() {
        
        return mValue;
    }

    E& Error() {
        return mError;
    }
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_RESULT_H_
