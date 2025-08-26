#ifndef CRYPTO_UTIL_ARACOREINITIALIZER
#define CRYPTO_UTIL_ARACOREINITIALIZER

#include <iostream>

#include "ara/core/initialization.h"

namespace ara
{
namespace crypto
{

/// @brief Helper class for doing ara::core::Initialize/Deinitialize RAII style 
/// @details Uses std::cout since ara-log cannot be used without ara::core::[De]Initialize()
class AraCoreInitializer final
{
public:
    /// @brief copy constructor
    AraCoreInitializer(const AraCoreInitializer&) = delete;
    /// @brief copy assignment operator
    AraCoreInitializer& operator=(const AraCoreInitializer&) = delete;
    /// @brief move constructor
    AraCoreInitializer(AraCoreInitializer&&) = delete;
    /// @brief move assignment
    AraCoreInitializer& operator=(AraCoreInitializer&&) = delete;

    /// @brief default constructor
    AraCoreInitializer() = default;

    /// @brief calls ara::core::Deinitialize
    ~AraCoreInitializer()
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto res = ara::core::Deinitialize();
        if (!res)
        {
            std::cout << "ara::core::Deinitialize() failed: " << res.Error().Message() << "\n";
        }
    }

    /// @brief calls ara::core::Initialize
    static bool Init() noexcept
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        const auto res = ara::core::Initialize();
        if (!res)
        {
            std::cout << "ara::core::Initialize() failed: " << res.Error().Message() << "\n";
            return false;
        }
        return true;
    }
};

} // namespace crypto
} // namespace ara

#endif
