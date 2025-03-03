#ifndef ICOMPONENTSWC_H_
#define ICOMPONENTSWC_H_

#include <cstdint>

namespace rb
{
namespace pt
{
namespace interfaces
{

class IComponentSwc
{
  public:
    virtual ~IComponentSwc() noexcept = default;

    virtual int32_t Init() = 0;
    virtual int32_t Run() = 0;
    virtual int32_t Shutdown() = 0;
};

} /* namespace interfaces */
} /* namespace pt */
} /* namespace rb */

#endif /* ICOMPONENTSWC_H_ */
