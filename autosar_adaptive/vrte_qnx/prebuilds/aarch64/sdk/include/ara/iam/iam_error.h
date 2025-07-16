// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef IAM_ERROR_H
#define IAM_ERROR_H

#include "ara/core/error_code.h"
#include "ara/core/exception.h"

namespace ara {
namespace iam {

/// @brief Enumeration of all iam Error Code values that may be reported by @c
/// ara::iam.
enum class IamErrc : ara::core::ErrorDomain::CodeType {
  kNoError = 0U,
  kEnvVarNull = 1U,
  kSwClusterError = 2U,
  kNoSwClusterFound = 3U,
  kFlatcfgLoadError = 4U,
  kGetIAMEcuCfgNull = 5U,
  kParseEcucfgPipcConfigError = 6U,
  kParseEcucfgSomeipConfigError = 7U
};

/// @brief Exception type thrown for Iam errors.
class IamException : public ara::core::Exception {
public:
  /// @brief Construct a new IamException from an ErrorCode.
  /// @param err  the ErrorCode
  using ara::core::Exception::Exception;
};

/// @brief Iam Error Domain class that provides interfaces as defined by
/// ara::core::ErrorDomain such as
///           a name of the Iam Error Domain or messages for each error code.
///          This class represents an error domain responsible for all errors
///          that may be reported by public APIs in @c ara::iam namespace.

class IamErrorDomain final : public ara::core::ErrorDomain {
  /// @brief Initialiaze a core::ErrorDomain::IdType
  constexpr static core::ErrorDomain::IdType kId{0x8000000000000801};

public:
  /// @brief Iam error
  using Errc = IamErrc;

  /// @brief Alias for the exception base class
  using Exception = IamException;

  /// @brief Ctor of the IamErrorDomain
  constexpr IamErrorDomain() noexcept : ara::core::ErrorDomain{kId} {}

  /// @brief returns Text "Iam"
  /// @returns "Iam" text
  const char *Name() const noexcept override { return "Iam"; }

  /// @brief Translate an error code value into a text message.
  /// @param[in] errorCode  an error code identifier from the @c IamErrc
  /// enumeration
  /// @returns message text of error code
  const char *
  Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override {
    Errc const kCode{static_cast<Errc>(errorCode)};

    const char *message{nullptr};

    switch (kCode) {
    case Errc::kNoError:
      message = "No error!";
      break;
    case Errc::kEnvVarNull:
      message = "Iam Initializaion failed during parsing - Config Path Null";
      break;
    case Errc::kSwClusterError:
      message =
          "Iam Initializaion failed during parsing - Software Cluster Error";
      break;
    case Errc::kNoSwClusterFound:
      message =
          "Iam Initializaion failed during parsing - No Software Cluster Found";
      break;
    case Errc::kFlatcfgLoadError:
      message = "Iam Initializaion failed during parsing - Flatcfg Load Error";
      break;
    case Errc::kGetIAMEcuCfgNull:
      message =
          "Iam Initializaion failed during parsing - IAM Ecucfg Buffer null";
      break;
    case Errc::kParseEcucfgPipcConfigError:
      message = "Iam Initializaion failed during parsing - Parsing ECUCFG PIPC "
                "configuration Failed";
      break;
    case Errc::kParseEcucfgSomeipConfigError:
      message = "Iam Initializaion failed during parsing - Parsing SomeIP PIPC "
                "configuration Failed";
      break;
    default:
      message = "Unknown error!";
      break;
    }
    return message;
  }
// clang-format off
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ANNOTATION This function cannot be covered in tests because once an exception is raised,code excecution flow will never return back to line 87
#pragma CTC SKIP
#endif
  // clang-format on
  /// @brief throws exception of error code
  /// @param[in] errorCode  an error code identifier from the @c IamErrc
  /// enumeration
  [[noreturn]] void
  ThrowAsException(const ara::core::ErrorCode &errorCode) const override {
    core::ThrowOrTerminate<Exception>(errorCode);
  }
// clang-format off
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
  // clang-format on
};

namespace internal {
constexpr IamErrorDomain g_iamErrorDomain{};
}
/// @brief Return a reference to the global IamErrorDomain.
/// @returns the IamErrorDomain
inline constexpr const ara::core::ErrorDomain &GetIamErrorDomain() noexcept {
  return internal::g_iamErrorDomain;
}

/// @brief Makes Error Code instances from the Iam Error Domain.
///  The returned @c ErrorCode instance always references to @c IamErrorDomain.
/// @param[in] code  an error code identifier from the @c IamErrc enumeration
/// @param[in] data  supplementary data for the error description
/// @returns an instance of @c ErrorCode created according the arguments
inline constexpr ara::core::ErrorCode
MakeErrorCode(IamErrorDomain::Errc code,
              ara::core::ErrorDomain::SupportDataType data) noexcept {
  return core::ErrorCode(static_cast<core::ErrorDomain::CodeType>(code),
                         GetIamErrorDomain(), data);
}

} // namespace iam
} // namespace ara

#endif
