//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2025] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file cstring_view.h
//==============================================================================================

#ifndef ARA_CORE_EXTENSION_CSTRING_VIEW_H_
#define ARA_CORE_EXTENSION_CSTRING_VIEW_H_

#include "ara/core/abort.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace ara {
namespace core {
namespace extension {
namespace internal {

/// @brief A readonly view over a contiguous sequence of characters, the storage of which is owned by another object.
///        This view is guaranteed to be null-terminated
template <class CharT, class Traits = std::char_traits<CharT>>
class basic_cstring_view final : public ara::core::internal::basic_string_view<CharT, Traits> {
    using ViewT = ara::core::internal::basic_string_view<CharT, Traits>;
    template <class Alloc>
    using StrT = ara::core::internal::basic_string<CharT, Traits, Alloc>;

   public:
    /// @brief Default constructor. Constructs a CStringView of an empty, null-terminated string
    constexpr basic_cstring_view() noexcept : ViewT("", 0) {
    }

    /// @brief Copy constructor. Constructs a CStringView from another CStringView.
    /// @param other  The CStringView to copy
    constexpr basic_cstring_view(const basic_cstring_view&) noexcept = default;

    /// @brief Move constructor. Constructs a CStringView by moving from another CStringView.
    /// @param other  The CStringView to move
    constexpr basic_cstring_view(basic_cstring_view&&) noexcept = default;

    /// @brief Copy assignment operator. Assigns a CStringView from another CStringView.
    /// @param other  The CStringView to copy
    constexpr basic_cstring_view& operator=(const basic_cstring_view&) noexcept = default;

    /// @brief Move assignment operator. Assigns a CStringView by moving from another CStringView.
    /// @param other  The CStringView to move
    constexpr basic_cstring_view& operator=(basic_cstring_view&&) noexcept = default;

    /// @brief Constructs a CStringView over an ara::core::String object
    /// @param str  The String object to construct a view over
    /// @attention This constructor aborts if the String object contains null characters other than the null terminator.
    ///            Otherwise, the length of the view would be larger than that of the underlying C string, which would
    ///            be truncated at the first null character.
    template <class Alloc = std::allocator<CharT>>
    explicit basic_cstring_view(const StrT<Alloc>& str) noexcept {
        if (str.find('\0') != StrT<Alloc>::npos) {
            Abort("[core-types][CStringView][FATAL] String contains intermediate null character");
        } else {
            ViewT::operator=(str);
        }
    }

    /// @brief Constructs a CStringView over a region in memory defined by a pointer and a length
    /// @param p Pointer to the start of the underlying range
    /// @param size Distance of the end of the underlying range from the start
    /// @attention This constructor aborts if the pointer is null, if there is no null char at p+size or if the range
    ///            [p, p+size) contains null characters.
    explicit basic_cstring_view(typename ViewT::const_pointer p, typename ViewT::size_type size) noexcept {
        if (p == nullptr) {
            Abort("[core-types][CStringView][FATAL] nullptr passed to CStringView constructor");
        }
        if (*(p + size) != '\0') {
            Abort("[core-types][CStringView][FATAL] CStringView not constructed from null-terminated string");
        }
        if (std::find(p, p + size, '\0') != p + size) {
            Abort(
                "[core-types][CStringView][FATAL] CStringView constructed from string with intermediate null character");
        }
        ViewT::operator=(ViewT(p, size));
    }

    /// @brief Constructor taking an rvalue reference to a String object. This constructor is deleted.
    /// @tparam Alloc The allocator type of the String object
    /// @param str  The String object to construct a view over
    template <class Alloc = std::allocator<CharT>>
    constexpr basic_cstring_view(StrT<Alloc>&&) = delete;

    /// @brief Constructor taking an rvalue reference to a CStringView object. This constructor is deleted.
    /// @param cv  The CStringView object to construct a view over
    constexpr basic_cstring_view(ViewT&&) = delete;

    /// @brief Constructor taking a const pointer. This constructor is deleted.
    /// @param ptr  The const pointer to construct a view over
    constexpr basic_cstring_view(typename ViewT::const_pointer) = delete;

