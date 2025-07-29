#include "RigtorpBoundedMpMcQueue.hpp"
#include "common.hpp"
#include "ext_wrappers/RigtorpMpMcQueue.hpp"

REGISTER_QUEUE_BM_SIZES(RigtorpMpMcQueue);
REGISTER_QUEUE_BM_SIZES(RigtorpBoundedMpMcQueue);

REGISTER_QUEUE_BM_MULTITHREADING(RigtorpMpMcQueue);
REGISTER_QUEUE_BM_MULTITHREADING(RigtorpBoundedMpMcQueue);