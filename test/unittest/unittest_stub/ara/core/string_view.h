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

/// @file string_view.h
//==============================================================================================

#ifndef ARA_CORE_STRING_VIEW_H_
#define ARA_CORE_STRING_VIEW_H_

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <iterator>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

#include "ara/core/abort.h"

namespace ara {
namespace core {
namespace internal {

/// @brief A readonly view over a contiguous sequence of characters, the storage of which is owned by another object.
template <typename CharT, typename Traits = std::char_traits<CharT>>
class basic_string_view {
   public:
    using traits_type = Traits;
    using value_type = CharT;
    using pointer = CharT*;
    using const_pointer = CharT const*;
    using reference = CharT&;
    using const_reference = CharT const&;
    using const_iterator = CharT const*;
    using iterator = const_iterator;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using reverse_iterator = const_reverse_iterator;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    constexpr static size_type npos{static_cast<size_type>(-1)};

   public:
    /// @brief Default constructor. Constructs an empty basic_string_view. After construction, data() is equal to
    /// nullptr, and size() is equal to 0
    constexpr basic_string_view() noexcept : basic_string_view(nullptr, 0U) {
    }

    /// @brief Default copy constructor. Constructs an empty basic string_view from another basic string_view. After construction,
    /// data() is equal to the other instance's data(), and size() is equal to the other instance's size()
    constexpr basic_string_view(const basic_string_view& /* other */) noexcept = default;

    /// @brief Default copy assignment. Copy a basic string_view from another basic string_view. After assignment,
    /// data() is equal to the other instance's data(), and size() is equal to the other instance's size()
    basic_string_view& operator=(const basic_string_view& /* other */) noexcept = default;

    /// @brief Constructs a view of the first count characters of the character array starting with the element pointed
    /// by p. p can contain null characters. The behavior is undefined if [p, p+count) is not a valid range (even though
    /// the constructor may not access any of the elements of this range). After construction, data() is equal to s, and
    /// size() is equal to count.
    /// @param p pointer to character array
    /// @param count number of elements in p to consider
    constexpr basic_string_view(const_pointer p, size_type count) : mPtr(p), mSize(count) {
    }

    /// @brief Constructs a view of the null-terminated character string pointed to by p, not including the terminating
    /// null character. The length of the view is determined as if by Traits::length(p). The behavior is undefined if
    /// [p, p+Traits::length(p)) is not a valid range. After construction, data() is equal to p, and size() is equal to
    /// Traits::length(p)
    /// @param p pointer to character array
    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    constexpr basic_string_view(const_pointer p) : basic_string_view(p, p == nullptr ? 0ULL : traits_type::length(p)) {
    }  // NOLINT (runtime/explicit)

    /// @brief Constructs a view over the entirety of the passed in string
    /// @param s string to construct a view over
    // RULECHECKER_comment(1, 1, check_non_explicit_non_fundamental_constructor, "This constructor is not explicit as per AUTOSAR Adaptive Standard.", true)
    constexpr basic_string_view(std::string const& s) : basic_string_view(s.c_str(), s.size()) {
    }  // NOLINT (runtime/explicit)

    /// @brief Returns an iterator to the first character of the view.
    /// @return const_iterator to the first character.
    constexpr const_iterator begin() const noexcept {
        return mPtr;
    }

    /// @brief Returns an iterator to the first character of the view.
    /// @return const_iterator to the first character.
    constexpr const_iterator cbegin() const noexcept {
        return mPtr;
    }

    /// @brief Returns an iterator to the character following the last character of the view.
    /// This character acts as a placeholder, attempting to access it results in undefined behavior.
    /// @return const_iterator to the character following the last character.
    constexpr const_iterator end() const noexcept {
        // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is preferred here since it is guaranteed that mSize will never exceed the bounds of the underlying character array.
        return &mPtr[mSize];
    }

    /// @brief Returns an iterator to the character following the last character of the view.
    /// This character acts as a placeholder, attempting to access it results in undefined behavior.
    /// @return const_iterator to the character following the last character.
    constexpr const_iterator cend() const noexcept {
        return &mPtr[mSize];
    }

