// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "JsonStore.h"

#include <algorithm>
#include <cstring>
#include <iostream>
#include <limits>
#include <sstream>

#include "ara/core/abort.h"
#include "ara/core/string_view.h"

namespace ara {
namespace tsync {

ara::core::StringView kTsyncJsonArrayName = "timebases";
ara::core::StringView kTsyncJsonTimeBaseName = "name";
ara::core::StringView kTsyncJsonTimeBaseType = "type";
ara::core::StringView kTsyncJsonTimeBaseId = "id";
ara::core::StringView kTsyncJsonTimeBaseRef = "ref";
ara::core::StringView kTsyncJsonTimeBaseTypeSynchronized = "synchronized";
ara::core::StringView kTsyncJsonTimeBaseTypeOffset = "offset";

bool JsonStore::CreateAndEnterSubnodeArrayToObject(const char* name) noexcept {
    if (_parserTimeBaseArrayOpen) {
        std::stringstream ss;
        ss << "JsonStore::CreateAndEnterSubnodeArrayToObject - array named " << name
           << " is not part of timebase configuration.\n";
        ara::core::Abort(ss.str().c_str());
    }

    if (name != kTsyncJsonArrayName) {
        std::stringstream ss;
        ss << "JsonStore::CreateAndEnterSubnodeArrayToObject - array named " << name
           << " is not part of timebase configuration.\n";
        ara::core::Abort(ss.str().c_str());
    }

    _parserTimeBaseArrayOpen = true;
    return true;
}

bool JsonStore::CreateAndEnterSubnodeArrayToArray() noexcept {
    std::cout << "JsonStore::CreateAndEnterSubnodeArrayToArray\n";
    return true;
}

bool JsonStore::CreateAndEnterSubnodeObjectToObject(const char* name) noexcept {
    if (_parserTimeBaseObjectPending) {
        std::stringstream ss;
        ss << "JsonStore::CreateAndEnterSubnodeObjectToObject - object named " << name
           << " is not part of timebase configuration.\n";
        ara::core::Abort(ss.str().c_str());
    }

    _parserTimeBaseObjectPending = true;
    return true;
}

bool JsonStore::CreateAndEnterSubnodeObjectToArray() noexcept {
    if (!_parserTimeBaseArrayOpen) {
        std::stringstream ss;
        ss << "JsonStore::CreateAndEnterSubnodeObjectToArray - timebases can only be specified as part of the timebases array\n";
        ara::core::Abort(ss.str().c_str());
    }
    if (_parserTimeBaseObjectPending) {
        std::stringstream ss;
        ss << "JsonStore::CreateAndEnterSubnodeObjectToArray - timebases do not have array members\n";
        ara::core::Abort(ss.str().c_str());
    }

    _parserTimeBaseObjectPending = true;
    return true;
}

bool JsonStore::AddStringToArray(const char* value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddStringToArray - Unexpected value " << value << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddBoolToArray(const bool value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddBoolToArray - Unexpected value " << (value ? "true" : "false") << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddDoubleToArray(const double value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddDoubleToArray - Unexpected value " << value << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddInt32ToArray(const int32_t value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddInt32ToArray - Unexpected value " << value << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddNullToArray() noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddNullToArray - Unexpected call\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddStringToObject(const char* name, const char* value) noexcept {
    if (!_parserTimeBaseObjectPending) {
        std::stringstream ss;
        ss << "JsonStore::AddStringToObject - Unexpected call\n";
        ara::core::Abort(ss.str().c_str());
    }

    if (name == kTsyncJsonTimeBaseName) {
        ara::core::StringView tmp = value;
        if (!(tmp.size() >= 2)) {
            ara::core::Abort("The name of the time base is too short! It must be longer than two characters.");
        } else if (tmp.front() == '/') {
            ara::core::Abort("The configured name of a timebase cannot start with a \"/\"!");
        } else if (tmp.back() == '/') {
            ara::core::Abort("The configured name of a timebase cannot end with a \"/\"!");
        } else if (TimeBaseConfiguration::GetInstance().GetConfigData(value).name == tmp.data()) {
            std::stringstream ss;
            ss << "JsonStore::AddStringToObject - Timebase " << tmp.data() << " has been defined more than once.\n";
            ara::core::Abort(ss.str().c_str());
        }
        _currenTimeBaseConfig.name = tmp;
    } else if (name == kTsyncJsonTimeBaseType) {
        if (value == kTsyncJsonTimeBaseTypeSynchronized) {
            _currenTimeBaseConfig.type = TimeBaseConfigData::TimeBaseType::Synchronized;
        } else if (value == kTsyncJsonTimeBaseTypeOffset) {
            _currenTimeBaseConfig.type = TimeBaseConfigData::TimeBaseType::Offset;
        } else {
            std::stringstream ss;
            ss << "JsonStore::AddStringToObject - Unknown timebase type: " << value << "\n";
            ara::core::Abort(ss.str().c_str());
        }
    } else if (name == kTsyncJsonTimeBaseId) {
        int conv_id = std::atoi(value);
        if ((conv_id <= 0) || (conv_id > static_cast<int>(std::numeric_limits<std::uint16_t>::max()))) {
            std::stringstream ss;
            ss << "JsonStore::AddStringToObject - id is outside of the valid range: " << value << "\n";
            ara::core::Abort(ss.str().c_str());
        }

        _currenTimeBaseConfig.id = static_cast<uint16_t>(conv_id);
    } else if (name == kTsyncJsonTimeBaseRef) {
        // this parameter has currently no relevance since offset timebases
        // are not supported
        // TODO: Add logic to check if the referenced timebase exists
        _currenTimeBaseConfig.referenced_timebase_name = value;

    }

    else {
        std::stringstream ss;
        ss << "JsonStore::AddStringToObject - " << name << " is not part of a timebase configuration.\n";
        ara::core::Abort(ss.str().c_str());
    }

    return true;
}

bool JsonStore::AddBoolToObject(const char* name, const bool value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddBoolToObject - Unexpected value " << (value ? "true" : "false") << " for " << name << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddDoubleToObject(const char* name, const double value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddBoolToObject - Unexpected value " << value << " for " << name << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddInt32ToObject(const char* name, const int32_t value) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddBoolToObject - Unexpected value " << value << " for " << name << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::AddNullToObject(const char* name) noexcept {
    std::stringstream ss;
    ss << "JsonStore::AddBoolToObject - Unexpected call for " << name << "\n";
    ara::core::Abort(ss.str().c_str());
}

bool JsonStore::CloseArrayAndLeaveSubnode() noexcept {
    if (!_parserTimeBaseArrayOpen) {
        std::stringstream ss;
        ss << "JsonStore::CloseArrayAndLeaveSubnode - Unexpected call, timebase array not opened\n";
        ara::core::Abort(ss.str().c_str());
    }
    _parserTimeBaseArrayOpen = false;
    return true;
}

bool JsonStore::CloseObjectAndLeaveSubnode() noexcept {
    if (!_parserTimeBaseArrayOpen) {
        _parserTimeBaseObjectPending = false;
        return true;
    }
    if (!_parserTimeBaseObjectPending) {
        std::stringstream ss;
        ss << "JsonStore::CloseObjectAndLeaveSubnode - Unexpected call, no pending timebase data\n";
        ara::core::Abort(ss.str().c_str());
    }

    _parserTimeBaseObjectPending = false;
    TimeBaseConfiguration::GetInstance().AddConfigData(_currenTimeBaseConfig);
    _numParsedTimeBases++;

    return true;
}

}  // namespace tsync
}  // namespace ara
