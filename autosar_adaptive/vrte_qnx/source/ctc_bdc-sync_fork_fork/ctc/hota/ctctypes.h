/*************************************************************************
  CTC++, Test Coverage Analyzer for C/C++, Version 9.1.4.1

  MODULE       : ctctypes.h
  PART OF      : CTC/LIBRARY Host-Target support
  DESCRIPTION  : This header defines the generally used types and macros
                 of CTC++ library

                 This file should not be modified by the user.

                 Verifysoft Technology GmbH
**************************************************************************/

#if !defined(_CTCTYPES_H)
#define _CTCTYPES_H

/************************* PUBLIC DEFINES ******************************/

/*
 * MANIFEST CONSTANTS:
 * - MAX_COUNTER: maximum value of a counter variable
 * - MAX_TIMER: maximum value of a timer variable
 * - MAX_TESTCASE_NAME: maximum length of a test case name
 */

#if !defined(MAX_COUNTER)
#  define MAX_COUNTER      4294967295UL
#endif

#if !defined(MAX_TIMER)
#  define MAX_TIMER        2147483647L
#endif

#define MAX_TESTCASE_NAME  32

/*
   CTC_CWRAP_START/END: extern "C" wrappers for C++ compilation
*/

#if !defined(CTC_CWRAP_START)
#  ifdef __cplusplus
#    define CTC_CWRAP_START extern "C" {
#  else
#    define CTC_CWRAP_START
#  endif
#endif
#if !defined(CTC_CWRAP_END)
#  ifdef __cplusplus
#    define CTC_CWRAP_END   }
#  else
#    define CTC_CWRAP_END
#  endif
#endif

/*************************************************************************
   Type definitions
   - CTC_COUNTER: type of the counter value, 32-bit
   - CTC_TIMER: type of the timer value, 32-bit
   - CTC_LONG: like 'long' but enforced to 32-bit if compiler has it
               already 64-bit
   - CTC_ULONG: like 'unsigned long' but ensured to be 32-bit
   - CTC_MODULE_INFO: type of the module information structure
   - CTC_STATUS : status codes
**************************************************************************/

#if !defined(CTC_COUNTER)
#  if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ > 4
     typedef unsigned int CTC_COUNTER;
#  else
     typedef unsigned long CTC_COUNTER;
#  endif
#endif

#if !defined(CTC_TIMER)
#  if defined(__HP_aCC) || defined(__HP_cc) || \
      defined(__hpux) || defined(__hpux__)
   /* HPUX aC++/cc/g++/gcc */
     typedef unsigned int CTC_TIMER;
#  else
#    if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ > 4
       typedef int CTC_TIMER;
#    else
       typedef long CTC_TIMER;
#    endif
#  endif
#endif

#if !defined(CTC_LONG)
#  if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ > 4
     typedef int CTC_LONG;
#  else			      
     typedef long CTC_LONG;
#  endif
#endif

#if !defined(CTC_ULONG)
#  if defined(__SIZEOF_LONG__) && __SIZEOF_LONG__ > 4
     typedef unsigned int CTC_ULONG;
#  else			      
     typedef unsigned long CTC_ULONG;
#  endif
#endif

typedef struct CTC_MODULE_INFO {
    /* Path of the source file */
    const char *source_path;

    /* Path of the datafile (usually absolute) */
    const char *dat_file;

    /* Time of the instrumentation */
    CTC_LONG time_stamp;
    
    /* Fingerprint of the instrumented file */
    CTC_ULONG finger_print;

    /* Rewrite count and update count of module data */
    unsigned int rewrite_count;
    unsigned int update_count;

    /* Number of function, jump, true/false, multicondition and
       timer/maxtimer counters */
    CTC_ULONG num_s, num_j, num_tf, num_c, num_time;

    /* Pointers to counter arrays (function, jump, true, false,
       multicondition, timer and maxtimer) */
    CTC_COUNTER *ctc_s, *ctc_j, *ctc_t, *ctc_f, *ctc_c;
    CTC_TIMER   *ctc_time, *ctc_maxtime;

    /* Pointer to the next registered module */
    struct CTC_MODULE_INFO* next;
} CTC_MODULE_INFO;

typedef enum
{
    ok,
    bad_number_format,
    bad_stamp,
    bad_configuration_parameter,
    close_error,
    create_error,
    licence_error,
    missing_configuration_parameter,
    open_error,
    out_of_memory,
    read_error,
    write_error,
    lock_error,
    unlock_error,
    bad_environment_variable,
    corrupted_module,
    corrupted_datafile,
    bad_testcase_name
} CTC_STATUS;

#endif /* _CTCTYPES_H */
