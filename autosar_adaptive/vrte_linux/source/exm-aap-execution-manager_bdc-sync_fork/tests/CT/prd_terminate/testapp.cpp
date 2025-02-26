//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   testapp.cpp
/// @brief  Definition of class testapp
//=============================================================================

#include <stdlib.h>
#include <unistd.h>
#include <libgen.h>
#include <fstream>
#include <stdio.h>
#include <cstring>

#include "gtest/gtest.h"

void testapp_exitSuccess()
{
    _exit( EXIT_SUCCESS );
}

void testapp_exitFailure()
{
    _exit( EXIT_FAILURE );
}

void testapp_delayedStart()
{
    _exit( EXIT_SUCCESS );
}

void testapp_invalidAppid()
{
    _exit( EXIT_SUCCESS );
}

void testapp_exitAppCrash(const char* vector)
{
    if( strcmp( vector, "testapp_exitSIGKILL" ) == 0 )
    {
        std::ofstream file;
        file.open("testapp_exitSIGKILL.txt");
        if(file)
        {
            file.close();
        }
        else
        {
            FAIL() << "Could not create file testapp_exitSIGKILL.txt\n";
        }

        while(1) {} // waiting for SIGKILL
    }

    if( strcmp( vector, "testapp_exitSIGSEGV" ) == 0 )
    {
        char* name=const_cast<char*>("Hello");
        *name='H';
    }

    if( strcmp( vector, "testapp_exitSIGFPE" ) == 0 )
    {
        int zero = 10 - 10;
        int a = 10 / zero;
        printf( "a=%d\n", a );
    }

    if( strcmp( vector, "testapp_exitSIGILL" ) == 0 )
    {
        __builtin_trap();
    }

    if( strcmp( vector, "testapp_exitSIGTERM" ) == 0 )
    {
        std::ofstream file;
        file.open("testapp_exitSIGTERM.txt");
        if(file)
        {
            file.close();
        }
        else
        {
            FAIL() << "Could not create file testapp_exitSIGTERM.txt\n";
        }

        while(1) {} // waiting for SIGTERM
    }

    else
    {
        FAIL() << "Invalid test vector";
    }

    _exit( EXIT_SUCCESS );
}



