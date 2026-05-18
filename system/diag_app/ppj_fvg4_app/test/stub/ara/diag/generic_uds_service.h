#ifndef ARA_DIAG_GENERIC_UDS_SERVICE_H_
#define ARA_DIAG_GENERIC_UDS_SERVICE_H_

#include <cstddef>
#include <cstdint>
#include <vector>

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

    Span(const T* data, std::size_t size) : data_(data), size_(size) {}

    template<typename C>
    Span(const C& container) : data_(container.data()), size_(container.size()) {}

    const T* data() const { return data_; }

    std::size_t size() const { return size_; }

    const T& operator[](std::size_t index) const { return data_[index]; }

    const T* begin() const { return data_; }

    const T* end() const { return data_ + size_; }

private:
    const T* data_;
    std::size_t size_;
};

}  // namespace core

namespace diag {

class GenericUDSService {
public:
    struct OperationOutput {
        std::vector<std::uint8_t> responseData;
    };

    explicit GenericUDSService(ara::core::InstanceSpecifier)
    {
    }

    virtual ~GenericUDSService() = default;

    virtual ara::core::Future<OperationOutput> HandleMessage(
        std::uint8_t sid,
        ara::core::Span<const std::uint8_t> request_data,
        const MetaInfo& meta_info,
        CancellationHandler cancellation_handler) = 0;
};

}  // namespace diag
}  // namespace ara

#endif