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
/// @file instance_specifier.h
/// @brief A class representing an AUTOSAR Instance Specifier, which is an AUTOSAR shortname-path wrapper.
//========================================================================================================

#ifndef ARA_CORE_INSTANCE_SPECIFIER_H_
#define ARA_CORE_INSTANCE_SPECIFIER_H_

#include <algorithm>

#include "ara/core/core_error_domain.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace ara {
namespace core {

inline namespace noncompliant {
/// @brief Class representing an AUTOSAR Instance Specifier, which is essentially an AUTOSAR shortname-path wrapper.
/// The valid meta-model related string is usually in the form:
/// "<shortname of Executable>/<shortname of ASWC>/.../<shortname context N>/<shortname of PortPrototype>".
/// This string has to be a valid shortname path in terms of AUTOSAR meta-model definitions i.e. a row of valid AUTOSAR
/// short names separated by "/" as path delimiter.
///
/// @warning Since the underlying data member of this class is an ara::core::String, this type is not compliant with the
///          non-owning requirement of AUTOSAR i.e SWS_CORE_08021. It uses heap memory on construction if the meta model
///          identifier exceeds the string length for small string optimization (15 characters for GCC and 22 for LLVM)
///
/// @note This type will be deprecated in future, please migrate to the non-owning ara::core::autosar::InstanceSpecifier type!
///
class InstanceSpecifier final {
   private:
    ara::core::String mMetaModelIdentifier;

    static Result<void> Validate(StringView metaModelIdentifier) noexcept {
        // list is empty
        if (metaModelIdentifier.empty()) {
            return Result<void>::FromError(CoreErrc::kInvalidMetaModelPath);
        }

        // list has only one element
        if (metaModelIdentifier.find('/') == StringView::npos) {
            if (!IsValidMetamodelIdentifierPart(metaModelIdentifier)) {
                return Result<void>::FromError(CoreErrc::kInvalidMetaModelShortname);
            } else {
                return Result<void>();
            }
        }

        // list has more then one element
        std::size_t delimeter{0U};
        std::size_t next_delimeter{0U};
        StringView path_component;
        bool first{true};

        while (next_delimeter != StringView::npos) {
            if (first) {
                next_delimeter = metaModelIdentifier.find('/', delimeter);
            } else {
                delimeter = next_delimeter;
                next_delimeter = metaModelIdentifier.find('/', delimeter + 1U);
            }

            if (next_delimeter != StringView::npos) {
                if (first) {  // first element
                    path_component = metaModelIdentifier.substr(delimeter, next_delimeter);
                    first = false;
                } else {  // element between first and last
                    path_component = metaModelIdentifier.substr(delimeter + 1U, next_delimeter - delimeter - 1U);
                }
            }

            // last element
            if (next_delimeter == StringView::npos) {
                path_component = metaModelIdentifier.substr(delimeter + 1U, metaModelIdentifier.length() - delimeter);
            }

            if (path_component.empty()) {
                return Result<void>::FromError(CoreErrc::kInvalidMetaModelPath);
            }
            if (!IsValidMetamodelIdentifierPart(path_component)) {
                return Result<void>::FromError(CoreErrc::kInvalidMetaModelShortname);
            }
        }

        return Result<void>();
    }

    /// @brief Checks if the character is in the range of ASCII values for lowercase and uppercase.
    ///
    /// If the character is in this range, the function returns true, indicating that it is a valid
    /// starting character for an identifier in C++. If the character is not in this range, the function
    /// returns false, indicating that it is not a valid starting character for an identifier
    ///
    /// @param func_ a character
    ///
    /// @returns a boolean according to the input provided
    constexpr static bool IsValidStartChar(char ch) noexcept {
        return ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'));
    }

    /// @brief Checks if a given character is a valid character for an identifier.
    ///
    /// uses the IsValidStartChar function to check if the character is a valid start character
    /// (an alphabetical character), and additionally checks if the character is a digit (0 to 9)
    /// or an underscore (_)
    ///
    /// @param func_ a character
    ///
    /// @returns a boolean according to the input provided
    constexpr static bool IsValidChar(char ch) noexcept {
        return IsValidStartChar(ch) || (ch >= '0' && ch <= '9') || (ch == '_');
    }

    /// @brief Checks whether or not it is a valid metamodel identifier part.
    ///
    /// uses the IsValidStartChar to check if the character is a valid start character (an
    /// alphabetical character), and additionally checks check if each character is a valid
    /// identifier character by calling the IsValidChar.
    ///
    /// @param func_ a StringView object
    ///
    /// @returns returns a boolean indicating whether or not it is a valid metamodel identifier part.
    constexpr static bool IsValidMetamodelIdentifierPart(StringView text) noexcept {
        return IsValidStartChar(*(text.begin())) && std::all_of(text.begin() + 1, text.end(), IsValidChar);
    }

    InstanceSpecifier(StringView metaModelIdentifier, bool /*tag*/) : mMetaModelIdentifier(metaModelIdentifier) {
    }

   public:
    /// @brief Create a new instance of this class
    /// @param metaModelIdentifier  StringView containing the metamodel path
    ///
    /// @returns a Result object, containing either a syntactically valid InstanceSpecifier or an ErrorCode. The possible
    /// error codes may be @e CoreErrc::kInvalidMetaModelShortname if any of the path elements of @a metaModelIdentifier
    /// are missing/contain invalid characters (or) @e CoreErrc::kInvalidMetaModelPath if the @a metaModelIdentifier is
    /// not a valid path to a model element.
    static Result<InstanceSpecifier> Create(StringView metaModelIdentifier) {
        Result<void> ret{Validate(metaModelIdentifier)};
        if (!ret) {
            return Result<InstanceSpecifier>::FromError(ret.Error());
        }

        return Result<InstanceSpecifier>::FromValue(InstanceSpecifier(metaModelIdentifier, true));
    }

    /// @brief Converting Constructor
    /// @param metaModelIdentifier  StringView metamodel identifier (short name path) where path separator is '/'
    ///
    /// @note When compiled with @e __cpp_exceptions, this constructor will throw
    /// @throws An exception of type @e CoreException if the given metamodel identifier is not valid
    ///
    explicit InstanceSpecifier(StringView metaModelIdentifier)
        : InstanceSpecifier(
#if defined(__cpp_exceptions)
              Create(metaModelIdentifier).ValueOrThrow()
#else
              Create(metaModelIdentifier).Value()
#endif
          ) {
    }

    /// @brief Copy constructor.
    /// @param other  the other instance
    InstanceSpecifier(const InstanceSpecifier& other) : mMetaModelIdentifier(other.mMetaModelIdentifier) {
    }

    /// @brief Move constructor.
    /// @param other  the other instance
    InstanceSpecifier(InstanceSpecifier&& other) noexcept
        : mMetaModelIdentifier(std::move(other.mMetaModelIdentifier)) {
    }

    /// @brief Copy assignment operator
    /// @param other  the other instance
    /// @return  a reference to *this
    InstanceSpecifier& operator=(const InstanceSpecifier& other) {
        if (this != &other) {
            if (mMetaModelIdentifier.compare(other.mMetaModelIdentifier) != 0) {
                mMetaModelIdentifier = other.mMetaModelIdentifier;
            }
        }
        return *this;
    }

    /// @brief Move assignment operator
    /// @param other  the other instance
    /// @return  a reference to *this
    InstanceSpecifier& operator=(InstanceSpecifier&& other) {
        if (this != &other) {
            mMetaModelIdentifier = std::move(other.mMetaModelIdentifier);
        }
        return *this;
    }

    /// @brief Destructor
    ~InstanceSpecifier() noexcept = default;

    /// @brief Method that returns a static view i.e StringView form of the underlying metamodel string
    /// @return StringView over the contents of *this
    StringView ToString() const noexcept {
        return mMetaModelIdentifier;
    }

    /// @brief equality operator overload to compare with another InstanceSpecifier
    /// @param other InstanceSpecifier instance to compare against *this
    /// @return true in case the contents of both *this and @a other denote exactly
    ///         the same model element, else false
    bool operator==(InstanceSpecifier const& other) const noexcept {
        return (mMetaModelIdentifier == other.mMetaModelIdentifier);
    }

    /// @brief equality operator overload to compare with a StringView instance
    /// @param other StringView instance to compare against contents of *this
    /// @return true in case the contents of *this and @a other denote exactly
    ///         the same model element, else false
    bool operator==(StringView other) const noexcept {
        return (ToString() == other);
    }

    /// @brief inequality operator overload to compare with another InstanceSpecifier
    /// @param other InstanceSpecifier instance to compare against *this
    /// @return true in case the contents of both *this and @a other do not denote exactly
    ///         the same model element, else true
    bool operator!=(InstanceSpecifier const& other) const noexcept {
        return !(*this == other);
    }

    /// @brief inequality operator overload to compare with a StringView instance
    /// @param other StringView instance to compare against contents of *this
    /// @return true in case the contents of both *this and @a other do not denote exactly
    ///         the same model element, else true
    bool operator!=(StringView other) const noexcept {
        return !(*this == other);
    }

    /// @brief Less than comparison operator overload to compare with other InstanceSpecifier for
    ///        ordering purposes (f.i. when collecting identifiers in maps)
    /// @param other InstanceSpecifier instance to compare this one with
    /// @return true in case this InstanceSpecifiers is lexically lower than other, else false
    bool operator<(InstanceSpecifier const& other) const noexcept {
        return mMetaModelIdentifier < other.mMetaModelIdentifier;
    }
};

}  // namespace noncompliant

namespace autosar {
/// @brief Class representing an AUTOSAR Instance Specifier, which is essentially an AUTOSAR shortname-path wrapper.
/// The valid meta-model related string is usually in the form:
/// "<shortname of Executable>/<shortname of ASWC>/.../<shortname context N>/<shortname of PortPrototype>".
/// This string has to be a valid shortname path in terms of AUTOSAR meta-model definitions i.e. a row of valid AUTOSAR
/// short names separated by "/" as path delimiter.
///
/// @traceid{SWS_CORE_08001}
class InstanceSpecifier final {
   private:
    ara::core::StringView mMetaModelIdentifier;

