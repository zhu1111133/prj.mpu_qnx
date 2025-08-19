// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// @copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file time_validation_measurement_types.h
/// @brief A struct data type  ara::tsync::TimeMasterMeasurementType
///
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#ifndef ARA_TSYNC_MEASUREMENT_TYPES_H_
#define ARA_TSYNC_MEASUREMENT_TYPES_H_

#include <chrono>
#include <cstdint>

#include "ara/tsync/timestamp.h"

namespace ara {
namespace tsync {

/// @brief Structure with detailed data for validation of the Time Master
/// @traceid{SWS_TS_00414}
struct TimeMasterMeasurementType final {
    /// @brief egress timestamp of Sync frame in Global Time
    /// @traceid{SWS_TS_14140}
    ara::tsync::Timestamp preciseOriginTimestamp{};

    /// @brief egress timestamp of Sync frame
    /// @traceid{SWS_TS_14141}
    std::uint64_t syncEgressTimestamp{};

    /// @brief sequence Id of sent Ethernet frame
    /// @traceid{SWS_TS_14142}
    std::uint16_t sequenceId{};
};

/// @brief Structure with detailed data for validation of the Time Slave
/// @traceid{SWS_TS_00415}
struct TimeSlaveMeasurementType final {
    /// @brief preciseOriginTimestamp taken from the received Follow_Up frame
    /// @traceid{SWS_TS_14150}
    ara::tsync::Timestamp preciseOriginTimestamp{};

    /// @brief SyncLocal Time Tuple (Global Time part)
    /// @traceid{SWS_TS_14151}
    ara::tsync::Timestamp referenceGlobalTimestamp{};

    /// @brief ingress timestamp of Sync frame converted to Virtual Local Time
    /// @traceid{SWS_TS_14152}
    std::uint64_t syncIngressTimestamp{};

    /// @brief correctionField taken from the received Follow_Up frame
    /// @traceid{SWS_TS_14153}
    std::int64_t correctionField{};

    /// @brief SyncLocal Time Tuple (Virtual Local Time part)
    /// @traceid{SWS_TS_14154}
    std::uint64_t referenceLocalTimestamp{};

    /// @brief currently valid pDelay value
    /// @traceid{SWS_TS_14155}
    std::uint32_t pDelay{};

    /// @brief sequence Id of received Sync frame
    /// @traceid{SWS_TS_14156}
    std::uint16_t sequenceId{};
};

/// @brief Structure with detailed timing data for the pDelay Initiator
/// @traceid{SWS_TS_00416}
struct PdelayInitiatorMeasurementType final {
    /// @brief egress timestamp of Pdelay_Req in Virtual Local Time
    /// @traceid{SWS_TS_14160}
    std::uint64_t requestOriginTimestamp{};

    /// @brief ingress timestamp of Pdelay_Resp in Virtual Local Time
    /// @traceid{SWS_TS_14161}
    std::uint64_t responseReceiptTimestamp{};

    /// @brief ingress timestamp of Pdelay_Req in Global Time taken from the received Pdelay_Resp
    /// @traceid{SWS_TS_14162}
    ara::tsync::Timestamp requestReceiptTimestamp{};

    /// @brief egress timestamp of Pdelay_Resp in Global Time taken from the received Pdelay_Resp_Follow_Up
    /// @traceid{SWS_TS_14163}
    ara::tsync::Timestamp responseOriginTimestamp{};

    /// @brief value of the Virtual Local Time of the reference Global Time Tuple
    /// @traceid{SWS_TS_14164}
    std::uint64_t referenceLocalTimestamp{};

    /// @brief value of the local instance of the Global Time of the reference Global Time Tuple
    /// @traceid{SWS_TS_14165}
    ara::tsync::Timestamp referenceGlobalTimestamp{};

    /// @brief currently valid pDelay value
    /// @traceid{SWS_TS_14166}
    std::uint32_t pDelay{};

    /// @brief sequence Id of sent Pdelay_Req frame
    /// @traceid{SWS_TS_14167}
    std::uint16_t sequenceId{};
};

/// @brief Structure with detailed timing data for the pDelay Responder
/// @traceid{SWS_TS_00417}
struct PdelayResponderMeasurementType final {
    /// @brief ingress timestamp of Pdelay_Req converted to Virtual Local Time
    /// @traceid{SWS_TS_14170}
    std::uint64_t requestReceiptTimestamp{};

    /// @brief egress timestamp of Pdelay_Resp converted to Virtual Local Time
    /// @traceid{SWS_TS_14171}
    std::uint64_t responseOriginTimestamp{};

    /// @brief value of the Virtual Local Time of the reference Global Time Tuple used to convert
    /// requestReceiptTimestamp and responseOriginTimestamp into Global Time
    /// @traceid{SWS_TS_14172}
    std::uint64_t referenceLocalTimestamp{};

    /// @brief value of the local instance of the Global Time of the reference Global Time Tuple used to convert
    /// requestReceiptTimestamp and responseOriginTimestamp into Global Time
    /// @traceid{SWS_TS_14173}
    ara::tsync::Timestamp referenceGlobalTimestamp{};

    /// @brief sequence Id of received Pdelay_Req frame
    /// @traceid{SWS_TS_14174}
    std::uint16_t sequenceId{};
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_MEASUREMENT_TYPES_H_
