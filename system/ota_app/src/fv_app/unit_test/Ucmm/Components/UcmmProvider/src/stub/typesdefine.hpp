#ifndef UCMM_PROVIDER_TYPESDEFINE_STUB_HPP
#define UCMM_PROVIDER_TYPESDEFINE_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class DataMgr
{
public:
    using Ptr = std::shared_ptr<DataMgr>;
};

class OtaPersistence
{
public:
    static void setTransferState(const swupdate::per::Persistence::Ptr&, const ara::core::String&)
    {
    }
};

template <typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;

enum class ApplicationErrorType : int
{
    Ok = 0,
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