    /// @brief Returns a reverse iterator to the first character of the reversed view. It corresponds to the last
    /// character of the non-reversed view.
    /// @return const_reverse_iterator to the first character.
    constexpr const_reverse_iterator rbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    /// @brief Returns a reverse iterator to the first character of the reversed view. It corresponds to the last
    /// character of the non-reversed view.
    /// @return const_reverse_iterator to the first character.
    constexpr const_reverse_iterator crbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    /// @brief Returns a reverse iterator to the last character of the reversed view. It corresponds to the first
    /// character of the non-reversed view.
    /// @return const_reverse_iterator to the first character.
    constexpr const_reverse_iterator rend() const noexcept {
        return const_reverse_iterator(begin());
    }

    /// @brief Returns a reverse iterator to the last character of the reversed view. It corresponds to the first
    /// character of the non-reversed view.
    /// @return const_reverse_iterator to the first character.
    constexpr const_reverse_iterator crend() const noexcept {
        return const_reverse_iterator(begin());
    }

    /// @brief Returns the number of CharT elements in the view, i.e. std::distance(begin(), end())
    /// @return The number of elements in the view.
    constexpr size_type size() const noexcept {
        return mSize;
    }

    /// @brief Returns the number of CharT elements in the view, i.e. std::distance(begin(), end())
    /// @return The number of elements in the view.
    constexpr size_type length() const noexcept {
        return mSize;
    }

    /// @brief The largest possible number of char-like objects that can be referred to by a basic_string_view.
    /// @return Maximum number of characters.
    constexpr size_type max_size() const noexcept {
        // TODO: not for wchar!
        return std::numeric_limits<size_type>::max();
    }

    /// @brief Checks if the view has no characters, i.e. whether size()== 0.
    /// @return true if the view is empty, false otherwise.
    constexpr bool empty() const noexcept {
        return mSize == 0ULL;
    }

    /// @brief Returns a const reference to the character at specified location pos.
    /// @attention No bounds checking is performed: the behavior is undefined if pos >= size().
    /// @param pos position of the character to return.
    /// @return Const reference to the requested character.
    constexpr const_reference operator[](size_type pos) const {
        return mPtr[pos];
    }

    /// @brief Returns a const reference to the character at specified location pos.
    /// Bounds checking is performed, exception of type std::out_of_range will be thrown on invalid access.
    /// @param pos position of the character to return.
    /// @return Const reference to the requested character.
    /// @throws std::out_of_range
    inline const_reference at(size_type pos) const {
        if (pos >= mSize) {
            Abort("[core-types][StringView<T>][FATAL] at(pos) - out of range since pos >= size of view");
        }
        return mPtr[pos];
    }

    /// @brief Returns reference to the first character in the view. The behavior is undefined if empty() == true.
    /// @return const reference to the first character, equivalent to operator[](0).
    constexpr const_reference front() const {
        return mPtr[0];
    }

    /// @brief Returns reference to the last character in the view. The behavior is undefined if empty() == true.
    /// @return Const reference to the last character, equivalent to operator[](size() - 1).
    constexpr const_reference back() const {
        return mPtr[mSize - static_cast<size_type>(1)];
    }

    /// @brief Returns a pointer to the underlying character array.
    /// The pointer is such that the range [data(); data() + size()) is valid and the values in it correspond to the
    /// values of the view.
    /// @return A pointer to the underlying character array.
    constexpr const_pointer data() const noexcept {
        return mPtr;
    }

    /// @brief Moves the start of the view forward by n characters.
    /// The behavior is undefined if n > size()
    /// @param n number of characters to remove from the start of the view.
    /// @note Not "constexpr" because that would make it also "const" on C++11 compilers.
    void remove_prefix(size_type n) {
        mPtr += n;
        mSize -= n;
    }

    /// @brief Moves the end of the view back by n characters.
    /// The behavior is undefined if n > size().
    /// @param n  	number of characters to remove from the end of the view.
    /// @note Not "constexpr" because that would make it also "const" on C++11 compilers.
    void remove_suffix(size_type n) {
        mSize -= n;
    }

