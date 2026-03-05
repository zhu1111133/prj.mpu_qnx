//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file string.h
/// @brief Interface to class ara::core::String
//==============================================================================================

#ifndef ARA_CORE_STRING_H_
#define ARA_CORE_STRING_H_

#include <algorithm>
#include <cassert>
#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/string_view.h"

namespace ara {
namespace core {

namespace internal {

template <typename CharT, typename Traits = std::char_traits<CharT>, typename Allocator = std::allocator<CharT>>
class basic_string final {
    using internal_type = std::basic_string<CharT, Traits, Allocator>;
    // RULECHECKER_comment(1, 1, check_friend_declaration, "The private data field must be known for the hash specialization of this type.", true)
    friend struct std::hash<basic_string<CharT, Traits, Allocator>>;

    internal_type value_;

   public:
    using traits_type = typename internal_type::traits_type;
    using size_type = typename internal_type::size_type;
    using value_type = typename internal_type::value_type;
    using allocator_type = typename internal_type::allocator_type;
    using difference_type = typename internal_type::difference_type;
    using reference = typename internal_type::reference;
    using const_reference = typename internal_type::const_reference;
    using pointer = typename internal_type::pointer;
    using const_pointer = typename internal_type::const_pointer;
    using iterator = typename internal_type::iterator;
    using const_iterator = typename internal_type::const_iterator;
    using reverse_iterator = typename internal_type::reverse_iterator;
    using const_reverse_iterator = typename internal_type::const_reverse_iterator;

    static const size_type npos = internal_type::npos;

    // AZB #19514: Add default no-argument ctor to support parameterless string object creation
    basic_string() noexcept(noexcept(Allocator())) : value_(Allocator()) {
    }

    explicit basic_string(Allocator const& a) : value_(a) {
    }

    // needed for interoperability with std::string and assignment from std::string.

    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    basic_string(internal_type const& other) : value_(other) {
    }  // NOLINT (runtime/explicit)

    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    basic_string(internal_type&& other) noexcept : value_(std::move(other)) {
    }  // NOLINT (runtime/explicit)

    // Standard copy and move constructors.
    basic_string(basic_string const& other) : value_(other.value_) {
    }

    basic_string(basic_string const& other, Allocator const& a) : value_(other.value_, a) {
    }

    basic_string(basic_string&& other) noexcept : value_(std::move(other.value_)) {
    }

    basic_string(basic_string&& other, Allocator const& a) : value_(std::move(other.value_), a) {
    }

    /// @traceid{SWS_CORE_03303}
    // RULECHECKER_comment(1, 4, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    template <typename T>
    basic_string(T const& t, size_type pos, size_type n, Allocator const& a = Allocator())
        : basic_string(basic_string_view<CharT, Traits>(t).substr(pos, n), a) {
    }

    // basic_string(size_type count, CharT ch, Allocator const& a = Allocator()) : value_(count, ch, a) {}
#if defined(__QNX__) && __QNX__ < 800
    /* QNX 7.1.0 and earlier have a bug in the string system header that prevents
     * this constructor from taking an allocator.
     * Workaround - internal_type{ count, ch } - for missing inlining in string system header:
     * basic_string<_CharT, _Traits, _Allocator>::basic_string(size_type __n, _CharT __c, const _Allocator& __a) [line
     * 1947] Keep in mind, while this workaround is in place, you ARE NOT ABLE to inject a custom allocator via this
     * constructor. Workaround [Problem AZB-10392]- for "warning: unused parameter 'a'" compiler warning generated by
     * this constructor. Keep this workaround in place, until the fix in basic_string from LLVM is available via QNX SDP
     * - Refer to the Known Limitations section for more information.
     */
    basic_string(size_type count, CharT ch) : value_(count, ch) {
    }
#else
    basic_string(size_type count, CharT ch, const Allocator& a = Allocator()) : value_(count, ch, a) {
    }
#endif

    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string(basic_string const& other, size_type pos, size_type count = npos, Allocator const& a = Allocator())
        : value_(other.value_, pos, count, a) {
    }

    basic_string(CharT const* s, size_type count, Allocator const& a = Allocator()) : value_(a) {
        if (s == nullptr) {
            // coverity[autosar_cpp14_a15_5_2_violation] Creating a std::string from a null pointer will result in undefined behaviour. AUTOSAR.15-5-2A
            // coverity[autosar_cpp14_a5_3_2_violation:FALSE] Appropriate null check in place to prevent creation of std::string from a nullptr. AUTOSAR.5-3-2A
            Abort("[core-types][String<T>][FATAL] nullptr passed to String constructor");
        }
        value_.append(s, count);
    }

    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    basic_string(CharT const* s, Allocator const& a = Allocator()) : value_(a) {
        if (s == nullptr) {
            // coverity[autosar_cpp14_a15_5_2_violation] Creating a std::string from a null pointer will result in undefined behaviour. AUTOSAR.15-5-2A
            // coverity[autosar_cpp14_a5_3_2_violation:FALSE] Appropriate null check in place to prevent creation of std::string from a nullptr. AUTOSAR.5-3-2A
            Abort("[core-types][String<T>][FATAL] nullptr passed to String constructor");
        }
        value_ = s;
    }  // NOLINT (runtime/explicit)

    template <class InputIt>
    basic_string(InputIt first, InputIt last, Allocator const& a = Allocator()) : value_(first, last, a) {
    }

    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    basic_string(std::initializer_list<CharT> ilist, Allocator const& a = Allocator()) : value_(ilist, a) {
    }

    /// destructor
    ~basic_string() = default;

    /// @traceid{SWS_CORE_03302}
    explicit basic_string(basic_string_view<CharT, Traits> sv, Allocator const& a = Allocator())
        : value_(sv.data(), sv.size(), a) {
    }

    // Standard copy and move assignment operators.
    basic_string& operator=(basic_string const& other) {
        (void)assign(other);
        return *this;
    }

    basic_string& operator=(basic_string&& other) noexcept {
        (void)assign(std::move(other));
        return *this;
    }

    basic_string& operator=(internal_type const& other) {
        (void)assign(other);
        return *this;
    }

    basic_string& operator=(internal_type&& other) {
        (void)assign(std::move(other));
        return *this;
    }

    basic_string& operator=(CharT const* s) {
        (void)assign(s);
        return *this;
    }

    basic_string& operator=(CharT c) {
        (void)assign(1, c);
        return *this;
    }

    basic_string& operator=(std::initializer_list<CharT> ilist) {
        (void)assign(ilist);
        return *this;
    }

