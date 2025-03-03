/*************************************************************************
  CTC++, Test Coverage Analyzer for C/C++, Version 9.1.4.1

  MODULE       : targcust.c
  PART OF      : CTC/LIBRARY Host-Target support
  DESCRIPTION  : targcust.c implements the target side functions that
                 the user may customize.

                 These functions are called from targdata.c file.

                 This file may (sometimes must!) be customized by the user.

                 Verifysoft Technology GmbH
**************************************************************************/

/* even if attempted, do not instrument this file */
#ifdef __CTC__
#pragma CTC SKIP
#endif

/*********************** STANDARD LIBRARY INCLUDES ***********************/

#ifndef NO_STDLIB
/* for the sake of seeing and using malloc() and exit()... */
#include <stdlib.h>
#endif

/************************* APPLICATION INCLUDES **************************/

#include "ctctypes.h"
#include "targdata.h"

/********************** GLOBAL VARIABLE DEFINITIONS **********************/

/**************************** PRIVATE DEFINES ****************************/

/***************************** PRIVATE TYPES *****************************/

/*************************** PRIVATE VARIABLES ***************************/

/********************* PRIVATE FUNCTION DECLARATIONS *********************/

/*************************** PUBLIC FUNCTIONS ****************************/

/*************************************************************************

   FUNCTION  : ctc_alloc
   PURPOSE   : Allocates block of memory from heap, i.e. a local 'malloc'
               implementation.

               Note 1: If you can't use malloc() from <stdlib.h>, i.e. you
               have to compile this file with -DNO_STDLIB, or if malloc()
               is not implemented in that C library, you have to implement
               this function by yourself.

               Note 2: This function can get called only if at least one
               source file of the code under test is instrumented so that
               the CTC++ counter arrays are allocated from heap. See the
               CTC++ User's Guide, the CTC++ configuration file (ctc.ini)
               and ctc.h for possible use and description of the macros
               CTC_STATIC_COUNTERS and CTC_HEAP_COUNTERS.

   ARGUMENTS : - size: bytes to allocate
   RETURNS   : a void pointer to the allocated space, or 0 if there is
               insufficient memory available

 *************************************************************************/

void* ctc_alloc(unsigned int size)
{
#ifndef NO_STDLIB

    return malloc(size);

#else

    #error Please give a working implementation of ctc_alloc()!
    /* if you can't invent anything, use */
    return 0;
    /* As if heap allocation had failed => headache moves to ctc_error()!
       And ensure that no files are instrumented under -DCTC_HEAP_COUNTERS
    */

#endif
}


/*************************************************************************

   FUNCTION  : ctc_exit
   PURPOSE   : This function terminates the instrumented program, i.e.
               a local 'exit' implementation.

               This function is called if a fatal error is encountered
               (like ctc_alloc() has failed or some other internal sanity
               check has failed), or the user has ordered the program to
               end by inserting #pragma CTC QUIT in the source file
               (hardly ever used).

               THIS FUNCTION MUST NOT RETURN, because the caller side
               assumes this!

   ARGUMENTS : - status : exit status
   RETURNS   : Does not return!

 *************************************************************************/

void ctc_exit(int status)
{
#ifndef NO_STDLIB

    exit(status);

#else

    #error Please give a working implementation of ctc_exit()!
    /* if you can't invent anything, use */
    for (;;) ;  /* HANGS!!!!! Does not return! */

#endif
}


/*************************************************************************

   FUNCTION  : ctc_show_error
   PURPOSE   : Shows an error message.

               The default implementation of this function does nothing.
               The implementation of this function may be written by
               the user if there is available some proper way to report
               errors. See readme.txt for further information.

   ARGUMENTS : - status_code : error code (enum) according to which
                 a message can be selected
   RETURNS   : Nothing

 *************************************************************************/

void ctc_show_error(CTC_STATUS status_code)
{
    return;  /* Does nothing! */

    /* If <stdio.h> is available at the target environment, a natural
       implementation could be...

       #include <stdio.h>
       fprintf(stderr,
               "\n*** CTC++ Host-Target run-time error code %i\n",
               status_code);
    */
}

#ifdef __CTC__
#pragma CTC ENDSKIP
#endif
