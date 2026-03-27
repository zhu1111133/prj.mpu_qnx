#ifndef ARA_CORE_OPTIONAL_H_
#define ARA_CORE_OPTIONAL_H_

#include <cstddef>

namespace ara {
namespace core {

template<typename T>
class Optional {
public:
    Optional() = default;
    Optional(const T& value) : value_(value), has_value_(true) {}
    Optional(T&& value) : value_(std::move(value)), has_value_(true) {}
    
    bool has_value() const { return has_value_; }
    
    T& value() { return value_; }
    const T& value() const { return value_; }
    
private:
    T value_;
    bool has_value_ = false;
};

} // namespace core
} // namespace ara

#endif // ARA_CORE_OPTIONAL_H_
