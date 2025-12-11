#ifndef ARA_CORE_RESULT_H_
#define ARA_CORE_RESULT_H_

#include "ara/core/error_code.h"
#include <variant>

namespace ara {
namespace core {

template<typename T, typename E = ErrorCode>
class Result {
    std::variant<T, E> mValue;
public:
    Result(T const& value) : mValue(value) {}
    Result(E const& error) : mValue(error) {}

    bool HasValue() const {
        return mValue.index() == 0;
    }

    T& Value() {
        return std::get<0>(mValue);
    }

    E& Error() {
        return std::get<1>(mValue);
    }
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_RESULT_H_