    /// @brief Exchanges the view with that of other.
    /// @param other Instance to swap with.
    /// @note Not "constexpr" because that would make it also "const" on C++11 compilers.
    void swap(basic_string_view& other) noexcept {
        std::swap(mPtr, other.mPtr);
        std::swap(mSize, other.mSize);
    }

    /// @brief Copies the substring [pos, pos + rcount) to the character array pointed to by dest, where rcount is the
    /// smaller of count and size() - pos.
    /// @param dest pointer to the destination character string.
    /// @param count requested substring length.
    /// @param pos position of the first character.
    /// @return Number of characters copied
    /// @throws std::out_of_range if pos > size().
    size_type copy(pointer dest, size_type count, size_type pos = 0ULL) const {
        if (pos > mSize) {
            Abort("[core-types][StringView<T>][FATAL] copy() - out of range since pos > size of view");
        }
        size_t const rcount = std::min(count, mSize - pos);
        std::copy(&mPtr[pos], &mPtr[pos + rcount], dest);
        return rcount;
    }

    /// @brief Returns a view of the substring [pos, pos + rcount), where rcount is the smaller of count and size() -
    /// pos.
    /// @param pos position of the first character.
    /// @param count requested length.
    /// @return View of the substring [pos, pos + rcount).
    /// @throws std::out_of_range if pos > size().
    constexpr basic_string_view substr(size_type pos = 0ULL, size_type count = npos) const {
        if (pos > mSize) {
            Abort("[core-types][StringView<T>][FATAL] substr() - out of range since pos > size of view");
        }
        size_t const rcount{std::min(count, mSize - pos)};
        // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is preferred here since it is guaranteed that mSize will never exceed the bounds of the underlying character array.
        return basic_string_view(&mPtr[pos], rcount);
    }

    /// @brief Compares two character sequences.
    /// @param v view to compare.
    /// @return negative value if this view is less than the other character sequence, zero if the both character
    /// sequences are equal, positive value if this view is greater than the other character sequence.
    constexpr int compare(basic_string_view v) const noexcept {
        std::int32_t ret{traits_type::compare(mPtr, v.mPtr, std::min(mSize, v.mSize))};

        if (ret == 0) {
            return (mSize < v.mSize) ? -1 : (mSize > v.mSize);
        }
        return ret;
    }

    /// @brief Compares two character sequences.
    /// @param pos1 position of the first character in this view to compare.
    /// @param count1 number of characters of this view to compare.
    /// @param v view to compare.
    /// @return negative value if this view is less than the other character sequence, zero if the both character
    /// sequences are equal, positive value if this view is greater than the other character sequence.
    constexpr int compare(size_type pos1, size_type count1, basic_string_view v) const {
        return substr(pos1, count1).compare(v);
    }

    /// @brief Compares two character sequences.
    /// @param pos1 position of the first character in this view to compare.
    /// @param count1 number of characters of this view to compare.
    /// @param v view to compare.
    /// @param pos2 position of the first character of the given view to compare.
    /// @param count2 number of characters of the given view to compare.
    /// @return negative value if this view is less than the other character sequence, zero if the both character
    /// sequences are equal, positive value if this view is greater than the other character sequence.
    // RULECHECKER_comment(1, 1, check_max_parameters, "Member functions are defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for these specific functions.", true)
    constexpr int compare(size_type pos1, size_type count1, basic_string_view v, size_type pos2,
                          size_type count2) const {
        return substr(pos1, count1).compare(v.substr(pos2, count2));
    }

    /// @brief Compares two character sequences.
    /// @param s pointer to the character string to compare to.
    /// @return negative value if this view is less than the other character sequence, zero if the both character
    /// sequences are equal, positive value if this view is greater than the other character sequence.
    constexpr int compare(const_pointer s) const {
        return compare(basic_string_view(s));
    }

