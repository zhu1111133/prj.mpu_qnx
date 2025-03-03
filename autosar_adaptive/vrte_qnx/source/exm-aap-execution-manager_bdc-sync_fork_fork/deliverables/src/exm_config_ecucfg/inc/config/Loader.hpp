//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      StartupStateStarter.hpp
/// @brief     Declaration/Definition of StartupStateStarter
/// @author    Arnaud Riess
//====================================================================================
#ifndef EXM_CONFIG_ECUCFG_LOADER_HPP_INCLUDED
#define EXM_CONFIG_ECUCFG_LOADER_HPP_INCLUDED

#include "cfgldr/ConfigLoader.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "utils/StdReturnType.hpp"
#include "cfgldr/IFunctionDependencies.hpp"

namespace exm
{
namespace config
{

/// @brief Loads the configruation from the ecucfg into the mfe.
class Loader
{
public:
    /// @brief Constructor
    Loader(cfgldr::IFunctionDependencies& mfe_);

    /// @brief Configures the exm: configruation from the ecucfg will be loaded into the mfe.
    StdReturnType Configure();

private:
    /// @brief Reference to ILoaderRegistrar implementation (actual mfe).
    cfgldr::IFunctionDependencies& mfe;

    /// @brief FlatCfg reader
    cfgldr::FlatCfgUtils& flatCfgUtils;

    pdbp::ProcessDataBaseProvider& provider;
    /// @brief Translation class between FlatCfgUtils and ILoaderRegistrar.
    cfgldr::ConfigLoader configLoader;
};

} // namespace config
} // namespace exm

#endif //
