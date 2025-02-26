/*************************************************************************
  CTC++, Test Coverage Analyzer for C/C++, Version 9.1.4.1

  MODULE       : transfer.h
  PART OF      : CTC/LIBRARY Host-Target support
  DESCRIPTION  : This header defines the generally used types and macros
                 of CTC++ library

  DESCRIPTION  : This header defines the internal protocol of coverage
                 data transfer.

                 This file should not be modified by the user.

                 Verifysoft Technology GmbH
**************************************************************************/

/*************************************************************************

    The data is arranged as follows:

    data          ::= START_SEQ
                      modules
                      END_SEQ

    modules       ::= module
                    | modules module

    module        ::= START_MODULE size_array data_arrays

    START_MODULE  ::= MODULE_MARKER END_NUMBER

    size_array    ::= size_path size_datfile size_s size_j size_tf
                      size_c size_timer
    -- so 7 logical integrals

    data_arrays   ::= time_stamp finger_print path datfile
                      data_s data_j data_t data_f  data_c
                      data_timer data_maxtimer
    -- so time_stamp and finger_print are like 1 long integral arrays
    -- path (source name) and datfile name are represented as strings,
       which are converted into number arrays (ending '\0' is not there)
    -- size values are represented by a number
    -- data arrays are represented by number arrays
    -- size_tf and size_timers determine both 2 array sizes

    array         ::= number
                    | array number

    number        ::= numberstr END_NUMBER

    numberstr     ::= numberset
                    | numberstr numberset

    numberset     ::= [0-9A-Za-z]

    START_SEQ     ::= "<START:"
    END_SEQ       ::= ">"
    END_NUMBER    ::= ','

    MODULE_MARKER ::= "MODUL"

    Consecutive zero-encode areas, like "...,0,0,0,0,0,..." can
    be encoded to a "compressed multizero", here to "...,05,...".
    (starts by 0 followed by encoded 0-count)
    
**************************************************************************/



/************************* PUBLIC DEFINES ******************************/

/*
   - START_SEQ, END_SEQ: strings marking the start and end of coverage
     data transmission
   - END_NUMBER: string marking the end of a number
   - MODULE_MARKER: string marking the start of module's coverage data
   - NUMBER_MAP, NUMBER_BASE: character map for the number representation
     in the NUMBER_BASE base
   - MAX_CHARS: size of largest unsigned long given in NUMBER_BASE base,
     including the END_NUMBER string and '\0'
 */

#define START_SEQ     "<START:"
#define END_SEQ       ">"
#define END_NUMBER    ','

#define MODULE_MARKER 0x13B8632D   /* "MODUL" */

#define NUMBER_MAP    "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz"

#define NUMBER_BASE   62

#define MAX_CHARS     20

/* EOF $RCSfile: transfer.h $ */
