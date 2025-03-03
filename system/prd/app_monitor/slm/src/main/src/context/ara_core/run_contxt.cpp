#include "run_contxt.hpp"

#include "ara/core/initialization.h"
#include <iostream>

namespace prd
{

bool Context::CreateContext() /*PRQA S 4212 ++ #RB_DEVIATION_PJ-W3_qacpp_4212*/
{
    /* Initalize adaptive AUTOSAR middleware components */
    /* the Persistency shall read in the manifest information and prepare the access structures to
       all Key- Value Storages and File Storages that are defined in the manifest */
    const ara::core::Result<void> rt {ara::core::Initialize()};
    if (rt.HasValue() == false) {
        const ara::core::ErrorCode ec {rt.Error()};
        std::cout << "ara::core could not be initialized. Error: " << ec.Message() << "["
            << ec.SupportData() << "]" << std::endl;
        return false;
    }
    return true;
}

bool Context::DestroyContext() /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 4212 ++ #RB_DEVIATION_PJ-W3_qacpp_4212*/
{
    /* all File Storages are persisted, and that not persisted
       values in all Key-Value Storages are dropped */
    const ara::core::Result<void> rt {ara::core::Deinitialize()};
    if (rt.HasValue() == false) {
        return false;
    }

    return true;
}

}  // namespace prd
