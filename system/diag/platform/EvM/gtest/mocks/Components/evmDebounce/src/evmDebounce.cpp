#include "evmDebounce.h"

using Diag::EvM::evmDebounce;

evmDebounce& evmDebounce::getInstance()
{
    static evmDebounce sInstance;
    return sInstance;
}