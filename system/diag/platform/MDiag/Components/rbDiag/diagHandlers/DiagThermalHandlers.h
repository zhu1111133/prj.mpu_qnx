#ifndef DIAGTHERMALHANDLERS_H
#define DIAGTHERMALHANDLERS_H

#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace Thermal {

/**
* @brief The ReadSocTemperature class is used for start get master temp
* DID: 0xFD29u
*/
DEF_DISPACTHER_HANDLER(ReadSocTemperature)

/**
* @brief The ReadUSSHeathStatus class is used for start get uss status
* DID: 0xFD28u
*/
DEF_DISPACTHER_HANDLER(ReadUSSHeathStatus)

} // namespace Thermal
} // namespace MDiag
} // namespace Diag

#endif // DIAGTHERMALHANDLERS_H
