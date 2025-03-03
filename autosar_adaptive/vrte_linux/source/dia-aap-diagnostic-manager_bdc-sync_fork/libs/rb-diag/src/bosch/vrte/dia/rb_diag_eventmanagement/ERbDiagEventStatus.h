#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ERBDIAGEVENTSTATUS_H
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ERBDIAGEVENTSTATUS_H

#include <cstdint>
#include <type_traits>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

enum class ERbDiagEventStatus : std::uint8_t
{
   kTestFailed                         = 0x01, ///< bit 0: TestFailed
   kTestFailedThisOperationCycle       = 0x02, ///< bit 1: TestFailedThisOperationCycle
   kTestNotCompletedThisOperationCycle = 0x40  ///< bit 6: TestNotCompletedThisOperationCycle
};
using ERbDiagEventStatusUnderlyingType = std::underlying_type_t<ERbDiagEventStatus>;

// Bit operators as shown in section 17.5.2.1.3 "Bitmask types" of the C++14 standard
constexpr ERbDiagEventStatus operator&( ERbDiagEventStatus X, ERbDiagEventStatus Y )
{
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
   return static_cast<ERbDiagEventStatus>( static_cast<ERbDiagEventStatusUnderlyingType>( X ) & static_cast<ERbDiagEventStatusUnderlyingType>( Y ) );
}

constexpr ERbDiagEventStatus operator|( ERbDiagEventStatus X, ERbDiagEventStatus Y )
{
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
   return static_cast<ERbDiagEventStatus>( static_cast<ERbDiagEventStatusUnderlyingType>( X ) | static_cast<ERbDiagEventStatusUnderlyingType>( Y ) );
}

constexpr ERbDiagEventStatus operator^( ERbDiagEventStatus X, ERbDiagEventStatus Y )
{
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
   return static_cast<ERbDiagEventStatus>( static_cast<ERbDiagEventStatusUnderlyingType>( X ) ^ static_cast<ERbDiagEventStatusUnderlyingType>( Y ) );
}

constexpr ERbDiagEventStatus operator~( ERbDiagEventStatus X )
{
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
   return static_cast<ERbDiagEventStatus>( static_cast<ERbDiagEventStatusUnderlyingType>( ~static_cast<ERbDiagEventStatusUnderlyingType>( X ) ) );
}

inline ERbDiagEventStatus& operator&=( ERbDiagEventStatus& X, ERbDiagEventStatus Y )
{
   X = X & Y;

   return X;
}

inline ERbDiagEventStatus& operator|=( ERbDiagEventStatus& X, ERbDiagEventStatus Y )
{
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   X = X | Y;

   return X;
}

inline ERbDiagEventStatus& operator^=( ERbDiagEventStatus& X, ERbDiagEventStatus Y )
{
   // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "Exception for BitmaskType, see PWI #38758", false);
   X = X ^ Y;

   return X;
}

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
