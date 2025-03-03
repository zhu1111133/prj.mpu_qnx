
#ifndef IUNIT_H_
#define IUNIT_H_

#include <cstdint>

namespace rb
{
namespace diag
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