    /// @traceid{SWS_CORE_03304}
    basic_string& operator=(basic_string_view<CharT, Traits> sv) {
        (void)assign(sv);
        return *this;
    }

    basic_string& operator+=(basic_string const& other) {
        (void)append(other);
        return *this;
    }

    basic_string& operator+=(internal_type const& other) {
        (void)value_.append(other);
        return *this;
    }

    basic_string& operator+=(CharT c) {
        (void)value_.append({c});
        return *this;
    }

    basic_string& operator+=(CharT const* s) {
        (void)append(s);
        return *this;
    }

    basic_string& operator+=(std::initializer_list<CharT> ilist) {
        (void)append(ilist);
        return *this;
    }

    /// @traceid{SWS_CORE_03307}
    basic_string& operator+=(basic_string_view<CharT, Traits> sv) {
        (void)append(sv);
        return *this;
    }

    basic_string& append(size_type count, CharT c) {
        (void)value_.append(count, c);
        return *this;
    }

    basic_string& append(basic_string const& other) {
        (void)value_.append(other.value_);
        return *this;
    }

    /// @brief  Append a substring.
    /// @param other  The string to append.
    /// @param pos  Index of the first character of str to append.
    /// @param count  The number of characters to append.
    /// @return  Reference to this string.
    /// @throws  std::out_of_range if @a pos is not a valid index.
    basic_string& append(basic_string const& other, size_type pos, size_type count = npos) {
        value_.append(other.value_, pos, count);
        return *this;
    }

    basic_string& append(internal_type const& other) {
        value_.append(other);
        return *this;
    }

    basic_string& append(internal_type const& other, size_type pos, size_type count) {
        value_.append(other, pos, count);
        return *this;
    }

    basic_string& append(CharT const* s, size_type pos, size_type count) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] append(ptr, pos, cnt) - nullptr passed");
        }
        (void)value_.append(s, pos, count);
        return *this;
    }