    /// @brief Compares two character sequences.
    /// @param pos1 position of the first character in this view to compare.
    /// @param count1 number of characters of this view to compare.
    /// @param s pointer to the character string to compare to.
    /// @return negative value if this view is less than the other character sequence, zero if the both character
    /// sequences are equal, positive value if this view is greater than the other character sequence.
    constexpr int compare(size_type pos1, size_type count1, const_pointer s) const {
        return substr(pos1, count1).compare(basic_string_view(s));
    }

    /// @brief Compares two character sequences.
    /// @param pos1 position of the first character in this view to compare.
    /// @param count1 number of characters of this view to compare.
    /// @param s pointer to the character string to compare to.
    /// @param count2  	number of characters of the given view to compare.
    /// @return negative value if this view is less than the other character sequence, zero if the both character
    /// sequences are equal, positive value if this view is greater than the other character sequence.
    // RULECHECKER_comment(1, 1, check_max_parameters, "Member functions are defined following the AUTOSAR standard, which allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be suppressed for these specific functions.", true)
    constexpr int compare(size_type pos1, size_type count1, const_pointer s, size_type count2) const {
        return substr(pos1, count1).compare(basic_string_view(s, count2));
    }

    /// @brief Finds the first occurrence of v in this view, starting at position pos.
    /// @param v view to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first character of the found substring, or npos if no such substring is found.
    size_type find(basic_string_view v, size_type pos = 0ULL) const noexcept {
        return find(v.data(), pos, v.size());
    }

    /// @brief Finds the first character equal to the given character.
    /// @param ch character to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first character of the found substring, or npos if no such substring is found.
    size_type find(value_type ch, size_type pos = 0ULL) const noexcept {
        if (pos >= mSize) {
            return npos;
        }
        const_pointer returned_pos = traits_type::find(mPtr + pos, mSize - pos, ch);
        if (returned_pos == nullptr) {
            return npos;
        }
        return static_cast<size_type>(returned_pos - mPtr);
    }

    /// @brief Finds the first occurrence of s in this view, starting at position pos.
    /// @param s pointer to a character string to search for.
    /// @param pos position at which to start the search in this view.
    /// @param sub_string_length length of substring to search for.
    /// @return Position of the first character of the found substring, or npos if no such substring is found.
    size_type find(const_pointer s, size_type pos, size_type sub_string_length) const {
        if (pos > mSize) {
            return npos;
        }
        if (sub_string_length == 0ULL) {
            return pos;
        }
        if (sub_string_length > (mSize - pos)) {
            return npos;
        }
        const_pointer result{std::search(mPtr + pos, mPtr + mSize, s, s + sub_string_length)};
        if (result == (mPtr + mSize)) {
            return npos;
        } else {
            return static_cast<size_type>(result - mPtr);
        }
    }

    /// @brief Finds the first occurrence of s in this view, starting at position pos.
    /// @param s pointer to a character string to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first character of the found substring, or npos if no such substring is found.
    size_type find(const_pointer s, size_type pos = 0ULL) const {
        return find(s, pos, traits_type::length(s));
    }

    /// @brief Finds the last substring equal to the given character sequence, beginning from right to left.
    /// Search begins at pos, i.e. the found substring must not begin in a position following pos. If npos or any value
    /// not smaller than size()-1 is passed as pos, whole string will be searched.
    /// @param v view to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first character of the found substring, or npos if no such substring is found.
    size_type rfind(basic_string_view v, size_type pos = npos) const noexcept {
        return rfind(v.data(), pos, v.size());
    }

    /// @brief Finds the last substring equal to the given character sequence, beginning from right to left.
    /// Search begins at pos, i.e. the found substring must not begin in a position following pos. If npos or any value
    /// not smaller than size()-1 is passed as pos, whole string will be searched.
    /// @param c character to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first instance of c found in the string view, or npos if no such substring is found.
    size_type rfind(value_type c, size_type pos = npos) const noexcept {
        if (empty()) {
            return npos;
        }
        if (pos < mSize) {
            ++pos;
        } else {
            pos = mSize;
        }
        for (const_pointer search_pos = mPtr + pos; search_pos != mPtr;) {
            if (Traits::eq(*--search_pos, c)) {
                return static_cast<size_type>(search_pos - mPtr);
            }
        }
        return npos;
    }

