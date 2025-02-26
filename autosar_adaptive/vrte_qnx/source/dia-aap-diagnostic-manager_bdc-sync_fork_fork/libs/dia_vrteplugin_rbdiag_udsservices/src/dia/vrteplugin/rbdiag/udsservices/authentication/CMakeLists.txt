# @copyright 2023 ETAS GmbH. All rights reserved.

target_sources(rb-dm-rbdiag-udsservices-vrte
    PRIVATE
        "ClientAuthenticationState.h"
        "ClientAuthenticationState.cpp"
        "ClientAuthenticationStateFsm.h"
        "ClientAuthenticationStateFsm.cpp"
        "AuthenticationTypes.h"
        "IAuthenticationManager.h"
        "IAuthenticationStateListener.h"
        "IClientAuthenticationState.h"
        "AuthenticationStateHandler.cpp"
        "AuthenticationStateHandler.h"
        "AuthenticationManager.cpp"
        "AuthenticationManager.h"
        "AuthenticationValidator.cpp"
        "AuthenticationValidator.h"
)
