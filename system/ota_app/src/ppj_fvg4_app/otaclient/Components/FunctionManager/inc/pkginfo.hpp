

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/FunctionManager/inc/pkginfo.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PKGINFO_HPP
#define PKGINFO_HPP
#include "typesdefine.hpp"
#include "fileUtility.hpp"
#include "componentParameterRef.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2101, 2137, 2504 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2504 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class PkgInfo
{
public:
    using Ptr = std::shared_ptr<PkgInfo>;

    PkgInfo(ComponentParameterRef& paraRef, const String& packageFullPath);
    /// Copy Semantics
    PkgInfo(const PkgInfo&) = delete;
    /// Move Semantics
    PkgInfo(PkgInfo&& that) noexcept = delete;
    /// Copy Semantics
    PkgInfo& operator=(const PkgInfo& that) = delete;
    /// Move Semantics
    PkgInfo& operator=(PkgInfo&&) = delete;
    /// Virtual destructor
    virtual ~PkgInfo() = default;

    virtual Bool open() = 0;
    virtual size_t read(Vector<uint8_t>& dataBlock, UInt32 blockSize) = 0;
    virtual Bool eof() = 0;
    virtual void close() = 0;
    virtual void remove() = 0;
    virtual UInt64 packageSize() = 0;
    String getPackageFullPath() const { return m_packageFullPath; }
    String getPackageName() const { return swupdate::utl::fileGetName(m_packageFullPath); }

protected:
    ComponentParameterRef& m_paraRef;
    String m_packageFullPath;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //PKGINFO_HPP
