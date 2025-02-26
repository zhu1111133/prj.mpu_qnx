#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ERBDIAGMONITORACTION_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ERBDIAGMONITORACTION_H_

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

enum class ERbDiagMonitorAction : std::uint8_t
{
   kClearPrestore      = 0x00,
   kFailed             = 0x01,
   kFdcThreshodReached = 0x02,
   kPassed             = 0x03,
   kPresore            = 0x04,
   kResetTestFailed    = 0x05
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
