#ifndef DIAGLCMHANDLERS_H
#define DIAGLCMHANDLERS_H

#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace Lcm {

/**
* @brief The ReadSystemMode class is used for ReadSystemMode
*/
DEF_DISPACTHER_HANDLER(ReadSystemMode)

/**
* @brief The WriteSystemMode class is used for WriteSystemMode
*/
DEF_DISPACTHER_HANDLER(WriteSystemMode)

/**
* @brief The ReadDomainSystemMode class is used for ReadDomainSystemMode
*/
DEF_DISPACTHER_HANDLER(ReadDomainSystemMode)

/**
* @brief The SetToFastSleepMode class is used for SetToFastSleepMode
*/
DEF_DISPACTHER_HANDLER(SetToFastSleepMode)

} // namespace Lcm
} // namespace MDiag
} // namespace Diag
#endif // DIAGLCMHANDLERS_H