    /// @brief Finds the last substring equal to the given character sequence, beginning from right to left.
    /// Search begins at pos, i.e. the found substring must not begin in a position following pos. If npos or any value
    /// larger than the length of character string is passed as pos, the entire string will be searched.
    /// @param s pointer to a character string to search for.
    /// @param pos position at which to start the search.
    /// @param sub_string_length length of substring to search for.
    /// @return Position of the first character of the found substring, pos if the substring is empty, or npos if no such substring is found.
    size_type rfind(const_pointer s, size_type pos, size_type sub_string_length) const {
        if (pos > mSize) {
            pos = mSize;
        }
        if (sub_string_length == 0ULL) {
            return pos;
        }
        if (empty()) {
            return npos;
        }
        if (sub_string_length < mSize - pos) {
            pos += sub_string_length;
        } else {
            pos = mSize;
        }
        const value_type* returned_pos = std::find_end(mPtr, mPtr + pos, s, s + sub_string_length, traits_type::eq);
        if (returned_pos == pos + mPtr) {
            return npos;
        }
        return static_cast<size_type>(returned_pos - mPtr);
    }

    /// @brief Finds the last substring equal to the given character sequence, beginning from right to left.
    /// Search begins at pos, i.e. the found substring must not begin in a position following pos. If npos or any value
    /// not smaller than size()-1 is passed as pos, whole string will be searched.
    /// @param s pointer to a character string to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first character of the found substring, or npos if no such substring is found.
    size_type rfind(const_pointer s, size_type pos = npos) const {
        return rfind(s, pos, traits_type::length(s));
    }

    /// @brief Finds the first character equal to any of the characters in the given character sequence.
    /// @param v view to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_first_of(basic_string_view v, size_type pos = 0ULL) const noexcept {
        return find_first_of(v.data(), pos, v.size());
    }

    /// @brief Finds the first character equal to any of the characters in the given character sequence.
    /// @param c character to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_first_of(value_type c, size_type pos = 0ULL) const noexcept {
        return find(c, pos);
    }

    /// @brief Finds the first character equal to any of the characters in the given character sequence.
    /// @param s pointer to a string of characters to search for.
    /// @param pos position at which to start the search.
    /// @param sub_string_length length of the string of characters to search for.
    /// @return Position of the first occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_first_of(const_pointer s, size_type pos, size_type sub_string_length) const {
        if (pos >= mSize || sub_string_length == 0ULL) {
            return npos;
        }
        const value_type* returned_pos =
            std::find_first_of(mPtr + pos, end(), s, s + sub_string_length, traits_type::eq);
        if (returned_pos == end()) {
            return npos;
        }
        return static_cast<size_type>(returned_pos - mPtr);
    }

