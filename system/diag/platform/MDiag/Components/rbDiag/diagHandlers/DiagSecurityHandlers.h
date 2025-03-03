#ifndef DIAGSECURITYHANDLERS_H_
#define DIAGSECURITYHANDLERS_H_
#include "Dispatcher.h"

namespace Diag{
namespace MDiag{
namespace Security{

/**
* @brief The FirewallControl class is used for FirewallControl
*/

DEF_DISPACTHER_HANDLER(FirewallControl)

/**
* @brief The SetLifeCycle class is used for set life cycle
* DID: FD0A
*/

DEF_DISPACTHER_HANDLER(SetLifeCycle)

/**
* @brief The GetLifeCycle class is used for get life cycle
* DID: FD0C
*/

DEF_DISPACTHER_HANDLER(GetLifeCycle)

/**
* @brief The injectkey class is used for inject key start routine
* DID: FE23
*/

DEF_DISPACTHER_HANDLER(InjectKey)

/**
* @brief The GetKeyInjectResult class is used for Get Key Inject Result request routine result
* DID: FE23
*/

DEF_DISPACTHER_HANDLER(GetKeyInjectResult)

/**
* @brief The GetALLKeyInjectResult class is used for Get ALL Key Inject Result
* DID: FDE2
*/

DEF_DISPACTHER_HANDLER(GetALLKeyInjectResult)

} // Security
} // MDiag
} // Diag
#endif //DIAGSECURTYHANDLERS_H_
