/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef ARA_PER_HANDLE_FACTORY_H
#define ARA_PER_HANDLE_FACTORY_H

#include <ara/per/shared_handle.h>
#include <ara/per/unique_handle.h>

#include <memory>

namespace ara
{
namespace per
{

/// @brief Helper class used to publicly construct handles because their constructors are private.
// coverity[autosar_cpp14_m3_4_1_violation] warning erroneously applied at class level instead of member level.
class HandleFactory
{
public:
    /// @brief Create SharedHandle<T> from std::shared_ptr<T>.
    template <class T>
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    // coverity[autosar_cpp14_m3_4_1_violation] Grouping the CreateHandle functions helps decrease code complexity
    [[nodiscard]] static SharedHandle<T>
    CreateSharedHandle(std::shared_ptr<T> sp) noexcept
    {
        return SharedHandle<T>(std::move(sp));
    }

    /// @brief Create UniqueHandle<T> from std::unique_ptr<T>.
    template <class T>
    // coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
    // coverity[autosar_cpp14_m3_4_1_violation] Grouping the CreateHandle functions helps decrease code complexity
    [[nodiscard]] static UniqueHandle<T>
    CreateUniqueHandle(std::unique_ptr<T>&& up) noexcept
    {
        return UniqueHandle<T>(std::move(up));
    }
};

}  // namespace per
}  // namespace ara

#endif  // ARA_PER_HANDLE_FACTORY_H