    /// @brief Finds the first character equal to any of the characters in the given character sequence.
    /// @param s pointer to a string of characters to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_first_of(const_pointer s, size_type pos = 0ULL) const {
        return find_first_of(s, pos, traits_type::length(s));
    }

    /// @brief Finds the last character equal to one of characters in the given character sequence.
    /// Exact search algorithm is not specified. The search considers only the interval [0; pos]. If the character is
    /// not present in the interval, npos will be returned.
    /// @param v view to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the last occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_last_of(basic_string_view v, size_type pos = npos) const noexcept {
        return find_last_of(v.data(), pos, v.size());
    }

    /// @brief Finds the last character equal to one of characters in the given character sequence.
    /// Exact search algorithm is not specified. The search considers only the interval [0; pos]. If the character is
    /// not present in the interval, npos will be returned.
    /// @param c character to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the last occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_last_of(value_type c, size_type pos = npos) const noexcept {
        return rfind(c, pos);
    }

    /// @brief Finds the last character equal to any of the characters in the given character sequence.
    /// @param s pointer to a string of characters to search for.
    /// @param pos position at which to start the search.
    /// @param sub_string_length length of the string of characters to compare.
    /// @return Position of the first occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_last_of(const_pointer s, size_type pos, size_type sub_string_length) const {
        if (sub_string_length == 0ULL || mSize == 0ULL || s == nullptr) {
            return npos;
        }
        if (pos >= mSize) {
            pos = mSize - 1ULL;
        }
        for (const_pointer search_pos = mPtr + pos; search_pos >= mPtr; --search_pos) {
            const_pointer returned_pos = traits_type::find(s, sub_string_length, *search_pos);
            if (returned_pos != nullptr) {
                return static_cast<size_type>(search_pos - mPtr);
            }
        }
        return npos;
    }
    /// @brief Finds the last character equal to one of characters in the given character sequence.
    /// Exact search algorithm is not specified. The search considers only the interval [0; pos]. If the character is
    /// not present in the interval, npos will be returned.
    /// @param s pointer to a string of characters to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the last occurrence of any character of the substring, or npos if no such character is
    /// found.
    size_type find_last_of(const_pointer s, size_type pos = npos) const {
        return find_last_of(s, pos, traits_type::length(s));
    }

    /// @brief Finds the first character not equal to any of the characters in the given character sequence.
    /// @param v view to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the first character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_first_not_of(basic_string_view v, size_type pos = 0ULL) const noexcept {
        return find_first_not_of(v.data(), pos, v.size());
    }

    /// @brief Finds the first character not equal to any of the characters in the given character sequence.
    /// @param c character to compare.
    /// @param pos position at which to start the search.
    /// @return Position of the first character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_first_not_of(value_type c, size_type pos = 0ULL) const noexcept {
        if (pos < mSize) {
            const_pointer src_string_end = end();
            for (const_pointer search_pos = mPtr + pos; search_pos < src_string_end; search_pos++) {
                if (!(traits_type::eq(*search_pos, c))) {
                    return static_cast<size_type>(search_pos - mPtr);
                }
            }
        }
        return npos;
    }

    /// @brief Finds the first character not equal to any of the characters in the given character sequence.
    /// @param s pointer to a string of characters to compare.
    /// @param pos position at which to start the search.
    /// @param sub_string_length length of the string of characters to compare.
    /// @return Position of the first character not equal to any of the characters in the given string,
    /// pos if the substring is empty, or npos if no such character is found.
    size_type find_first_not_of(const_pointer s, size_type pos, size_type sub_string_length) const {
        if (mSize == 0ULL || pos >= mSize) {
            return npos;
        }
        if (sub_string_length == 0ULL || s == nullptr) {
            return pos;
        }
        const_pointer src_string_end = end();
        for (const_pointer search_pos = mPtr + pos; search_pos < src_string_end; search_pos++) {
            if (traits_type::find(s, sub_string_length, *search_pos) == nullptr) {
                return static_cast<size_type>(search_pos - mPtr);
            }
        }
        return npos;
    }

    /// @brief Finds the first character not equal to any of the characters in the given character sequence.
    /// @param s pointer to a string of characters to compare.
    /// @param pos position at which to start the search.
    /// @return Position of the first character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_first_not_of(const_pointer s, size_type pos = 0ULL) const {
        return find_first_not_of(s, pos, traits_type::length(s));
    }

    /// @brief Finds the last character not equal to any of the characters in the given character sequence. The search
    /// considers only the interval [0, pos].
    /// @param v view to search for.
    /// @param pos position at which to start the search.
    /// @return Position of the last character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_last_not_of(basic_string_view v, size_type pos = npos) const noexcept {
        return find_last_not_of(v.data(), pos, v.size());
    }

    /// @brief Finds the last character not equal to any of the characters in the given character sequence. The search
    /// considers only the interval [0, pos].
    /// @param c character to compare.
    /// @param pos position at which to start the search.
    /// @return Position of the last character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_last_not_of(value_type c, size_type pos = npos) const noexcept {
        if (mSize == 0ULL) {
            return npos;
        }
        if (pos >= mSize) {
            pos = mSize - 1ULL;
        }
        for (const_pointer search_pos = mPtr + pos; search_pos >= mPtr; --search_pos) {
            if (!(traits_type::eq(*search_pos, c))) {
                return static_cast<size_type>(search_pos - mPtr);
            }
        }
        return npos;
    }

    /// @brief Finds the last character not equal to any of the characters in the given character sequence. The search
    /// considers only the interval [0, pos].
    /// @param s pointer to a string of characters to compare.
    /// @param pos position at which to start the search.
    /// @param sub_string_length length of the string of characters to compare.
    /// @return Position of the last character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_last_not_of(const_pointer s, size_type pos, size_type sub_string_length) const {
        if (mSize == 0ULL) {
            return npos;
        }
        if (sub_string_length == 0ULL || s == nullptr) {
            if (pos >= mSize) {
                return mSize - 1ULL;
            }
            return pos;
        }
        if (pos >= mSize) {
            pos = mSize - 1ULL;
        }
        for (const_pointer search_pos = mPtr + pos; search_pos >= mPtr; --search_pos) {
            if (traits_type::find(s, sub_string_length, *search_pos) == nullptr) {
                return static_cast<size_type>(search_pos - mPtr);
            }
        }
        return npos;
    }

    /// @brief Finds the last character not equal to any of the characters in the given character sequence. The search
    /// considers only the interval [0, pos].
    /// @param s pointer to a string of characters to compare.
    /// @param pos position at which to start the search.
    /// @return Position of the last character not equal to any of the characters in the given string, or npos if no
    /// such character is found.
    size_type find_last_not_of(const_pointer s, size_type pos = npos) const {
        return find_last_not_of(s, pos, traits_type::length(s));
    }

   private:
    value_type const* mPtr{nullptr};
    size_type mSize{0ULL};
};

