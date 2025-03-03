//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class empty
//=============================================================================

#include "config/Loader.hpp"

namespace exm
{
namespace config
{

#if (EXM_CONFIG_TYPE_ECUCFG)
Loader::Loader(cfgldr::IFunctionDependencies& mfe_)
    : mfe(mfe_), ecuCfgUtils(mfe.GetEcucfgUtils()), provider(mfe.GetProcessDataBaseProvider()), configLoader(mfe, ecuCfgUtils, provider)
{
}
#else 
Loader::Loader(cfgldr::IFunctionDependencies& mfe_)
    : mfe(mfe_), flatCfgUtils(mfe.GetFlatcfgUtils()), provider(mfe.GetProcessDataBaseProvider()), configLoader(mfe, flatCfgUtils, provider)
{
}
#endif

StdReturnType Loader::Configure()
{
    return configLoader.Configure();
}

}
}
