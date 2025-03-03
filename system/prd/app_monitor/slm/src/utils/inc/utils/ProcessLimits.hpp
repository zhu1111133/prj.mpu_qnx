#ifndef UTILS_PROCESSLIMITS_HPP
#define UTILS_PROCESSLIMITS_HPP

#include <vector>
#include "utils/PrimaryConfig.hpp"

namespace prd
{

namespace utils
{

class ProcessLimit
{
public:
    typedef uint64_t LimitValue;

    enum class LimitType : uint8_t
    {
        INVALID = 0,
        CPU,
        STACK,
        ADDRESSSPACE,
        HEAP,
    };

    ProcessLimit(LimitType type, LimitValue value)
        : type_(type)
        , value_(value) {}

    virtual ~ProcessLimit() = default;

    ProcessLimit(const ProcessLimit& other) = default;

    ProcessLimit& operator=(const ProcessLimit &other) = default;

    ProcessLimit(ProcessLimit&&) = default;
    ProcessLimit& operator=(ProcessLimit&&) = default;

    bool is_same_type(LimitType type) const { return type == type_; }

    LimitValue get_limit_value() const { return value_; }
    LimitType get_limit_type() const { return type_; }

private:
    LimitType type_{LimitType::INVALID};
    LimitValue value_{0};
};

class ProcessLimits
{
public:
    ProcessLimits() = default;

    virtual ~ProcessLimits() = default;

    ProcessLimits(const ProcessLimits&) = delete;
    ProcessLimits& operator=(const ProcessLimits &other)
    {
        if (this != &other) {
            this->limits_ = other.limits_;
        }

        return *this;
    }

    bool push_limit(const utils::ProcessLimit &plimit);

    bool get_value_by(ProcessLimit::LimitType type, ProcessLimit::LimitValue &value) const;
 
private:
    bool is_already_set(ProcessLimit::LimitType type) const;

    std::vector<ProcessLimit> limits_{};
};

} // namespace utils
} // namespace prd

#endif
