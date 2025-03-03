
#ifndef COMMON_PM_SOC_MODE_BIT_HELPER
#define COMMON_PM_SOC_MODE_BIT_HELPER

#include <cstdint>

namespace stm
{
namespace launch
{

constexpr const uint32_t    IN_NORMAL    = 1u;
constexpr const uint32_t    IN_HOL       = 2u;
constexpr const uint32_t    IN_HIL       = 4u;
constexpr const uint32_t    IN_SWUPDATE  = 8u;
constexpr const uint32_t    IN_DV        = 16u;
constexpr const uint32_t    IN_CF        = 32u;
constexpr const uint32_t    IN_EOL       = 64u;
constexpr const uint32_t    IN_RCM       = 128u;

}  // namespace launch
}  // namespace stm

#endif
