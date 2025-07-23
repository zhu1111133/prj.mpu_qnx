#ifndef UTILS_ZSTRING_VIEW
#define UTILS_ZSTRING_VIEW

#include <ara/core/abort.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

namespace ara
{
namespace core
{
namespace internal
{

template <class CharT, class Traits = std::char_traits<CharT>>
class basic_zstring_view : public basic_string_view<CharT, Traits>
{
    using ViewT = basic_string_view<CharT, Traits>;
    template <class Alloc>
    using StrT = basic_string<CharT, Traits, Alloc>;

public:
    /// @brief default constructor
    ///     points to empty null-terminated string
    constexpr basic_zstring_view() noexcept : ViewT("\0", 0)
    { }

    /// @brief copying is allowed
    constexpr basic_zstring_view(const basic_zstring_view&) noexcept = default;

    /// @brief moving is allowed
    constexpr basic_zstring_view(basic_zstring_view&&) noexcept = default;

    /// @brief copy assignment is fine
    constexpr basic_zstring_view&
    operator=(const basic_zstring_view&) noexcept = default;

    /// @brief move assignment is fine
    constexpr basic_zstring_view&
    operator=(basic_zstring_view&&) noexcept = default;

    /// @brief constructable from string which is always null-terminated
    template <class Alloc = std::allocator<CharT>>
    constexpr basic_zstring_view(const StrT<Alloc>& str) noexcept : ViewT(str)
    { }

    /// @brief not constructible from string_view
    ///     can't be guaranteed that they are null-terminated
    constexpr basic_zstring_view(ViewT) = delete;

    /// @brief not constructible const char* or
    ///     can't be guaranteed that they are null-terminated
    constexpr basic_zstring_view(typename ViewT::const_pointer) = delete;

    /// @brief not constructible const char* + size_t
    ///     can't be guaranteed that they are null-terminated
    constexpr basic_zstring_view(typename ViewT::const_pointer, typename ViewT::size_type) = delete;

    /// @brief not constructible from const string&&
    ///     ensure that a temporary cannot be used
    template <class Alloc = std::allocator<CharT>>
    constexpr basic_zstring_view(const StrT<Alloc>&&) = delete;

    /// @brief constructible from string
    ///     available so that named constructor usage is a superset of all
    ///     constructors
    template <class Alloc = std::allocator<CharT>>
    static constexpr basic_zstring_view
    FromNullTerminated(const StrT<Alloc>& str) noexcept
    {
        return basic_zstring_view(str);
    }

    /// @brief constructible from self (essentially copy constructor)
    ///     available so that named constructor usage is a superset of all
    ///     constructors
    static constexpr basic_zstring_view
    FromNullTerminated(basic_zstring_view zv) noexcept
    {
        return zv;
    }

    /// @brief constructible from string_view
    /// @warning UB if not null-terminated (we will try to abort)
    /// @detail it's potentially UB to check past the end of a StringView,
    ///     however we require that the user has placed a null-terminator there
    ///     or calling this function is UB, so if we commit any UB by checking
    ///     for a null-terminator it's because the user has committed UB by
    ///     calling this function without ensuring one exists
    static constexpr basic_zstring_view
    FromNullTerminated(ViewT sv) noexcept
    {

        if (sv[sv.size()] != '\0')
        {
            ara::core::Abort("First character past the end of input is not a "
                             "null character.");
        };

        std::size_t pos { sv.find('\0') };

        if (pos != sv.npos)
        {
            if (pos != (sv.size() - 1))
            {
                ara::core::Abort("Input cannot contain non-terminating null character.");
            };
        };

        return basic_zstring_view(sv, internal_t {});
    }

    /*
    // not constructible from const char*
    // user should create a string_view or pass the size instead
    static constexpr basic_zstring_view
    FromNullTerminated(ViewT::const_pointer buf) = delete;

     Would like to have above function (deleted), but we want below function more
     So that we can construct from string literals
    */

    /// @brief constructible from char[n]
    /// @warning UB if not null terminated
    template <std::size_t N>
    static constexpr basic_zstring_view
    FromNullTerminated(const char (&arr)[N]) noexcept
    {
        return FromNullTerminated(ara::core::StringView(arr, N));
    }

    /// @brief constructible from const char* + size_t
    /// @warning UB if not null terminated (we will try to abort)
    static constexpr basic_zstring_view
    FromNullTerminated(typename ViewT::const_pointer buf, typename ViewT::size_type size) noexcept
    {
        return FromNullTerminated(ara::core::StringView(buf, size));
    }

    /// @brief not constructible from const string&&
    ///     ensure that a temporary cannot be used
    template <class Alloc = std::allocator<CharT>>
    static constexpr basic_zstring_view
    FromNullTerminated(const StrT<Alloc>&&) = delete;

protected:
    /// @brief .substr() is not supported (may remove null terminator)
    using ViewT::substr;

    /// @brief .remove_suffix() is not supported (may remove null terminator)
    using ViewT::remove_prefix;

private:
    /// @brief tag type for internal overloads
    struct internal_t
    { };

    /// @brief dangerously construct from a checked string_view
    constexpr basic_zstring_view(ViewT sv, internal_t) noexcept : ViewT(sv)
    { }
};

}  // namespace internal

using ZStringView = ara::core::internal::basic_zstring_view<char>;

}  // namespace core
}  // namespace ara

#endif  // UTILS_ZSTRING_VIEW
