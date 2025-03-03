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

Loader::Loader(ldr::ILoaderRegistrar&)
{
}

StdReturnType Loader::Configure()
{
    return StdReturnType::OK;
}

}
}
