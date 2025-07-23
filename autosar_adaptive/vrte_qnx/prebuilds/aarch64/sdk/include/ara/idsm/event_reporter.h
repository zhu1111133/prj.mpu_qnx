//==============================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------------------------------
// copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef EVENT_REPORTER_H
#define EVENT_REPORTER_H

#include <ara/core/instance_specifier.h>
#include <ara/core/span.h>
#include <ara/core/string.h>
#include <ara/idsm/common.h>

namespace ara
{
namespace idsm
{

// {SWS_IDSM_10101}
///@class ara::idsm::EventReporter
///@brief Generate SEv based on various data and request SEv notification
///@attention None
///@note
class EventReporter
{
public:
    // {SWS_IDSM_10301}
    /// @brief Constructor
    /// @param[in] eventType the instance specifier of the port prototype that implements the
    /// security event reporting interface
    /// @returns EventReporter object
    EventReporter(const ara::core::InstanceSpecifier& eventType) noexcept;

    /// @brief Destructor
    virtual ~EventReporter();

    // Copy Constructor: Necessary to comply with coding rule A12-0-1
    EventReporter(EventReporter const&) = delete;

    // Move Constructor: Necessary to comply with coding rule A12-0-1
    EventReporter(EventReporter&&) = delete;

    // Copy assignment operator : Necessary to comply with coding rule A12-0-1
    EventReporter& operator=(EventReporter const&) = delete;

    // Move assignment operator : Necessary to comply with coding rule A12-0-1
    EventReporter& operator=(EventReporter&&) = delete;

    // {SWS_IDSM_10302}
    /// @brief Reports Security Event with optional countType parameter
    /// @param[in] counttype [optional] the number of times security event has been recorded by the
    /// security sensor. If not specified, countType = 1 by default
    void ReportEvent(const CountType counttype = 1U) noexcept;
    // {SWS_IDSM_10303}
    /// @brief Reports Security Event with timestamp and optional countType parameter
    /// @param[in] timestamp the timestamp reported by security sensor
    /// @param[in] counttype [optional] the number of times security event has been recorded by the
    /// security sensor. If not specified, countType = 1 by default
    void ReportEvent(const TimestampType timestamp, const CountType counttype = 1U) noexcept;
    // {SWS_IDSM_10304}
    /// @brief Reports Security Event with contextData and optional countType parameter
    /// @param[in] contextData the context data reported by security sensor
    /// @param[in] counttype [optional] the number of times security event has been recorded by the
    /// security sensor. If not specified, countType = 1 by default
    /* RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "To comply with AUTOSAR specification", true) */
    void ReportEvent(const ContextDataType& contextData, const CountType counttype = 1U) noexcept;
    // {SWS_IDSM_10305}
    /// @brief Reports Security Event with contextData and optional countType parameter
    /// @param[in] contextData the context data reported by security sensor
    /// @param[in] timestamp the timestamp reported by security sensor
    /// @param[in] counttype [optional] the number of times security event has been recorded by the
    /// security sensor. If not specified, countType = 1 by default
    /* RULECHECKER_comment(1, 1, check_cheap_to_copy_in_parameter, "To comply with AUTOSAR specification", true) */
    void ReportEvent(const ContextDataType& contextData,
                     const TimestampType timestamp,
                     const CountType counttype = 1U) noexcept;

#ifndef EVENTREPORTER_CPP_UT
private:
#endif
    /// @brief Initializes the EventReporter object
    /// @param[in] eventType the instance specifier of the port prototype that implements the
    /// security event reporting interface
    void Initialize(const core::InstanceSpecifier& eventType);

    static const uint16_t IDSM_MAX_PROCESS_NAME_LENGTH{248U};
    static const uint16_t IDSM_MAX_INSTANCE_SPECIFIER_STRING_LENGTH{256U};
    ara::core::Array<char, (IDSM_MAX_PROCESS_NAME_LENGTH+1U)> m_processName{};
    ara::core::Array<char, (IDSM_MAX_INSTANCE_SPECIFIER_STRING_LENGTH+1U)> m_instanceSpecifierString{};

    bool m_SocketInitStatus{false};
    std::uint8_t m_count_Retry{0U};
    std::uint8_t m_count_RetryFail{0U};
};

} // namespace idsm
} // namespace ara

#endif // EVENT_REPORTER_H
