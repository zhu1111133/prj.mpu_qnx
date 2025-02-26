/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_CCRC_FACTORY_H
#define UTILS_CCRC_FACTORY_H

#include "utils/icrc_factory.h"

#include "ara/core/result.h"

#include <cstdint>
#include <memory>

namespace utils
{

class CCrcFactory : public ICrcFactory
{
public:
    ~CCrcFactory()  = default;

    ara::core::Result<std::shared_ptr<CICrc>>
    create(std::size_t length, CrcAlgo algorithm) override;
};

}  // namespace utils

#endif  // UTILS_CCRC_FACTORY_H
