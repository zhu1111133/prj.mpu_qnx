#include "Trace.hpp"

#ifdef __QNX__
#include <sys/neutrino.h>
#include <sys/trace.h>
#endif

#include <unistd.h>

#ifdef __QNX__
exm::trc::Trace::Trace() noexcept
{
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    (void)TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 101, "First constructor");
}
#endif

#ifdef __QNX__
void exm::trc::Trace::mainEntrance()
{
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    (void)TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 102, "Entered main");
}
#endif

#ifdef __QNX__
void exm::trc::Trace::emStarted()
{
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    (void)TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 103, "EM started");
}
#endif