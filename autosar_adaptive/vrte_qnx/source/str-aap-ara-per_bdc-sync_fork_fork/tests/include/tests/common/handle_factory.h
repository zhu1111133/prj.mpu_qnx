/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_COMMON_HANDLE_FACTORY_H
#define TESTS_COMMON_HANDLE_FACTORY_H

#include <ara/per/shared_handle.h>
#include <ara/per/unique_handle.h>

#include <memory>

namespace ara
{
namespace per
{

/// @brief Helper class used to publicly construct handles because their constructors are private.
class HandleFactory
{
public:
    /// @brief Create SharedHandle<T> from std::shared_ptr<T>.
    template <class T>
    [[nodiscard]] static SharedHandle<T>
    CreateSharedHandle(std::shared_ptr<T> sp) noexcept
    {
        return SharedHandle<T>(std::move(sp));
    }

    /// @brief Create UniqueHandle<T> from std::unique_ptr<T>.
    template <class T>
    [[nodiscard]] static UniqueHandle<T>
    CreateUniqueHandle(std::unique_ptr<T>&& up) noexcept
    {
        return UniqueHandle<T>(std::move(up));
    }
};

}  // namespace per
}  // namespace ara

#endif  // TESTS_COMMON_HANDLE_FACTORY_H
