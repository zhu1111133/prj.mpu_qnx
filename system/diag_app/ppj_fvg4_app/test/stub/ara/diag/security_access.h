#ifndef ARA_DIAG_SECURITY_ACCESS_H_
#define ARA_DIAG_SECURITY_ACCESS_H_

#include <cstdint>

#include "ara/core/future.h"
#include "ara/core/instance_specifier.h"
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/meta_info.h"

namespace ara {
namespace core {

template<typename T>
class Span {
public:
    Span() : data_(nullptr), size_(0U) {}

    Span(T* data, std::size_t size) : data_(data), size_(size) {}

    template<typename C>
    Span(const C& container) : data_(const_cast<T*>(container.data())), size_(container.size()) {}

    T* data() const { return data_; }

    std::size_t size() const { return size_; }

    T& operator[](std::size_t index) const { return data_[index]; }

private:
    T* data_;
    std::size_t size_;
};

}  // namespace core

namespace diag {

enum class KeyCompareResultType : std::uint8_t {
    kKeyValid = 0U,
    kKeyInvalid = 1U
};

class SecurityAccess {
public:
    explicit SecurityAccess(ara::core::InstanceSpecifier)
    {
    }

    virtual ~SecurityAccess() = default;

    virtual ara::core::Future<ara::core::Span<std::uint8_t>> GetSeed(
        ara::core::Span<const std::uint8_t> security_access_data_record,
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) = 0;

    virtual ara::core::Future<KeyCompareResultType> CompareKey(
        ara::core::Span<const std::uint8_t> key,
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler) = 0;
};

}  // namespace diag
}  // namespace ara

#endif