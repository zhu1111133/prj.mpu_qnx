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

/// @file         src/lib/utl/uuid.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef ARA_UCM_UUID_H
#define ARA_UCM_UUID_H

#include "typesdefine.hpp"
/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 1052, 2176, 2186, 4024 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4024 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class UUID
{
protected:
    virtual void setTimeLow() = 0;
    virtual void setTimeMid() = 0;
    virtual void setTimeHiAndVersion() = 0;
    virtual void setClockSeqHiAndReserved() = 0;
    virtual void setClockSeqLow() = 0;
    virtual void setNode() = 0;

    class UUIDMember
    {
    public:
        /// \brief Getter for the private member m_timeLow
        ///
        /// \return m_timeLow private member as reference
        /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
        Array<std::uint8_t, 4>& getTimeLow() &
        {
            return m_timeLow;
        }
        /// \brief Getter for the private member m_timeMid
        ///
        /// \return m_timeMid private member as reference
        Array<std::uint8_t, 2>& getTimeMid() &
        {
            return m_timeMid;
        }
        /// \brief Getter for the private member m_timeHiAndVersion
        ///
        /// \return m_timeHiAndVersion private member as reference
        Array<std::uint8_t, 2>& getTimeHi() &
        {
            return m_timeHiAndVersion;
        }
        /// \brief Getter for the private member m_clockSeqHiAndReserved
        ///
        /// \return m_clockSeqHiAndReserved private member as reference
        std::uint8_t& getClockSeqHi() &
        {
            return m_clockSeqHiAndReserved;
        }
        /// \brief Getter for the private member m_clockSeqLow
        ///
        /// \return m_clockSeqLow private member as reference
        std::uint8_t& getClockSeqLow() &
        {
            return m_clockSeqLow;
        }
        /// \brief Getter for the private member m_node
        ///
        /// \return m_node private member as reference
        Array<std::uint8_t, 6>& getNode() &
        {
            return m_node;
        }

    private:
        Array<std::uint8_t, 4> m_timeLow;
        Array<std::uint8_t, 2> m_timeMid;
        Array<std::uint8_t, 2> m_timeHiAndVersion;
        std::uint8_t m_clockSeqHiAndReserved;
        std::uint8_t m_clockSeqLow;
        Array<std::uint8_t, 6> m_node;
    };

    /* RULECHECKER_comment(1,1, check_union, "false positive, see PWI #35053", false); */
    /* PRQA S 2176 EOF #RB_DEVIATION_PJ-W3_qacpp_2176 */
    union UUIDType
    {
    public:
        /// \brief Getter for the private member m_id
        ///
        /// \return m_id private member as reference
        Array<std::uint8_t, 16>& getUIDT() &
        {
            return m_id;
        }
        /// \brief Getter for the private member m_member
        ///
        /// \return m_member private member as reference
        UUIDMember& getMember() &
        {
            return m_member;
        }

    private:
        Array<std::uint8_t, 16> m_id;
        UUIDMember m_member;
    };

public:
    /// \brief Calls getUIDT of the actual member
    ///
    /// \return m_id of the current element
    Array<std::uint8_t, 16> getId();

    /// \brief Getter for the private member m_id
    ///
    /// \return m_id private member as reference
    UUIDType& getUuidType() &
    {
        return m_id;
    }
    /// Default constructor.
    UUID() = default;
    /// Copy constructor.
    UUID(const UUID&) = delete;
    /// Move constructor.
    UUID(UUID&&) = delete;
    /// Copy assignment.
    UUID& operator=(const UUID&) = delete;
    /// Move assignment.
    UUID& operator=(UUID&&) = delete;
    /// Virtual default destructor.
    virtual ~UUID() = default;

private:
    /* RULECHECKER_comment(1,1, check_union_object, "false positive, see PWI #35053", false); */
    UUIDType m_id{};
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
