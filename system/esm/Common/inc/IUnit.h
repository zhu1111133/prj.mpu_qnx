
#ifndef IUNIT_H
#define IUNIT_H

#include <cstdint>

namespace rb
{
namespace esm
{
namespace interfaces
{

class IUnit
{
  public:
    virtual ~IUnit() noexcept = default;

    virtual int32_t Init() = 0;
};

} /* namespace interfaces */
} /* namespace pt */
} /* namespace rb */
#endif /* IUNIT_H_ */
