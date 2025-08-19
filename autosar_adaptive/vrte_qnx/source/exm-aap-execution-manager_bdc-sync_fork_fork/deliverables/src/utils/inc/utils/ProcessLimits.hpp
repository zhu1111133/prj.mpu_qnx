//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      ProcessLimits.hpp
/// @brief     Declaration/Definition of ProcessLimits
/// @author    Yohan Pistor
//====================================================================================
#ifndef UTILS_PROCESSLIMITS_HPP
#define UTILS_PROCESSLIMITS_HPP

#include "utils/PrimaryConfig.hpp"
#include "utils/vector.hpp"

namespace exm
{

namespace utils
{

/// @brief class defining a process limit.
///
class ProcessLimit
{
public:
    using LimitValue = uint64_t;

    enum class LimitType : uint8_t
    {
        INVALID = 0,  ///< Invalid type
        CPU,          ///< Maximum amount of CPU time
        STACK,        ///< The maximum size of process stack
        ADDRESSSPACE, ///< Mapped address space
        HEAP,         ///< Process heap memory size
    };

    /// @brief Default Constructor
    ProcessLimit() : type(LimitType::INVALID), value(0U) {}

    /// @brief Constructor
    ProcessLimit(LimitType type_, LimitValue value_) : type(type_), value(value_) {}

    /// @brief Destructor
    virtual ~ProcessLimit() = default;

    /// @brief Copy constructor
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 35375 - The default constructor member initialization is not required.", false) */
    // clang-format on
    ProcessLimit(const ProcessLimit& other) = default;

    /// @brief Copy assignment operator
    ProcessLimit& operator=(const ProcessLimit& other)
    {
        if (this != &other)
        {
            this->type = other.type;
            this->value = other.value;
        }

        return *this;
    }

    /// @brief Checks against a defined limit type
    /// @param[in] type_ Type to be checked
    /// @return true Limit is of defined type
    bool IsOfType(LimitType type_) const
    {
        return (type_ == type);
    }

    /// @brief Gets the process limit value
    /// @return LimitValue Value of the limit
    LimitValue GetLimitValue() const
    {
        return value;
    }

    /// @brief Gets the process limit type
    /// @return LimitType Type of the limit
    LimitType GetLimitType() const
    {
        return type;
    }

private:
    LimitType type;   ///< Type of the process limit
    LimitValue value; ///< Value of the process limit
};

class ProcessLimits
{
public:
    /// @brief Constructor
    ProcessLimits() : limits() {}

    /// @brief Destructor
    virtual ~ProcessLimits() = default;

    /// @brief No copy constructor needed.
    ProcessLimits(const ProcessLimits&) = delete;

    /// @brief copy assignment operator
    ProcessLimits& operator=(const ProcessLimits& other)
    {
        if (this != &other)
        {
            this->limits = other.limits;
        }

        return *this;
    }

    /// @brief Pushes a process limit
    /// @param[in] plimit Process limit
    /// @return OK on success, GENERAL_ERROR on failures
    StdReturnType PushLimit(const utils::ProcessLimit& plimit);

    /// @brief Clears a process limit
    void ClearLimit();

    /// @brief Gets the process limit for a given type
    /// @param[in]  type_ Process limit type
    /// @param[out] value_ Value of the process limit
    /// @return OK on Success, INVALID_STATE if limit is not set
    StdReturnType GetLimitByType(ProcessLimit::LimitType type_, ProcessLimit::LimitValue& value_) const;

private:
    /// @brief Checks whether a specific type of limit is already set
    /// @param[in] type_ Process limit type
    /// @return true Limit is already set
    bool IsLimitAlreadySet(ProcessLimit::LimitType type_) const;

    /// @brief Vector to hold process limits
    vector<ProcessLimit, MAX_PROCESS_LIMITS> limits;
};

} // namespace utils
} // namespace exm

#endif