/// @brief Behaves as a FormattedOutputFunction.
/// After constructing and checking the sentry object, determines the output format padding as follows:
/// a) If v.size() is not less than os.width(), uses the range [v.begin(), v.end()) as-is
/// b) Otherwise, if (os.flags() & ios_base::adjustfield) == ios_base::left, places os.width()-v.size() copies of the
/// os.fill() character after the character sequence c) Otherwise, places os.width()-v.size() copies of the os.fill()
/// character before the character sequence Then stores each character from the resulting sequence (the contents of v
/// plus padding) to the output stream os as if by calling os.rdbuf()->sputn(seq, n), where n=std::max(os.width(),
/// str.size()) Finally, calls os.width(0) to cancel the effects of std::setw, if any.
/// @param os a character output stream.
/// @param v the view to be inserted.
/// @return output stream
/// @throws May throw std::ios_base::failure if an exception is thrown during output.
template <typename CharT, typename Traits>
inline std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
                                                     basic_string_view<CharT, Traits> const& v) {
    os.write(v.data(), v.size());
    return os;
}

// This struct is used to ensure that template argument deduction works with types convertible to StringView
// See https://en.cppreference.com/w/cpp/language/template_argument_deduction#Non-deduced_contexts
template <class T>
struct type_identity {
    using type = T;
};

template <typename T>
using Identity = typename type_identity<T>::type;

template <typename CharT, typename Traits>
constexpr bool operator==(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) == 0;
}
template <typename CharT, typename Traits>
constexpr bool operator==(basic_string_view<CharT, Traits> lhs,
                          Identity<basic_string_view<CharT, Traits>> rhs) noexcept {
    return lhs.compare(rhs) == 0;
}
template <typename CharT, typename Traits>
constexpr bool operator==(Identity<basic_string_view<CharT, Traits>> lhs,
                          basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) == 0;
}

template <typename CharT, typename Traits>
constexpr bool operator!=(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) != 0;
}
template <typename CharT, typename Traits>
constexpr bool operator!=(basic_string_view<CharT, Traits> lhs,
                          Identity<basic_string_view<CharT, Traits>> rhs) noexcept {
    return lhs.compare(rhs) != 0;
}
template <typename CharT, typename Traits>
constexpr bool operator!=(Identity<basic_string_view<CharT, Traits>> lhs,
                          basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) != 0;
}

