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
#ifndef EXM_CONFIG_MANUAL_LOADER_HPP_INCLUDED
#define EXM_CONFIG_MANUAL_LOADER_HPP_INCLUDED

#include "ldr/ILoaderRegistrar.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace config
{

/// @brief Loads the configruation from the ecucfg into the mfe.
class Loader
{
public:
    /// @brief Constructor
    Loader(ldr::ILoaderRegistrar&);

    /// @brief Configures the exm: configruation from the ecucfg will be loaded into the mfe.
    StdReturnType Configure();
};

} // namespace em
} // namespace exm

#endif //
