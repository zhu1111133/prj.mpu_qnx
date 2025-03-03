#include "DiagIncHandler.h"

DiagIncHandler& DiagIncHandler::getInstance()
{
    static DiagIncHandler sInstance;
    return sInstance;
}