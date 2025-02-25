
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

/// @file src/app/FlashAdapter/Components/McuUpdater/inc/mcuupdaterparameters.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       HHI2SGH
/// @version
/// @remarks

#ifndef MCU_UPDATER_MCU_UPDATE_PARAMETERS_HPP__
#define MCU_UPDATER_MCU_UPDATE_PARAMETERS_HPP__

#include <iostream>
#include <iterator>
#include <vector>

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace flashadapter
{
// update parameters from MasterMcuUpdateRequest/SlaveMcuUpdateRequest to
// McuUpdateRequest
class McuUpdateParameters
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
public:
    McuUpdateParameters(Vector<UInt8> secKeys, UInt8 programYear, UInt8 programMonth, UInt8 programDay, String fingerPrint, Vector<String> vPkgPath)
        : m_secKeys(std::move(secKeys)), m_programYear(std::move(programYear)), m_programMonth(std::move(programMonth)), m_programDay(std::move(programDay)), m_fingerPrint(std::move(fingerPrint)), m_vPkgPath(std::move(vPkgPath)) {}

    Bool getSecKeys(Vector<UInt8>& keys) const
    {
        Bool ret{false};
        if (!m_secKeys.empty()) {
            keys = m_secKeys;
            ret = true;
        }
        return ret;
    }
    void getProgramingYear(UInt8& year) const
    {
        // valid value 0-255
        year = m_programYear;
    }
    Bool getProgramingMonth(UInt8& month) const
    {
        Bool ret{false};
        // valid value 1-12
        if (m_programMonth >= 1 && m_programMonth <= 12) {
            month = m_programMonth;
            ret = true;
        }
        return ret;
    }
    Bool getProgramingDay(UInt8& day) const
    {
        Bool ret{false};
        // valid value 1-31
        if (m_programMonth >= 1 && m_programMonth <= 31) {
            day = m_programDay;
            ret = true;
        }
        return ret;
    }
    Bool getFingerPrint(String& fingerPrint) const
    {
        Bool ret{false};
        if (!m_fingerPrint.empty()) {
            fingerPrint = m_fingerPrint;
            ret = true;
        }
        return ret;
    }

    Bool getUpdatePkgPath(Vector<String>& pkgPath) const
    {
        Bool ret{false};
        if (!m_vPkgPath.empty()) {
            pkgPath = m_vPkgPath;
            ret = true;
        }
        return ret;
    }

private:
    Vector<UInt8> m_secKeys;
    UInt8 m_programYear;
    UInt8 m_programMonth;
    UInt8 m_programDay;
    String m_fingerPrint;
    Vector<String> m_vPkgPath;
};

}  // namespace flashadapter
}  // namespace bsw
}  // namespace bosch

#endif  // MCU_UPDATER_MCU_UPDATE_PARAMETERS_HPP__
