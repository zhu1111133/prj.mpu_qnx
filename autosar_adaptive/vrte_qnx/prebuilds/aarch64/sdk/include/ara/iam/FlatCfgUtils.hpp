// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef IAM_FLATCFG_UTILS_HPP
#define IAM_FLATCFG_UTILS_HPP

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "flatcfg/flatcfg.h"
#include "grantCOMPIPC.hpp"
#include "iam_flatcfg_generated.h"
#include <iostream>
#include <mutex>
#include <string>
#include <unordered_map>

namespace ara {
namespace iam {
namespace config {

/// @brief   Helper function that converts flatbuffers::String to
/// ara::core::String and does nullptr checking
/// @details 1. As it is not guaranteed that flatbuffers returns a pointer to a
/// valid string,
///             this has to be checked before the string is used.
///          2. There is no conversion available from flatbuffers::String to
///          ara::core::String, so this
///             has to be done manually for now
///
///          Note: It is planned to replace the flatbuffers:: datatypes with
///          ara::core:: datatypes
inline std::string outputString(const flatbuffers::String *fbStr) {
  if (nullptr == fbStr) {
    return std::string("<NULL>");
  } else {
    return std::string(fbStr->c_str());
  }
}

} // namespace config
} // namespace iam
} // namespace ara

#endif
