#ifndef ARA_COM_TYPES_H_
#define ARA_COM_TYPES_H_

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace ara {
namespace com {

class FindServiceHandle {};

class InstanceIdentifier {
public:
    InstanceIdentifier() = default;
    explicit InstanceIdentifier(const char*) {}
    explicit InstanceIdentifier(const std::string&) {}

    std::string ToString() const
    {
        return std::string{"1"};
    }
};

template <typename T>
using ServiceHandleContainer = std::vector<T>;

enum class SubscriptionState : std::uint8_t {
    kNotSubscribed = 0U,
    kSubscribed = 1U
};

template <typename T>
using SamplePtr = std::shared_ptr<T>;

} // namespace com
} // namespace ara

#endif // ARA_COM_TYPES_H_
