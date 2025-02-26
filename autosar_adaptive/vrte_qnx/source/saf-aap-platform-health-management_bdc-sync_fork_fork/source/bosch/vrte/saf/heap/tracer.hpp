//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BOSCH_VRTE_SAF_HEAP_TRACER_HPP_INCLUDED
#define BOSCH_VRTE_SAF_HEAP_TRACER_HPP_INCLUDED

#include <cstddef>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace heap
{

/// @brief This class provides methods to enable/disable heap measurement.
/// @details This class is only for testing/debugging purpose.
class Tracer
{
public:
    /// @brief Enable heap measurement
    static void Enable();

    /// @brief Disable heap measurement
    /// @details Currently this is unused. However this is needed to debug/test heap allocations during shutdown.
    static void Disable();

private:
    /// @brief Set enable value via dynamically loaded symbol.
    static void SetEnableValue(int value);
};

}  // namespace heap
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
