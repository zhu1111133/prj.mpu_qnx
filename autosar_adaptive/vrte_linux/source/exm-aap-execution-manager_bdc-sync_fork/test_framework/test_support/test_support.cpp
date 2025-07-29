//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//! \file       test_support.cpp
//  \brief      Test support framework implementation.
//  \copyright  Robert Bosch GmbH 2017
//  \author
//  \version
//  \remarks    to be changed by user: no<BR>
//              platform dependent:    no
//
//  <B>Description</B>
// Very lightweight tests framework that simplify and unify test developing.
// First version will log to the console.
//

#include <stdarg.h>
#include <stdio.h>
#include <pthread.h>
#include "test_support.hpp"

// variable to store information if our test did fail
// starting with test pass (let's be optimistic...)
volatile int test_result_failed = 0;
// current test name, default: empty sting i.e. no name
char test_name[250] = {'\0'};
// mutex to make our printing atomic
pthread_mutex_t test_printf_lock = PTHREAD_MUTEX_INITIALIZER;
// mutex to make write and read access to test_name atomic
pthread_mutex_t test_name_lock = PTHREAD_MUTEX_INITIALIZER;
// test variable to do init tasks like buffer allocation only during the first call to test_printf
unsigned int test_printf_init = 0;

int test_printf(const char *format, ...) 
{
    int ret_val;
    va_list args;

    if (test_printf_init == 0)
    {
        // Automatically acquire 1kB buffer with full buffering enabled to prevent intermixed output
        // from different processes
        setvbuf(stdout, NULL, _IOFBF, 1024); 
        test_printf_init = 1;
    }
    
    pthread_mutex_lock(&test_printf_lock);

    va_start(args, format);
    ret_val = vprintf(format, args);
    va_end(args);

    fflush(stdout);
    
    pthread_mutex_unlock(&test_printf_lock);

    return ret_val;
}

void test_start(const char *new_test_name)
{
    pthread_mutex_lock(&test_name_lock);
    strncpy(test_name, (new_test_name), sizeof(test_name) - 1); // the last char shall always be \0 as we never touch it
    pthread_mutex_unlock(&test_name_lock);
}

void test_fail_assert(const char *expr, const char *errmsg, const char *file, unsigned line) 
{
    test_result_failed = 1;

    pthread_mutex_lock(&test_name_lock);
    test_printf("\n%s --> %s (%s:%d)\n%s\n\n", test_name, errmsg, file, line, expr);
    pthread_mutex_unlock(&test_name_lock);
}

void test_fail_binop(unsigned expect, unsigned actual, const char *expr, const char *errmsg, const char *file, unsigned line) 
{
    test_result_failed = 1;

    pthread_mutex_lock(&test_name_lock);
    test_printf("\n%s --> %s (%s:%d)\nExpected: %u%s%u\n\n", test_name, errmsg, file, line, expect, expr, actual);
    pthread_mutex_unlock(&test_name_lock);
}

void test_passed(void) 
{
    if (test_result_failed) 
    {
        test_failed("One or more asserts failed, or TEST_FAILED call has been registered.", __FILE__, __LINE__);
    } 
    else 
    {
        pthread_mutex_lock(&test_name_lock);
        test_printf("\n-----------------------------\n%s: TEST_RESULT=PASS\n-----------------------------\n", test_name);
        pthread_mutex_unlock(&test_name_lock);
    }
}

void test_failed(const char *errmsg, const char *file, unsigned line) 
{
    test_result_failed = 1;

    pthread_mutex_lock(&test_name_lock);
    test_printf("\n-----------------------------\n%s: TEST_RESULT=FAIL --> %s\n-----------------------------\n(%s:%d)\n",
                test_name, errmsg, file, line);
    pthread_mutex_unlock(&test_name_lock);
}
