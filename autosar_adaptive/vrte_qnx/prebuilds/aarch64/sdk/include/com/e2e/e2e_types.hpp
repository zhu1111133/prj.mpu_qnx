//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================
//
/// @file      e2e_types.hpp
/// @brief     Common types for E2E
/// @copyright Robert Bosch GmbH  2022
//=============================================================================

#ifndef E2ETYPES_HPP
#define E2ETYPES_HPP

#include "ara/com/e2e/result.h"

namespace com
{
namespace e2e
{
/// @brief The enumeration class defines the message type
enum class MessageType : uint8_t
{
    kRequest  = 0, ///< Request message
    kResponse = 1, ///< Response message
};

/// @brief The enumeration class defines the message result
enum class MessageResult : uint8_t
{
    kOk    = 0, ///< Request message or normal response message
    kError = 1, ///< Error response message
};

/// @brief The InternalProfileCheckStatus represents the results of the E2E check.
enum class InternalProfileCheckStatus : std::uint8_t
{
    kOk            = 0, ///< The checks of the sample were successful (including counter check).
    kRepeated      = 1, ///< Sample has a repeated counter.
    kWrongSequence = 2, ///< Sample counter jump was bigger than the allowed delta.
    kError         = 3, ///< Error not related to counters occurred (e.g. wrong crc, wrong length, wrong Data ID).
    kNotAvailable  = 4, ///< No sample was received yet. This is used as the initialization value for the E2E state
                        ///< machine, it is not returned by any E2E profile.
    kNoNewData = 5,     ///< No new data is available since the last one.
    kCheckDisabled      ///< No E2E check status available (no E2E protection is configured).
};

/// @brief Class used by E2E Checkers to return the result
class InternalResult
{
public:
    /// @brief Operator overload, to covert the values of the internalResult.checkStatus
    ///        Class to the ara::com::e2e::E2EErrc enum.
    explicit operator ara::com::e2e::E2EErrc() const
    {
        static const ara::com::e2e::E2EErrc errorCodes[] = {
            // ProfileCheckStatus values
            ara::com::e2e::E2EErrc::kOk,            ///< 0, kOk
            ara::com::e2e::E2EErrc::kRepeated,      ///< 1, kRepeated
            ara::com::e2e::E2EErrc::kWrongSequence, ///< 2, kWrongSequence
            ara::com::e2e::E2EErrc::kError,         ///< 3, kError
            ara::com::e2e::E2EErrc::kNotAvailable,  ///< 4, kNotAvailable
            ara::com::e2e::E2EErrc::kNoNewData,     ///< 5, kNoNewData
            ara::com::e2e::E2EErrc::kOk,            ///< 6, kCheckDisabled
            ara::com::e2e::E2EErrc::kError          ///< x, kError for out of bounds values
        };
        constexpr size_t lastIdx{(sizeof(errorCodes) / sizeof(ara::core::ErrorDomain::CodeType)) - 1U};
        size_t n{static_cast<size_t>(checkStatus)};
        n                        = (n < lastIdx) ? n : lastIdx;

        return errorCodes[n];
    }

    /// @brief Operator overload, to adapt the values of the internalResult Class to the ara::com::e2e::Result class.
    explicit operator ara::com::e2e::Result() const
    {
        ara::com::e2e::Result result;
        switch (this->checkStatus)
        {
        case ::com::e2e::InternalProfileCheckStatus::kOk:
            result.checkStatus = ara::com::e2e::ProfileCheckStatus::kOk;
            break;
        case ::com::e2e::InternalProfileCheckStatus::kRepeated:
            result.checkStatus = ara::com::e2e::ProfileCheckStatus::kRepeated;
            break;
        case ::com::e2e::InternalProfileCheckStatus::kWrongSequence:
            result.checkStatus = ara::com::e2e::ProfileCheckStatus::kWrongSequence;
            break;
        case ::com::e2e::InternalProfileCheckStatus::kCheckDisabled:
            result.checkStatus = ara::com::e2e::ProfileCheckStatus::kCheckDisabled;
            break;
        case ::com::e2e::InternalProfileCheckStatus::kNoNewData:
        case ::com::e2e::InternalProfileCheckStatus::kNotAvailable:
        case ::com::e2e::InternalProfileCheckStatus::kError:
            result.checkStatus = ara::com::e2e::ProfileCheckStatus::kError;
            break;
        default:
            result.checkStatus = ara::com::e2e::ProfileCheckStatus::kError;
            break;
        }
        result.smStatus = this->smStatus;
        return result;
    }

    /// @brief Check result of the sample
    InternalProfileCheckStatus checkStatus{};

    /// @brief State Machine status after the sample was checked
    ara::com::e2e::SMState smStatus{};
};

} // namespace e2e
} // namespace com

#endif
