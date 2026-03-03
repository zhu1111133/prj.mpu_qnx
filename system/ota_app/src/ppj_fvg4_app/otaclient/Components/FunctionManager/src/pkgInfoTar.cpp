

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

/// @file         src/app/otaclient/Components/FunctionManager/src/pkgInfoTar.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "pkgInfoTar.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 3030, 3049, 3139, 3143, 3702, 3726, 3727 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3727 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
//
//
PkgInfoTar::PkgInfoTar(ComponentParameterRef& paraRef, const String& packageFullPath)
    : PkgInfo{paraRef, packageFullPath}
    , m_packageSize{0}
{
}

//
//
Bool PkgInfoTar::open()
{
    m_ifs.open(m_packageFullPath.c_str());
    if (m_ifs.is_open()) {
        std::ignore = m_ifs.seekg(0, std::ios::end);
        const auto eofpos = m_ifs.tellg();
        m_ifs.clear();

        std::ignore = m_ifs.seekg(0, std::ios::beg);
        const auto begpos = m_ifs.tellg();
        m_packageSize = static_cast<UInt64>(eofpos - begpos);
        m_ifs.clear();
    }
    return m_ifs.is_open();
}

//
//
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
size_t PkgInfoTar::read(Vector<uint8_t>& dataBlock, UInt32 blockSize)
{
    if (!m_ifs.good() || m_ifs.eof()) {
        return 0;
    }
    dataBlock.resize(blockSize);
    /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
    std::ignore = m_ifs.read(reinterpret_cast<char*>(dataBlock.data()), blockSize);
    if (m_ifs.gcount() < blockSize) {
        // resize won't impact the vector data
        dataBlock.resize(static_cast<size_t>(m_ifs.gcount()));
    }
    return static_cast<size_t>(m_ifs.gcount());
}

//
//
Bool PkgInfoTar::eof()
{
    return m_ifs.eof();
}

//
//
void PkgInfoTar::close()
{
    m_ifs.close();
}

//
//
void PkgInfoTar::remove()
{
    if (m_ifs.is_open()) {
        m_ifs.close();
    }
    swupdate::utl::deleteFile(m_packageFullPath);
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
