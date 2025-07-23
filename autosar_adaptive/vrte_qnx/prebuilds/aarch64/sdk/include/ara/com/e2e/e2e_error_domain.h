//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// Copyright (c) 2020-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
//
/// @file      e2e_error_domain.h.hpp
/// @brief     Definition of COM E2E Error Domain
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_E2E_ERROR_DOMAIN_H
#define ARA_COM_E2E_ERROR_DOMAIN_H

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

namespace ara
{
namespace com
{
namespace e2e
{
/**
 * \brief The E2EErrc enumeration defines the error codes for the E2E Error Domain.
 *
 * \remark
 * @ID{[SWS_CM_EXT_10474]}
 *
 */
enum class E2EErrc : ara::core::ErrorDomain::CodeType
{
    kOk            = 0, ///< No error
    kRepeated      = 1, ///< Data has a repeated counter
    kWrongSequence = 2, ///< Counter jump changed more than the allowed delta.
    kError         = 3, ///< Error not related to counters occurred.
    kNotAvailable  = 4, ///< No value has been received yet.
    kNoNewData     = 5, ///< No new data is available.
};

/**
 * \brief Exception type thrown for E2E errors.
 */
class E2EException : public ara::core::Exception
{
public:
    /**
     * \brief Construct a new E2EException from an ErrorCode.
     * \param errorCode the ErrorCode
     */
    using ara::core::Exception::Exception;
};

/**
 * @brief An error domain for E2E errors.
 *
 * @traceid{SWS_CORE_00221}@tracestatus{draft}
 * @uptrace{RS_AP_00130}
 *
 * \remark
 * @ID{[SWS_CM_EXT_99026]}
 */
class E2EErrorDomain final : public ara::core::ErrorDomain
{
    /**
     * \brief Identifier for E2E Error Domain
     *
     * \remark
     * @ID{[SWS_CM_EXT_99026]}
     */
    constexpr static ErrorDomain::IdType kId{0x8000000000001268};

public:
    /**
     * \brief Alias for the error code value enumeration
     *
     *  @traceid{SWS_CORE_00231}@tracestatus{draft}
     *  @uptrace{RS_AP_00130}
     */
    using Errc = E2EErrc;

    /**
     * \brief Alias for the exception base class
     */
    using Exception = E2EException;

    /** \brief Default constructor */
    constexpr E2EErrorDomain() noexcept : ErrorDomain(kId)
    {
    }

    /**
     * \brief Return the "shortname" of this error domain.
     * \return "E2E"
     *
     * \remark
     * @ID{[SWS_CM_EXT_99026]}
     */
    const char* Name() const noexcept override
    {
        return "E2E";
    }

    /**
     * \brief Translate an error code value into a text message.
     * \param errorCode  the error code value
     * \return the text message, never nullptr
     */
    const char* Message(ara::core::ErrorDomain::CodeType errorCode) const noexcept override
    {
        Errc const code{static_cast<Errc>(errorCode)};
        const char* returnMessage;
        switch (code)
        {
        case Errc::kOk:
            returnMessage = "No Error.";
            break;
        case Errc::kRepeated:
            returnMessage = "Data has a repated counter.";
            break;
        case Errc::kWrongSequence:
            returnMessage = "Counter jump changed more than the allowed delta.";
            break;
        case Errc::kError:
            returnMessage = "Error not related to counters occurred.";
            break;
        case Errc::kNotAvailable:
            returnMessage = "No value has been received yet.";
            break;
        case Errc::kNoNewData:
            returnMessage = "No new data is available.";
            break;
        default:
            returnMessage = "Unknown error.";
            break;
        }
        return returnMessage;
    }

    /**
     * \brief Throws the exception type corresponding to the given ErrorCode.
     * \param errorCode the ErrorCode instance
     */
    // RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "required parameters are passed by const reference, so it's cheap to copy and doesn't impact performance", false)
    [[noreturn]] void ThrowAsException(ara::core::ErrorCode const& errorCode) const noexcept(false) override
    {
        ara::core::ThrowOrTerminate<Exception>(errorCode);
    }
};

namespace internal
{
constexpr E2EErrorDomain g_E2EErrorDomain;
}

/**
 * \brief Return a reference to the global E2EErrorDomain.
 * \returns the ComErrorDomain
 *
 * @uptrace{SWS_CORE_05280}
 */
inline constexpr ara::core::ErrorDomain const& GetE2EErrorDomain() noexcept
{
    return internal::g_E2EErrorDomain;
}

/** \brief Create a new ErrorCode within CoreErrorDomain.
 *
 * This function is used internally by constructors of ErrorCode. It is usually not
 * used directly by users.
 *
 * \param code the CoreErrorDomain-specific error code value
 * \param data optional vendor-specific error data
 * \returns a new ErrorCode instance
 *
 * @uptrace{SWS_CORE_05290}
 */
inline constexpr ara::core::ErrorCode MakeErrorCode(E2EErrc code,
                                                    ara::core::ErrorDomain::SupportDataType data = 0) noexcept
{
    return ara::core::ErrorCode(static_cast<ara::core::ErrorDomain::CodeType>(code), GetE2EErrorDomain(), data);
}

} // namespace e2e
} // namespace com
} // namespace ara

#endif // ARA_COM_E2E_ERROR_DOMAIN_H
