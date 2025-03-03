#include "evmIncHandler.h"

using Diag::EvM::evmIncHandler;

evmIncHandler& evmIncHandler::getInstance()
{
    static evmIncHandler sInstance;
    return sInstance;
}