#ifndef ARA_CORE_FUTURE_H_
#define ARA_CORE_FUTURE_H_

#include "ara/core/result.h"
#include "ara/core/error_code.h"

namespace ara {
namespace core {

template<typename T, typename E = ErrorCode>
class Future {
public:
    Future() = default;
    
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_FUTURE_H_