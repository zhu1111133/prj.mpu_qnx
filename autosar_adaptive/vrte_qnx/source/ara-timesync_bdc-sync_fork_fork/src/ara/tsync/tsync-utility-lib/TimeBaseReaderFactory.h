
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_TIMEBASEREADERFACTORY_H_
#define ARA_TSYNC_INTERNAL_TIMEBASEREADERFACTORY_H_

#include <memory>

#include "ara/core/string_view.h"

namespace ara {
namespace tsync {

class ITimeBaseReader;

class TimeBaseReaderFactory {   
    public:
        using PointerType = std::unique_ptr<ITimeBaseReader>;
    
        static PointerType Create(ara::core::StringView name, std::size_t max_size);
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TIMEBASEREADERFACTORY_H_
