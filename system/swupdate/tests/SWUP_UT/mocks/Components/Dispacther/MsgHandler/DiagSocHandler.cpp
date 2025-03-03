#include "DiagSocHandler.h"

DiagSocHandler& DiagSocHandler::getInstance()
{
    static DiagSocHandler sInstance;
    return sInstance;
}