    /// @brief Constructor taking a StringView object. This constructor is deleted.
    /// @param sv The StringView object to construct a view over
    constexpr basic_cstring_view(const ViewT& sv) noexcept = delete;

    /// @brief Returns a pointer the underlying C-string
    /// @return Pointer to the underlying C-string
    constexpr typename ViewT::const_pointer c_str() const noexcept {
        return ViewT::data();
    }

    /// @brief Constructs a CStringView over an ara::core::String object
    ///        This may fail if the String object contains null characters other than the null terminator
    /// @tparam Alloc The allocator type of the String object
    /// @param str The String object to construct a view over
    /// @return A Result containing the constructed CStringView or an ErrorCode
    template <class Alloc = std::allocator<CharT>>
    static Result<basic_cstring_view> FromNullTerminated(const StrT<Alloc>& str) noexcept {
        if (str.find('\0') != StrT<Alloc>::npos) {
            return Result<basic_cstring_view>::FromError(CoreErrc::kInvalidArgument);
        }
        return basic_cstring_view(str);
    }

    /// @brief Constructs a CStringView from another CStringView
    /// @param cv The CStringView to copy
    /// @return A Result containing the copied CStringView
    static Result<basic_cstring_view> FromNullTerminated(basic_cstring_view cv) noexcept {
        return cv;
    }

    /// @brief Tries to construct a CStringView from a const pointer and a length.
    ///        This may fail if the pointer is null, the view is not null-terminated or
    ///        if the range [p, p+size) contains null characters
    /// @param p Pointer to the start of the underlying range
    /// @param size Length of the underlying range
    /// @return A Result containing either the constructed CStringView or an ErrorCode
    static Result<basic_cstring_view> FromNullTerminated(typename ViewT::const_pointer p,
                                                         typename ViewT::size_type size) noexcept {
        if (p == nullptr || *(p + size) != '\0' || std::find(p, p + size, '\0') != p + size) {
            return Result<basic_cstring_view>::FromError(CoreErrc::kInvalidArgument);
        }

        return basic_cstring_view(p, size);
    }

    /// @brief Tries to construct a CStringView from a pair of iterators.
    ///        This may fail if last is smaller than first, if the range [first, last)
    ///        is not null-terminated or if it contains null characters
    /// @tparam It The iterator type
    /// @param first First iterator of the underlying range
    /// @param last Last iterator of the underlying range
    /// @return A Result containing either the constructed CStringView or an ErrorCode
    template <typename It, typename std::enable_if<!std::is_same<typename std::iterator_traits<It>::value_type,
                                                                 void>::value>::type* = nullptr>
    static Result<basic_cstring_view> FromNullTerminated(It first, It last) {
        auto length = std::distance(first, last);
        if (length < 0) {
            return Result<basic_cstring_view>::FromError(CoreErrc::kInvalidArgument);
        }
        return FromNullTerminated(&(*first), static_cast<typename ViewT::size_type>(length));
    }

   private:
    using ViewT::operator=;

    using ViewT::substr;

    using ViewT::remove_suffix;
};

}  // namespace internal

using CStringView = internal::basic_cstring_view<char>;

}  // namespace extension

}  // namespace core
}  // namespace ara

/// @brief Specialization of std::hash for ara::core::extension::internal::basic_cstring_view<CharT>
/// @note ara::core::CStringView corresponds to ara::core::extension::internal::basic_cstring_view<char>
/// @tparam CharT character type
template <typename CharT>
// RULECHECKER_comment(1, 1, check_template_specialization_location, "Template specialization cannot be declared in the same file as the primary template.", true)
struct std::hash<ara::core::extension::internal::basic_cstring_view<CharT>> {
    using result_type = std::size_t;

    /// @brief Function call operator to retrieve the hash value
    ///
    /// @param k  the ara::core::extension::CStringView to be hashed.
    /// @returns the hash value
    result_type operator()(ara::core::extension::internal::basic_cstring_view<CharT> const& s) const noexcept {
        return ara::core::internal::string_hasher_impl(s.data(), s.length());
    }
};

#endif  // ARA_CORE_EXTENSION_CSTRING_VIEW_H_
