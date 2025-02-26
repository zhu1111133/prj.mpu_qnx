//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      StartupStateStarter.hpp
/// @brief     Declaration/Definition of StartupStateStarter
/// @author    Arnaud Riess
//=============================================================================
#ifndef EXM_CONFIG_ECUCFG_LOADER_HPP_INCLUDED
#define EXM_CONFIG_ECUCFG_LOADER_HPP_INCLUDED

#ifndef EXM_CONFIG_TYPE_ECUCFG
#define EXM_CONFIG_TYPE_ECUCFG 0
#endif

#ifndef EXM_CONFIG_TYPE_FLATCFG
#define EXM_CONFIG_TYPE_FLATCFG 0
#endif

#include "cfgldr/ConfigLoader.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "utils/StdReturnType.hpp"
#include "cfgldr/IFunctionDependencies.hpp"

#if (EXM_CONFIG_TYPE_ECUCFG)
    #include "cfgldr/EcuCfgUtils.hpp"
#endif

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

#if (EXM_CONFIG_TYPE_ECUCFG)
    /// @brief EcuCfg reader
    cfgldr::EcuCfgUtils& ecuCfgUtils;
#elif EXM_CONFIG_TYPE_FLATBUFFER
    /// @brief FlatCfg reader
    cfgldr::FlatCfgUtils& flatCfgUtils;
#endif

    pdbp::ProcessDataBaseProvider& provider;
    /// @brief Translation class between EcuCfgUtils and ILoaderRegistrar.
    cfgldr::ConfigLoader configLoader;
};

} // namespace em
} // namespace exm

#endif //
