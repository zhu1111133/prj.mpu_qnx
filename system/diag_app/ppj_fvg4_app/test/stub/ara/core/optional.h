#ifndef ARA_CORE_OPTIONAL_H_
#define ARA_CORE_OPTIONAL_H_

namespace ara {
namespace core {

template <typename T>
class Optional {
public:
    Optional() : has_value_(false), value_{} {}
    Optional(const T& value) : has_value_(true), value_(value) {}

    bool has_value() const { return has_value_; }

    T value_or(const T& default_value) const
    {
        return has_value_ ? value_ : default_value;
    }

private:
    bool has_value_;
    T value_;
};

}  // namespace core
}  // namespace ara

#endif