    /**
     *  @traceid{SWS_CORE_10200}
     *  @traceid{SWS_CORE_10201}
     */
    static Result<void> Validate(StringView metaModelIdentifier) noexcept {
        // list is empty
        if (metaModelIdentifier.empty()) {
            return Result<void>::FromError(CoreErrc::kInvalidMetaModelPath);
        }

        // list has only one element
        if (metaModelIdentifier.find('/') == StringView::npos) {
            if (!IsValidMetamodelIdentifierPart(metaModelIdentifier)) {
                return Result<void>::FromError(CoreErrc::kInvalidMetaModelShortname);
            } else {
                return Result<void>();
            }
        }

        // list has more then one element
        std::size_t delimeter{0U};
        std::size_t next_delimeter{0U};
        StringView path_component;
        bool first{true};

        while (next_delimeter != StringView::npos) {
            if (first) {
                next_delimeter = metaModelIdentifier.find('/', delimeter);
            } else {
                delimeter = next_delimeter;
                next_delimeter = metaModelIdentifier.find('/', delimeter + 1U);
            }

            if (next_delimeter != StringView::npos) {
                if (first) {  // first element
                    path_component = metaModelIdentifier.substr(delimeter, next_delimeter);
                    first = false;
                } else {  // element between first and last
                    path_component = metaModelIdentifier.substr(delimeter + 1U, next_delimeter - delimeter - 1U);
                }
            }

            // last element
            if (next_delimeter == StringView::npos) {
                path_component = metaModelIdentifier.substr(delimeter + 1U, metaModelIdentifier.length() - delimeter);
            }

            if (path_component.empty()) {
                return Result<void>::FromError(CoreErrc::kInvalidMetaModelPath);
            }
            if (!IsValidMetamodelIdentifierPart(path_component)) {
                return Result<void>::FromError(CoreErrc::kInvalidMetaModelShortname);
            }
        }

        return Result<void>();
    }

