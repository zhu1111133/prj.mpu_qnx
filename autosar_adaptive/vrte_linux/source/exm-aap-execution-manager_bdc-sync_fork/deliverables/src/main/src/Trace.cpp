#include "Trace.hpp"

#ifdef __QNX__
#include <sys/neutrino.h>
#include <sys/trace.h>
#endif

#include <unistd.h>

exm::trc::Trace::Trace()
{
#ifdef __QNX__
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    (void)TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 101, "First constructor");
#endif
}

void exm::trc::Trace::mainEntrance()
{
#ifdef __QNX__
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    (void)TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 102, "Entered main");
#endif
}

void exm::trc::Trace::emStarted()
{
#ifdef __QNX__
    /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
    (void)TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 103, "EM started");
#endif
}