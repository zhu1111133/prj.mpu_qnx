/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/uuidv4.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "uuidv4.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
UInt32 UUIDv4::m_z1{};
UInt32 UUIDv4::m_z2{};
UInt32 UUIDv4::m_z3{};
UInt32 UUIDv4::m_z4{};
std::once_flag UUIDv4::m_bOnce{};

UUIDv4::UUIDv4()
    : UUID{}
{
    std::call_once(m_bOnce, initSeed);
    UUIDv4::setTimeLow();
    UUIDv4::setTimeMid();
    UUIDv4::setTimeHiAndVersion();
    UUIDv4::setClockSeqHiAndReserved();
    UUIDv4::setClockSeqLow();
    UUIDv4::setNode();
}

// LFSR113 Pierre L'Ecuyer
UInt32 UUIDv4::myRand()
{
    UInt32 b = 0;
    b = ((UUIDv4::z1() << 6U) ^ UUIDv4::z1()) >> 13U;
    UUIDv4::z1() = ((UUIDv4::z1() & 4294967294U) << 18U) ^ b;
    b = ((UUIDv4::z2() << 2U) ^ UUIDv4::z2()) >> 27U;
    UUIDv4::z2() = ((UUIDv4::z2() & 4294967288U) << 2U) ^ b;
    b = ((UUIDv4::z3() << 13U) ^ UUIDv4::z3()) >> 21U;
    UUIDv4::z3() = ((UUIDv4::z3() & 4294967280U) << 7U) ^ b;
    b = ((UUIDv4::z4() << 3U) ^ UUIDv4::z4()) >> 12U;
    UUIDv4::z4() = ((UUIDv4::z4() & 4294967168U) << 13U) ^ b;
    const UInt32 result = (UUIDv4::z1() ^ UUIDv4::z2() ^ UUIDv4::z3() ^ UUIDv4::z4());
    return result;
}

void UUIDv4::setTimeLow()
{
    auto& container = getUuidType().getMember().getTimeLow();
    for (std::uint8_t& tmp : container) {
        tmp = static_cast<std::uint8_t>(myRand() % 255U);
    }
}

void UUIDv4::setTimeMid()
{
    auto& container = getUuidType().getMember().getTimeMid();
    for (std::uint8_t& tmp : container) {
        tmp = static_cast<std::uint8_t>(myRand() % 255U);
    }
}

void UUIDv4::setTimeHiAndVersion()
{
    auto& container = getUuidType().getMember().getTimeHi();
    for (std::uint8_t& tmp : container) {
        tmp = static_cast<std::uint8_t>(myRand() % 255U);
    }
    /// @note Set the four most significant bits (bits 12 through 15) of the
    ///       m_timeHiAndVersion field to the 4-bit version number from
    ///       Section 4.1.3.
    getUuidType().getMember().getTimeHi()[0UL] &= static_cast<unsigned char>(0x0F);
    getUuidType().getMember().getTimeHi()[0UL] |= static_cast<unsigned char>(0x40);
}

void UUIDv4::setClockSeqHiAndReserved()
{
    getUuidType().getMember().getClockSeqHi() = static_cast<std::uint8_t>(myRand() % 255U);
    /// @note Set the two most significant bits (bits 6 and 7) of the
    ///       m_clockSeqHiAndReserved to zero and one, respectively.
    getUuidType().getMember().getClockSeqHi() &= static_cast<unsigned char>(0x3F);
    getUuidType().getMember().getClockSeqHi() |= static_cast<unsigned char>(0x40);
}

void UUIDv4::setClockSeqLow()
{
    getUuidType().getMember().getClockSeqLow() = static_cast<std::uint8_t>(myRand() % 255U);
}

void UUIDv4::setNode()
{
    auto& container = getUuidType().getMember().getNode();
    for (std::uint8_t& tmp : container) {
        tmp = static_cast<std::uint8_t>(myRand() % 255U);
    }
}

void UUIDv4::initSeed()
{
    /* PRQA S 2427 EOF # RB_DEVIATION_PJ-W3_qacpp_2427 */
    struct timespec spec
    {
    };
    std::ignore = clock_gettime(CLOCK_REALTIME, &spec);
    constexpr std::uint64_t mMILLISECONDS_TO_NANOSECONDS_FACTOR{1000000U};
    constexpr std::uint64_t mSECONDS_TO_MILLISECONDS_FACTOR{1000U};
    const std::uint64_t ms{static_cast<UInt32>(spec.tv_sec) * mSECONDS_TO_MILLISECONDS_FACTOR + static_cast<UInt32>(spec.tv_nsec) / mMILLISECONDS_TO_NANOSECONDS_FACTOR};  // Convert nanoseconds to milliseconds
    m_z1 = static_cast<UInt32>(ms);
    m_z2 = static_cast<UInt32>(ms);
    m_z3 = static_cast<UInt32>(ms);
    m_z4 = static_cast<UInt32>(ms);
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