    /// @brief Checks if the character is in the range of ASCII values for lowercase and uppercase.
    ///
    /// If the character is in this range, the function returns true, indicating that it is a valid
    /// starting character for an identifier in C++. If the character is not in this range, the function
    /// returns false, indicating that it is not a valid starting character for an identifier
    ///
    /// @param func_ a character
    ///
    /// @returns a boolean according to the input provided
    constexpr static bool IsValidStartChar(char ch) noexcept {
        return ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'));
    }

    /// @brief Checks if a given character is a valid character for an identifier.
    ///
    /// uses the IsValidStartChar function to check if the character is a valid start character
    /// (an alphabetical character), and additionally checks if the character is a digit (0 to 9)
    /// or an underscore (_)
    ///
    /// @param func_ a character
    ///
    /// @returns a boolean according to the input provided
    constexpr static bool IsValidChar(char ch) noexcept {
        return IsValidStartChar(ch) || (ch >= '0' && ch <= '9') || (ch == '_');
    }

    /// @brief Checks whether or not it is a valid metamodel identifier part.
    ///
    /// uses the IsValidStartChar to check if the character is a valid start character (an
    /// alphabetical character), and additionally checks check if each character is a valid
    /// identifier character by calling the IsValidChar.
    ///
    /// @param func_ a StringView object
    ///
    /// @returns returns a boolean indicating whether or not it is a valid metamodel identifier part.
    constexpr static bool IsValidMetamodelIdentifierPart(StringView text) noexcept {
        return IsValidStartChar(*(text.begin())) && std::all_of(text.begin() + 1, text.end(), IsValidChar);
    }

