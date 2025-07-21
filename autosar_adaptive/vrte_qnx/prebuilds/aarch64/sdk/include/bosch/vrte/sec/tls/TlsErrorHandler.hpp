/// @copyright (c) 2024 ETAS GmbH . All rights reserved.

#ifndef TLS_INC_PUBLIC_TLSERRORHANDLER_HPP
#define TLS_INC_PUBLIC_TLSERRORHANDLER_HPP

#include "TlsTypes.hpp"
#include "ara/core/exception.h"

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace tls
{
/// @brief Exception type thrown for TLS errors.
class TlsException : public ara::core::Exception
{
public:
    using ara::core::Exception::Exception;
};

//- @class TlsErrorDomain
///
/// @brief TLS Error Domain class that provides interfaces from ara::core::ErrorDomain
/// such as the name of the domain and the messages associated with each return code.
/// This class is responsible for all errors reported in the TLS namespace.
class TlsErrorDomain final : public ara::core::ErrorDomain
{
    /// @brief Initialiaze ara::core::ErrorDomain::IdType
    constexpr static ara::core::ErrorDomain::IdType kId{0x8000000000000801};

public:
    using Exception = TlsException;
    /// @brief Constructor
    constexpr TlsErrorDomain() noexcept: ara::core::ErrorDomain{kId}
    {
    }

    /// @brief Returns domain name
    /// @return "TLS"
    const char* Name() const noexcept override
    {
        return "TLS";
    }

    /// @brief Translate error code value into text message
    /// @param errorCode ErrorCode identifier using TlsReturnCode convention
    /// @return message text of error code
    const char* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        TlsReturnCode const kCode{static_cast<TlsReturnCode>(errorCode)};
        const char* message{nullptr};

        switch (kCode)
        {
        case TlsReturnCode::kSuccess:
            message = "Success!";
            break;

        case TlsReturnCode::kUnsupported:
            message = "Unsupported parameter!";
            break;

        case TlsReturnCode::kCtxNotInitialized:
            message = "Unitialized context!";
            break;

        case TlsReturnCode::kInvalidParameter:
            message = "Invalid Parameter!";
            break;

        case TlsReturnCode::kClientConnectFailed:
            message = "Client failed to connect!";
            break;

        case TlsReturnCode::kServerAcceptFailed:
            message = "Server failed to accept connection!";
            break;

        case TlsReturnCode::kProtocolLibraryError:
            message = "Protocol library error!";
            break;

        case TlsReturnCode::kReadWriteError:
            message = "Failure to read or write message!";
            break;

        case TlsReturnCode::kPeerUnreachable:
            message = "Unable to reach communication peer!";
            break;

        case TlsReturnCode::kCertificateVerifyFailed:
            message = "Unable to verify certificate!";
            break;

        case TlsReturnCode::kCertificateNotFound:
            message = "Unable to find Certificate!";
            break;

        case TlsReturnCode::kCANotFound:
            message = "Unable to find CA!";
            break;

        case TlsReturnCode::kUnknownCertificate:
            message = "Unknown certificate!";
            break;

        case TlsReturnCode::kKeyNotFound:
            message = "Unable to find the given crypto key!";
            break;

        case TlsReturnCode::kUnknownCipherConfig:
            message = "Unknown crypto cipher configuration!";
            break;

        case TlsReturnCode::kSetCipherListFailure:
            message = "Error when setting cipher list!";
            break;

        case TlsReturnCode::kClearCipherFailure:
            message = "Error when clearing cipher list!";
            break;

        case TlsReturnCode::kCryptoError:
            message = "Error with the crypto service!";
            break;

        case TlsReturnCode::kVersionMismatch:
            message = "Version provided is lower than the allowed minimum version!";
            break;

        case TlsReturnCode::kUndefinedSocket:
            message =
                "Communication socket has not been defined. Please set Endpoint IO functions or "
                "Socket!";
            break;

        case TlsReturnCode::kHandShakeFailed:
            message = "Handshake failed!";
            break;

        case TlsReturnCode::kCreateSecureEndPointFailed:
            message = "Failure creating secure endpoint!";
            break;

        case TlsReturnCode::kSetSocketError:
            message = "Failure setting the communication socket!";
            break;

        case TlsReturnCode::kSendBufferError:
            message = "Could not send! Buffer error.";
            break;

        case TlsReturnCode::kReceiveBufferError:
            message = "Could not receive! Buffer error.";
            break;

        case TlsReturnCode::kSendFailure:
            message = "Failure sending data!";
            break;

        case TlsReturnCode::kReceiveFailure:
            message = "Failure reading data!";
            break;

        case TlsReturnCode::kAlgIdMismatch:
            message = "Provided algorithm doesn't match the certificate!";
            break;

        case TlsReturnCode::kWantReadWrite:
            message = "Non-blocking socket Read/Write notification!";
            break;

        case TlsReturnCode::kRuntimeError:
            message = "Runtime error!";
            break;

        case TlsReturnCode::kCryptoGetPrivateKeyError:
            message = "No private key linked to the certificate!";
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
#pragma CTC ANNOTATION This function cannot be covered in tests because once an exception is raised,code excecution flow will never return back to line 175
#pragma CTC SKIP
#endif
    // clang-format on
    /// @brief Throws exception of error code
    /// @param errorCode an error code identifier from the TlsReturnCode enumeration
    [[noreturn]] void ThrowAsException(const ara::core::ErrorCode& errorCode) const override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
// clang-format off
#if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
/* RULECHECKER_comment(1:0,1:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
#pragma CTC ENDSKIP
#endif
    // clang-format on
};

namespace internal
{
constexpr TlsErrorDomain g_tlsErrorDomain{};
}

/// @brief Return a reference to the global TlsErrorDomain.
/// @returns the TlsErrorDomain
inline constexpr const ara::core::ErrorDomain& GetTlsErrorDomain() noexcept
{
    return internal::g_tlsErrorDomain;
}

/// @brief Makes an Error Code instance from the Tls Error Domain.
/// The returned @c ErrorCode instance always references @c TlsErrorDomain
/// @param[in] code an error code identifier from the @c TlsReturnTypes enumeration
/// @param[in] data supplementary data for the error description
/// @returns an instance of @c ErrorCode created according to the arguments
inline constexpr ara::core::ErrorCode
MakeErrorCode(TlsReturnCode code, ara::core::ErrorDomain::SupportDataType data) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code),
                                GetTlsErrorDomain(),
                                data);
}
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif