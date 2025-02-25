
#include "evmFsiHandler.h"

#include "gmock/gmock.h"

using Diag::EvM::evmFsiHandler;

evmFsiHandler& evmFsiHandler::getInstance()
{
    static evmFsiHandler sInstance;
    return sInstance;
}
