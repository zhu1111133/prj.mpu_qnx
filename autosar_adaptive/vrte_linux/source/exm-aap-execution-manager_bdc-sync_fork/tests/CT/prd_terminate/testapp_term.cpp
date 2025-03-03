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
/// @file   testapp_spawn.cpp
/// @brief  This is the code for spawned process for all tests
///
/// The distinction between different tests is made by argv[0]
//=============================================================================

#include <signal.h>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>
#include <cstring>
#include <stdio.h>
#include <libgen.h>
#include <iostream>

#include "test_support.hpp"
#include "FileSync.hpp"
#include "Config.hpp"

#define TEST_PASSED_SYNC(filelock) do { if(FileSync::LockIfPossible(filelock)) { TEST_PASSED(); } } while(0)

int argc;
char** argv;

static void sigterm_ignore(int sig, siginfo_t *siginfo, void *context) {
    (void)sig;
    (void)siginfo;
    (void)context;

    /* ignoring SIGTERM */
}
static void sigterm_handler(int sig, siginfo_t *siginfo, void *context) {
    (void)siginfo;
    (void)context;
     printf("Caught SIGTERM exiting.... \n");
     // terminate program
     exit(sig);
}

void releaseParent() {
    char semname[exm::testing::STRSIZE];
    sprintf(semname, "/%s", basename(argv[0]));

    sem_t* sem = sem_open(semname, O_WRONLY | O_CREAT, 0666, 0);
    if( SEM_FAILED == sem )
        TEST_FAILED( "Could not open semaphore" );

    if( 0 != sem_post(sem) )
        TEST_FAILED( "Could not post semaphore" );
}

int main(int largc, char* largv[])
{
    argc = largc;
    argv = largv;
    
    char* testname = basename(argv[0]);
    char filelockname[500];
    
    sprintf(filelockname, "%s_filelock", testname);

    TEST_START(testname);
    printf("starting test: %s\n", basename(argv[0]));

    /* issue SIGTERM/SIGKILL to an application which has already terminated normally by itself */
    if( (0 == strcmp("testapp_termNormal", basename(argv[0]))) ||
        (0 == strcmp("testapp_killNormal", basename(argv[0])))
      ) {
        TEST_PASSED_SYNC(filelockname); fflush(stdout);
        return 0;
    }

    /* calling SIGTERM/SIGKILL on a process which runs continuously */
    else if( (0 == strcmp("testapp_termSIGTERM", basename(argv[0]))) ||
             (0 == strcmp("testapp_killSIGTERM", basename(argv[0])))
            ) {
        struct sigaction action;
        sigemptyset (&action.sa_mask);
        action.sa_sigaction = &sigterm_handler;
            action.sa_flags = SA_SIGINFO;
            if(0 != sigaction(SIGTERM, &action, NULL))
                TEST_FAILED("sigaction() failed");
        TEST_PASSED_SYNC(filelockname); fflush(stdout);
        releaseParent();
        while(1) usleep(100);
        return 0;
    }

    /* calling SIGTERM/SIGKILL on a process which ignores SIGTERM */
    else if( (0 == strcmp("testapp_termSIGKILL", basename(argv[0]))) ||
             (0 == strcmp("testapp_killSIGKILL", basename(argv[0])))
            ){
        struct sigaction action;
        sigemptyset (&action.sa_mask);
        action.sa_sigaction = &sigterm_ignore;
        action.sa_flags = SA_SIGINFO;
        if(0 != sigaction(SIGTERM, &action, NULL))
            TEST_FAILED("sigaction() failed");
        TEST_PASSED_SYNC(filelockname); fflush(stdout);
        releaseParent();
        while(1) usleep(100);
        return 0;
    }

    /* binary name does not correspond to any test */
    else {
        TEST_FAILED( "Invalid test" );
        return 0;
    }
}


