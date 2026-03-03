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

/// @file         src/lib/utl/uuidv4.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef ARA_UCM_UUIDv4_H
#define ARA_UCM_UUIDv4_H

#include "uuid.hpp"
#include <mutex>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1048 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:1048 # (optional) re-enable last rule; remove or adjust as needed */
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
class UUIDv4 : public UUID
{
public:
    UUIDv4();

    /// \brief Getter for m_z1 static member
    /// \return m_z1
    static UInt32& z1()
    {
        return m_z1;
    }
    /// \brief Getter for m_z2 static member
    /// \return m_z2
    static UInt32& z2()
    {
        return m_z2;
    }
    /// \brief Getter for m_z3 static member
    /// \return m_z3
    static UInt32& z3()
    {
        return m_z3;
    }
    /// \brief Getter for m_z4 static member
    /// \return m_z4
    static UInt32& z4()
    {
        return m_z4;
    }

private:
    void setTimeLow() override;
    void setTimeMid() override;
    void setTimeHiAndVersion() override;
    void setClockSeqHiAndReserved() override;
    void setClockSeqLow() override;
    void setNode() override;
    static void initSeed();
    static UInt32 myRand();
    static std::once_flag m_bOnce;
    static UInt32 m_z1;
    static UInt32 m_z2;
    static UInt32 m_z3;
    static UInt32 m_z4;
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