template <typename CharT, typename Traits>
constexpr bool operator<(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) < 0;
}
template <typename CharT, typename Traits>
constexpr bool operator<(basic_string_view<CharT, Traits> lhs,
                         Identity<basic_string_view<CharT, Traits>> rhs) noexcept {
    return lhs.compare(rhs) < 0;
}
template <typename CharT, typename Traits>
constexpr bool operator<(Identity<basic_string_view<CharT, Traits>> lhs,
                         basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) < 0;
}

template <typename CharT, typename Traits>
constexpr bool operator>(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) > 0;
}
template <typename CharT, typename Traits>
constexpr bool operator>(basic_string_view<CharT, Traits> lhs,
                         Identity<basic_string_view<CharT, Traits>> rhs) noexcept {
    return lhs.compare(rhs) > 0;
}
template <typename CharT, typename Traits>
constexpr bool operator>(Identity<basic_string_view<CharT, Traits>> lhs,
                         basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) > 0;
}

template <typename CharT, typename Traits>
constexpr bool operator<=(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) <= 0;
}
template <typename CharT, typename Traits>
constexpr bool operator<=(basic_string_view<CharT, Traits> lhs,
                          Identity<basic_string_view<CharT, Traits>> rhs) noexcept {
    return lhs.compare(rhs) <= 0;
}
template <typename CharT, typename Traits>
constexpr bool operator<=(Identity<basic_string_view<CharT, Traits>> lhs,
                          basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) <= 0;
}

template <typename CharT, typename Traits>
constexpr bool operator>=(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) >= 0;
}
template <typename CharT, typename Traits>
constexpr bool operator>=(basic_string_view<CharT, Traits> lhs,
                          Identity<basic_string_view<CharT, Traits>> rhs) noexcept {
    return lhs.compare(rhs) >= 0;
}
template <typename CharT, typename Traits>
constexpr bool operator>=(Identity<basic_string_view<CharT, Traits>> lhs,
                          basic_string_view<CharT, Traits> rhs) noexcept {
    return lhs.compare(rhs) >= 0;
}

}  // namespace internal

/// @brief A read-only view over a contiguous sequence of characters.
///
/// @traceid{SWS_CORE_02001}
using StringView = internal::basic_string_view<char>;

namespace internal {

/// @brief implements the Fowler–Noll–Vo hash function for character arrays
/// https://en.wikipedia.org/wiki/Fowler%E2%80%93Noll%E2%80%93Vo_hash_function
/// https://datatracker.ietf.org/doc/html/draft-eastlake-fnv-17.html
/// @param arr array of char
/// @param size size of array 
/// @return hash value 
inline std::size_t string_hasher_impl(const char* arr, std::size_t len) {
    static_assert(sizeof(std::size_t) == 8UL, "FNV constants only defined for 64 bit arch");
    const std::size_t kFnvOffsetBasis = 0xcbf29ce484222325UL;
    const std::size_t kFnvPrime = 0x100000001b3UL;
    const char* b = arr;

    std::size_t tmp = kFnvOffsetBasis;
    for (std::size_t i{0UL}; i < len; ++i) {
        tmp ^= static_cast<std::size_t>(*b);
        tmp *= kFnvPrime;
        b++;
    }
    return tmp;
}
}  // namespace internal

}  // namespace core
}  // namespace ara

/// @brief Specialization of std::hash for ara::core::internal::basic_string_view<CharT>
/// @note ara::core::StringView corresponds ara::core::internal::basic_string_view<char>
/// @tparam CharT character type
template <typename CharT>
// RULECHECKER_comment(1, 1, check_template_specialization_location, "Template specialization cannot be declared in the same file as the primary template.", true)
struct std::hash<ara::core::internal::basic_string_view<CharT>> {
    using result_type = std::size_t;

    /// @brief Function call operator to retrieve the hash value
    ///
    /// @param k  the ara::core::StringView to be hashed.
    /// @returns the hash value
    result_type operator()(ara::core::internal::basic_string_view<CharT> const& s) const noexcept {
        return ara::core::internal::string_hasher_impl(s.data(), s.length());
    }
};

#endif  // ARA_CORE_STRING_VIEW_H_
