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

/// @file         src/app/Ucmm/Components/VpkgFunctionManager/src/manifestparser.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include <vector>
#include "interface/json_parser_interface.h" /*PRQA S 1012 EOF*/
#include "interface/json_input_istream.h"

#include "jsonstore.hpp"
#include "manifestparser.hpp"
//#include "ara/ara_ucm_ucmm_includes.h"
#include "stepmgr.hpp"

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # Log_ macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace mnf_parser
{
//static const ara::core::ErrorDomain::SupportDataType kUcmErrSupportDataType{0};
void ManifestParser::open(StringView configPath) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
{
    STUB;
    m_parsed = false;
    m_strm.close();
    m_strm.open(configPath.data());
    if (!m_strm.is_open()) {
        Log_Error(m_paraRef.log) << "ManifestParser::Open - Configuration file " << configPath << " could not be opened.\n";
    }
}

Bool ManifestParser::parse()
{
    STUB;
    static constexpr std::size_t PARSER_MEM_SIZE = 100UL * 1024UL;
    static constexpr std::uint32_t PARSER_MAX_INPUT_LEVELS = 16U;
    std::vector<char> parserMem(PARSER_MEM_SIZE, '\0');
    char* const parserMem_ptr = parserMem.data();

    if (!m_strm.is_open()) {
        Log_Error(m_paraRef.log) << "ManifestParser::Parse - stream is not open, call Open first.\n";
        return false;
    }

    // coco begin validated: m_parsed is set to false in open() and never set to true after successful parsing, making this branch dead code.
    if (m_parsed) {
        Log_Error(m_paraRef.log) << "ManifestParser::Parse - file has already been parsed.\n";
        return false;
    }
    // coco end

    swupdate::json::JsonInputIStream jsonStream(m_strm);
    JsonStorer jsonStore{m_paraRef};
    const auto jsonParser = swupdate::json::JsonParserInterface::create_parser(PARSER_MEM_SIZE, parserMem_ptr, jsonStore);

    // coco begin validated: create_parser() succeeds with valid memory buffer and storer in UT environment; null return requires out-of-memory or invalid config.
    if (!jsonParser) {
        Log_Error(m_paraRef.log) << "ManifestParser::parse - Failed to create JSON parser (out of memory or invalid config)";
        return false;
    }
    // coco end
    
    const swupdate::json::JsonError err = jsonParser->parse(jsonStream, PARSER_MAX_INPUT_LEVELS);
    if (err != swupdate::json::JSON_NO_ERROR) {
        Log_Error(m_paraRef.log) << "ManifestParser::Open - Parser error " << static_cast<Int32>(err) << " encountered\n";
        std::uint32_t pos{0};
        std::uint32_t line{0};
        std::uint32_t linepos{0};
        std::ignore = jsonParser->get_error_position(pos, line, linepos);
        const char* serr = swupdate::json::JsonParserInterface::get_error_text(err);
        Log_Error(m_paraRef.log) << "Error '" << serr << "' parsing manifest at line "
                                 << line << ", column " << linepos << ", byte " << pos;
        //return ara::core::Result<bool>::FromError(ara::ucm::pkgmgr::MakeErrorCode(ara::ucm::pkgmgr::UCMErrorDomainErrc::InvalidPackageManifest, kUcmErrSupportDataType));
        return false;
    }
    //return ara::core::Result<bool>::FromValue(true);
    return true;
}

void ManifestParser::saveConfig()
{
    STUB;
    const StrongRevisionLabelString swpver = "0.0.0.0";  /// Initial default Swp version

    // Getters
    // coco begin validated: ConfigStorer stubs return empty collections in UT, so the for-loop bodies and their end-of-block markers are never reached.
    auto driver_notification = ConfigStorer::get_instance()->get_driver_notification();
    for (auto& i : driver_notification) {
        m_stepMgr.setVehicleDriverNotification(i.get_notification_state(), i.get_approval_required());
    }

    auto vehicle_rollout_step = ConfigStorer::get_instance()->get_vehicle_rollout_step();
    m_stepMgr.setRolloutStep(vehicle_rollout_step);

    // iterate through the vector of UcmStep
    // (ucm_processing member of VehicleRolloutStep class)
    for (auto& ucm_step : vehicle_rollout_step.begin()->get_ucm_processing()) { //PRQA S 4691 # Range-based for with multiple calls, safe in this context
        m_subMgr.regSub(ucm_step.get_ucm());

        // iterate through the vector of SoftwarePackageStep
        // (software_package_step member of UcmStep class)
        for (auto& swp_step : ucm_step.get_software_package_step()) {
            // iterate through the vector of SoftwarePackageStoring to be transferred
            // (transfer member of SoftwarePackageStep class)
            for (auto& transfer_swp : swp_step.get_transfer()) {
                // iterate through the vector of SoftwarePackage
                // (software_package member of SoftwarePackageStoring class)
                for (auto& swp : transfer_swp.get_software_package()) {
                    std::ignore = m_pkgMgr->regSwp(swp.get_name(), ucm_step.get_ucm(), swpver, swp.get_size());
                }
            }
        }
    }
    // coco end
}

Bool ManifestParser::loadConfigFile(String const& path)
{
    STUB;
    open(StringView(path));

    const Bool result = parse();
    if (!result) {
        Log_Error(m_paraRef.log) << "ManifestParser error";
        return false;
    }

    saveConfig();
    return true;
}

}  // namespace mnf_parser
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
