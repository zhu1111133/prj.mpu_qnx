/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_ICRC_FACTORY_H
#define UTILS_ICRC_FACTORY_H

#include "utils/icrc.h"

#include "ara/core/result.h"

#include <cstdint>
#include <memory>

namespace utils
{

class ICrcFactory
{
public:
    ICrcFactory() = default;
    virtual ~ICrcFactory() = default;

    virtual ara::core::Result<std::shared_ptr<CICrc>>
    create(std::size_t length, CrcAlgo algorithm) = 0;

protected:
    ICrcFactory(const ICrcFactory&) = default;
    ICrcFactory&
    operator=(const ICrcFactory&) = default;
    ICrcFactory(ICrcFactory&&) = default;
    ICrcFactory&
    operator=(ICrcFactory&&) = default;
};

}  // namespace utils

#endif  // UTILS_ICRC_FACTORY_H
