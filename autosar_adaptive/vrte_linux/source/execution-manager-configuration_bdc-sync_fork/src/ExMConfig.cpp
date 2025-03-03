//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

    ExMConfig exmConfig;
    ILoaderControl& getLoaderControl()
    {
        return exmConfig;
    }
    
    StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
    {
        // This method shall be left empty since the coniguration of any XAAP project shall be done via ARXML.

        return StdReturnType::OK;
    }
        
    StdReturnType ExMConfig::join()
    {
        return StdReturnType::OK;
    }       

    StdReturnType ExMConfig::cancel()
    {
        return StdReturnType::OK;
    }

} /* namespace ldr */
} /* namespace exm */

