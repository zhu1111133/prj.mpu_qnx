/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_CICRC_H
#define UTILS_CICRC_H

#include "config/redundancy.h"
#include "utils/pmr.h"

#include <ara/core/result.h>
#include <ara/core/string.h>

namespace utils
{

/// @brief Defer to config for a maintained list of support algorithms.
/// @note  Unsupported algorithms will cause config initialization to fail, so will not be present in runtime config.
using CrcAlgo = ::config::RedundancyHandlingChecksum::AlgorithmFamily;

class CICrc
{
public:
    // TODO: should be pure virtual
    CICrc() = default;
    virtual ~CICrc() = default;

    virtual ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) = 0;
    virtual ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) = 0;

protected:
    CICrc(const CICrc&) = default;
    CICrc&
    operator=(const CICrc&) = default;
    CICrc(CICrc&&) = default;
    CICrc&
    operator=(CICrc&&) = default;
};

}  // namespace utils

#endif  // UTILS_CICRC_H
