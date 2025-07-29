//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2024] ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "core/pool_allocator.h"

namespace ara {
namespace log {
namespace internal {

StringType to_string(int value);
StringType to_string(long value);
StringType to_string(long long value);
StringType to_string(unsigned value);
StringType to_string(unsigned long value);
StringType to_string(unsigned long long value);
StringType to_string(float value);
StringType to_string(double value);
StringType to_string(long double value);

}  // namespace internal
}  // namespace log
}  // namespace ara
