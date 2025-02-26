//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef NMMAIN_H_INCLUDED
#define NMMAIN_H_INCLUDED

#include "gmock/gmock.h"

namespace nm
{

class CNmMain
{
public:
    CNmMain(){};
    ~CNmMain(){};

    void mainLoop(){};
};

} // namespace nm

#endif // NMMAIN_H_INCLUDED