    basic_string& append(CharT const* s, size_type count) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] append(ptr, cnt) - nullptr passed");
        }
        (void)value_.append(s, count);
        return *this;
    }

    basic_string& append(CharT const* s) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] append(ptr) - nullptr passed");
        }
        (void)value_.append(s);
        return *this;
    }

    basic_string& append(CharT c) {
        value_.append({c});
        return *this;
    }

    template <class InputIt>
    basic_string& append(InputIt first, InputIt last) {
        value_.append(first, last);
        return *this;
    }

    basic_string& append(std::initializer_list<CharT> ilist) {
        value_.append(ilist);
        return *this;
    }

    /// @traceid{SWS_CORE_03308}
    basic_string& append(basic_string_view<CharT, Traits> sv) {
        value_.append(sv.data(), sv.size());
        return *this;
    }

    /// @traceid{SWS_CORE_03309}
    template <typename T, typename = typename std::enable_if<!std::is_convertible<T const&, CharT const*>::value>::type>
    basic_string& append(T const& t, size_type pos, size_type n = npos) {
        // TODO: out_of_range if pos > sv.size()
        basic_string_view<CharT, Traits> const sv = t;
        size_type const rlen = std::min(n, size_type(sv.size() - pos));
        (void)value_.append(sv.data() + pos, rlen);
        return *this;
    }

    basic_string& assign(size_type count, CharT c) {
        value_.assign(count, c);
        return *this;
    }

    basic_string& assign(basic_string const& other) {
        value_.assign(other.value_);
        return *this;
    }

    /// @brief  Set value to a substring of a string.
    /// @param other  The string to use.
    /// @param pos  Index of the first character of str.
    /// @param count  Number of characters to use.
    /// @return  Reference to this string.
    /// @throws  std::out_of_range if @a pos is not a valid index.
    basic_string& assign(basic_string const& other, size_type pos, size_type count) {
        value_.assign(other.value_, pos, count);
        return *this;
    }

    basic_string& assign(basic_string&& other) noexcept {
        value_.assign(std::move(other.value_));
        return *this;
    }

    basic_string& assign(internal_type const& other) {
        value_.assign(other);
        return *this;
    }

    basic_string& assign(internal_type const& other, size_type pos, size_type count) {
        value_.assign(other, pos, count);
        return *this;
    }

    basic_string& assign(internal_type&& other) {
        value_.assign(std::move(other));
        return *this;
    }

    basic_string& assign(CharT const* s, size_type pos, size_type count) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] assign(ptr, pos, cnt) - nullptr passed");
        }
        value_.assign(s, pos, count);
        return *this;
    }

    basic_string& assign(CharT const* s, size_type count) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] assign(ptr, cnt) - nullptr passed");
        }
        value_.assign(s, count);
        return *this;
    }

    basic_string& assign(CharT const* s) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] assign(ptr) - nullptr passed");
        }
        value_.assign(s);
        return *this;
    }

    template <class InputIt>
    basic_string& assign(InputIt first, InputIt last) {
        value_.assign(first, last);
        return *this;
    }

    basic_string& assign(std::initializer_list<CharT> ilist) {
        value_.assign(ilist);
        return *this;
    }

    /// @traceid{SWS_CORE_03305}
    basic_string& assign(basic_string_view<CharT, Traits> sv) {
        value_.assign(sv.data(), sv.size());
        return *this;
    }

    /// @traceid{SWS_CORE_03306}
    template <typename T, typename = typename std::enable_if<
                              std::is_convertible<T const&, basic_string_view<CharT, Traits>>::value &&
                              !std::is_convertible<T const&, CharT const*>::value>::type>
    basic_string& assign(T const& t, size_type pos, size_type n = npos) {
        // TODO: out_of_range if pos > sv.size()
        basic_string_view<CharT, Traits> const sv = t;
        size_type const rlen = std::min(n, size_type(value_.size() - pos));
        value_.assign(sv.data() + pos, rlen);
        return *this;
    }

    ///  @brief  Insert multiple characters.
    ///  @param index  Index in string to insert at.
    ///  @param count  Number of characters to insert
    ///  @param ch  The character to insert.
    ///  @return  Reference to this string.
    ///  @throw  std::length_error  If new length exceeds @c max_size().
    ///  @throw  std::out_of_range  If @a index is beyond the end of this
    ///  string.
    basic_string& insert(size_type index, size_type count, CharT ch) {
        value_.insert(index, count, ch);
        return *this;
    }

    /// @brief  Insert a C string.
    /// @param index  Position in string to insert at.
    /// @param s  The C string to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    /// @throws  std::out_of_range  If @a index is beyond the end of this
    /// string.
    basic_string& insert(size_type index, const CharT* s) {
        if (s == nullptr) {
            Abort("[core-types][String<T>][FATAL] insert(index, ptr) - nullptr passed");
        }
        value_.insert(index, s);
        return *this;
    }

    /// @brief  Insert a C substring.
    /// @param index  Position in string to insert at.
    /// @param s  The C string to insert.
    /// @param count  The number of characters to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    /// @throws std::out_of_range  If @a index is beyond the end of this
    /// string.
    basic_string& insert(size_type index, const CharT* s, size_type count) {
        value_.insert(index, s, count);
        return *this;
    }

    /// @brief  Insert value of a string.
    /// @param index  Position in string to insert at.
    /// @param other  The string to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    basic_string& insert(size_type index, const basic_string& other) {
        value_.insert(index, other.value_);
        return *this;
    }

    /// @brief  Insert a substring.
    /// @param index  Position in string to insert at.
    /// @param other  The string to insert.
    /// @param index_str  Start of characters in str to insert.
    /// @param count  Number of characters to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    /// @throws  std::out_of_range  If @a index > size() or
    /// @a index_str > @a other.size().
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string& insert(size_type index, const basic_string& other, size_type index_str, size_type count = npos) {
        value_.insert(index, other.value_, index_str, count);
        return *this;
    }

    /// @brief  Insert one character.
    /// @param pos  Iterator referencing position in string to insert at.
    /// @param ch  The character to insert.
    /// @return  Iterator referencing newly inserted char.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    iterator insert(const_iterator pos, CharT ch) {
        return value_.insert(pos, ch);
    }

    /// @brief  Insert multiple characters.
    /// @param pos  Iterator referencing location in string to insert at.
    /// @param count  Number of characters to insert
    /// @param ch  The character to insert.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    iterator insert(const_iterator pos, size_type count, CharT ch) {
        return value_.insert(pos, count, ch);
    }

    /// @brief  Insert a range of characters.
    /// @param pos  Iterator referencing location in string to insert at.
    /// @param first  Start of range.
    /// @param last  End of range.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    template <class InputIt>
    iterator insert(const_iterator pos, InputIt first, InputIt last) {
        return value_.insert(pos, first, last);
    }

    /// @brief  Insert an initializer_list of characters.
    /// @param pos  Iterator referencing location in string to insert at.
    /// @param ilist  The initializer_list of characters to insert.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    iterator insert(const_iterator pos, std::initializer_list<CharT> ilist) {
        return value_.insert(pos, ilist);
    }

    /// @brief  Insert a StringView.
    /// @param pos  Iterator referencing position in string to insert at.
    /// @param sv  The StringView to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    /// @traceid{SWS_CORE_03310}
    basic_string& insert(size_type pos, basic_string_view<CharT, Traits> sv) {
        value_.insert(pos, sv.data(), sv.size());
        return *this;
    }

    /// @traceid{SWS_CORE_03311}
    // RULECHECKER_comment(1, 11, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    template <typename T, typename = typename std::enable_if<
                              std::is_convertible<T const&, basic_string_view<CharT, Traits>>::value &&
                              !std::is_convertible<T const&, CharT const*>::value>::type>
    basic_string& insert(size_type pos1, const T& t, size_type pos2, size_type n = npos) {
        basic_string_view<CharT, Traits> sv = t;
        if (pos1 > value_.size()) {
            Abort("[core-types][String<T>][FATAL] insert() - Passed insertion index 1 is out of range");
        } else if (pos2 > sv.size()) {
            Abort("[core-types][String<T>][FATAL] insert() - Passed insertion index 2 is out of range");
        } else {
            return insert(pos1, sv.data() + pos2, std::min(n, sv.size() - pos2));
        }
    }

    /// @brief  Remove characters.
    /// @param index  Index of first character to remove (default 0).
    /// @param count  Number of characters to remove (default remainder).
    /// @return  Reference to this string.
    /// @throws  std::out_of_range  If @a index is beyond the end of this
    /// string.
    basic_string& erase(size_type index = 0, size_type count = npos) {
        value_.erase(index, count);
        return *this;
    }

    iterator erase(const_iterator position) {
        return value_.erase(position);
    }

    iterator erase(const_iterator first, const_iterator last) {
        return value_.erase(first, last);
    }

    ///@brief  Replace characters with value from another string.
    ///@param pos  Index of first character to replace.
    ///@param count  Number of characters to be replaced.
    ///@param other  String to insert.
    ///@return  Reference to this string.
    ///@throw  std::out_of_range  If @a pos is beyond the end of this
    /// string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    basic_string& replace(size_type pos, size_type count, basic_string const& other) {
        value_.replace(pos, count, other.value_);
        return *this;
    }

    /// @brief  Replace range of characters with string.
    /// @param first  Iterator referencing start of range to replace.
    /// @param last  Iterator referencing end of range to replace.
    /// @param other  String value to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    basic_string& replace(const_iterator first, const_iterator last, basic_string const& other) {
        value_.replace(first, last, other.value_);
        return *this;
    }

    /// @brief  Replace characters with value from another string.
    /// @param pos  Index of first character to replace.
    /// @param count  Number of characters to be replaced.
    /// @param other  String to insert.
    /// @param pos2  Index of first character of str to use.
    /// @param count2  Number of characters from str to use.
    /// @return  Reference to this string.
    /// @throws  std::out_of_range  If @a pos > size() or @a pos2 >
    /// other.size().
    /// @throws  std::length_error  If new length exceeds @c max_size().
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string& replace(size_type pos, size_type count, basic_string const& other, size_type pos2, size_type count2) {
        value_.replace(pos, count, other.value_, pos2, count2);
        return *this;
    }

    /// @brief  Replace range of characters with range.
    /// @param first  Iterator referencing start of range to replace.
    /// @param last  Iterator referencing end of range to replace.
    /// @param first2  Iterator referencing start of range to insert.
    /// @param last2  Iterator referencing end of range to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    // RULECHECKER_comment(1, 4, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    template <class InputIt>
    basic_string& replace(const_iterator first, const_iterator last, InputIt first2, InputIt last2) {
        value_.replace(first, last, first2, last2);
        return *this;
    }

    /// @brief  Replace characters with value of a C substring.
    /// @param pos  Index of first character to replace.
    /// @param count  Number of characters to be replaced.
    /// @param cstr  C string to insert.
    /// @param count2  Number of characters from @a s to use.
    /// @return  Reference to this string.
    /// @throws std::out_of_range  If @a pos > size().
    /// @throws  std::length_error  If new length exceeds @c max_size().
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string& replace(size_type pos, size_type count, CharT const* cstr, size_type count2) {
        value_.replace(pos, count, cstr, count2);
        return *this;
    }

    /// @brief  Replace range of characters with C substring.
    /// @param first  Iterator referencing start of range to replace.
    /// @param last  Iterator referencing end of range to replace.
    /// @param cstr  C string value to insert.
    /// @param count2  Number of characters from s to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string& replace(const_iterator first, const_iterator last, CharT const* cstr, size_type count2) {
        value_.replace(first, last, cstr, count2);
        return *this;
    }

    /// @brief  Replace characters with value of a C string.
    /// @param pos  Index of first character to replace.
    /// @param count  Number of characters to be replaced.
    /// @param cstr  C string to insert.
    /// @return  Reference to this string.
    /// @throws  std::out_of_range  If @a pos > size().
    /// @throws  std::length_error  If new length exceeds @c max_size().
    basic_string& replace(size_type pos, size_type count, CharT const* cstr) {
        value_.replace(pos, count, cstr);
        return *this;
    }

    /// @brief  Replace range of characters with C string.
    /// @param first  Iterator referencing start of range to replace.
    /// @param last  Iterator referencing end of range to replace.
    /// @param cstr  C string value to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    basic_string& replace(const_iterator first, const_iterator last, CharT const* cstr) {
        value_.replace(first, last, cstr);
        return *this;
    }

    /// @brief  Replace characters with multiple characters.
    /// @param pos  Index of first character to replace.
    /// @param count  Number of characters to be replaced.
    /// @param count2  Number of characters to insert.
    /// @param ch  Character to insert.
    /// @return  Reference to this string.
    /// @throws  std::out_of_range  If @a pos > size().
    /// @throws  std::length_error  If new length exceeds @c max_size().
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string& replace(size_type pos, size_type count, size_type count2, CharT ch) {
        value_.replace(pos, count, count2, ch);
        return *this;
    }

    /// @brief  Replace range of characters with multiple characters
    /// @param first  Iterator referencing start of range to replace.
    /// @param last  Iterator referencing end of range to replace.
    /// @param count2  Number of characters to insert.
    /// @param ch  Character to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    basic_string& replace(const_iterator first, const_iterator last, size_type count2, CharT ch) {
        value_.replace(first, last, count2, ch);
        return *this;
    }

    /// @brief  Replace range of characters with initializer_list.
    /// @param first  Iterator referencing start of range to replace.
    /// @param last  Iterator referencing end of range to replace.
    /// @param ilist  The initializer_list of characters to insert.
    /// @return  Reference to this string.
    /// @throws  std::length_error  If new length exceeds @c max_size().
    basic_string& replace(const_iterator first, const_iterator last, std::initializer_list<CharT> ilist) {
        value_.replace(first, last, ilist);
        return *this;
    }

    /// @traceid{SWS_CORE_03312}
    basic_string& replace(size_type pos1, size_type n1, basic_string_view<CharT, Traits> sv) {
        value_.replace(pos1, n1, sv.data(), sv.size());
        return *this;
    }

    /// @traceid{SWS_CORE_03313}
    // RULECHECKER_comment(1, 9, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    template <typename T, typename = typename std::enable_if<
                              std::is_convertible<T const&, basic_string_view<CharT, Traits>>::value &&
                              !std::is_convertible<T const&, CharT const*>::value>::type>
    basic_string& replace(size_type pos1, size_type n1, T const& t, size_type pos2, size_type n2 = npos) {
        // TODO: out_of_range if pos1 > size() or pos2 > sv.size()
        basic_string_view<CharT, Traits> sv = t;
        size_type const rlen = std::min(n2, size_type(sv.size() - pos2));
        value_.replace(pos1, n1, sv.data() + pos2, rlen);
        return *this;
    }

    /// @traceid{SWS_CORE_03314}
    basic_string& replace(const_iterator i1, const_iterator i2, basic_string_view<CharT, Traits> sv) {
        std::ptrdiff_t const pos1 = i1 - value_.begin();
        std::ptrdiff_t const pos2 = i2 - i1;
        return replace(static_cast<std::size_t>(pos1), static_cast<std::size_t>(pos2), sv);
    }

    /// @traceid{SWS_CORE_03301}
    // RULECHECKER_comment(1, 1, check_non_explicit_conversion_function, "AUTOSAR Specification SWS_CORE_03301 overrules A13.5.2", true)
    operator basic_string_view<CharT, Traits>() const noexcept {
        return StringView(value_.data(), value_.size());
    }

    /// @brief  Provides access to the data contained in the %string.
    /// @param pos The index of the character to access.
    /// @return  Read/write reference to the character.
    /// @throws  std::out_of_range  If @a pos is an invalid index.
    CharT& at(size_type pos) {
        return value_.at(pos);
    }

    /// @brief  Provides access to the data contained in the %string.
    /// @param pos The index of the character to access.
    /// @return  Read-only (const) reference to the character.
    /// @throws  std::out_of_range  If @a pos is an invalid index.
    const CharT& at(size_type pos) const {
        return value_.at(pos);
    }

    /// @brief  Copy substring into C string.
    /// @param s  C string to copy value into.
    /// @param len  Number of characters to copy.
    /// @param pos  Index of first character to copy.
    /// @return  Number of characters actually copied
    /// @throws  std::out_of_range  If pos > size().
    size_type copy(CharT* s, size_type len, size_type pos = 0) const {
        return value_.copy(s, len, pos);
    }

    size_type find(basic_string const& str, size_type pos = 0) const noexcept {
        return value_.find(str.value_, pos);
    }

    size_type find(CharT const* s, size_type pos, size_type count) const {
        return value_.find(s, pos, count);
    }

    size_type find(CharT const* s, size_type pos = 0) const {
        return value_.find(s, pos);
    }

    size_type find(CharT ch, size_type pos = 0) const noexcept {
        return value_.find(ch, pos);
    }

    /// @traceid{SWS_CORE_03315}
    size_type find(basic_string_view<CharT, Traits> sv, size_type pos = 0) const noexcept {
        return value_.find(sv.data(), pos, sv.size());
    }

    size_type rfind(basic_string const& str, size_type pos = npos) const noexcept {
        return value_.rfind(str.value_, pos);
    }

    size_type rfind(CharT const* s, size_type pos, size_type count) const {
        return value_.rfind(s, pos, count);
    }

    size_type rfind(CharT const* s, size_type pos = npos) const {
        return value_.rfind(s, pos);
    }

    size_type rfind(CharT ch, size_type pos = npos) const noexcept {
        return value_.rfind(ch, pos);
    }

    /// @traceid{SWS_CORE_03316}
    size_type rfind(basic_string_view<CharT, Traits> sv, size_type pos = npos) const noexcept {
        return value_.rfind(sv.data(), pos, sv.size());
    }

    size_type find_first_of(CharT const* s, size_type pos, size_type count) const {
        return value_.find_first_of(s, pos, count);
    }

    size_type find_first_of(CharT const* s, size_type pos = 0) const {
        return value_.find_first_of(s, pos);
    }

    size_type find_first_of(CharT ch, size_type pos = 0) const noexcept {
        return value_.find_first_of(ch, pos);
    }

    size_type find_first_of(basic_string const& other, size_type pos = 0) const noexcept {
        return value_.find_first_of(other.value_, pos);
    }

    /// @traceid{SWS_CORE_03317}
    size_type find_first_of(basic_string_view<CharT, Traits> sv, size_type pos = 0) const noexcept {
        return value_.find_first_of(sv.data(), pos, sv.size());
    }

    size_type find_last_of(CharT const* s, size_type pos, size_type count) const {
        return value_.find_last_of(s, pos, count);
    }

    size_type find_last_of(CharT const* s, size_type pos = npos) const {
        return value_.find_last_of(s, pos);
    }

    size_type find_last_of(CharT ch, size_type pos = npos) const noexcept {
        return value_.find_last_of(ch, pos);
    }

    size_type find_last_of(basic_string const& other, size_type pos = npos) const noexcept {
        return value_.find_last_of(other.value_, pos);
    }

    /// @traceid{SWS_CORE_03318}
    size_type find_last_of(basic_string_view<CharT, Traits> sv, size_type pos = npos) const noexcept {
        return value_.find_last_of(sv.data(), pos, sv.size());
    }

    size_type find_first_not_of(CharT const* s, size_type pos, size_type count) const {
        return value_.find_first_not_of(s, pos, count);
    }

    size_type find_first_not_of(CharT const* s, size_type pos = 0) const {
        return value_.find_first_not_of(s, pos);
    }

    size_type find_first_not_of(CharT ch, size_type pos = 0) const noexcept {
        return value_.find_first_not_of(ch, pos);
    }

    size_type find_first_not_of(basic_string const& other, size_type pos = 0) const noexcept {
        return value_.find_first_not_of(other.value_, pos);
    }

    /// @traceid{SWS_CORE_03319}
    size_type find_first_not_of(basic_string_view<CharT, Traits> sv, size_type pos = 0) const noexcept {
        return value_.find_first_not_of(sv.data(), pos, sv.size());
    }

    size_type find_last_not_of(CharT const* s, size_type pos, size_type count) const {
        return value_.find_last_not_of(s, pos, count);
    }

    size_type find_last_not_of(CharT const* s, size_type pos = npos) const {
        return value_.find_last_not_of(s, pos);
    }

    size_type find_last_not_of(CharT ch, size_type pos = npos) const noexcept {
        return value_.find_last_not_of(ch, pos);
    }

    size_type find_last_not_of(basic_string const& other, size_type pos = npos) const noexcept {
        return value_.find_last_not_of(other.value_, pos);
    }

    /// @traceid{SWS_CORE_03320}
    size_type find_last_not_of(basic_string_view<CharT, Traits> sv, size_type pos = npos) const noexcept {
        return value_.find_last_not_of(sv.data(), pos, sv.size());
    }

    int compare(basic_string const& other) const noexcept {
        return value_.compare(other.value_);
    }

    int compare(size_type pos, size_type count, basic_string const& other) const {
        return value_.compare(pos, count, other.value_);
    }

    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    int compare(size_type pos1, size_type count1, basic_string const& other, size_type pos2, size_type count2) const {
        return value_.compare(pos1, count1, other.value_, pos2, count2);
    }

    int compare(internal_type const& other) const noexcept {
        return value_.compare(other);
    }

    int compare(size_type pos, size_type count, internal_type const& other) const {
        return value_.compare(pos, count, other);
    }

    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    int compare(size_type pos1, size_type count1, internal_type const& other, size_type pos2, size_type count2) const {
        return value_.compare(pos1, count1, other, pos2, count2);
    }

    int compare(CharT const* s) const {
        return value_.compare(s);
    }

    int compare(size_type pos1, size_type count1, CharT const* s) const {
        return value_.compare(pos1, count1, s);
    }

    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    int compare(size_type pos1, size_type count1, CharT const* s, size_type pos2, size_type count2) const {
        return value_.compare(pos1, count1, s + pos2, count2);
    }
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    int compare(size_type pos1, size_type count1, CharT const* s, size_type count2) const {
        return value_.compare(pos1, count1, s, count2);
    }

    /// @traceid{SWS_CORE_03321}
    int compare(basic_string_view<CharT, Traits> sv) const noexcept {
        size_type const rlen = std::min(value_.size(), sv.size());
        std::int32_t const ret = Traits::compare(value_.data(), sv.data(), rlen);
        if (ret == 0) {
            return (value_.size() < sv.size()) ? -1 : value_.size() > sv.size();
        }
        return ret;
    }

    /// @traceid{SWS_CORE_03322}
    // RULECHECKER_comment(1, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    int compare(size_type pos1, size_type n1, basic_string_view<CharT, Traits> sv) const {
        return basic_string_view<CharT, Traits>(value_.data(), value_.size()).substr(pos1, n1).compare(sv);
    }

    /// @traceid{SWS_CORE_03323}
    // RULECHECKER_comment(1, 9, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
    template <typename T, typename = typename std::enable_if<
                              std::is_convertible<T const&, basic_string_view<CharT, Traits>>::value &&
                              !std::is_convertible<T const&, CharT const*>::value>::type>
    int compare(size_type pos1, size_type n1, T const& t, size_type pos2, size_type n2 = npos) const {
        basic_string_view<CharT, Traits> const sv = t;
        return basic_string_view<CharT, Traits>(value_.data(), value_.size())
            .substr(pos1, n1)
            .compare(sv.substr(pos2, n2));
    }

    bool empty() const noexcept {
        return value_.empty();
    }

    size_type size() const noexcept {
        return value_.size();
    }

    size_type length() const noexcept {
        return value_.length();
    }

    size_type max_size() const noexcept {
        return value_.max_size();
    }

    size_type capacity() const noexcept {
        return value_.capacity();
    }

    /// @brief  Attempt to preallocate enough memory for specified number of
    ///         characters.
    /// @param  newCap  Number of characters required.
    /// @throws  std::length_error  If @a newCap exceeds @c max_size().
    void reserve(size_type newCap = 0) {
        value_.reserve(newCap);
    }

    void resize(size_type count) {
        value_.resize(count);
    }

    void resize(size_type count, CharT ch) {
        value_.resize(count, ch);
    }

    void shrink_to_fit() {
        value_.shrink_to_fit();
    }

    void clear() noexcept {
        value_.clear();
    }

    CharT const* c_str() const noexcept {
        return value_.c_str();
    }

    CharT const* data() const noexcept {
        return value_.data();
    }

    CharT& operator[](size_type pos) {
        return value_[pos];
    }

    CharT const& operator[](size_type pos) const {
        return value_[pos];
    }

    CharT& front() {
        return value_.front();
    }

    CharT const& front() const {
        return value_.front();
    }

    CharT& back() {
        return value_.back();
    }

    CharT const& back() const {
        return value_.back();
    }

    void push_back(CharT ch) {
        value_.push_back(ch);
    }

    void pop_back() {
        value_.pop_back();
    }

    /// @brief  Get a substring.
    /// @param pos  Index of first character (default 0).
    /// @param count  Number of characters in substring (default remainder).
    /// @return The new string.
    /// @throws std::out_of_range  If pos > size().
    basic_string substr(size_type pos = 0, size_type count = npos) const {
        return value_.substr(pos, count);
    }

    void swap(basic_string& other) {
        value_.swap(other.value_);
    }

    iterator begin() noexcept {
        return value_.begin();
    }

    const_iterator begin() const noexcept {
        return value_.begin();
    }

    const_iterator cbegin() const noexcept {
        return value_.cbegin();
    }

    iterator end() noexcept {
        return value_.end();
    }

    const_iterator end() const noexcept {
        return value_.end();
    }

    const_iterator cend() const noexcept {
        return value_.cend();
    }

    reverse_iterator rbegin() noexcept {
        return value_.rbegin();
    }

    const_reverse_iterator rbegin() const noexcept {
        return value_.rbegin();
    }

    const_reverse_iterator crbegin() const noexcept {
        return value_.crbegin();
    }

    reverse_iterator rend() noexcept {
        return value_.rend();
    }

    const_reverse_iterator rend() const noexcept {
        return value_.rend();
    }

    const_reverse_iterator crend() const noexcept {
        return value_.crend();
    }

    allocator_type get_allocator() const {
        return value_.get_allocator();
    }
};

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs,
                                                 basic_string<CharT, Traits, Allocator> const& rhs) {
    return basic_string<CharT, Traits, Allocator>(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs,
                                                 basic_string<CharT, Traits, Allocator> const& rhs) {
    return std::move(lhs.append(rhs));
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs,
                                                 basic_string<CharT, Traits, Allocator>&& rhs) {
    return std::move(rhs.insert(0, lhs));
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs,
                                                 basic_string<CharT, Traits, Allocator>&& rhs) {
    return std::move(lhs.append(rhs));
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(CharT const* lhs, basic_string<CharT, Traits, Allocator>&& rhs) {
    return std::move(rhs.insert(0U, lhs));
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(CharT lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return basic_string<CharT, Traits, Allocator>(1, lhs) + rhs;
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(CharT lhs, basic_string<CharT, Traits, Allocator>&& rhs) {
    return std::move(rhs.insert(0, 1, lhs));
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs, CharT const* rhs) {
    return std::move(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs, CharT rhs) {
    std::int32_t i = 1;
    return std::move(lhs.append(static_cast<size_t>(i), rhs));
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return basic_string<CharT, Traits, Allocator>(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return basic_string<CharT, Traits, Allocator>(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(std::basic_string<CharT, Traits, Allocator> const& lhs,
                                                 basic_string<CharT, Traits, Allocator> const& rhs) {
    return basic_string<CharT, Traits, Allocator>(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs,
                                                 std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return basic_string<CharT, Traits, Allocator>(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs, CharT rhs) {
    return basic_string<CharT, Traits, Allocator>(lhs).append(rhs);
}

template <typename CharT, typename Traits, typename Allocator>
bool operator==(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) == 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator!=(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return !(lhs == rhs);
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) < 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<=(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) <= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) > 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>=(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) >= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator==(basic_string<CharT, Traits, Allocator> const& lhs,
                std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) == 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator!=(basic_string<CharT, Traits, Allocator> const& lhs,
                std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return !(lhs == rhs);
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<(basic_string<CharT, Traits, Allocator> const& lhs,
               std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) < 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<=(basic_string<CharT, Traits, Allocator> const& lhs,
                std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) <= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>(basic_string<CharT, Traits, Allocator> const& lhs,
               std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) > 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>=(basic_string<CharT, Traits, Allocator> const& lhs,
                std::basic_string<CharT, Traits, Allocator> const& rhs) {
    return lhs.compare(rhs) >= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator==(std::basic_string<CharT, Traits, Allocator> const& lhs,
                basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) == 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator!=(std::basic_string<CharT, Traits, Allocator> const& lhs,
                basic_string<CharT, Traits, Allocator> const& rhs) {
    return !(lhs == rhs);
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<(std::basic_string<CharT, Traits, Allocator> const& lhs,
               basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) > 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<=(std::basic_string<CharT, Traits, Allocator> const& lhs,
                basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) <= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>(std::basic_string<CharT, Traits, Allocator> const& lhs,
               basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) < 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>=(std::basic_string<CharT, Traits, Allocator> const& lhs,
                basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) >= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator==(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) == 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator==(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return lhs.compare(rhs) == 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator!=(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return !(lhs == rhs);
}

template <typename CharT, typename Traits, typename Allocator>
bool operator!=(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return !(lhs == rhs);
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) > 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return lhs.compare(rhs) < 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<=(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) >= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator<=(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return lhs.compare(rhs) <= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) < 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return lhs.compare(rhs) > 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>=(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs) {
    return rhs.compare(lhs) <= 0;
}

template <typename CharT, typename Traits, typename Allocator>
bool operator>=(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs) {
    return lhs.compare(rhs) >= 0;
}

template <class CharT, class Traits, class Allocator>
std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
                                              basic_string<CharT, Traits, Allocator> const& str) {
    return os << str.c_str();
}

template <class CharT, class Traits, class Allocator>
std::basic_istream<CharT, Traits>& operator>>(std::basic_istream<CharT, Traits>& is,
                                              basic_string<CharT, Traits, Allocator>& str) {
    std::basic_string<CharT, Traits, Allocator> value;
    if (is >> value) {
        basic_string<CharT, Traits, Allocator>(value).swap(str);
    }
    return is;
}

}  // namespace internal

/// @brief Representation of a contiguous sequence of narrow characters with custom allocator
///
/// @note The @tparam Allocator defaults to std::allocator<char>, which allocates on the heap.
///       For use in a safety-relevant context to prevent heap allocations, please use this
///       together with a custom allocator (refer to the product documentation).
///
/// @traceid{SWS_CORE_03000}
template <typename Allocator = std::allocator<char>>
using BasicString = internal::basic_string<char, std::char_traits<char>, Allocator>;

/// @brief Representation of a contiguous sequence of narrow characters
///
/// @traceid{SWS_CORE_03001}
using String = BasicString<>;

/// @brief Add overload of swap() for BasicString.
///
/// @param lhs  the first argument of the swap invocation
/// @param rhs  the second argument of the swap invocation
///
/// @traceid{SWS_CORE_03296}
template <typename Allocator>
void swap(BasicString<Allocator>& lhs, BasicString<Allocator>& rhs) {
    lhs.swap(rhs);
}

template <class CharT, class Traits, class Allocator>
std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>& input,
                                           internal::basic_string<CharT, Traits, Allocator>& s, CharT delim) {
    std::basic_string<CharT, Traits, Allocator> line;
    std::basic_istream<CharT, Traits>& result = std::getline(input, line, delim);
    s.assign(line.c_str());
    return result;
}

template <class CharT, class Traits, class Allocator>
std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>&& input,
                                           internal::basic_string<CharT, Traits, Allocator>& s, CharT delim) {
    std::basic_string<CharT, Traits, Allocator> line;
    std::basic_istream<CharT, Traits>& result = std::getline(input, line, delim);
    s.assign(line.c_str());
    return result;
}

template <class CharT, class Traits, class Allocator>
std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>& input,
                                           internal::basic_string<CharT, Traits, Allocator>& s) {
    std::basic_string<CharT, Traits, Allocator> line;
    std::basic_istream<CharT, Traits>& result = std::getline(input, line);
    s.assign(line.c_str());
    return result;
}

template <class CharT, class Traits, class Allocator>
std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>&& input,
                                           internal::basic_string<CharT, Traits, Allocator>& s) {
    std::basic_string<CharT, Traits, Allocator> line;
    std::basic_istream<CharT, Traits>& result = std::getline(input, line);
    s.assign(line.c_str());
    return result;
}

namespace internal {
// To distinguish success/failure after call
class SaveErrNo final {
   public:
    SaveErrNo() : errno_(errno) {
        errno = 0;
    }
    SaveErrNo(SaveErrNo const&) = delete;
    SaveErrNo(SaveErrNo&&) = delete;
    SaveErrNo& operator=(SaveErrNo const&) = delete;
    SaveErrNo& operator=(SaveErrNo&&) = delete;
    ~SaveErrNo() {
        errno = errno_;
    }
    std::int32_t errno_;
};

// RULECHECKER_comment(3, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
template <typename TRet, typename Func,
          typename std::enable_if<std::is_floating_point<TRet>::value, int>::type* = nullptr>
inline TRet CallFunction(Func f, const char* c_str, char** endptr, int) {
    return f(c_str, endptr);
}

// RULECHECKER_comment(3, 1, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
template <typename TRet, typename Func,
          typename std::enable_if<!std::is_floating_point<TRet>::value, int>::type* = nullptr>
inline TRet CallFunction(Func f, const char* c_str, char** endptr, int base) {
    return f(c_str, endptr, base);
}

/// @brief This function shall never be called directly.
// RULECHECKER_comment(2, 2, check_max_parameters, "This member function is defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for this specific function.", true)
template <typename TRet, typename Ret = TRet, typename Func>
Ret StrConvHelper(ara::core::StringView conversion_tostring_function, Func c_str_conv_f, const char* c_str,
                  std::size_t* pos, int base = 0) {
    if (c_str_conv_f == nullptr) {
        Abort(("[core-types][String<T>][FATAL] " + String(conversion_tostring_function) +
               ": c_str_conv_f nullptr check failed")
                  .c_str());
    }

    const SaveErrNo save_errno{};
    char* endptr{nullptr};

    // Needed because conversion functions for integral and floating point types have different signatures
    TRet tmp = CallFunction<TRet>(c_str_conv_f, c_str, &endptr, base);

    if (endptr == c_str) {
        Abort(("[core-types][String<T>][FATAL] " + String(conversion_tostring_function) +
               ": String could not be converted")
                  .c_str());
    } else if (errno == ERANGE || !(tmp >= std::numeric_limits<Ret>::min() && tmp <= std::numeric_limits<Ret>::max())) {
        Abort(("[core-types][String<T>][FATAL] " + String(conversion_tostring_function) +
               ": Converted value is out of range of the return type")
                  .c_str());
    }

    if (pos != nullptr) {
        std::ptrdiff_t diff{endptr - c_str};
        *pos = static_cast<std::size_t>(std::abs(diff));
    }

    return static_cast<Ret>(tmp);
}
}  // namespace internal

/// @brief Interprets a signed integer value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Integer value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline int stoi(BasicString<Allocator> const& str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<long, int>(StringView("ara::core::stoi"), &std::strtol, str.c_str(), pos, base);
}

inline int stoi(const char* str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<long, int>(StringView("ara::core::stoi"), &std::strtol, str, pos, base);
}

/// @brief Interprets a signed integer value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Integer value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline long stol(BasicString<Allocator> const& str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<long>(StringView("ara::core::stol"), &std::strtol, str.c_str(), pos, base);
}

inline long stol(const char* str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<long>(StringView("ara::core::stol"), &std::strtol, str, pos, base);
}

/// @brief Interprets a signed integer value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Integer value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline long long stoll(BasicString<Allocator> const& str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<long long>(StringView("ara::core::stoll"), &std::strtoll, str.c_str(), pos, base);
}

inline long long stoll(const char* str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<long long>(StringView("ara::core::stoll"), &std::strtoll, str, pos, base);
}

/// @brief Interprets an unsigned integer value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Unsigned integer value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline unsigned long stoul(BasicString<Allocator> const& str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<unsigned long>(StringView("ara::core::stoul"), &std::strtoul, str.c_str(), pos,
                                                  base);
}

inline unsigned long stoul(const char* str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<unsigned long>(StringView("ara::core::stoul"), &std::strtoul, str, pos, base);
}

/// @brief Interprets an unsigned integer value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Unsigned integer value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline unsigned long long stoull(BasicString<Allocator> const& str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<unsigned long long>(StringView("ara::core::stoull"), &std::strtoull, str.c_str(),
                                                       pos, base);
}

