
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_TIMEBASEWRITERFACTORY_H_
#define ARA_TSYNC_INTERNAL_TIMEBASEWRITERFACTORY_H_

#include <memory>

#include "ara/core/string_view.h"

namespace ara {
namespace tsync {

class ITimeBaseWriter;

class TimeBaseWriterFactory {
    public:
        using PointerType = std::unique_ptr<ITimeBaseWriter>;
        
        static PointerType Create(ara::core::StringView name, std::size_t max_size, bool is_owner = false);
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TIMEBASEWRITERFACTORY_H_
