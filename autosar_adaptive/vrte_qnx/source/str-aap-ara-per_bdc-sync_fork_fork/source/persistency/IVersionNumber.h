/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IVERSIONNUMBER_H
#define PERSISTENCY_IVERSIONNUMBER_H

namespace persistency
{

/// @brief Interface-Class that represents a version number
class IVersionNumber
{
public:
    /// @brief Default constructor
    IVersionNumber() = default;

    /// @brief Virtual destructor
    virtual ~IVersionNumber() noexcept = default;

    /// @brief  Returns if the version number is valid (means that all parts could be extracted from the string)
    /// @return true if the version number is valid, false otherwise
    virtual bool
    isValid() const noexcept = 0;

    /// @brief     Check if the current version number is lower than the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is lower than rhs, false otherwise
    virtual bool
    isLowerThan(const IVersionNumber& rhs) const noexcept = 0;

    /// @brief     Check if the current version number is equal to the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is equal to rhs, false otherwise
    virtual bool
    isEqualTo(const IVersionNumber& rhs) const noexcept = 0;

    /// @brief     Check if the current version number is greater than the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is greater than rhs, false otherwise
    bool
    isGreaterThan(const IVersionNumber& rhs) const noexcept
    {
        return rhs.isLowerThan(*this);
    }

    /// @brief     Check if the current version number is greater than or equal to the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is greater than or equal to rhs, false otherwise
    bool
    isGreaterThanOrEqualTo(const IVersionNumber& rhs) const noexcept
    {
        return !(isLowerThan(rhs));
    }

    /// @brief     Check if the current version number is lower than or equal to the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is lower than or equal to rhs, false otherwise
    bool
    isLowerThanOrEqualTo(const IVersionNumber& rhs) const noexcept
    {
        return !(isGreaterThan(rhs));
    }

    /// @brief     Check if the current version number is not equal to the given version number
    /// @param[in] rhs The version number to be used for comparison
    /// @return    true if the current version number is not equal to rhs, false otherwise
    bool
    isNotEqualTo(const IVersionNumber& rhs) const noexcept
    {
        return !isEqualTo(rhs);
    }

protected:
    IVersionNumber(const IVersionNumber&) = default;
    IVersionNumber&
    operator=(const IVersionNumber&) = default;
    IVersionNumber(IVersionNumber&&) = default;
    IVersionNumber&
    operator=(IVersionNumber&&) = default;
};

}  // namespace persistency

#endif  // PERSISTENCY_IVERSIONNUMBER_H
