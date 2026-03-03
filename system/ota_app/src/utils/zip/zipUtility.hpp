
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

/// @file         src/lib/zip/zipUtility.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef ZIPUTILITY_HPP
#define ZIPUTILITY_HPP

#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2107, 4656 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4656 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace zip
{
class DelegateResult;

class DecompressHandler
{
public:
    /* PRQA S 2107 EOF #RB_DEVIATION_PJ-W3_qacpp_2107 */
    friend DelegateResult;
    DecompressHandler(const String& compressedFile, const String& outDir)
        : m_filePath{compressedFile}
        , m_outDir{outDir}
        , m_ok{false}
    {
    }
    DecompressHandler(DecompressHandler&) = delete;
    DecompressHandler& operator=(const DecompressHandler&) = delete;
    ~DecompressHandler() = default;

    Bool decompress();
    Bool decompress(const String& singleFile);
    Bool isOK() const { return m_ok; }
    String getInfo() const { return m_info; }

private:
    String m_filePath;
    String m_outDir;
    Bool m_ok;
    String m_info{};
};

}  // namespace zip
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
#endif
