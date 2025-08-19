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
/// @file time_precision_measurement_type.h
/// @brief A ara::tsync::TimePrecisionMeasurement variable type
///
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#ifndef ARA_TSYNC_TIME_PRECISION_MEASUREMENT_TYPES_H_
#define ARA_TSYNC_TIME_PRECISION_MEASUREMENT_TYPES_H_

#include <cstdint>

namespace ara {
namespace tsync {
/// @brief Structure with detailed data for precision measurement of the Time Slave
/// @traceid{SWS_TS_01400}
struct TimePrecisionMeasurement final {
    /// @brief Seconds of the Local Time Base directly after synchronization with the Global Time Base
    ///
    /// Range: 0..4294967295 (4 Byte)
    /// @traceid{SWS_TS_01401}
    std::uint32_t glbSeconds{};

    /// @brief Nanoseconds of the Local Time Base directly after synchronization with the Global Time Base
    ///
    /// Range: 0..999999999 (4 Byte)
    /// @traceid{SWS_TS_01402}
    std::uint32_t glbNanoSeconds{};

    /// @brief TimeBaseStatus Time Base Status of the Local Time Base directly after synchronization with the Global
    /// Time Base TIMEOUT 0x01            Bit 0 (LSB): 0x00: No Timeout on receiving Synchronisation Messages 0x01:
    /// Timeout on receiving Synchronisation Messages SYNC_TO_GATEWAY 0x04    Bit 2 0x00: Local Time Base is synchronous
    /// to Global Time Master 0x04: Local Time Base updates are based on a Time Gateway below the Global Time Master
    /// GLOBAL_TIME_BASE 0x08   Bit 3 0x00: Local Time Base is based on Local Time Base reference clock only (never
    /// synchronized with Global Time Base) 0x08: Local Time Base was at least synchronized with Global Time Base one
    /// time TIMELEAP_FUTURE 0x10    Bit 4 0x00: No leap into the future within the received time for Time Base 0x10:
    /// Leap into the future within the received time for Time Base exceeds a configured threshold TIMELEAP_PAST 0x20
    /// Bit 5 0x00: No leap into the past within the received time for Time Base 0x20: Leap into the past within the
    /// received time for Time Base exceeds a configured threshold Description Bit 1, 6, and 7 are always 0 (reserved
    /// for future usage) Variables of this type are used to express if and how a Local Time Base is synchronized to the
    /// Global Time Master. The type is a bitfield of individual status bits, although not every combination is
    /// possible, i.e. any of the bits TIMEOUT, TIMELEAP_FUTURE, TIMELEAP_PAST and SYNC_TO_GATEWAY can only be set if
    /// the GLOBAL_TIME_BASE bit is set.
    /// @traceid{SWS_TS_01403}
    std::uint8_t timeBaseStatus{};
    /// @brief Least significant 32 bit of the Virtual Local Time directly after synchronization with the Global Time
    /// Base
    ///
    /// Range: 0..4294967295 (4 Byte)
    /// @traceid{SWS_TS_01404}
    std::uint32_t virtualLocalTimeLow{};
    /// @brief Calculated Rate Deviation directly after rate deviation measurement
    ///
    /// Range: 0..+-32000 (2 Byte)
    /// @traceid{SWS_TS_01405}
    std::int16_t rateDeviation{};
    /// @brief Seconds of the Local Time Base directly before synchronization with the Global Time Base
    ///
    /// Range: 0..4294967295 (4 Byte)
    /// @traceid{SWS_TS_01406}
    std::uint32_t locSeconds{};
    /// @brief Nanoseconds of the Local Time Base directly before synchronization with the Global Time Base
    ///
    /// Range: 0..999999999 (4 Byte)
    /// @traceid{SWS_TS_01407}
    std::uint32_t locNanoSeconds{};
    /// @brief Current propagation delay in nanoseconds
    ///
    /// Range: 0..4294967295 (4 Byte)
    /// @traceid{SWS_TS_01408}
    std::uint32_t pathDelay{};
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TIME_PRECISION_MEASUREMENT_TYPES_H_
