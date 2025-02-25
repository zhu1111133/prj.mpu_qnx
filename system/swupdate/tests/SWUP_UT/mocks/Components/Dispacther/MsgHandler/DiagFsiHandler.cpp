
#include "DiagFsiHandler.h"

#include "gmock/gmock.h"

DiagFsiHandler& DiagFsiHandler::getInstance()
{
    static DiagFsiHandler sInstance;
    return sInstance;
}