inline unsigned long long stoull(const char* str, String::size_type* pos = nullptr, int base = 10) {
    return internal::StrConvHelper<unsigned long long>(StringView("ara::core::stoull"), &std::strtoull, str, pos, base);
}

/// @brief Interprets a floating point value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Floating point value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline float stof(BasicString<Allocator> const& str, String::size_type* pos = nullptr) {
    return internal::StrConvHelper<float>(StringView("ara::core::stof"), &std::strtof, str.c_str(), pos);
}

inline float stof(const char* str, String::size_type* pos = nullptr) {
    return internal::StrConvHelper<float>(StringView("ara::core::stof"), &std::strtof, str, pos);
}

/// @brief Interprets a floating point value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Floating point value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline double stod(BasicString<Allocator> const& str, String::size_type* pos = nullptr) {
    return internal::StrConvHelper<double>(StringView("ara::core::stod"), &std::strtod, str.c_str(), pos);
}

inline double stod(const char* str, String::size_type* pos = nullptr) {
    return internal::StrConvHelper<double>(StringView("ara::core::stod"), &std::strtod, str, pos);
}

/// @brief Interprets a floating point value in the ara::core::String str
/// @param str the string to convert
/// @param pos  address of an integer to store the number of characters processed
/// @param base  the number base
/// @returns Floating point value corresponding to the content of str
/// @throws std::invalid_argument if no conversion could be performed
/// @throws std::out_of_range if the converted value would fall outside the
/// range of the result type or if errno is set to ERANGE..
template <typename Allocator>
inline long double stold(BasicString<Allocator> const& str, String::size_type* pos = nullptr) {
    return internal::StrConvHelper<long double>(StringView("ara::core::stold"), &std::strtold, str.c_str(), pos);
}

