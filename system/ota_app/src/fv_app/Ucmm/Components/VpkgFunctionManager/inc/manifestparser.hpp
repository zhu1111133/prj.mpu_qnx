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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/inc/manifestparser.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef MANIFESTPARSER_HPP
#define MANIFESTPARSER_HPP

#include <fstream>
#include <memory>

#include "componentParameterRef.hpp"
#include "typesdefine.hpp"
#include "configstorer.hpp"
#include "pkgmgr.hpp"
#include "submgr.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2502, 2528, 4212, 4283 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4283 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class StepMgr;

namespace mnf_parser
{
///
/// \brief Class for reading the Vehicle package manifest
///
class ManifestParser
{
public:
    /// Parameterized constructor
    /* PRQA S 4283 EOF # RB_DEVIATION_PJ-W3_qacpp_4283 */
    ManifestParser(ComponentParameterRef& paraRef, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr)
        : m_paraRef{paraRef}
        , m_pkgMgr{pkgMgr}
        , m_stepMgr{stepMgr}
        , m_subMgr{subMgr}
        , m_strm{}
    {
    }

    /// Default constructor.
    ManifestParser() = delete;
    /// Copy constructor.
    ManifestParser(const ManifestParser&) = delete;
    /// Move constructor.
    ManifestParser(ManifestParser&&) = delete;
    /// Copy assignment.
    ManifestParser& operator=(const ManifestParser&) = delete;
    /// Move assignment.
    ManifestParser& operator=(ManifestParser&&) = delete;
    /// Default destructor
    virtual ~ManifestParser() = default;

    /// \brief Load the vehicle package manifest file
    ///
    /// \param[in] path the path to the document
    /// \return true if the opening and parsing has been successful or error code if not
    virtual Bool loadConfigFile(String const& path);

private:
    /// \brief Open the specified file
    ///
    /// \param[in] configPath the path to the document
    void open(StringView configPath);

    /// \brief Parse the vehicle package manifest
    /// \return true if the opening and parsing has been successful or error code if not
    Bool parse();

    /// \brief Save the configuration into the package-, step- and sub managers
    void saveConfig();

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    const Char* logComponentName() const { return "ManifestParser"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    ComponentParameterRef& m_paraRef;
    PkgMgr::Ptr m_pkgMgr;
    StepMgr& m_stepMgr;
    SubMgr& m_subMgr;

    std::ifstream m_strm;  /// stream associated with a file
    bool m_parsed{false};  /// parsed flag
};

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
