//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "utils/Try.hpp"
namespace exm
{
namespace ldr
{

MyLoader myloader;

ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType MyLoader::join()
{
    return StdReturnType::OK;
}

StdReturnType MyLoader::cancel()
{
    return StdReturnType::OK;
}

} /* namespace ldr */
} /* namespace exm */