inline long double stold(const char* str, String::size_type* pos = nullptr) {
    return internal::StrConvHelper<long double>(StringView("ara::core::stold"), &std::strtold, str, pos);
}

/// @brief Converts an integer value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(int value, const Allocator& alloc = Allocator{}) {
    // The decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // Here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // Just to be safe, one char is allocated for the null-terminator and one for a minus sign
    const std::size_t n = sizeof(int) * 3U + 2U;
    char buffer[n];

    std::snprintf(buffer, n, "%d", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts a long value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(long value, const Allocator& alloc = Allocator{}) {
    // The decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // Here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // Just to be safe, one char is allocated for the null-terminator and one for a minus sign
    const std::size_t n = sizeof(long) * 3U + 2U;
    char buffer[n];

    std::snprintf(buffer, n, "%ld", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts a long long value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(long long value, const Allocator& alloc = Allocator{}) {
    // The decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // Here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // Just to be safe, one char is allocated for the null-terminator and one for a minus sign
    const std::size_t n = sizeof(long long) * 3U + 2U;
    char buffer[n];

    std::snprintf(buffer, n, "%lld", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts an unsigned value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(unsigned value, const Allocator& alloc = Allocator{}) {
    // The decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // Here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // Just to be safe, one char is allocated for the null-terminator and one for a minus sign
    const std::size_t n = sizeof(unsigned) * 3U + 2U;
    char buffer[n];

    std::snprintf(buffer, n, "%u", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts an unsigned long value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(unsigned long value, const Allocator& alloc = Allocator{}) {
    // the decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // just to be safe, one char is allocated for the null-terminator and one for a minus sign
    const std::size_t n = sizeof(unsigned long) * 3u + 2u;
    char buffer[n];

    std::snprintf(buffer, n, "%lu", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts an unsigned long long value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(unsigned long long value, const Allocator& alloc = Allocator{}) {
    // the decimal representation of an integral n-bit number has at most log10(2)*n digits.
    // here we reserve space for 3/8 * n digits, which is 0,375*n, while log10(2)*n is 0.301*n
    // just to be safe, one char is allocated for the null-terminator and one for a minus sign
    const std::size_t n = sizeof(unsigned long long) * 3u + 2u;
    char buffer[n];

    std::snprintf(buffer, n, "%llu", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts a float value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(float value, const Allocator& alloc = Allocator{}) {
    // It is not obvious how many digits the decimal representation of
    // a floating point number has. We use a constant to determine the maximum length.
    const std::size_t n = static_cast<std::size_t>(std::numeric_limits<float>::max_exponent10) + 20U;
    char buffer[n];

    std::snprintf(buffer, n, "%f", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts a double value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(double value, const Allocator& alloc = Allocator{}) {
    // It is not obvious how many digits the decimal representation of
    // a floating point number has. We use a constant to determine the maximum length.
    const std::size_t n = static_cast<std::size_t>(std::numeric_limits<double>::max_exponent10) + 20U;
    char buffer[n];

    std::snprintf(buffer, n, "%f", value);

    return BasicString<Allocator>{buffer, alloc};
}

/// @brief Converts a long double value to a string
/// @tparam Allocator the allocator type
/// @param value the value to convert
/// @param alloc the allocator to use
/// @return the string representation of the value
template <typename Allocator = std::allocator<char>>
BasicString<Allocator> to_string(long double value, const Allocator& alloc = Allocator{}) {
    // It is not obvious how many digits the decimal representation of
    // a floating point number has. We use a constant to determine the maximum length.
    const std::size_t n = static_cast<std::size_t>(std::numeric_limits<long double>::max_exponent10) + 20U;
    char buffer[n];

    std::snprintf(buffer, n, "%Lf", value);

    return BasicString<Allocator>{buffer, alloc};
}

}  // namespace core
}  // namespace ara

/// @brief Specialization of std::hash for ara::core::internal::basic_string<CharT, Traits, Allocator>
/// @note ara::core::String corresponds ara::core::internal::basic_string<char, std::char_traits<char>, std::allocator<char>>;
/// @tparam CharT character type
/// @tparam Traits character traits
/// @tparam Allocator allocator
template <typename CharT, typename Traits, typename Allocator>
// RULECHECKER_comment(1, 1, check_template_specialization_location, "Template specialization cannot be declared in the same file as the primary template.", true)
struct std::hash<ara::core::internal::basic_string<CharT, Traits, Allocator>> {
    using result_type = std::size_t;

    /// @brief Function call operator to retrieve the hash value
    ///
    /// @param k  the ara::core::String to be hashed.
    /// @returns the hash value
    result_type operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& k) const noexcept {
        return ara::core::internal::string_hasher_impl(k.c_str(), k.length());
    }
};

#endif  // ARA_CORE_STRING_H_