    InstanceSpecifier(StringView metaModelIdentifier, bool /*tag*/) : mMetaModelIdentifier(metaModelIdentifier) {
    }

   public:
    /// @brief Create a new InstanceSpecifier using the passed StringView.
    ///
    /// The possible error codes may be:
    ///     - @e kInvalidMetaModelShortname if any of the path elements of @a metaModelIdentifier are missing/contain invalid characters, or
    ///     - @e InvalidMetaModelPath if the @a metaModelIdentifier is not a valid path to a model element
    ///
    /// @param metaModelIdentifier  StringView containing the metamodel path
    /// @returns a Result object, containing either a syntactically valid InstanceSpecifier or an ErrorCode.
    ///
    /// @traceid{SWS_CORE_08032}
    static Result<InstanceSpecifier> Create(StringView metaModelIdentifier) {
        Result<void> ret{Validate(metaModelIdentifier)};
        if (!ret) {
            return Result<InstanceSpecifier>::FromError(ret.Error());
        }

        return Result<InstanceSpecifier>::FromValue(InstanceSpecifier(metaModelIdentifier, true));
    }

    /// @brief Converting Constructor
    /// @param metaModelIdentifier  StringView metamodel identifier (short name path) with path separator as '/'
    ///
    /// @note When compiled with exceptions enabled, this constructor will throw
    /// @throws An exception of type @e CoreException if the given metamodel identifier is not valid
    ///
    /// @traceid{SWS_CORE_08021}
    /// @traceid{SWS_CORE_10202}
    explicit InstanceSpecifier(StringView metaModelIdentifier)
        : InstanceSpecifier(
#if defined(__cpp_exceptions)
              Create(metaModelIdentifier).ValueOrThrow()
#else
              Create(metaModelIdentifier).Value()
#endif
          ) {
    }

    /// @brief Copy constructor.
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_08022}
    InstanceSpecifier(const InstanceSpecifier& other) : mMetaModelIdentifier(other.mMetaModelIdentifier) {
    }

    /// @brief Move constructor.
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_08023}
    InstanceSpecifier(InstanceSpecifier&& other) noexcept
        : mMetaModelIdentifier(std::move(other.mMetaModelIdentifier)) {
    }

    /// @brief Copy assignment operator
    /// @param other  the other instance
    /// @return  a reference to *this
    ///
    /// @traceid{SWS_CORE_08024}
    InstanceSpecifier& operator=(const InstanceSpecifier& other) {
        if (this != &other) {
            if (mMetaModelIdentifier.compare(other.mMetaModelIdentifier) != 0) {
                mMetaModelIdentifier = other.mMetaModelIdentifier;
            }
        }
        return *this;
    }

    /// @brief Move assignment operator
    /// @param other  the other instance
    /// @return  a reference to *this
    ///
    /// @traceid{SWS_CORE_08025}
    InstanceSpecifier& operator=(InstanceSpecifier&& other) {
        if (this != &other) {
            mMetaModelIdentifier = std::move(other.mMetaModelIdentifier);
        }
        return *this;
    }

    /// @brief Destructor
    ///
    /// @traceid{SWS_CORE_08029}
    ~InstanceSpecifier() noexcept = default;

