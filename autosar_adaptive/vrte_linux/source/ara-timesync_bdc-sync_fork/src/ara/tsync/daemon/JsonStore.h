// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_JSONSTORE_H_
#define ARA_TSYNC_JSONSTORE_H_

#include <ara/core/array.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <json/json_parser_interface.h>

#include "TimeBaseConfiguration.h"

namespace ara {
namespace tsync {
class JsonStore final : public bosch::vrte::json::JsonStorerInterface {
   public:
    JsonStore() = default;
    ~JsonStore() = default;
    JsonStore(const JsonStore&) = delete;
    JsonStore& operator=(const JsonStore&) = delete;

    bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override;
    bool CreateAndEnterSubnodeArrayToArray() noexcept override;
    bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override;
    bool CreateAndEnterSubnodeObjectToArray() noexcept override;
    bool AddStringToArray(const char* value) noexcept override;
    bool AddBoolToArray(const bool value) noexcept override;
    bool AddDoubleToArray(const double value) noexcept override;
    bool AddInt32ToArray(const int32_t value) noexcept override;
    bool AddNullToArray() noexcept override;
    bool AddStringToObject(const char* name, const char* value) noexcept override;
    bool AddBoolToObject(const char* name, const bool value) noexcept override;
    bool AddDoubleToObject(const char* name, const double value) noexcept override;
    bool AddInt32ToObject(const char* name, const int32_t value) noexcept override;
    bool AddNullToObject(const char* name) noexcept override;
    bool CloseArrayAndLeaveSubnode() noexcept override;
    bool CloseObjectAndLeaveSubnode() noexcept override;

   private:
    std::size_t _numParsedTimeBases = 0;
    TimeBaseConfigData _currenTimeBaseConfig;
    bool _parserTimeBaseArrayOpen = false;
    bool _parserTimeBaseObjectPending = false;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_JSONSTORE_H_
