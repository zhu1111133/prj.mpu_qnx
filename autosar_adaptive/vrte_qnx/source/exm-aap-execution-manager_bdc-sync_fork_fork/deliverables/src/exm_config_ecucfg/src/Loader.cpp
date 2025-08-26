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
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class empty
//====================================================================================

#include "config/Loader.hpp"

namespace exm
{
namespace config
{

Loader::Loader(cfgldr::IFunctionDependencies& mfe_)
        : mfe(mfe_),
          flatCfgUtils(mfe.GetFlatcfgUtils()),
          provider(mfe.GetProcessDataBaseProvider()),
          configLoader(mfe, flatCfgUtils, provider)
{
}

StdReturnType Loader::Configure()
{
    return configLoader.Configure();
}

} // namespace config
} // namespace exm
