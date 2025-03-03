#ifndef DIAGLOGHANDLERS_H__
#define DIAGLOGHANDLERS_H__

#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace Log {

/**
* @brief The StartClearLog class is used for start clear master log
* DID: FE33
*/
DEF_DISPACTHER_HANDLER(StartClearLog)

/**
* @brief The RequestClearLogResult class is used for request clear master log result
* DID: FE33
*/
DEF_DISPACTHER_HANDLER(RequestClearLogResult)


/**
* @brief The StartGatherLog class is used for start gather master log
* DID: FE35
*/
DEF_DISPACTHER_HANDLER(StartGatherLog)

/**
* @brief The RequestGatherLogResult class is used for request gather master result
* DID: FE35
*/
DEF_DISPACTHER_HANDLER(RequestGatherLogResult)

}
} // namespace MDiag
} // namespace Diag

#endif // DIAGLOGHANDLERS_H__
