//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/tools/envprint/main.c
/// @brief     Environment variables printer
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Compare two strings
int comparator(const void* a, const void* b)
{
    return strcmp(*(const char* const *) a, *(const char* const *) b);
}

// Print all environment variables (sorted alphabetically)
void printenv() {
    extern char ** environ;

    size_t size = 0;
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] increment operations are allowed
    for (char ** env = environ; *env; ++env) {
        // coverity[autosar_cpp14_a4_7_1_violation] cannot exceed the maximum range of size_t in 64-bit system
        ++size;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] cannot exceed the maximum range of size_t in 64-bit system
    char **myenv = malloc((size + 1)*sizeof(char*));

    if(NULL != myenv)
    {
        size_t pos = 0;
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] increment operations are allowed
        for (char ** env = environ; *env; ++env) {
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] 'myenv' is an array object, array indexing is allowed
            myenv[pos] = strdup(*env);
            // coverity[autosar_cpp14_a4_7_1_violation] cannot exceed the maximum range of size_t in 64-bit system
            ++pos;
        }
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] 'myenv' is an array object, array indexing is allowed
        myenv[pos] = NULL;

        qsort(myenv,size,sizeof(char*),comparator);
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] increment operations are allowed
        for (char ** e = myenv; *e; ++e) {
            printf("%s\n", *e);
        }
        free(myenv);
    }
}

int main()
{
    printenv();
    return 0;
}
