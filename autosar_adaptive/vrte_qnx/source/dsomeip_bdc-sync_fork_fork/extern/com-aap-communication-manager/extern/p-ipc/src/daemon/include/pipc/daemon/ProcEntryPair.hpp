//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_PROCENTRYPAIR_HPP
#define PIPC_DAEMON_PROCENTRYPAIR_HPP

#include "ProcEntry.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief An unordered pair of proc entries.
 *
 * This class has two pointers to ProcEntries.
 * Since the pair is unordered, a pair {A,B} is considered equal to {B,A}.
 */
struct ProcEntryPair
{
    /** @brief ConnectionState definition. */
    enum class ConnectionState : uint8_t
    {
        kNotConnected,
        kConnected
    };

    /**
     * @brief Default constructor.
     *
     * @remark
     * A default-constructed ProcEntryPair is invalid,
     * but we currently need it since the Registry class uses std::array.
     */
    ProcEntryPair() = default;

    /** @brief Constructor with two ProcEntries. */
    ProcEntryPair(const ProcEntry* proc0, const ProcEntry* proc1)
        : p0(proc0),
          p1(proc1),
          p0ConnectionState(ConnectionState::kNotConnected),
          p1ConnectionState(ConnectionState::kNotConnected)
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const ProcEntryPair& other) const
    {
        bool same = (((p0 == other.p0) && (p1 == other.p1)) || ((p0 == other.p1) && (p1 == other.p0)));
        return same;
    }

    /** @brief The first proc. */
    const ProcEntry* p0{};
    /** @brief The second proc. */
    const ProcEntry* p1{};
    /** @brief The first proc's connection state. */
    ConnectionState p0ConnectionState{};
    /** @brief The second proc's connection state. */
    ConnectionState p1ConnectionState{};
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_PROCENTRYPAIR_HPP
