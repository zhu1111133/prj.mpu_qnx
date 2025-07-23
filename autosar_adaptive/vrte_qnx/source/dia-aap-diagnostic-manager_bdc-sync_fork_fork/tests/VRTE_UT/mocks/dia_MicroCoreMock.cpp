/// @file
/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <dia_MicroCore.h>

namespace dia {

namespace ukernel {

bool                     isMicrocoreReturnsNull = false;
dia::ukernel::MicroCore* MicroCore::mpInstance { nullptr };
std::vector<std::string> MicroCore::mArgv;

MicroCore* getInstanceOfMicroCore()
{
   return MicroCore::getInstance();
}

} //ukernel

} //dia
