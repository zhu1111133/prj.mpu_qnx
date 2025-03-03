//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"

// Proxies
#ifdef CM_ACTIVATED
#include "componentstate.hpp"
#endif

#include "genericproxy.hpp"
#include "logging.hpp"

#include <cstdlib>  // EXIT_FAILURE

static constexpr char c_AppName[]       = "/ara-exampleapp";
static constexpr char c_aralogContext[] = "EAPP";

int main()
{
    CApp app(c_AppName, c_aralogContext);
    if (!app.init())
    {
        return EXIT_FAILURE;
    }

#ifdef CM_ACTIVATED
    ComponentState componentState;
    componentState.addComponent("ExampleComponent", "1");
#endif

    GenericProxy genericProxy("GenericStmInterface", "cm_state");

    LOG_INFO() << c_aralogContext << ": startup complete";

    app.waitForSigterm();

    return app.deinit();
}