    /// @brief Method that returns a static view i.e StringView form of the underlying metamodel string
    /// @return StringView over the contents of *this
    /// @note Lifetime of the returned StringView is only guaranteed for the lifetime of the underlying
    ///       metamodel string passed to the constructor of *this.
    ///
    /// @traceid{SWS_CORE_08041}
    StringView ToString() const noexcept {
        return mMetaModelIdentifier;
    }

    /// @brief equality operator overload to compare with another InstanceSpecifier
    /// @param other InstanceSpecifier instance to compare against *this
    /// @return true in case the contents of both *this and @a other denote exactly
    ///         the same model element, else false
    ///
    /// @traceid{SWS_CORE_08042}
    bool operator==(InstanceSpecifier const& other) const noexcept {
        return (mMetaModelIdentifier == other.mMetaModelIdentifier);
    }

    /// @brief equality operator overload to compare with a StringView instance
    /// @param other StringView instance to compare against contents of *this
    /// @return true in case the contents of *this and @a other denote exactly
    ///         the same model element, else false
    ///
    /// @traceid{SWS_CORE_08043}
    bool operator==(StringView other) const noexcept {
        return (ToString() == other);
    }

    /// @brief inequality operator overload to compare with another InstanceSpecifier
    /// @param other InstanceSpecifier instance to compare against *this
    /// @return true in case the contents of both *this and @a other do not denote exactly
    ///         the same model element, else true
    ///
    /// @traceid{SWS_CORE_08044}
    bool operator!=(InstanceSpecifier const& other) const noexcept {
        return !(*this == other);
    }

    /// @brief inequality operator overload to compare with a StringView instance
    /// @param other StringView instance to compare against contents of *this
    /// @return true in case the contents of both *this and @a other do not denote exactly
    ///         the same model element, else true
    ///
    /// @traceid{SWS_CORE_08045}
    bool operator!=(StringView other) const noexcept {
        return !(*this == other);
    }

    /// @brief Lesser than comparison operator overload to compare with other InstanceSpecifier for
    ///        ordering purposes (e.g: when collecting identifiers in maps)
    /// @param other InstanceSpecifier instance to compare this one with
    /// @return true in case the mMetaModelIdentifier of *this is lexically lesser than @a other, else false
    ///
    /// @traceid{SWS_CORE_08046}
    bool operator<(InstanceSpecifier const& other) const noexcept {
        return mMetaModelIdentifier < other.mMetaModelIdentifier;
    }
};

/// @brief Non-member operator overload to compare a StringView and an InstanceSpecifier for equality
///
/// @param lhs  stringified form of a InstanceSpecifier
/// @param rhs  an InstanceSpecifier
/// @returns true in case rhs string representation equals lhs
///
/// @traceid{SWS_CORE_08081}
inline bool operator==(StringView lhs, InstanceSpecifier const& rhs) noexcept {
    return lhs == rhs.ToString();
}

/// @brief Non-member operator overload to compare a StringView and an InstanceSpecifier for inequality
///
/// @param lhs  stringified form of a InstanceSpecifier
/// @param rhs  an InstanceSpecifier
/// @returns true in case rhs string representation is not equal to lhs
///
/// @traceid{SWS_CORE_08082}
inline bool operator!=(StringView lhs, InstanceSpecifier const& rhs) noexcept {
    return lhs != rhs.ToString();
}

}  // namespace autosar

/// @brief Non-member operator overload to compare a StringView and an InstanceSpecifier for equality
///
/// @tparam Alloc  the allocator type used to construct the InstanceSpecifier
/// @param lhs  stringified form of a InstanceSpecifier
/// @param rhs  an InstanceSpecifier
/// @returns true in case rhs string representation equals lhs
inline bool operator==(StringView lhs, InstanceSpecifier const& rhs) noexcept {
    return lhs == rhs.ToString();
}

/// @brief Non-member operator overload to compare a StringView and an InstanceSpecifier for inequality
///
/// @tparam Alloc  the allocator type used to construct the InstanceSpecifier
/// @param lhs  stringified form of a InstanceSpecifier
/// @param rhs  an InstanceSpecifier
/// @returns true in case rhs string representation not equals lhs
inline bool operator!=(StringView lhs, InstanceSpecifier const& rhs) noexcept {
    return lhs != rhs.ToString();
}

}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INSTANCE_SPECIFIER_H_
