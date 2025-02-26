// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @attention Disclaimer - This is currently under development, therefore
/// it should not be used by clients
//==============================================================================

#include "ara/tsync/tsync.h"

#include <mutex>

#include "tsync-utility-lib/TsyncIdMappingsHandler.h"

namespace ara {
namespace tsync {

static std::once_flag o_flag;
static TsyncIdMappingsHandler id_mappings_handler;

static void DoInit(const TsyncIdentifierMap& tbrs);

ara::core::Result<void> InitializeTimeBaseResources(const TsyncIdentifierMap& tbrs) {
    ara::core::Result<void> res;

    std::call_once(o_flag, DoInit, tbrs);

    if (!id_mappings_handler.IsEmpty()) {
        res.EmplaceValue();
    }

    return res;
}

void DoInit(const TsyncIdentifierMap& tbrs) {
    for (auto it : tbrs) {
        id_mappings_handler.AddDomainMapping(it.first, it.second);
    }
    id_mappings_handler.CommitMappingsToSharedMemory();
}

}  // namespace tsync
}  // namespace ara
