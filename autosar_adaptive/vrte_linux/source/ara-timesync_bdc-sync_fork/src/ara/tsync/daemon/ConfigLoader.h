// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_CONFIGLOADER_H_
#define ARA_TSYNC_CONFIGLOADER_H_

#include <ara/core/string_view.h>

#include <fstream>

#include "JsonStore.h"

namespace ara {
namespace tsync {

// TODO (WI-42451): refactor for reading ECU configuration
class ConfigLoader final {
   public:
    ConfigLoader() = default;
    ~ConfigLoader() = default;
    ConfigLoader(const ConfigLoader&) = delete;
    ConfigLoader& operator=(const ConfigLoader&) = delete;

    void Open(ara::core::StringView configPath) noexcept;
    void Parse() noexcept;
    const TimeBaseConfiguration& GetConfig() const noexcept;
    void DumpConfig() noexcept;

   private:
    JsonStore _jsonStore;
    std::ifstream _strm;
    bool _parsed = false;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_CONFIGLOADER_H_
